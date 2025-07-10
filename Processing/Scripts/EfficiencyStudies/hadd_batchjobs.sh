#!/bin/bash

usage() {
    echo
    echo "Usage $0: [-h] [-o output_dir]"
    echo
    exit 0
}

while getopts "ho:" option; do
    case "$option" in
        h) usage;;
        o) WORKDIR=${OPTARG};;
        *) echo "Invalid option: -$OPTARG" >&2; usage;;
    esac
done

if [ -z "${WORKDIR}" ]; then
    echo "Output directory not specified. Aborting..."
    exit 5
fi

function run_hadd {
    TARGET=$1
    shift
    INPUTS="$@"
    echo "Run hadd with target ${TARGET}"
    hadd -f -j 4 "$TARGET" $INPUTS
}

set -e

echo 
if [ -d ${WORKDIR}/*_zmumu_DATA_13TeV ]; then
    run_hadd "${WORKDIR}/zmumu_DATA_13TeV.root" ${WORKDIR}/*_zmumu_DATA_13TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zmumu_MC_13TeV ]; then
    run_hadd "${WORKDIR}/zmumu_MC_13TeV.root" ${WORKDIR}/*_zmumu_DATA_13TeV/Nominal/*.root ${WORKDIR}/*_zmumu_DATA_13TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zee_DATA_13TeV ]; then
    run_hadd "${WORKDIR}/zee_DATA_13TeV.root" ${WORKDIR}/*_zee_DATA_13TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zee_MC_13TeV ]; then
    run_hadd "${WORKDIR}/zee_MC_13TeV.root" ${WORKDIR}/*_zee_MC_13TeV/Nominal/*.root ${WORKDIR}/*_zee_MC_13TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zmumu_DATA_5TeV ]; then
    run_hadd "${WORKDIR}/zmumu_DATA_5TeV.root" ${WORKDIR}/*_zmumu_DATA_5TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zmumu_MC_5TeV ]; then
    run_hadd "${WORKDIR}/zmumu_MC_5TeV.root" ${WORKDIR}/*_zmumu_MC_5TeV/Nominal/*.root
fi
if [ -d ${WORKDIR}/*_zee_DATA_5TeV ]; then
    run_hadd "${WORKDIR}/zee_DATA_5TeV.root" ${WORKDIR}/*_zee_DATA_5TeV/Nominal/*.root 
fi
if [ -d ${WORKDIR}/*_zee_MC_5TeV ]; then
    run_hadd "${WORKDIR}/zee_MC_5TeV.root" ${WORKDIR}/*_zee_MC_5TeV/Nominal/*.root
fi