#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=wminusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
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

NPERJOB=5000000


# Nominal

#Data
if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}
fi

python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list -v prod_${analysis} -n ${NPERJOB}


#MC
python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

python3 ${WZDIR}/Scripts/submit_jobs.py  -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB}

