#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusenu
list=test2_electrons.list

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-l list]"
    echo
    echo  Default value:
    echo "sqrts = 5 (allowed values 5,13)"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo "list = ${list} (give absolute path to intended input list)"
    echo
    exit 0
}

while getopts "hs:a:c:l:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
        a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
	l) list=${OPTARG};;
    esac
done
/
NPERJOB=10000000

genConfig.sh -c commands_${analysis}_noqcd_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
	     -s ${WZDIR}/Inputs/${list} -f var_NoQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} -m "--sqrts ${sqrts} --isMC 1" \
	     -r "AI_REWEIGHT : 0 ; PTYM_REWEIGHT : 0" 

genConfig.sh -c commands_${analysis}_oldqcd_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
	     -s ${WZDIR}/Inputs/${list} -f var_OldQCD -t PDFVar -v prod_${analysis}  -n ${NPERJOB} -m "--sqrts ${sqrts} --isMC 1" \
	     -r "AI_REWEIGHT : 0 ; PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ.root ; PTYM_SOURCE : Powheg_Rebin1GeV_${sqrts}TeV ; PTYM_TARGET : Powheg_MCFix_${sqrts}TeV ; PTYM_RWTMODE : Dim1_pT" 

IFS=$'\n' read -d '' -r varList < $WZDIR/Scripts/SystLists/qcd_sysnames_${sqrts}TeV.txt
for ivar in ${varList[@]}; do
    ivar2=`echo $ivar | sed "s/\//_/"`
    echo $ivar $ivar2 test
    genConfig.sh -c commands_${analysis}_${ivar2}_signal_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
	       -s ${WZDIR}/Inputs/${list} -f var_${ivar2} -t PDFVar -v prod_${analysis}  -n ${NPERJOB} -m "--sqrts ${sqrts} --isMC 1" \
	       -r "AI_REWEIGHT : 0 ; PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ_dyturbo-1.4.root ; PTYM_SOURCE : Powheg_${sqrts}TeV ; PTYM_TARGET : ${ivar} ; PTYM_RWTMODE : Dim2_pTY" 
done
#launchConfig.sh -c commands_${analysis}_ecalibVar_signal_${channel}_${sqrts}TeV.list
