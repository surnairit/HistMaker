#!/bin/bash


####
#  simple script to launch all SF systematic on all the signal samples
#  For now it's only working with files in the Config/ directory
#
# Argument 1 is the SF uncertainty (ELECSF_USR_DOSYS or MUONSF_USR_DOSYS) ; argument 2 is the type of uncertainty (reco, iso, id, trig)
#  you have to set :
#  -out : output directory; actually output dir will be out/$1/$2
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory with the total number of events in front of it(!!)
#     see exemple file syst_samples.txt
#  -hmpath : HistMaker path, where setup.sh is
#  -selection : each sample should correspond to a particular selection in Config/SigmaXanalysis
#  -cfgdir : directory inside Config/ where the main config file is
#  - nevt : number of events per condor job
# 
#  This will launch a batch of jobs sliced in nevt for each sample with a given selection
####
#########
out=/eos/atlas/user/f/fballi/Histmaker/Nov2018/syst
samples=syst_samples.txt
hmpath=/afs/cern.ch/work/f/fballi/private/plotting/HistMaker
selection=( wplusenuanalysis wminusenuanalysis zeeanalysis )
cfgdir=( SigmaWanalysis SigmaWanalysis SigmaZanalysis )
#selection=( wplusenuanalysis wplusmunuanalysis wminusenuanalysis wminusmunuanalysis zeeanalysis zmumuanalysis wplusenuanalysis wplusmunuanalysis wminusenuanalysis wminusmunuanalysis zeeanalysis zmumuanalysis )
#cfgdir=( SigmaWanalysis SigmaWanalysis SigmaWanalysis SigmaWanalysis SigmaZanalysis SigmaZanalysis SigmaWanalysis SigmaWanalysis SigmaWanalysis SigmaWanalysis SigmaZanalysis SigmaZanalysis )
nevt=5000 #nevents per job
jobflav=workday
###

if [[ $1 = "-h" || $1 = "--help" ]]; then
  echo "launchSyst.sh : simple script to launch all SF systematic on all the signal samples"
  echo "Using HTcondor@CERN"
  echo "Argument 1 is the SF uncertainty (ELECSF_USR_DOSYS or MUONSF_USR_DOSYS)"
  echo "argument 2 is the type of uncertainty (reco, iso, id, trig)"
  echo "ex. use : ./launchSyst.sh ELECSF_USR_DOSYS trig"
  exit 1
fi

if [[ $1 != ELECSF_USR_DOSYS && $1 != MUONSF_USR_DOSYS ]]; then
  echo "$1 is not a SF uncertainty ! input should be ELECSF_USR_DOSYS or MUONSF_USR_DOSYS"
  echo "exiting"
  exit 14
fi
if [[ $2 != reco && $2 != iso && $2 != id && $2 != trig ]]; then
  echo "$2 is not a SF uncertainty category (reco, id, iso, trig)"
  echo "exiting"
  exit 14
fi
#c
#create directories for condor output
mkdir output error log sub

nsamples=`cat ${samples} | wc -l`
if [ ! -f ${samples} ]; then
  echo "File ${samples} not found!! Exiting"
  exit 10
fi
if [[ ${#selection[@]} != $nsamples || ${#cfgdir[@]} != $nsamples ]]; then
  echo "number of selection not equal to number of samples in file $samples !! Exiting"
  exit 12
fi
if [ ! -f templates/template_sys.sub ] || [ ! -f runHM_sys.sh ]; then
  echo "Missing file template_sys.sub or runHM_sys.sh not found!! Exiting"
  exit 10
fi
echo "Creating runHM_sys_mod.sh, will use ${hmpath} installation"
sed -e "s#HMPATH#${hmpath}#g" runHM_sys.sh > runHM_sys_mod.sh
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
  echo "nTotEvents / nEventsPerJob = $((${array[0]}/nevt))"
  let njobs=(${array[0]}+$nevt-1)/$nevt;
  echo "nJobs to be submitted  = $njobs "
  sed -e "s#queue.*#queue ${njobs}#g" templates/template_sys.sub > ${array[1]}.sub
  sed -i "s#SYST#$1#g" ${array[1]}.sub
  sed -i "s#CAT#$2#g" ${array[1]}.sub
  sed -i "s#NEVTS#$nevt#g" ${array[1]}.sub
  sed -i "s#CFGDIR#${cfgdir[$i]}#g" ${array[1]}.sub
  sed -i "s#INPUT#${array[1]}#g" ${array[1]}.sub
  sed -i "s#SELECTION#${selection[$i]}#g" ${array[1]}.sub
  sed -i "s#OUTDIR#${out}#g" ${array[1]}.sub
  sed -i "s#JOBFLAVOUR#${jobflav}#g" ${array[1]}.sub
  mv ${array[1]}.sub sub/
  i=$((i+1))
  condor_submit sub/${array[1]}.sub
  
done < "$samples"


