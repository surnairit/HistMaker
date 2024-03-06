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

NPERJOB=10000000
BSRECONF=""
BSTAG=""
if [ "$dobs" == "DOBS" ]; then
    NPERJOB=1000000
    BSRECONF=" ; REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 100"
    BSTAG="_Bootstrap"
fi

## Nominal recoil calibration
genConfig.sh -c commands_${analysis}_recoilNomCl_signal_${channel}_${sqrts}TeV${BSTAG}.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis} -n ${NPERJOB}
launchConfig.sh -c commands_${analysis}_recoilNomCl_signal_${channel}_${sqrts}TeV${BSTAG}.list


## Nominal OT calibration
genConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_191_gradient_testing_for_onnx_meta.onnx ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/sumETUE_calibration.onnx ; RECOILCALIB_SYSVAR : NOMINAL ${BSRECONF}" -t RecoilVar${BSTAG} -v prod_${analysis} -n ${NPERJOB}
launchConfig.sh -c commands_${analysis}_recoilNom_signal_${channel}_${sqrts}TeV${BSTAG}.list

varList=( 
    "ONNX_BOOTSTRAP" )

if [ $sqrts -eq 5 ]; then #5 TeV recoil calibration uncertainties bins
  varBins=( 42 )
elif [ $sqrts -eq 13 ]; then #13 TeV recoil calibration uncertainties bins
  varBins=( 42 )
else
  echo "sqrts $sqrts not supported : use either 5 or 13"
  exit 2
fi


echo ${#varList[@]} ${#varBins[@]}

ivar=0
while [ $ivar -lt ${#varList[@]} ]; do

    ibin=0
    if [[ ${varList[$ivar]} == *"RESOLUTION_SYS_"* ]] ; then
	echo "hello world ${varList[$ivar]} "
	ivar=$((ivar+1))
	continue
    fi 
    while [[ $ibin -le ${varBins[$ivar]} ]]; do
	
	IOPT=""
	if [ $ibin -eq 0 ]; then
	    IOPT="-i"
	fi
	
	echo $ivar ${varList[$ivar]} $ibin/${varBins[$ivar]} IOPT=$IOPT
	onnx_model="cvx_potential_ot_2024_02_06_${ibin}_gradient_testing_for_onnx_meta.onnx"
	if [ $ibin -ge 17 ]; then
	    onnx_model="cvx_potential_ot_2024_02_29_${ibin}_gradient_testing_for_onnx_meta.onnx"
	fi
	genConfig.sh -c commands_${analysis}_recoilVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV${BSTAG}.list ${IOPT} \
	    -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
            -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/bootstrap/${onnx_model} ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/sumETUE_calibration.onnx" -f var${varList[$ivar]}bin${ibin} \
	    -t RecoilVar${BSTAG} -v prod_${analysis}  -n ${NPERJOB}
	
	ibin=$((ibin+1))
	
    done
    
    launchConfig.sh -c commands_${analysis}_recoilVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV${BSTAG}.list

    ivar=$((ivar+1))

done
