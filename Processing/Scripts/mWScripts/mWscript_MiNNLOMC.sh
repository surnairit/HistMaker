#!/bin/bash

sqrts=13
analysis=WmassAnalysis
channel=wplusenu
NPERJOB=500000
##signalmc=powheg
signalmc=minnlo

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-n nperjob]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo "nperjob = ${NPERJOB}"
    exit 0
}

while getopts "hbs:a:c:n:" option; do
    case "$option" in
        h) usage;;
        b) dobs="DOBS";;
        s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
        n) NPERJOB=${OPTARG};;
    esac
done

# Nominal


if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signalmc}_signal_${sqrts}TeV_10243.list -v prod_${analysis}  -n ${NPERJOB} \
        --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"   -m "--optincludes true"
fi



if [ $sqrts -eq 13 ]; then

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signalmc}_signal_${sqrts}TeV_10244.list -v prod_${analysis}  -n ${NPERJOB}   -m "--optincludes true" \
	    --reconf "AI_REWEIGHT : 0 ; PTYM_REWEIGHT : 0"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signalmc}_signal_${sqrts}TeV_11165.list -v prod_${analysis}  -n ${NPERJOB}  -m "--optincludes true" \
	    --reconf "AI_REWEIGHT : 0 ; PTYM_REWEIGHT : 0"

fi
