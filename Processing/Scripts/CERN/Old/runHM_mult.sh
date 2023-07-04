#!/bin/bash

curdir=`pwd`; echo "Working directory : " $curdir
cd HMPATH; source setup.sh; cd $curdir

NUM=$1
echo "num = $NUM"
NUM=$((NUM+1))
echo "num = $NUM"

SEL=$2
input=`head -${NUM} CURPATH/SAMPLES | tail -1`
echo "input = $input"
cfg=$4/${SEL}_DATA.config
if [[ ${input} == mc16_5TeV* ]]; then
  cfg=$4/${SEL}_MC_5TeV.config
elif [[ ${input} == mc16_13TeV* ]]; then
  cfg=$4/${SEL}_MC_13TeV.config
fi  
sample=`echo $input | awk -F '.txt' '{print $1}'`
echo "running over sample $sample and selection $SEL"
OUTDIR=$3
OUTDIR=$OUTDIR/$SEL/$5
echo "output directory is $OUTDIR"
mkdir -p $OUTDIR
OUTFILE=${sample}.root
  
HistMaker --config HMPATH/Processing/Config/${cfg} --inputs HMPATH/Processing/Inputs/cern_eos/${input} --outfile ${OUTDIR}/${OUTFILE} --confpath HMPATH/Processing/Config  RECONF
