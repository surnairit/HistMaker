#!/bin/bash


####
#  simple script to launch all calibration systematics on all the signal samples
#  For now it's only working with files in the Config/ directory
#
# Argument is the Calibration uncertainty (ELECPT_SYST_CP, MUONPT_SYST_CP, ELECCALIB_USR_SYSVAR, RECOILCALIB_SYSVAR)
#  you have to set :
#  -out : output directory; actually output dir will be out/$1
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory with the total number of events in front of it(!!)
#     see exemple file syst_samples.txt
#  -selecpath : selection config file path in Config/ repository of your installation
#  -allsystfile : only needed for CP systematic variations : see exemple on eos
#  -varfile : file listing user calib systematic variations with the number of bins, see exemple vars.txt file
#  This will launch a batch of jobs sliced in nevt for each sample with a given selection
####
#########

out=/eos/atlas/user/f/fballi/Histmaker/Nov2018/syst
samples=syst_samples.txt
selecpath=( SigmaWanalysis/wplusenuanalysis_MC_13TeV.config SigmaWanalysis/wminusenuanalysis_MC_13TeV.config SigmaZanalysis/zeeanalysis_MC_13TeV.config ) #This is inside Config directory of your installation
allsystfile=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/2018_v00/allsysts.txt
varfile=${WZDIR}/Scripts/runHTCondorAtCern/vars.txt
jobflav=workday
###


systfile=""
hmpath="${WZDIR}/.."
if [[ $1 = "-h" || $1 = "--help" ]]; then
  echo "launchSystCalib.sh : simple script to launch calibration systematic on the signal samples"
  echo "Using HTcondor@CERN"
  echo "Argument is the Calib uncertainty (ELECPT_SYST_CP, MUONPT_SYST_CP, ELECCALIB_USR_SYSVAR, RECOILCALIB_SYSVAR)"
  echo "ex. use : ./launchSystCalib.sh ELECPT_SYST_CP"
  exit 1
fi

if [[ $1 != ELECPT_SYST_CP && $1 != MUONPT_SYST_CP && $1 != ELECCALIB_USR_SYSVAR && $1 != RECOILCALIB_SYSVAR ]]; then
  echo "$1 is not a calibration uncertainty category (ELECPT_SYST_CP, ELECCALIB_USR_SYSVAR, MUONPT_SYST_CP, RECOILCALIB_SYSVAR)" ##For now, no user muon calibration uncertianty (?)
  echo "exiting"
  exit 14
fi
########
# case ELECPT_SYST_CP or MUONPT_SYST_CP : read $allsystfile, look for el_syspt_vec or muon_syspt_vec
# loop over all variations
# case *_SYSVAR : reads $varfile, loops over all corresponding systematic variations, all bins

addline=""
var=()
njobs=0
if [[ $1 == *_SYSVAR ]]; then
  cal=$(echo $1 | cut -f 1 -d '_')
  while IFS='' read -r line || [[ -n "$line" ]]; do
    if [ "x$line" != x ]; then
      IFS=' ' read -r -a array <<< "$line"
      if [[ ${#array[@]} != 3 ]]; then
        echo "wrong format of input file list $varfile"
        echo "each line should have : $cal VarName nBins"
        echo "Exiting"
        exit 11
      fi
      if [[ ${array[0]} != $cal ]]; then
        continue
      else
        var+=("${array[1]}")
        njobs=$(($njobs+${array[2]}))
      fi
    fi
  done < "$varfile"
sysfile=$varfile  
elif [[ $1 = *_SYST_CP ]]; then
  cal=$(echo $1 | cut -f 1 -d '_')
  while IFS='' read -r line || [[ -n "$line" ]]; do
    if [ "x$line" != x ]; then
      IFS='#' read -r -a array <<< "$line"
      if [[ ${#array[@]} != 2 ]]; then
        echo "wrong format of input file list $allsystfile"
        echo "each line should have : syst_type#syst_var"
        echo "Exiting"
        exit 11
      fi
      if [ $cal = ELECPT ] && [ ${array[0]} != el_syspt_vec ]; then
        continue
      elif [ $cal = MUONPT ] && [ ${array[0]} != mu_syspt_vec ]; then
        continue
      elif [ $cal = MUONPT ] || [ $cal = ELECPT ]; then
        var+=("${array[1]}")
      fi
    fi
  done < "$allsystfile"
  njobs=${#var[@]}
  sysfile=$allsystfile  
fi

#create directories for condor output
mkdir -p output error log sub

nsamples=`cat ${samples} | wc -l`
if [ ! -f ${samples} ]; then
  echo "File ${samples} not found!! Exiting"
  exit 10
fi
if [[ ${#selecpath[@]} != $nsamples ]]; then
  echo "number of selection paths not equal to number of samples in file $samples !! Exiting"
  exit 12
fi
echo "Creating runHM_sysCal_mod.sh, will use ${hmpath} installation"
sed -e "s#HMPATH#${hmpath}#g" runHM_sysCal.sh > runHM_sysCal_mod.sh
echo "......starting loop over samples"
i=0
while IFS='' read -r line || [[ -n "$line" ]]; do
  IFS=' ' read -r -a array <<< "$line"
  if [[ ${#array[@]} != 2 ]]; then
    echo "wrong format of input file list $samples"
    echo "each line should have : total_number_of_event txt_filename"
    echo "Exiting"
    exit 14
  fi
  echo "Running over ${array[1]}"
  echo "nJobs to be submitted  = $njobs "
  sed -e "s#queue.*#queue ${njobs}#g" templates/template_sys.sub > ${array[1]}.sub
  sed -i "s#executable            \=.*#executable            \= runHM_sysCal_mod.sh#g" ${array[1]}.sub
  sed -i "s#SYSLIST#$sysfile#g" ${array[1]}.sub
  sed -i "s#SYST#$1#g" ${array[1]}.sub
  sed -i "s#INPUT#${array[1]}#g" ${array[1]}.sub
  sed -i "s#SELECTION#${selecpath[$i]}#g" ${array[1]}.sub
  sed -i "s#OUTDIR#${out}#g" ${array[1]}.sub
  sed -i "s#JOBFLAVOUR#${jobflav}#g" ${array[1]}.sub
  mv ${array[1]}.sub sub/
  i=$((i+1))
  condor_submit sub/${array[1]}.sub
done < "$samples"


