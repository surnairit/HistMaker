#!/bin/bash

dobs=""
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
    echo "If option -d is provided, jobs are not submitted"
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
   d) dryrun=true;;
    esac
done

NPERJOB=10000000
BSRECONF=""
BSTAG=""
if [ "$dobs" == "DOBS" ]; then
    NPERJOB=1000000
    BSRECONF=" ; REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100"
    BSTAG="_Bootstrap"
fi


genConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF}" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB}
if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list
fi

varList=( 
    "RESOLUTION_STAT0_UP" "RESOLUTION_STAT0_DOWN"
    "RESOLUTION_STAT1_UP" "RESOLUTION_STAT1_DOWN"
    "RESOLUTION_SYS_UP" "RESOLUTION_SYS_DOWN"
    "RESOLUTION_EXTSYS_UP" "RESOLUTION_EXTSYS_DOWN"
    "RESPONSE_STAT0_UP" "RESPONSE_STAT0_DOWN"
    "RESPONSE_STAT1_UP" "RESPONSE_STAT1_DOWN"
    "RESPONSE_SYS_UP" "RESPONSE_SYS_DOWN"
    "RESPONSE_EXTSYS_UP" "RESPONSE_EXTSYS_DOWN"
    "SET_SYS" )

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
    if [[ ${varList[$ivar]} == *"RESOLUTION_SYS_"* ]] ; then
	echo "hello world ${varList[$ivar]} "
	ivar=$((ivar+1))
	continue
    fi 
    while [[ $ibin -le ${varBins[$ivar]} ]]; do
	
	IOPT=""
	if [ $ibin -eq 1 ]; then
	    IOPT="-i"
	fi
	
	echo $ivar ${varList[$ivar]} $ibin/${varBins[$ivar]} IOPT=$IOPT
	
	genConfig.sh -c commands_${analysis}_recoilVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV${BSTAG}.list ${IOPT} \
	    -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
            -r "RECOILCALIB_SYSVAR : ${varList[$ivar]} ; RECOILCALIB_SYSBIN : ${ibin} ${BSRECONF}" -f var${varList[$ivar]}bin${ibin} \
	    -t RecoilVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB}
	
	ibin=$((ibin+1))
	
    done

    if [ ! $dryrun ]; then
       launchConfig.sh -c commands_${analysis}_recoilVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV${BSTAG}.list
    fi

    ivar=$((ivar+1))

done
