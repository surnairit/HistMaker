#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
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

python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -r "MUONCALIB_SAGCORR_SYSVAR : Nominal" \
    -t MuCalibVar -v prod_${analysis} -n ${NPERJOB} # submit 1/4

#CP systematics
for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
	-s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	-r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v prod_${analysis} # submit 2/4
done


varList=( "statUp" "statDown" )

varBins=( 48 48 )

echo ${#varList[@]} ${#varBins[@]}

ivar=0
while [ $ivar -le ${#varList[@]} ]; do

    ibin=1
    
    while [[ $ibin -le ${varBins[$ivar]} ]]; do

	# IOPT=""
	# if [ $ibin -eq 1 ]; then
	#     IOPT="-i"
	# fi
    #TODO: check if IOPT is still needed

	echo $ivar ${varList[$ivar]} $ibin/${varBins[$ivar]} #IOPT=$IOPT
	
	python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	    -r "MUONCALIB_SAGCORR_SYSVAR : ${varList[$ivar]} ; MUONCALIB_SAGCORR_SYSBIN : ${ibin}" -f varSagittaBias${varList[$ivar]}bin${ibin} \
	    -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB}  # submit 3/4

	ibin=$((ibin+1))

    done
    
    ivar=$((ivar+1))

done

varList=( "OffsetUp" "OffsetDown" )

for ivar in ${varList[@]}; do 
  python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
	    -r "MUONCALIB_SAGCORR_SYSVAR : $ivar" -f varSagittaBias$ivar \
	    -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB} #submit 4/4
done


