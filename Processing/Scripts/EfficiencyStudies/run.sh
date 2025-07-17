#!/bin/bash

sqrts=13
lepton=electron
JOB_NAME=EfficiencyStudies
NPERJOB=1000000
EVENTFRACTION=1.00

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-l lepton] [-n job_name] [-j nperjob] [-e eventfraction] [-o output_dir] [-r run_local]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "lepton = ${lepton} (other allowed values: electron/muon)"
    echo "job_name = ${JOB_NAME}"
    echo "nperjob = ${NPERJOB}"
    echo "eventfraction = ${EVENTFRACTION}"
    echo "output_dir = ${WORKDIR} (should be a directory accessible from the worker nodes if running in batch mode)"
    echo
    exit 0
}

while getopts "hs:l:n:j:e:o:r" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
        l) lepton=${OPTARG};;
        n) JOB_NAME=${OPTARG};;
        j) NPERJOB=${OPTARG};;
        e) EVENTFRACTION=${OPTARG};;
        o) WORKDIR=${OPTARG};;
        r) RUN_LOCAL=1;;
        *) echo "Invalid option: -$OPTARG" >&2; usage;;
    esac
done

if [ -z "${WORKDIR}" ]; then
    echo "Output directory not specified. Aborting..."
    exit 5
fi

if [ "${lepton}" != "electron" ] && [ "${lepton}" != "muon" ]; then
    echo "Invalid lepton specified. Use 'electron' or 'muon'. Aborting..."
    exit 1
fi

if [ "${sqrts}" -ne 5 ] && [ "${sqrts}" -ne 13 ]; then
    echo "Invalid value for sqrts specified. Use '5' or '13'. Aborting..."
    exit 2
fi

INPUT_DIR=${WZDIR}/Inputs/Lists_${HMSITE}_December2024
CONF_DIR=${WZDIR}/Config

# Define a function for calling the script
function submit_jobs {
    SUBMIT_SCRIPT=${WZDIR}/Scripts/submit_jobs.py
    local config_file=$1
    local input_list=$2
    local reconf=$3

    if [ -z "$RECONF" ]; then
        command="""
        python3 ${SUBMIT_SCRIPT} \
            -a ${config_file} \
            -s ${input_list} \
            -v ${JOB_NAME} \
            -n ${NPERJOB} \
            -o ${WORKDIR} \
            --eventfraction ${EVENTFRACTION} \
        """
    else
        command="""
        python3 ${SUBMIT_SCRIPT} \
            -a ${config_file} \
            -s ${input_list} \
            -v ${JOB_NAME} \
            -n ${NPERJOB} \
            -o ${WORKDIR} \
            --eventfraction ${EVENTFRACTION} \
            --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"
        """
    fi

    echo -e "\n\nSubmitting jobs with the following configuration:"
    echo "Config file: ${config_file}"
    echo -e "Input list: ${input_list}\n"
    eval ${command}
    
    # Wait for a few seconds to avoid overwhelming the server
    sleep 2s
}

function run_locally {
    CONFIG=$1
    INPUT_LIST=$2
    RECONF=$3
    echo $RECONF

    echo "Run locally with config: $(basename "${CONFIG%.*}") and input list: $(basename "${INPUT_LIST%.*}")"
    while read -r FILEPATH EVENTCOUNT; do
        OUTFILE="$WORKDIR/samples/$(basename "${CONFIG%.*}")/$(basename "${FILEPATH%.*}").root"
        mkdir -p "$(dirname "$OUTFILE")"
        NLAST=$(awk -v n="$EVENTCOUNT" -v f="$EVENTFRACTION" 'BEGIN { printf "%d", n * f }')
        # If reconf not empty, add it to the command
        if [ -z "$RECONF" ]; then
            HistMaker --config ${CONFIG} --inputs ${WZDIR}/Inputs/${FILEPATH} --outfile "$OUTFILE" --first 0 --last $NLAST #>> run_local.log 2>&1
        else
            HistMaker --config ${CONFIG} --inputs ${WZDIR}/Inputs/${FILEPATH} --outfile "$OUTFILE" --first 0 --last $NLAST --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true" #>> run_local.log 2>&1
        fi
    done < "$INPUT_LIST"
}

function run_hadd {
    TARGET=$1
    shift
    INPUTS="$@"
    echo "Run hadd with target ${TARGET}"
    hadd -f -j 4 "$TARGET" $INPUTS >> run_local.log 2>&1
}

