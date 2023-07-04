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

Sherpa_calib=""
if [[ "$channel" == *"plus"* ]]; then
  Sherpa_calib="wplus"
elif [[ "$channel" == *"minus"* ]]; then
  Sherpa_calib="wminus"
elif [[ "$channel" == *"z"* ]]; then
  Sherpa_calib="zmumu"
fi

##Will need to modify PVLEPWEIGHT_FILE : PvLepCorrection_13TeV.root when electron and 5 TeV are available

genConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
  -r "RECOILCALIB_EXPERT : true ; RECOILCALIB_GENSYS : true ; RECOILCALIB_GENERATOR : SHERPA ;  RECOILCALIBFILE_GENSYS : HRCalib_genSys_${sqrts}TeV.root ; PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : Sherpa_${sqrts}TeV ; PVLEPWEIGHT_USR : 1 ; PVLEPWEIGHT_FILE : PvLepCorrection_${sqrts}TeV.root ; PVLEPWEIGHT_SOURCE : sherpa ; PVLEPWEIGHT_TARGET : powheg ; AI_SOURCE : Sherpa"

genConfig.sh -c commands_${analysis}_gensys_ph7_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_PhH7_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
  -r "RECOILCALIB_EXPERT : true ; RECOILCALIB_GENSYS : true ; RECOILCALIB_GENERATOR : POWHEGHERWIG7 ;  RECOILCALIBFILE_GENSYS : HRCalib_genSys_${sqrts}TeV.root ; PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : PowhegHerwig7_${sqrts}TeV ; PVLEPWEIGHT_USR : 1 ; PVLEPWEIGHT_FILE : PvLepCorrection_${sqrts}TeV.root ; PVLEPWEIGHT_SOURCE : herwig ; PVLEPWEIGHT_TARGET : powheg ; AI_SOURCE : Herwig"

genConfig.sh -c commands_${analysis}_gensys_powheg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
  -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0"

# Submit

launchConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_gensys_ph7_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_gensys_powheg_${channel}_${sqrts}TeV.list
