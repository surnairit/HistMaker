#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=zmumu
NPERJOB=1000000

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-n nperjob]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (allowed values are zee, zmumu)"
    echo "nperjob = ${NPERJOB}"
    echo
    exit 0
}

while getopts "hs:a:c:n:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
        a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
        n) NPERJOB=${OPTARG};;
    esac
done




# Z channel recoil calibration checks


if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis} \
        -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10243.list -v prod_${analysis} \
        -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_10243.list -v prod_${analysis} \
        -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"
fi



if [ $sqrts -eq 13 ]; then

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis} \
        -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data18_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis} \
        -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10244.list -v prod_${analysis} \
        -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_11165.list -v prod_${analysis} \
        -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_10244.list -v prod_${analysis} \
        -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_11165.list -v prod_${analysis} \
        -n ${NPERJOB}

fi
