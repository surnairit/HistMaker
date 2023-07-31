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
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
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

# !!!!!!! WARNING !!!!!!!!
# THE COMMAND BELOW USES A LOW MU SAMPLE: FIXME
genConfig.sh -c commands_${analysis}_pdfsyst_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV_notrig.config \
    -s ${WZDIR}/Inputs/Lists_LYON_xrootd/zmumu_signal_13TeV_PhH7EG_lowmu.list \
    -r "REWEIGHTERS : [BosonMass,PDF]" \
    -t PdfSyst -v prod_${analysis} -n ${NPERJOB}

if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_pdfsyst_signal_${channel}_${sqrts}TeV.list
fi

