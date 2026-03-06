#!/bin/bash

sqrts=5
signal_mc=powheg
analysis=WmassAnalysis
channel=wminusmunu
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

    # Nominal with ID track
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list -f IDnom -r "MUON_KINTYPE : ID_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true" # sub 1/3
    

    # Nominal with CB track
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list -f CBnom -r "MUON_KINTYPE : CB_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true" #sub 2/3

    
    # momentum scale systematic uncertainties
    varList=()
    while IFS= read -r line; do
	varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/mucalib_sysnames.txt

    for ivar in ${varList[@]}; do 

	echo Muon calibration syst : $ivar
	
	# ID track variations
	python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

	# CB track variations
	python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done

    # sagitta systematic uncertainties
    varList=()
    while IFS= read -r line; do
	varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/musagitta_sysnames.txt

    for ivar in ${varList[@]}; do 

	echo Muon sagitta syst : $ivar
	
	# ID track variations
	python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

	# CB track variations
	python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done
fi




if [ $sqrts -eq 13 ]; then

    # Nominal with ID track
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list -f IDnom -r "MUON_KINTYPE : ID_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} # sub 1/3
    
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list -f IDnom -r "MUON_KINTYPE : ID_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} # sub 1/3
    
    # Nominal with CB track
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list -f CBnom -r "MUON_KINTYPE : CB_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} #sub 2/3
    
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
            -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list -f CBnom -r "MUON_KINTYPE : CB_uncalib" \
            -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} #sub 2/3

    # momentum scale systematic uncertainties
    varList=()
    while IFS= read -r line; do
	varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/mucalib_sysnames.txt

    for ivar in ${varList[@]}; do 

	echo Muon calibration syst : $ivar
	
	# ID track variations
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar}" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3
	
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar}" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

	# CB track variations
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar}" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3
	
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SYST_SUFFIX : ${ivar}" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done

    # sagitta systematic uncertainties
    varList=()
    while IFS= read -r line; do
	varList+=("$line")
    done < ${WZDIR}/Scripts/SystLists/musagitta_sysnames.txt

    for ivar in ${varList[@]}; do 

	echo Muon sagitta syst : $ivar
	
	# ID track variations
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar}" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3
	
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		-r "MUON_KINTYPE : ID_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar}" -f IDvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

	# CB track variations
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar}" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3
	
        python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		-r "MUON_KINTYPE : CB_uncalib ; MUONCALIB_SAGCORR_SYSVAR : ${ivar}" -f CBvar_${ivar} \
		-t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} # sub 3/3

    done
fi
