#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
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

NPERJOB=5000000


# Nominal


if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10243.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_10243.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"
fi



if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data18_WZ_lowMu_${sqrts}TeV.list -v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10244.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_11165.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_10244.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"

    python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV_11165.list -v prod_${analysis}  -n ${NPERJOB} -o /eos/user/b/backes/W/Nominal_December -q "workday"
fi
