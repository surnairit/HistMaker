#!/bin/bash

sqrts=5

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts]"
    echo
    echo  Default value:
    echo "sqrts = 5"
    echo
    exit 0
}

while getopts "hs:" option; do
    case "$option" in
        h) usage;;
	s) sqrts=${OPTARG};;
    esac
done

NPERJOB=10000000

genConfig.sh -c commands_ecalibNom_signal_wmenu.list -i -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list -r "ELECCALIB_USR_SYSVAR : Nominal" -t ElCalibVar -v pTWvariations -n ${NPERJOB}
launchConfig.sh -c commands_ecalibNom_signal_wmenu.list

varList=( "scaleUp" "scaleDown" "cUp" "cDown" )

varBins=( 24 24 24 24 )

echo ${#varList[@]} ${#varBins[@]}

ivar=0
while [ $ivar -le ${#varList[@]} ]; do

    ibin=1
    
    while [[ $ibin -le ${varBins[$ivar]} ]]; do

	IOPT=""
	if [ $ibin -eq 1 ]; then
	    IOPT="-i"
	fi

	echo $ivar ${varList[$ivar]} $ibin/${varBins[$ivar]} IOPT=$IOPT
	
	genConfig.sh -c commands_ecalibVar_${varList[$ivar]}_signal_wmenu.list ${IOPT} -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
	    -r "ELECCALIB_USR_SYSVAR : ${varList[$ivar]} ; ELECCALIB_USR_SYSBIN : ${ibin}" -f var${varList[$ivar]}bin${ibin} -t ElCalibVar -v pTWvariations  -n ${NPERJOB}

	ibin=$((ibin+1))

    done
    
    launchConfig.sh -c commands_ecalibVar_${varList[$ivar]}_signal_wmenu.list

    ivar=$((ivar+1))

done
