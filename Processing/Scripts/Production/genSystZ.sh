#!/bin/bash

sqrts=13
analysis=pTZanalysis
channel=zee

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
#RecCor_GenSysN_Sherpa_W13_minus_e.root
TailCalib="RecCor_GenSysN_Sherpa_${channel}_${sqrts}.root"
Gen_calib="HRCalib_genSys_${sqrts}TeV.root_fix_20220512.root" # only Sherpa done ATM
if [[ "$channel" == *"mu"* ]]; then
  decay="Muon"
elif [[ "$channel" == *"e"* ]]; then
  decay="Elec"
  Gen_calib="HRCalib_genSys_${sqrts}TeV_electron.root_fix_20220512.root" # only Sherpa done ATM
else
  echo "channel decay for $channel not recognized"
  exit 1
fi

aisrc_sherpa="Sherpa_${decay}_13TeV"
ptysrc_sherpa="Sherpa_${decay}_13TeV"

if [[ $sqrts == 5 ]]; then
  aisrc_sherpa="Sherpa"
  ptysrc_sherpa="Sherpa_5TeV"
fi

chan=`echo "${channel^}"`
echo $chan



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
  -r "RECOILCALIB_USR : 0 ; PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : ${ptysrc_sherpa} ; PVLEPWEIGHT_USR : 1 ; PVLEPWEIGHT_FILE : PvLepCorrection_${sqrts}TeV.root ; PVLEPWEIGHT_SOURCE : sherpa ; PVLEPWEIGHT_TARGET : powheg ; AI_SOURCE : ${aisrc_sherpa}"

genConfig.sh -c commands_${analysis}_gensys_powheg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst \
  -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0"

# Submit

launchConfig.sh -c commands_${analysis}_gensys_sherpa_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_gensys_powheg_${channel}_${sqrts}TeV.list
