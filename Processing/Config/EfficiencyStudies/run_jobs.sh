#!/bin/bash

JOB_NAME=UparaEfficiencies_DRCorrection
NPERJOB=1000000
NPERJOB=800000
EVENTFRACTION=1.0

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
        --eventfraction ${EVENTFRACTION} \
    """

    echo -e "\n\nSubmitting jobs with the following configuration:"
    echo "Config file: ${config_file}"
    echo -e "Input list: ${input_list}\n"
    eval ${command}
    
    # Wait for a few seconds to avoid overwhelming the server
    sleep 2s
}

echo "=========================================================================================="
echo "===== Submitting jobs for Zmumu 13TeV"
echo "=========================================================================================="
submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config"   "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config"   "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_11165.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_11165.list"

echo -e "\n\n"

echo "=========================================================================================="
echo "===== Submitting jobs for Zee 13TeV"
echo "=========================================================================================="
submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config"   "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config"   "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_11165.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_10244.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_11165.list"

echo -e "\n\n"

echo "=========================================================================================="
echo "===== Submitting jobs for Zmumu 5TeV"
echo "=========================================================================================="
submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_powheg_signal_5TeV_10243.list"
submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_powheg_backgrounds_5TeV_10243.list"

echo -e "\n\n"

echo "=========================================================================================="
echo "===== Submitting jobs for Zee 5TeV"
echo "=========================================================================================="
submit_jobs "UparaEfficiencies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_powheg_signal_5TeV_10243.list"
submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_powheg_backgrounds_5TeV_10243.list"


# echo "=========================================================================================="
# echo "===== Submitting jobs for Zmumu 13TeV for minnlo samples"
# echo "=========================================================================================="
# submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config"   "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_13TeV.config"   "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_minnlo_signal_13TeV_10244.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_minnlo_signal_13TeV_11165.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_minnlo_backgrounds_13TeV_10244.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_minnlo_backgrounds_13TeV_11165.list"

# echo -e "\n\n"

# echo "=========================================================================================="
# echo "===== Submitting jobs for Zee 13TeV for minnlo samples"
# echo "=========================================================================================="
# submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config"   "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zee_DATA_13TeV.config"   "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_minnlo_signal_13TeV_10244.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_minnlo_signal_13TeV_11165.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_minnlo_backgrounds_13TeV_10244.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_minnlo_backgrounds_13TeV_11165.list"

# echo -e "\n\n"

# echo "=========================================================================================="
# echo "===== Submitting jobs for Zmumu 5TeV for minnlo samples"
# echo "=========================================================================================="
# submit_jobs "UparaEfficiencies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_minnlo_signal_5TeV_10243.list"
# submit_jobs "UparaEfficiencies/Configs/zmumu_MC_5TeV.config"   "${INPUT_DIR}/zmumu_minnlo_backgrounds_5TeV_10243.list"

# echo -e "\n\n"

# echo "=========================================================================================="
# echo "===== Submitting jobs for Zee 5TeV for minnlo samples"
# echo "=========================================================================================="
# submit_jobs "UparaEfficiencies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_minnlo_signal_5TeV_10243.list"
# submit_jobs "UparaEfficiencies/Configs/zee_MC_5TeV.config"   "${INPUT_DIR}/zee_minnlo_backgrounds_5TeV_10243.list"
