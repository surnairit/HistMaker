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
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu)"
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

python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
-v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass

python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list \
    -v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass

python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
    -v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass

if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a MJ_Wmass/${channel}_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list \
      -v prod_${analysis} -n ${NPERJOB} -o /eos/user/b/backes/W/MJ_Wmass
fi




