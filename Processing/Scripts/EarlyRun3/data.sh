#!/bin/bash

sqrts=13p6
analysis=pTZanalysis
channel=zmumu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = 13p6" 
    echo "analysis = pTZanalysis (should be a directory under Config/)"
    echo "channel = zmumu (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo
    exit 0
}

while getopts "hs:a:c:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
    esac
done

NPERJOB=100000
#data23
genConfig.sh -c commands_${analysis}_nom_data23_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_13TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data23_13p6TeV.list -v earlyRun3_${analysis} -n ${NPERJOB} -r "REWEIGHTERS : []"  -m "--sqrts 13.6"

launchConfig.sh -c commands_${analysis}_nom_data23_${channel}_${sqrts}TeV.list

##data22
#genConfig.sh -c commands_${analysis}_nom_data22_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_13TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data22_13p6TeV.list -v earlyRun3_${analysis} -n ${NPERJOB} -r "REWEIGHTERS : []" -m "--sqrts 13.6"
#
#launchConfig.sh -c commands_${analysis}_nom_data22_${channel}_${sqrts}TeV.list