set -e # Exit on error

# Branch if run batch or locally
if [ -z "${RUN_LOCAL}" ]; then
    echo "Running in batch mode..."
    if [ "${sqrts}" -eq 13 ] && [ "${lepton}" == "muon" ]; then
        submit_jobs "EfficiencyStudies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
        submit_jobs "EfficiencyStudies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_10244.list"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_11165.list"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_10244.list"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_11165.list"
    elif [ "${sqrts}" -eq 13 ] && [ "${lepton}" == "electron" ]; then
        submit_jobs "EfficiencyStudies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
        submit_jobs "EfficiencyStudies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_10244.list"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_11165.list"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_10244.list"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_11165.list"
    elif [ "${sqrts}" -eq 5 ] && [ "${lepton}" == "muon" ]; then
        submit_jobs "EfficiencyStudies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list" "reconf"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_5TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_5TeV_10243.list" "reconf"
        submit_jobs "EfficiencyStudies/Configs/zmumu_MC_5TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_5TeV_10243.list" "reconf"
    elif [ "${sqrts}" -eq 5 ] && [ "${lepton}" == "electron" ]; then
        submit_jobs "EfficiencyStudies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list" "reconf"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_5TeV.config" "${INPUT_DIR}/zee_powheg_signal_5TeV_10243.list" "reconf"
        submit_jobs "EfficiencyStudies/Configs/zee_MC_5TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_5TeV_10243.list" "reconf"
    fi
else
    echo "Running in local mode..."
    if [ "${sqrts}" -eq 13 ] && [ "${lepton}" == "muon" ]; then
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_10244.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_13TeV_11165.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_Y17_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_10244.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_Y18_13TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_13TeV_11165.list"
        # wait
        run_hadd "${WORKDIR}/zmumu_DATA_13TeV.root" ${WORKDIR}/samples/zmumu_DATA_13TeV/*.root
        run_hadd "${WORKDIR}/zmumu_MC_13TeV.root" ${WORKDIR}/samples/zmumu_MC_Y17_13TeV/*.root ${WORKDIR}/samples/zmumu_MC_Y18_13TeV/*.root
    elif [ "${sqrts}" -eq 13 ] && [ "${lepton}" == "electron" ]; then
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_DATA_13TeV.config" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_10244.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_signal_13TeV_11165.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_Y17_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_10244.list"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_Y18_13TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_13TeV_11165.list"
        # wait
        run_hadd "${WORKDIR}/zee_DATA_13TeV.root" ${WORKDIR}/samples/zee_DATA_13TeV/*.root
        run_hadd "${WORKDIR}/zee_MC_13TeV.root" ${WORKDIR}/samples/zee_MC_Y17_13TeV/*.root ${WORKDIR}/samples/zee_MC_Y18_13TeV/*.root
    elif [ "${sqrts}" -eq 5 ] && [ "${lepton}" == "muon" ]; then
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list" "reconf"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_5TeV.config" "${INPUT_DIR}/zmumu_powheg_signal_5TeV_10243.list" "reconf"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zmumu_MC_5TeV.config" "${INPUT_DIR}/zmumu_powheg_backgrounds_5TeV_10243.list" "reconf"
        # wait
        run_hadd "${WORKDIR}/zmumu_DATA_5TeV.root" ${WORKDIR}/samples/zmumu_DATA_5TeV/*.root
        run_hadd "${WORKDIR}/zmumu_MC_5TeV.root" ${WORKDIR}/samples/zmumu_MC_5TeV/*.root
    elif [ "${sqrts}" -eq 5 ] && [ "${lepton}" == "electron" ]; then
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_DATA_5TeV.config" "${INPUT_DIR}/data17_WZ_lowMu_5TeV.list" "reconf"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_5TeV.config" "${INPUT_DIR}/zee_powheg_signal_5TeV_10243.list" "reconf"
        run_locally "${CONF_DIR}/EfficiencyStudies/Configs/zee_MC_5TeV.config" "${INPUT_DIR}/zee_powheg_backgrounds_5TeV_10243.list" "reconf"
        # wait
        run_hadd "${WORKDIR}/zee_DATA_5TeV.root" ${WORKDIR}/samples/zee_DATA_5TeV/*.root 
        run_hadd "${WORKDIR}/zee_MC_5TeV.root" ${WORKDIR}/samples/zee_MC_5TeV/*.root
    fi
fi