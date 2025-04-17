#!/bin/bash

# builds anlaysis input lists from a grid container + RSE where is located
# ensure rucio is set up, and a valid proxy is present

usage() {
    echo
    echo "Usage $0: [-h] [-c container] [-s rse] [-v version]"
    echo
    echo  Default values:
    echo "container user.fballi:user.fballi.test.ds_December2024_b" 
    echo "rse       IN2P3-CC_LOCALGROUPDISK"
    echo "version   December2024"
    echo
    exit 0
}

WORKDIR=`pwd`
CONTAINER=user.fballi:user.fballi.test.ds_December2024_b
RSE=IN2P3-CC_LOCALGROUPDISK
VERSION=December2024

while getopts "hc:s:v:" OPTION; do
    case "$OPTION" in
        h) usage;;
        c) CONTAINER=${OPTARG};;
        s) RSE=${OPTARG};;
        v) VERSION=${OPTARG};;
    esac
done

# prepare sample files

mkdir -p $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}; rm -f $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/*
TMPLIST=/tmp/`uuidgen`.txt
rucio list-file-replicas --pfns --rse ${RSE} ${CONTAINER} > ${TMPLIST}

# Data

grep data17_5TeV  ${TMPLIST} > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/data17_WZ_lowMu_5TeV.txt
grep data17_13TeV ${TMPLIST} > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/data17_WZ_lowMu_13TeV.txt
grep data18_13TeV ${TMPLIST} > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/data18_WZ_lowMu_13TeV.txt

# MC

for aaa in `cat DAOD_${VERSION}/mc16_5TeV_2017_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r10243 > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/${aaa}_r10243.txt
done

for aaa in `cat DAOD_${VERSION}/mc16_13TeV_2017_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r10244 > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/${aaa}_r10244.txt
done

for aaa in `cat DAOD_${VERSION}/mc16_13TeV_2018_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r11165 > $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/${aaa}_r11165.txt
done

echo Samples:
ls -l $WZDIR/Inputs/Samples_${HMSITE}_${VERSION}/

# prepare list files

echo Lists:
cd $WZDIR/..; source setup.sh; cd $WORKDIR
mkdir -p $WZDIR/Inputs/Lists_${HMSITE}_${VERSION}; rm -f $WZDIR/Inputs/Lists_${HMSITE}_${VERSION}/*
for aaa in `ls Samples_${HMSITE}_${VERSION}/*`; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $WZDIR/Inputs/Lists_${HMSITE}_${VERSION}/$bbb
    python $WZDIR/Inputs/getEventNumbers.py $WZDIR/Inputs/Lists_${HMSITE}_${VERSION}/$bbb
done

# Done
