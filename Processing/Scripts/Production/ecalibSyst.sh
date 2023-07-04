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

NPERJOB=10000000

genConfig.sh -c commands_${analysis}_ecalibNom_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -r "ELECCALIB_USR_SYSVAR : Nominal" \
    -t ElCalibVar -v prod_${analysis} -n ${NPERJOB}
launchConfig.sh -c commands_${analysis}_ecalibNom_signal_${channel}_${sqrts}TeV.list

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
	
	genConfig.sh -c commands_${analysis}_ecalibVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list ${IOPT} \
	    -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	    -r "ELECCALIB_USR_SYSVAR : ${varList[$ivar]} ; ELECCALIB_USR_SYSBIN : ${ibin}" -f var${varList[$ivar]}bin${ibin} \
	    -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB}

	ibin=$((ibin+1))

    done
    
    launchConfig.sh -c commands_${analysis}_ecalibVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list

    ivar=$((ivar+1))

done
