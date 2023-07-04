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

# Nominal
if [ $sqrts -eq 13 ]; then
    genConfig.sh -c commands_nom_data18_wpmunu_${sqrts}TeV.list   -a pTWanalysis/ptwplusmunu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list \
	-v pTWvariations -n ${NPERJOB}
fi
genConfig.sh -c commands_nom_data_wpmunu_${sqrts}TeV.list   -a pTWanalysis/ptwplusmunu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
    -v pTWvariations -n ${NPERJOB}
genConfig.sh -c commands_nom_sig_wpmunu_${sqrts}TeV.list    -a pTWanalysis/ptwplusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wplusmunu_signal_${sqrts}TeV.list \
    -v pTWvariations -n ${NPERJOB}
genConfig.sh -c commands_nom_bkg_wpmunu_${sqrts}TeV.list    -a pTWanalysis/ptwplusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wplusmunu_backgrounds_${sqrts}TeV.list \
    -v pTWvariations -n ${NPERJOB}

# Submit

launchConfig.sh -c commands_nom_data_wpmunu_${sqrts}TeV.list
launchConfig.sh -c commands_nom_sig_wpmunu_${sqrts}TeV.list
launchConfig.sh -c commands_nom_bkg_wpmunu_${sqrts}TeV.list
if [ $sqrts -eq 13 ]; then
  launchConfig.sh -c commands_nom_data18_wpmunu_${sqrts}TeV.list
fi
