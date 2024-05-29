#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis]"
    echo
    echo  Default value:
    echo "sqrts = 13" 
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo "channel = wminusenu (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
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

NPERJOB=1000000


genConfig.sh -c commands_${analysis}_ph7db_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_PhH7_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t PowhegHerwig7 \
  -r "RECOILCALIB_USR : 0 ; CALIBCORRTAG :  CalibCorr/ ; AI_SOURCE : Herwig ; PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_SOURCE : herwig ; REWEIGHTERS : [PDF] ; VARWEIGHT_ABSCUT : 2. ; DRAW_WEIGHTS : true ; PTYM_REWEIGHT : 0"
  #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF] ; RECOILCALIB_USR : 0"
  #-r "PTYM_REWEIGHT : 0 ; PVLEPWEIGHT_USR : 0 ; REWEIGHTERS : [PDF]"

launchConfig.sh -c commands_${analysis}_ph7db_${channel}_${sqrts}TeV.list # sub 1/1
