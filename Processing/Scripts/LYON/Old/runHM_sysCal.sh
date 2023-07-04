#!/bin/bash


#fors testing
source HMPATH/setup.sh
#source setup.sh
echo "************************"
echo "input txt = $1 "
echo "job number = $2 "
echo "selection = $3 "
echo "output directory = $4 "
echo "Systematic name = $5 "
echo "Syst Txt file = $6"
echo "************************"

VarList=()
nBins=()
var=()
addline=""
sample=`echo $1 | awk -F '.txt' '{print $1}'`
if [[ $5 == *_SYSVAR ]]; then
  cal=$(echo $5 | cut -f 1 -d '_')
  while IFS='' read -r line || [[ -n "$line" ]]; do   ###build variation list and bin numbers
    if [ "x$line" != x ]; then
      IFS=' ' read -r -a array <<< "$line"
      if [[ ${#array[@]} != 3 ]]; then
        echo "wrong format of input file list $varfile"
        echo "each line should have : $5 VarName nBins"
        echo "Exiting"
        exit 11
      fi
      if [[ ${array[0]} != $cal ]]; then
        continue
      else
        nBins+=("${array[2]}")
        VarList+=("${array[1]}")
      fi
    fi
  done < "$6"
  sumj=( ${nBins[0]} )
  for i in "${!nBins[@]}"; do #calculate total number of jobs
    sumj[$i+1]=$((sumj[$i] + nBins[$i+1]))
  done
  unset 'sumj[${#sumj[@]}-1]'
  bin=-1
  aaa=`echo $5 | awk -F '_SYSVAR' '{print $1}'`
  addline+=${aaa}"_SYSBIN : "
  for i in "${!sumj[@]}"; do
    if [[ "${sumj[$i]}" -le $2 ]]; then 
      scale=${VarList[$((i+1))]}
      x=$2
      y=${sumj[$i]}
      bin=$(( $x - $y +1))
    elif [[ $i = 0 ]]; then
      scale=${VarList[$i]}
      bin=$2
    fi
  done
  addline+=" ${bin}"
  OUTFILE=${sample}_bin${bin}_${scale}.root
elif [[ $5 == *_SYST_CP ]]; then
  cal=$(echo $5 | cut -f 1 -d '_')
  while IFS='' read -r line || [[ -n "$line" ]]; do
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
  done < "$6"
  scale=${var[$2]}
  OUTFILE=${sample}_${scale}.root
else
  echo "ERROR : wrong variation provided $5, exiting"
  exit 18
fi

echo "running over variation $scale"
input=$1
SEL=$3
sysname=$5

cfg=`echo ${SEL} | rev | cut -d '/' -f 1 | rev`
echo "running over sample $sample and selection $SEL"
OUTDIR=$4/$cfg/$5
echo "output directory is $OUTDIR"
mkdir -p $OUTDIR
  
HistMaker --config HMPATH/Processing/Config/${SEL} \
--inputs HMPATH/Processing/Inputs/cern_eos/${input} \
--outfile ${OUTDIR}/${OUTFILE} --confpath HMPATH/Processing --reconf "$5 : $scale ;$addline"

newcfg=$(echo ${cfg} | sed 's/\.config/\_mod\.config/g')

cp ${newcfg} ${OUTDIR}/
