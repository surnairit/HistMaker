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

NPERJOB=20000000
##### CP tool systematic uncertainties
varList=()
while IFS= read -r line; do
    varList+=("$line")
done < ${WZDIR}/Scripts/SystLists/ecalib_sysnames.txt

genConfig.sh -c commands_${analysis}_ecalibNom_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list  -r "ELECCALIB_USR : 0"  \
    -t ElCalibVar -v prod_${analysis} -n ${NPERJOB}
#launchConfig.sh -c commands_${analysis}_ecalibNom_signal_${channel}_${sqrts}TeV.list

for ivar in ${varList[@]}; do 
  genConfig.sh -c commands_${analysis}_ecalibVar_signal_${channel}_${sqrts}TeV.list \
   -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
   -r "ELECCALIB_USR : 0 ; ELECPT_SYST_CP : ${ivar}" -f varElCalib_${ivar} \
   -t ElCalibVar -v prod_${analysis}  -n ${NPERJOB}
done
#launchConfig.sh -c commands_${analysis}_ecalibVar_signal_${channel}_${sqrts}TeV.list
