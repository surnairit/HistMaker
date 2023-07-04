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
echo "Systematic category = $7"
echo "Number of events per job = $8"
echo "************************"


input=$1
SEL=$3
cfg=`echo ${SEL} | rev | cut -d '/' -f 1 | rev`

jobN=$2
NevtRun=$8
sysname=$5
ifirst=$((jobN*NevtRun))
jobN=$((jobN+1))
ilast=$((jobN*NevtRun))
ilast=$((ilast-1))

echo "ifirst = $ifirst "
echo "ilast = $ilast "

sample=`echo $input | awk -F '.txt' '{print $1}'`
echo "running over sample $sample and selection $SEL"
OUTDIR=$4/$cfg/$sysname/$7
echo "output directory is $OUTDIR"
mkdir -p $OUTDIR
OUTFILE=${sample}_${ifirst}_${ilast}.root
  
HistMaker --first $ifirst --last $ilast --config HMPATH/Processing/Config/$5/${cfg} \
--inputs HMPATH/Processing/Inputs/cern_eos/${input} \
--outfile ${OUTDIR}/${OUTFILE} --confpath HMPATH/Processing \
--reconf "REWEIGHTERS : [SF];$sysname : [$7]"
newcfg=$(echo ${cfg} | sed 's/\.config/\_mod\.config/g')

cp ${newcfg} ${OUTDIR}/
