#!/bin/bash

sqrts=5
signal_mc=powheg
analysis=WmassAnalysis
channel=wminusenu
NPERJOB=1000000

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-mc signal_mc] [-a analysis] [-c channel] [-n nperjob]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "signal_mc = ${signal_mc}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo "nperjob = ${NPERJOB}"
    exit 0
}

while getopts "hbs:mc:a:c:n:" option; do
    case "$option" in
        h) usage;;
        b) dobs="DOBS";;
        s) sqrts=${OPTARG};;
        mc) signal_mc=${OPTARG};;
	    a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
        n) NPERJOB=${OPTARG};;
    esac
done

if [ $signal_mc=="minnlo" ]; then analysis=${analysis}_MiNNLO; fi

if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -v prod_${analysis} -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_backgrounds_${sqrts}TeV_10243.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list \
        -v prod_${analysis} -n ${NPERJOB}
fi



if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_backgrounds_${sqrts}TeV_10244.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_backgrounds_${sqrts}TeV_11165.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list \
        -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data18_WZ_lowMu_${sqrts}TeV.list \
        -v prod_${analysis} -n ${NPERJOB}
fi




