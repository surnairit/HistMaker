#!/bin/bash

sqrts=5
analysis=pTWanalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = 5" 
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

NPERJOB=10000000

# Nominal
if [[ "$channel" == *"plus"* ]]; then

  genConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
    -r "AI_REWEIGHT : 0 ; PTYM_RWTMODE : Dim2_pTY ; RECOILCALIB_EXPERT : true ; RECOILCALIB_SHERPA : true ; RECOILCALIBFILE_SHERPA : HRCalib_Sherpa_to_Powheg_wplus_${sqrts}TeV.root ; PTYM_REWEIGHT : 1 ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : Sherpa_${sqrts}TeV"

elif [[ "$channel" == *"minus"* ]]; then

  genConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
    -r "AI_REWEIGHT : 0 ; PTYM_RWTMODE : Dim2_pTY ; RECOILCALIB_EXPERT : true ; RECOILCALIB_SHERPA : true ; RECOILCALIBFILE_SHERPA : HRCalib_Sherpa_to_Powheg_wminus_${sqrts}TeV.root ; PTYM_REWEIGHT : 1 ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : Sherpa_${sqrts}TeV"

elif [[ "$channel" == *"z"* ]]; then

  genConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
    -r "AI_REWEIGHT : 0 ; PTYM_RWTMODE : Dim2_pTY ; RECOILCALIB_EXPERT : true ; RECOILCALIB_SHERPA : true ; RECOILCALIBFILE_SHERPA : HRCalib_Sherpa_to_Powheg_zmumu_${sqrts}TeV.root ; PTYM_REWEIGHT : 1 ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : Sherpa_${sqrts}TeV"

fi

genConfig.sh -c commands_${analysis}_gensys_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
    -r "AI_REWEIGHT : 0 ; RECOILCALIB_USR : 0"


# Submit

launchConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_gensys_sig_${channel}_${sqrts}TeV.list
