#!/bin/bash

# parse arguments
jobnum=$1; jobnum=$((jobnum+1))
cmdlist=$2
wzdir=$3

echo $jobnum $cmdlist $wzdir

# setup
curdir=`pwd`
echo "Working directory : " $curdir
cd ${wzdir}/.. ; source setup.sh ; cd ${curdir}

# run
head -${jobnum} ${cmdlist} | tail -1 > command.sh

echo
echo command.sh : 
cat command.sh
echo

source ./command.sh

rm -f command.sh mod.config
