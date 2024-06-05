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
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo "channel = wminusenu (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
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

NPERJOB=5000000

# Nominal

#Data
if [ $sqrts -eq 13 ]; then
    genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}
fi

genConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list -v prod_${analysis} -n ${NPERJOB}


#MC
genConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

genConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

# Submit

launchConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list
if [ $sqrts -eq 13 ]; then
  launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list
fi

