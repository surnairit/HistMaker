#!/bin/bash

#fors testing
source HMPATH/setup.sh
#source setup.sh
echo "************************"
echo "input txt = $1 "
echo "job number = $2 "
echo "selection = $3 "
echo "output directory = $4 "
echo "config file directory = $5 "
echo "Systematic name = $6 "
echo "Systematic category = $8 "
echo "Number of events per job = $9 "
echo "************************"


input=$1
SEL=$3
jobN=$2
NevtRun=$9
sysname=$6
ifirst=$((jobN*NevtRun))
jobN=$((jobN+1))
ilast=$((jobN*NevtRun))
ilast=$((ilast-1))

echo "ifirst = $ifirst "
echo "ilast = $ilast "

cfg=${SEL}_DATA.config
if [[ ${input} == mc16_5TeV* ]]; then
  cfg=${SEL}_MC_5TeV.config
elif [[ ${input} == mc16_13TeV* ]]; then
  cfg=${SEL}_MC_13TeV.config
fi  
sample=`echo $input | awk -F '.txt' '{print $1}'`
echo "running over sample $sample and selection $SEL"
OUTDIR=$4
OUTDIR=$OUTDIR/$SEL/$sysname/$8
echo "output directory is $OUTDIR"
mkdir -p $OUTDIR
OUTFILE=${sample}_${ifirst}_${ilast}.root
  
HistMaker --first $ifirst --last $ilast --config HMPATH/Processing/Config/$5/${cfg} \
--inputs HMPATH/Processing/Inputs/cern_eos/${input} \
--outfile ${OUTDIR}/${OUTFILE} --reconf "REWEIGHTERS : [SF];$sysname : [$8]"
newcfg=$(echo ${cfg} | sed 's/\.config/\_mod\.config/g')

cp ${newcfg} ${OUTDIR}/
