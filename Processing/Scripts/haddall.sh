#!/bin/bash

if [ "$#" -lt 1 ]; then
  echo "Usage: $0 SOURCEDIR [TARGETDIR]"
  exit 1
fi

SOURCE=$1

if [ -d $SOURCE ]; then
    
    echo
    echo "Will hadd HistMaker output from base dir $SOURCE"

    if [ "$#" -gt 1 ]; then
	TARGET=$2
	mkdir -p $TARGET
    else
	TARGET=$SOURCE
    fi
    echo "Output will go to dir $TARGET"
    echo

    RED='\033[0;31m'
    BLUE='\033[0;34m'
    NC='\033[0m'

    for sub in `ls -d ${SOURCE}/*`; do
	echo
	echo "====================================================="
	echo
	subbase=`basename $sub`
	echo -e "${RED}Processing $sub ${NC}"
	mkdir -p ${TARGET}/${subbase}
	for sample in `ls ${sub}/*.root | sed -e "s/_[0-9]*.root$//" | sort | uniq`; do
	    echo
	    echo -e "${BLUE}Sample: $sample${NC}"
	    samplebase=`basename $sample`
	    ##	hadd -j -f ${TARGET}/${subbase}/${samplebase}.root ${sub}/${samplebase}_[0-9]*.root
	    hadd -f ${TARGET}/${subbase}/${samplebase}.root ${sub}/${samplebase}_[0-9]*.root
	    if [[ ${TARGET} == ${SOURCE} ]]; then
		mkdir -p ${sub}_unmerged
		mv ${sub}/${samplebase}_[0-9]*.root ${sub}_unmerged
	    fi
	done
    done

else

    echo
    echo "directory $SOURCE does not exit : skipping"

fi
