#!/bin/bash

JOB_NAME=test2
NPERJOB=1000000

SUBMIT_SCRIPT=${WZDIR}/Scripts/submit_jobs.py
WORKDIR=/eos/home-o/obut/clusterruns/cr
INPUT_DIR=${WZDIR}/Inputs/Lists_CERN_December2024

# Define a function for calling the script
function submit_jobs {
    local config_file=$1
    local input_list=$2

    python3 ${SUBMIT_SCRIPT} \
        -a ${config_file} \
        -s ${input_list} \
        -v ${JOB_NAME} \
        -n ${NPERJOB} \
        -o ${WORKDIR}
    
    sleep 5s
}

# ==================================================================================================================================================
# Zmumu 13TeV
# ==================================================================================================================================================

CONFIG_FILE=UparaEfficiencies/test.config
submit_jobs "${CONFIG_FILE}" "${INPUT_DIR}/data17_WZ_lowMu_13TeV.list"
# submit_jobs "${CONFIG_FILE}" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
# submit_jobs "${CONFIG_FILE}" "${INPUT_DIR}/data18_WZ_lowMu_13TeV.list"
# submit_jobs "${CONFIG_FILE}" "${INPUT_DIR}/zmumu_signal_13TeV.list"
# submit_jobs "${CONFIG_FILE}" "${INPUT_DIR}/zmumu_backgrounds_13TeV.list"

# ==================================================================================================================================================
# Zee 13TeV
# ==================================================================================================================================================

# python3 submit_jobs.py -a RapidityCrossChecks/zee_DATA_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_13TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zee_DATA_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_13TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zee_MC_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zee_signal_13TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zee_MC_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zee_backgrounds_13TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# ==================================================================================================================================================
# Zmumu 5TeV
# ==================================================================================================================================================

# python3 submit_jobs.py -a RapidityCrossChecks/zmumu_DATA_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zmumu_MC_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zmumu_MC_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_backgrounds_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s


# ==================================================================================================================================================
# Zee 5TeV
# ==================================================================================================================================================

# python3 submit_jobs.py -a RapidityCrossChecks/zee_DATA_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zee_MC_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zee_signal_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs

# sleep 5s

# python3 submit_jobs.py -a RapidityCrossChecks/zee_MC_5TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zee_backgrounds_5TeV.list -v Wmass \
#     -n ${NPERJOB} -o /eos/user/b/backes/W/Cluster_runs



# ==================================================================================================================================================

# Turn off Recoil calibration
# -r "RECOILCALIB_USR : 0"

# Long run
# -q "workday"

