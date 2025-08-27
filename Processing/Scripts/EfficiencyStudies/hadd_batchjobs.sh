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

function hadd_channel {
    lep=$1
    energy=$2
    if [ -d ${WORKDIR}/*_z${lep}_DATA_${energy}TeV ]; then run_hadd "${WORKDIR}/z${lep}_DATA_${energy}TeV.root" ${WORKDIR}/*_z${lep}_DATA_${energy}TeV/Nominal/*.root; fi

    if [ "$energy" == 5 ]; then
        if [ -d ${WORKDIR}/*_z${lep}_MC_${energy}TeV ]; then run_hadd "${WORKDIR}/z${lep}_MC_${energy}TeV.root" ${WORKDIR}/*_z${lep}_MC_${energy}TeV/Nominal/*.root; fi   
    else
        if [ -d ${WORKDIR}/*_z${lep}_MC_Y17_${energy}TeV ]; then run_hadd "${WORKDIR}/z${lep}_MC_Y17_${energy}TeV.root" ${WORKDIR}/*_z${lep}_MC_Y17_${energy}TeV/Nominal/*.root; fi
        if [ -d ${WORKDIR}/*_z${lep}_MC_Y18_${energy}TeV ]; then run_hadd "${WORKDIR}/z${lep}_MC_Y18_${energy}TeV.root" ${WORKDIR}/*_z${lep}_MC_Y18_${energy}TeV/Nominal/*.root; fi
        if [ -d ${WORKDIR}/*_z${lep}_MC_${energy}TeV ]; then run_hadd "${WORKDIR}/z${lep}_MC_${energy}TeV.root" ${WORKDIR}/z${lep}_MC_Y17_${energy}TeV.root ${WORKDIR}/z${lep}_MC_Y18_13TeV.root; fi   
    fi
}

set -e

echo 

# Muons
# =====
# 13 TeV
# ------
if [ -d ${WORKDIR}/*_zmumu_DATA_13TeV ];   then run_hadd "${WORKDIR}/zmumu_DATA_13TeV.root"   ${WORKDIR}/*_zmumu_DATA_13TeV/Nominal/*.root;   fi
if [ -d ${WORKDIR}/*_zmumu_MC_Y17_13TeV ]; then run_hadd "${WORKDIR}/zmumu_MC_Y17_13TeV.root" ${WORKDIR}/*_zmumu_MC_Y17_13TeV/Nominal/*.root; fi
if [ -d ${WORKDIR}/*_zmumu_MC_Y18_13TeV ]; then run_hadd "${WORKDIR}/zmumu_MC_Y18_13TeV.root" ${WORKDIR}/*_zmumu_MC_Y18_13TeV/Nominal/*.root; fi
if [ -f ${WORKDIR}/zmumu_MC_Y17_13TeV.root ] && [ -f ${WORKDIR}/zmumu_MC_Y18_13TeV.root ]; then
    run_hadd "${WORKDIR}/zmumu_MC_13TeV.root" ${WORKDIR}/zmumu_MC_Y17_13TeV.root ${WORKDIR}/zmumu_MC_Y18_13TeV.root
fi

# 5 TeV
# -----
if [ -d ${WORKDIR}/*_zmumu_DATA_5TeV ]; then run_hadd "${WORKDIR}/zmumu_DATA_5TeV.root" ${WORKDIR}/*_zmumu_DATA_5TeV/Nominal/*.root; fi
if [ -d ${WORKDIR}/*_zmumu_MC_5TeV ];   then run_hadd "${WORKDIR}/zmumu_MC_5TeV.root"   ${WORKDIR}/*_zmumu_MC_5TeV/Nominal/*.root;   fi

# Electrons
# =========
# 13 TeV
# ------
if [ -d ${WORKDIR}/*_zee_DATA_13TeV ];   then run_hadd "${WORKDIR}/zee_DATA_13TeV.root"   ${WORKDIR}/*_zee_DATA_13TeV/Nominal/*.root;   fi
if [ -d ${WORKDIR}/*_zee_MC_Y17_13TeV ]; then run_hadd "${WORKDIR}/zee_MC_Y17_13TeV.root" ${WORKDIR}/*_zee_MC_Y17_13TeV/Nominal/*.root; fi
if [ -d ${WORKDIR}/*_zee_MC_Y18_13TeV ]; then run_hadd "${WORKDIR}/zee_MC_Y18_13TeV.root" ${WORKDIR}/*_zee_MC_Y18_13TeV/Nominal/*.root; fi
if [ -f ${WORKDIR}/zee_MC_Y17_13TeV.root ] && [ -f ${WORKDIR}/zee_MC_Y18_13TeV.root ]; then
    run_hadd "${WORKDIR}/zee_MC_13TeV.root" ${WORKDIR}/zee_MC_Y17_13TeV.root ${WORKDIR}/zee_MC_Y18_13TeV.root
fi

# 5 TeV
# -----
if [ -d ${WORKDIR}/*_zee_DATA_5TeV ]; then run_hadd "${WORKDIR}/zee_DATA_5TeV.root" ${WORKDIR}/*_zee_DATA_5TeV/Nominal/*.root; fi
if [ -d ${WORKDIR}/*_zee_MC_5TeV ]; then run_hadd "${WORKDIR}/zee_MC_5TeV.root" ${WORKDIR}/*_zee_MC_5TeV/Nominal/*.root; fi
