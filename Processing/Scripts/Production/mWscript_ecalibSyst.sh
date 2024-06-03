#!/bin/bash

sqrts=5
analysis=WmassAnalysis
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
launchConfig.sh -c commands_${analysis}_ecalibNom_signal_${channel}_${sqrts}TeV.list # sub 1/5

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
    
    launchConfig.sh -c commands_${analysis}_ecalibVar_${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list # sub 2/5

    ivar=$((ivar+1))

done

#NPERJOB=30000000
NPERJOB=10000000
##### high mu systematic uncertainties
varList=( "EG_RESOLUTION_MATERIALCALO" "EG_RESOLUTION_MATERIALCRYO" "EG_RESOLUTION_MATERIALGAP" "EG_RESOLUTION_MATERIALIBL" "EG_RESOLUTION_MATERIALID" "EG_RESOLUTION_MATERIALPP0" "EG_RESOLUTION_SAMPLINGTERM" "EG_SCALE_E4SCINTILLATOR__ETABIN1" "EG_SCALE_E4SCINTILLATOR__ETABIN2" "EG_SCALE_G4" "EG_SCALE_L1GAIN" "EG_SCALE_L2GAIN" "EG_SCALE_LARCALIB__ETABIN0" "EG_SCALE_LARCALIB__ETABIN1" "EG_SCALE_LARELECCALIB" "EG_SCALE_MATCALO__ETABIN0" "EG_SCALE_MATCALO__ETABIN1" "EG_SCALE_MATCALO__ETABIN2" "EG_SCALE_MATCALO__ETABIN3" "EG_SCALE_MATCALO__ETABIN4" "EG_SCALE_MATCALO__ETABIN5" "EG_SCALE_MATCALO__ETABIN6" "EG_SCALE_MATCALO__ETABIN7" "EG_SCALE_MATCALO__ETABIN8" "EG_SCALE_MATCALO__ETABIN9" "EG_SCALE_MATCRYO__ETABIN0" "EG_SCALE_MATCRYO__ETABIN10" "EG_SCALE_MATCRYO__ETABIN11" "EG_SCALE_MATCRYO__ETABIN1" "EG_SCALE_MATCRYO__ETABIN2" "EG_SCALE_MATCRYO__ETABIN3" "EG_SCALE_MATCRYO__ETABIN4" "EG_SCALE_MATCRYO__ETABIN5" "EG_SCALE_MATCRYO__ETABIN6" "EG_SCALE_MATCRYO__ETABIN7" "EG_SCALE_MATCRYO__ETABIN8" "EG_SCALE_MATCRYO__ETABIN9" "EG_SCALE_MATID__ETABIN0" "EG_SCALE_MATID__ETABIN1" "EG_SCALE_MATID__ETABIN2" "EG_SCALE_MATID__ETABIN3" "EG_SCALE_MATPP0__ETABIN0" "EG_SCALE_MATPP0__ETABIN1" "EG_SCALE_PEDESTAL" "EG_SCALE_PS_BARREL_B12" "EG_SCALE_PS__ETABIN0" "EG_SCALE_PS__ETABIN1" "EG_SCALE_PS__ETABIN2" "EG_SCALE_PS__ETABIN3" "EG_SCALE_PS__ETABIN4" "EG_SCALE_PS__ETABIN5" "EG_SCALE_PS__ETABIN6" "EG_SCALE_PS__ETABIN7" "EG_SCALE_PS__ETABIN8" "EG_SCALE_S12__ETABIN0" "EG_SCALE_S12__ETABIN1" "EG_SCALE_S12__ETABIN2" "EG_SCALE_S12__ETABIN3" "EG_SCALE_S12__ETABIN4" "EG_SCALE_WTOTS1" )

# Nominal should be without low mu calibration
genConfig.sh -c commands_${analysis}_ecalibNomNoCalib_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -r "ELECCALIB_USR : 0" -f NoCalib \
    -t ElCalibVar -v prod_${analysis} -n ${NPERJOB}
launchConfig.sh -c commands_${analysis}_ecalibNomNoCalib_signal_${channel}_${sqrts}TeV.list #sub 3/5

for ivar in ${varList[@]}; do 
  genConfig.sh -c commands_${analysis}_ecalibVar_Highmu__1up_signal_${channel}_${sqrts}TeV.list ${IOPT} \
   -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
   -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar}__1up" -f varHIGHMU_${ivar}__1up \
   -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB}

  genConfig.sh -c commands_${analysis}_ecalibVar_Highmu__1down_signal_${channel}_${sqrts}TeV.list ${IOPT} \
   -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
   -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar}__1down" -f varHIGHMU_${ivar}__1down \
   -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB}
done

#produce high mu syst
launchConfig.sh -c commands_${analysis}_ecalibVar_Highmu__1up_signal_${channel}_${sqrts}TeV.list # sub 4/5
launchConfig.sh -c commands_${analysis}_ecalibVar_Highmu__1down_signal_${channel}_${sqrts}TeV.list # sub 5/5


