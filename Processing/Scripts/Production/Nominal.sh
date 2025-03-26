#!/bin/bash

sqrts=5
analysis=pTZanalysis
channel=zee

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

NPERJOB=1000000

# Nominal

if [ $sqrts -eq 13 ]; then
    echo "Here "
    #   genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_testwithMC18_${HMSITE}/data18_${sqrts}TeV.list -v prod_${analysis} -r "ELECCALIB_USR : 0" -n ${NPERJOB}
fi

#genConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_testwithMC18_${HMSITE}/data17_${sqrts}TeV.list -v prod_${analysis} -r "ELECCALIB_USR : 0" -n ${NPERJOB}

#genConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_testwithMC18_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -r "AI_REWEIGHT : 0 ; ELECCALIB_USR : 0" -n ${NPERJOB}

genConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_testwithMC18_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v prod_${analysis}  -r "AI_REWEIGHT : 0 ; ELECCALIB_USR : 0" -n ${NPERJOB}

# Submit

#launchConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list
if [ $sqrts -eq 13 ]; then
    echo "here again "
#  launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list
fi

