#!/bin/bash

sqrts=5
analysis=pTWanalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = 5" 
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo "channel = wminusenu (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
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

NPERJOB=10000000

# Signal MC                                                                                                                                                                                                         

genConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t MuonChecks -f AllOff        -v prod_${analysis} -n ${NPERJOB} -r "MUONSF_USR : 0 ; MUONCALIB_USR : 0 ; RECOILCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t MuonChecks -f SFOffCalibOff -v prod_${analysis} -n ${NPERJOB} -r "MUONSF_USR : 0 ; MUONCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t MuonChecks -f SFOffCalibOn  -v prod_${analysis} -n ${NPERJOB} -r "MUONSF_USR : 0 ; MUONCALIB_USR : 1"

genConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t MuonChecks -f SFOnCalibOff  -v prod_${analysis} -n ${NPERJOB} -r "MUONSF_USR : 1 ; MUONCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t MuonChecks -f SFOnCalibOn   -v prod_${analysis} -n ${NPERJOB}

launchConfig.sh -c commands_${analysis}_muonchecks_signal_${channel}_${sqrts}TeV.list
