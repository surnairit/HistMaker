#!/bin/bash

# builds anlaysis input lists from a grid container + RSE where is located
# ensure rucio is set up, and a valid proxy is present

# best is to run this from a clean directory, and move the ouputs to $WZDIR/Inputs if they look ok.

# December 2024
#CONTAINER=user.fballi:user.fballi.test.ds_December2024_b
#RSE=IN2P3-CC_LOCALGROUPDISK
#VERSION=December2024 

# September 2025
#CONTAINER=user.fballi.lowmuW_September2025_prod
#RSE=IN2P3-CC_LOCALGROUPDISK
#VERSION=September2025

# February 2026 (use this)
CONTAINER=user.fballi:user.fballi.lowmuW_February2026_prod
RSE=IN2P3-CC_PHYS-SM
VERSION=February2026

usage() {
    echo
    echo "Usage $0: [-h] [-c container] [-s rse] [-v version]"
    echo
    echo  Default values:
    echo "container $CONTAINER" 
    echo "rse       $RSE"
    echo "version   $VERSION"
    echo
    exit 0
}

WORKDIR=`pwd`

while getopts "hc:s:v:" OPTION; do
    case "$OPTION" in
        h) usage;;
        c) CONTAINER=${OPTARG};;
        s) RSE=${OPTARG};;
        v) VERSION=${OPTARG};;
    esac
done

# prepare sample files

mkdir -p $WORKDIR/Samples_${HMSITE}_${VERSION}; rm -f $WORKDIR/Samples_${HMSITE}_${VERSION}/*
TMPLIST=/tmp/`uuidgen`.txt
rucio list-file-replicas --pfns --rse ${RSE} ${CONTAINER} > ${TMPLIST}

# Data

# ... standard
grep data17_5TeV  ${TMPLIST} | grep -v lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data17_WZ_lowMu_5TeV.txt
grep data17_13TeV ${TMPLIST} | grep -v lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data17_WZ_lowMu_13TeV.txt
grep data18_13TeV ${TMPLIST} | grep -v lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data18_WZ_lowMu_13TeV.txt

# ... lowpt (for J/psi)
grep data17_5TeV  ${TMPLIST} | grep lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data17_Jpsi_lowMu_5TeV.txt
grep data17_13TeV ${TMPLIST} | grep lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data17_Jpsi_lowMu_13TeV.txt
grep data18_13TeV ${TMPLIST} | grep lowpt > $WORKDIR/Samples_${HMSITE}_${VERSION}/data18_Jpsi_lowMu_13TeV.txt

# MC

for aaa in `cat $WZDIR/Inputs/DAOD_${VERSION}/mc16_5TeV_2017_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r10243 > $WORKDIR/Samples_${HMSITE}_${VERSION}/${aaa}_r10243.txt
done

for aaa in `cat $WZDIR/Inputs/DAOD_${VERSION}/mc16_13TeV_2017_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r10244 > $WORKDIR/Samples_${HMSITE}_${VERSION}/${aaa}_r10244.txt
done

for aaa in `cat $WZDIR/Inputs/DAOD_${VERSION}/mc16_13TeV_2018_DAOD.list | cut -d "." -f 1-3`; do
    grep $aaa ${TMPLIST} | grep r11165 > $WORKDIR/Samples_${HMSITE}_${VERSION}/${aaa}_r11165.txt
done

echo Samples:
ls -l $WORKDIR/Samples_${HMSITE}_${VERSION}/

# prepare list files

echo Lists:
mkdir -p $WORKDIR/Lists_${HMSITE}_${VERSION}; rm -f $WORKDIR/Lists_${HMSITE}_${VERSION}/*
for aaa in `ls $WORKDIR/Samples_${HMSITE}_${VERSION}/*`; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $WORKDIR/Lists_${HMSITE}_${VERSION}/$bbb
    $WZDIR/Inputs/getEventNumbers.sh $WORKDIR/Lists_${HMSITE}_${VERSION}/$bbb
done

# Done
