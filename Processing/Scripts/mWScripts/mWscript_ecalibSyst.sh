#!/bin/bash

sqrts=5
signal_mc=powheg
analysis=WmassAnalysis
channel=wminusenu
NPERJOB=5000000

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

while getopts "hbs:mc:a:c:n" option; do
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
    # Nominal
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list -r "ELECCALIB_USR_SYSVAR : Nominal ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} # sub 1/3


    # Nominal high mu should be without low mu calibration
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list -r "ELECCALIB_USR : 0 ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f NoCalib \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} #sub 2/3


    # Load list of systematic uncertainties
    varList=()
    while IFS= read -r line; do
    varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/ecalib_sysnames.txt


    for ivar in ${varList[@]}; do 
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
    -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f var_${ivar} \
    -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done
fi




if [ $sqrts -eq 13 ]; then
    # Nominal
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list -r "ELECCALIB_USR_SYSVAR : Nominal" \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} # sub 1/3

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list -r "ELECCALIB_USR_SYSVAR : Nominal" \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} # sub 1/3

    # Nominal high mu should be without low mu calibration
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list -r "ELECCALIB_USR : 0" -f NoCalib \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} #sub 2/3

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list -r "ELECCALIB_USR : 0" -f NoCalib \
        -t ElCalibVar -v prod_${analysis} -n ${NPERJOB} #sub 2/3

    # Load list of systematic uncertainties
    varList=()
    while IFS= read -r line; do
    varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/ecalib_sysnames.txt


    for ivar in ${varList[@]}; do 
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
            -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar}" -f var_${ivar} \
            -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
            -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar}" -f var_${ivar} \
            -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done
fi


