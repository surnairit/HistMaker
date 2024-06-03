#!/bin/bash

dobs=""
sqrts=13
analysis=WmassAnalysis
channel=wplusmunu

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

while getopts "hbs:a:c:" option; do
    case "$option" in
        h) usage;;
        b) dobs="DOBS";;
        s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
    esac
done

NPERJOB=5000000
BSRECONF=""
BSTAG=""
if [ "$dobs" == "DOBS" ]; then
    NPERJOB=1000000
    BSRECONF=" ; REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100"
    BSTAG="_Bootstrap"
fi


#genConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
#    -r "RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF}" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB}
#launchConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list # sub 1/2

varList=(
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_0Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_0Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_1Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_1Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_2Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_2Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_3Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_3Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_4Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_4Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_5Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_5Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_6Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_6Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_7Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_7Down"
    "Powheg_MCFix_varsUnf_${sqrts}TeV/var_8Up" "Powheg_MCFix_varsUnf_${sqrts}TeV/var_8Down"
    )

varBins=()
if [ $sqrts -eq 5 ]; then #5 TeV recoil calibration uncertainties bins
  varBins=( 12 12 12 12 1 1 1 1 20 20 20 20 1 1 1 1 1 )
elif [ $sqrts -eq 13 ]; then #13 TeV recoil calibration uncertainties bins
  varBins=( 14 14 14 14 1 1 1 1 15 15 15 15 1 1 1 1 1 )
else
  echo "sqrts $sqrts not supported : use either 5 or 13"
  exit 2
fi


echo ${#varList[@]} ${#varBins[@]}

ivar=0
while [ $ivar -lt ${#varList[@]} ]; do

    ibin=1
    genConfig.sh -c commands_${analysis}_WpTVar${ivar}_signal_${channel}_${sqrts}TeV${BSTAG}.list \
        -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
        -r "PTYM_SOURCE : Powheg_Rebin1GeV_${sqrts}TeV ; PTYM_TARGET : ${varList[${ivar}]} ; PTYM_RWTMODE : Dim1_pT" \
        -t WpTVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB} -f WpT${ivar}Var
    
    ibin=$((ibin+1))
	
    
    launchConfig.sh -c commands_${analysis}_WpTVar${ivar}_signal_${channel}_${sqrts}TeV${BSTAG}.list # sub 2/2

    ivar=$((ivar+1))

done
