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

NPERJOB=1000000
decay=""
if [[ "$channel" == *"mu"* ]]; then
  decay="Muon"
elif [[ "$channel" == *"e"* ]]; then
  decay="Elec"
else
  echo "channel decay for $channel not recognized"
  exit 1
fi

aisrc_sherpa="Sherpa_${decay}_${sqrts}TeV"
ptysrc_sherpa="Sherpa_${decay}_${sqrts}TeV"

chan=`echo "${channel^}"`
echo $chan


genConfig.sh -c commands_${analysis}_powheg_noCalib_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
  -r "RECOILCALIB_USR : 0 ; USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection"

# Submit
launchConfig.sh -c commands_${analysis}_powheg_noCalib_${channel}_${sqrts}TeV.list


#genConfig.sh -c commands_${analysis}_sherpa_noCalib_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
#  -r "PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_test.root ; PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : ${ptysrc_sherpa} ; PVLEPWEIGHT_USR : 1 ; PVLEPWEIGHT_SOURCE : sherpa ; PVLEPWEIGHT_TARGET : powheg ; AI_TARGET : Powheg_profileYPT ; AI_SOURCE : ${aisrc_sherpa} ; AI_CORRFILE : ai/Ai_ReweightInput_${sqrts}TeV_WZ_NNLO_DYNNLO_POWHEG_test.root ; RECOILCALIB_USR : 0 ; USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection"


# Submit

#launchConfig.sh -c commands_${analysis}_sherpa_noCalib_${channel}_${sqrts}TeV.list

