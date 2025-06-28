#!/bin/bash

dobs=""
sqrts=5
analysis=WmassAnalysis
channel=wminusenu
NPERJOB=10000000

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

BSRECONF=""
BSTAG=""
if [ "$dobs" == "DOBS" ]; then
    NPERJOB=1000000
    BSRECONF=" ; REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100"
    BSTAG="_Bootstrap"
fi


if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10243.list \
        -r "RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB} # sub 1/2
fi

if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10244.list \
        -r "RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF}" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB} # sub 1/2

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_11165.list \
        -r "RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF}" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB} # sub 1/2
fi



tail -n +2 ${WZDIR}/Scripts/SystLists/recoil_sysnames.txt | while IFS= read -r line; do
    set -- $line

    name=$1
    nbins_5tev=$2
    nbins_13tev=$3

    if [ $sqrts -eq 5 ]; then #5 TeV recoil calibration uncertainties bins
        nBins=$nbins_5tev
    elif [ $sqrts -eq 13 ]; then #13 TeV recoil calibration uncertainties bins
        nBins=$nbins_13tev
    else
        echo "sqrts $sqrts not supported : use either 5 or 13"
        exit 2
    fi

    ibin=1
    
    while [[ $ibin -le ${nBins} ]]; do
        if [ $sqrts -eq 5 ]; then
            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
                -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10243.list \
                -r "RECOILCALIB_SYSVAR : ${name} ; RECOILCALIB_SYSBIN : ${ibin} ${BSRECONF} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f var${name}bin${ibin} \
                -t RecoilVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB} # sub 2/2
        fi

        if [ $sqrts -eq 13 ]; then
            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
                -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10244.list \
                -r "RECOILCALIB_SYSVAR : ${name} ; RECOILCALIB_SYSBIN : ${ibin} ${BSRECONF}" -f var${name}bin${ibin} \
                -t RecoilVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB} # sub 2/2

            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
                -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_11165.list \
                -r "RECOILCALIB_SYSVAR : ${name} ; RECOILCALIB_SYSBIN : ${ibin} ${BSRECONF}" -f var${name}bin${ibin} \
                -t RecoilVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB} # sub 2/2
        fi

        ibin=$((ibin+1))
        echo $name
    done

done


