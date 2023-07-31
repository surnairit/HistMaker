#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-d]"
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

while getopts "hs:a:c:d" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
   d) dryrun=true;;
    esac
done

NPERJOB=10000000

# Nominal

if [ $analysis = "ZmassAnalysis" ]; then
   HMSITE_orig=${HMSITE}
   HMSITE=LYON_xrootd
   # HMSITE=LYON
fi

if [ $sqrts -eq 13 ]; then
    genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_${analysis}  -n ${NPERJOB}
fi

if [ $analysis = "ZmassAnalysis" ]; then
    genConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data16_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_${analysis}  -n ${NPERJOB}
    genConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data15_13TeV.AllYear.STDM12_BphysLS_v06.list -v prod_${analysis}  -n ${NPERJOB}
fi

genConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_${analysis} -n ${NPERJOB}

genConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

genConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

# Submit

if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list
   if [ $sqrts -eq 13 ]; then
      launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list
   fi
   if [ $analysis = "ZmassAnalysis" ]; then
      launchConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list
      launchConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list
   fi
fi

# restore things as they were before
if [ $analysis = "ZmassAnalysis" ]; then
   HMSITE=${HMSITE_orig}
fi
