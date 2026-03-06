#!/bin/bash

dobs=""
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


getai() {
    pdf=`basename $1 | cut -d "_" -f 4`
    if [[ $pdf == HERAPDF20 ]]; then pdf=HERAPDF20_NNLO; fi
    if [[ $pdf == NNPDF31 ]]; then pdf=NNPDF31_nnlo; fi
    if [[ $pdf == NNPDF40 ]]; then pdf=NNPDF40_nnlo; fi
    AIPRED=DYTURBO_NNLO_${pdf}_${sqrts}TeV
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

BSRECONF=""
BSTAG=""
if [ "$dobs" == "DOBS" ]; then
    BSRECONF=" ; REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100"
    BSTAG="_Bootstrap"
fi

if [ $sqrts -eq 5 ]; then

    # No QCD reweighting

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -f var_NoQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 0 ; RECOILCALIB_POWHEGV2_5TeVPATCH : true"

    # Old QCD reweighting (WpT analysis)

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -f var_OldQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ.root ; PTYM_SOURCE : Powheg_Rebin1GeV_${sqrts}TeV ; PTYM_TARGET : Powheg_MCFix_${sqrts}TeV ; PTYM_RWTMODE : Dim1_pT ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" 

    # QCD Systematics

    # ... DYTURBO
    
    for file in $WZDIR/Scripts/SystLists/qcd*DYTURBO*_${sqrts}TeV.txt; do
	IFS=$'\n' read -d '' -r varList < $file
	for ivar in ${varList[@]}; do

	    getai $file    # deteremines Ai prediction for this PDF

            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_dyturbo-1.4.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" 

	done
    done

    # ... SCETLIB
    
    for file in $WZDIR/Scripts/SystLists/qcd*SCETLIB*_${sqrts}TeV.txt; do
	IFS=$'\n' read -d '' -r varList < $file
	for ivar in ${varList[@]}; do
	    
	    getai $file    # deteremines Ai prediction for this PDF

            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_ScetLib.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED} ; RECOILCALIB_POWHEGV2_5TeVPATCH : true" 

       	done
    done
	
fi



if [ $sqrts -eq 13 ]; then

    # No QCD reweighting

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -f var_NoQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 0"

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -f var_NoQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 0"

    # Old QCD reweighting (WpT analysis)

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -f var_OldQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ.root ; PTYM_SOURCE : Powheg_Rebin1GeV_${sqrts}TeV ; PTYM_TARGET : Powheg_MCFix_${sqrts}TeV ; PTYM_RWTMODE : Dim1_pT" 

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -f var_OldQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
        -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ.root ; PTYM_SOURCE : Powheg_Rebin1GeV_${sqrts}TeV ; PTYM_TARGET : Powheg_MCFix_${sqrts}TeV ; PTYM_RWTMODE : Dim1_pT" 

    # QCD Systematics

    # ... DYTURBO
    
    for file in $WZDIR/Scripts/SystLists/qcd*DYTURBO*_${sqrts}TeV.txt; do
	IFS=$'\n' read -d '' -r varList < $file
	for ivar in ${varList[@]}; do

	    getai $file    # deteremines Ai prediction for this PDF

            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_dyturbo-1.4.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED}" 
            
            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_dyturbo-1.4.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED}" 

	done
    done

    # ... SCETLIB
    
    for file in $WZDIR/Scripts/SystLists/qcd*SCETLIB*_${sqrts}TeV.txt; do
	IFS=$'\n' read -d '' -r varList < $file
	for ivar in ${varList[@]}; do

	    getai $file    # deteremines Ai prediction for this PDF

            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_ScetLib.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED}" 
            
            python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
		    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
		    -f var_${ivar} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} \
		    -r "PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_ScetLib.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY ; AI_TARGET : ${AIPRED}" 

	done
    done

fi

