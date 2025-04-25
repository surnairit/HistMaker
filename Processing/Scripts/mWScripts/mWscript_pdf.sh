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

NPERJOB=100000

if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_PhH7_${sqrts}TeV_10243.list \
        -v prod_${analysis} -n ${NPERJOB} -t PowhegHerwig7 \
        -r "RECOILCALIB_USR : 0 ; CALIBCORRTAG :  CalibCorr/ ; AI_SOURCE : Herwig ; PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_SOURCE : herwig ; REWEIGHTERS : [PDF] ; VARWEIGHT_ABSCUT : 2. ; DRAW_WEIGHTS : true ; PTYM_REWEIGHT : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF] ; RECOILCALIB_USR : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF]"
fi


if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_PhH7_${sqrts}TeV_10244.list \
        -v prod_${analysis} -n ${NPERJOB} -t PowhegHerwig7 \
        -r "RECOILCALIB_USR : 0 ; CALIBCORRTAG :  CalibCorr/ ; AI_SOURCE : Herwig ; PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_SOURCE : herwig ; REWEIGHTERS : [PDF] ; VARWEIGHT_ABSCUT : 2. ; DRAW_WEIGHTS : true ; PTYM_REWEIGHT : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF] ; RECOILCALIB_USR : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF]"

     python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_PhH7_${sqrts}TeV_11165.list \
        -v prod_${analysis} -n ${NPERJOB} -t PowhegHerwig7 \
        -r "RECOILCALIB_USR : 0 ; CALIBCORRTAG :  CalibCorr/ ; AI_SOURCE : Herwig ; PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_SOURCE : herwig ; REWEIGHTERS : [PDF] ; VARWEIGHT_ABSCUT : 2. ; DRAW_WEIGHTS : true ; PTYM_REWEIGHT : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF] ; RECOILCALIB_USR : 0"
        #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF]"
fi
