#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusmunu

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

genConfig.sh -c commands_${analysis}_mucalibNom_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -r "MUONCALIB_SAGCORR_SYSVAR : Nominal" \
    -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
launchConfig.sh -c commands_${analysis}_mucalibNom_signal_${channel}_${sqrts}TeV.list # submit 1/4

#CP systematics
for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
    genConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
	-s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	-r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v prod_${analysis}
    launchConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list # submit 2/4
done


varList=( "statUp" "statDown" )

varBins=( 48 48 )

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
	
	genConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list ${IOPT} \
	    -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	    -r "MUONCALIB_SAGCORR_SYSVAR : ${varList[$ivar]} ; MUONCALIB_SAGCORR_SYSBIN : ${ibin}" -f varSagittaBias${varList[$ivar]}bin${ibin} \
	    -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB}

	ibin=$((ibin+1))

    done
    
    launchConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list # submit 3/4

    ivar=$((ivar+1))

done

varList=( "OffsetUp" "OffsetDown" )

for ivar in ${varList[@]}; do 
  genConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${ivar}_signal_${channel}_${sqrts}TeV.list ${IOPT} \
	    -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	    -r "MUONCALIB_SAGCORR_SYSVAR : $ivar" -f varSagittaBias$ivar \
	    -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB}
    launchConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${ivar}_signal_${channel}_${sqrts}TeV.list #submit 4/4
done


