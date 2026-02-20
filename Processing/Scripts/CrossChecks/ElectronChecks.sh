#!/bin/bash
# Script to submit electron calibration checks for W mass analyses 
# Feb2026 To note that the configuration for the ELECCALIB_USR : 1 are obsolete for the low-mu W mass analsyis and should *not* be used.
# Official calibration for electron both for 13 TeV and 5 TeV are at level of Minitree eg [ ELECCALIB_USR : 0 ] 

sqrts=5
analysis=pTWanalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = 5"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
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

# Data

if [ $sqrts -eq 13 ]; then

    genConfig.sh -c commands_${analysis}_ecalibchecks_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -t ElCalibChecks -f CalibOff -v prod_${analysis}  -n ${NPERJOB} -r "ELECSF_USR : 0 ; ELECCALIB_USR : 0" 

    genConfig.sh -c commands_${analysis}_ecalibchecks_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -t ElCalibChecks -f CalibOn  -v prod_${analysis}  -n ${NPERJOB}
fi

genConfig.sh -c commands_${analysis}_ecalibchecks_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list -t ElCalibChecks -f CalibOff -v prod_${analysis} -n ${NPERJOB} -r "ELECSF_USR : 0 ; ELECCALIB_USR : 0" 

genConfig.sh -c commands_${analysis}_ecalibchecks_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list -t ElCalibChecks -f CalibOn  -v prod_${analysis} -n ${NPERJOB}

launchConfig.sh -c commands_${analysis}_ecalibchecks_data_${channel}_${sqrts}TeV.list

# Signal MC

genConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t ElCalibChecks -f AllOff        -v prod_${analysis} -n ${NPERJOB} -r "ELECSF_USR : 0 ; ELECCALIB_USR : 0 ; RECOILCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t ElCalibChecks -f SFOffCalibOff -v prod_${analysis} -n ${NPERJOB} -r "ELECSF_USR : 0 ; ELECCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t ElCalibChecks -f SFOffCalibOn  -v prod_${analysis} -n ${NPERJOB} -r "ELECSF_USR : 0 ; ELECCALIB_USR : 1"

genConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t ElCalibChecks -f SFOnCalibOff  -v prod_${analysis} -n ${NPERJOB} -r "ELECSF_USR : 1 ; ELECCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -t ElCalibChecks -f SFOnCalibOn   -v prod_${analysis} -n ${NPERJOB}

launchConfig.sh -c commands_${analysis}_ecalibchecks_signal_${channel}_${sqrts}TeV.list



