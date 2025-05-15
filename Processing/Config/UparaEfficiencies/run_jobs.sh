#!/bin/bash

JOB_NAME=UparaEfficienciesBulkOverNight
NPERJOB=1000000

SUBMIT_SCRIPT=${WZDIR}/Scripts/submit_jobs.py
WORKDIR=/eos/home-o/obut/clusterruns/cr
INPUT_DIR=${WZDIR}/Inputs/Lists_CERN_December2024
CONF_DIR=${WZDIR}/Config

# Define a function for calling the script
function submit_jobs {
    local config_file=$1
    local input_list=$2

    command="""
    python3 ${SUBMIT_SCRIPT} \
        -a ${config_file} \
        -s ${input_list} \
        -v ${JOB_NAME} \
        -n ${NPERJOB} \
        -o ${WORKDIR} \
    """
    echo ${command}
    eval ${command}
    
    sleep 5s
}

# ==================================================================================================
# Zmumu 13TeV
# ==================================================================================================

submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_13TeV.config"   "${INPUT_DIR}/zmumu_minnlo_signal_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_13TeV.config"   "${INPUT_DIR}/zmumu_minnlo_backgrounds_13TeV_10244.list"

# ==================================================================================================
# Zee 13TeV
# ==================================================================================================

submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_13TeV.config"   "${INPUT_DIR}/zee_minnlo_signal_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_13TeV.config"   "${INPUT_DIR}/zee_minnlo_backgrounds_13TeV_10244.list"

# ==================================================================================================
# Zmumu 5TeV
# ==================================================================================================

submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_minnlo_signal_5TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_minnlo_backgrounds_5TeV_10244.list"

# ==================================================================================================
# Zee 5TeV
# ==================================================================================================

submit_jobs "UparaEfficiencies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_minnlo_signal_5TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_minnlo_backgrounds_5TeV_10244.list"
