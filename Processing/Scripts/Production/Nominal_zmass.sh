#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu
HMSITE=LYON_xrootd_r22
dryrun=

usage() {
    echo
    echo "Usage $0: [-h] [-d]"
    echo
    echo "If option -d is provided, jobs are not submitted"
    echo
    exit 0
}

while getopts "hs:a:c:d" option; do
    case "$option" in
        h) usage;;
   d) dryrun=true;;
    esac
done

NPERJOB=10000000

# Nominal


genConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/data15.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/data16.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data17_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18.list -v prod_${analysis}  -n ${NPERJOB}

genConfig.sh -c commands_${analysis}_nom_diboson_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/diboson.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_hfjets_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/hfjets.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_ttbar_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/ttbar.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_zmumu_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_ztautau_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/ztautau.list -v prod_${analysis}  -n ${NPERJOB}


# Submit

if [ ! $dryrun ]; then
   echo "Submitting jobs..."
   launchConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data17_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_diboson_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_hfjets_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ttbar_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_zmumu_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ztautau_${channel}_${sqrts}TeV.list
fi
