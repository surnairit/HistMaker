#!/bin/bash


NPERJOB=1000000


# ==================================================================================================================================================
# Zmumu 13TeV
# ==================================================================================================================================================

python3 ${WZDIR}/Scripts/submit_jobs.py -a histmaker/UparaEfficiencies/test.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_13TeV.list -v test \
    -n ${NPERJOB} -o /eos/home-o/obut/clusterruns/cr 

sleep 5s

# python3 submit_jobs.py -a first_example/wminusenu_DATA_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_13TeV.list -v test\
#     -n ${NPERJOB} -o /eos/home-o/obut/clusterruns/cr

# sleep 5s

# python3 submit_jobs.py -a first_example/wminusenu_MC_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list -v test \
#     -n ${NPERJOB} -o /eos/home-o/obut/clusterruns/cr
    
# sleep 5s

# python3 submit_jobs.py -a first_example/wminusenu_MC_13TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_backgrounds_13TeV.list -v test \
#     -n ${NPERJOB} -o /eos/home-o/obut/clusterruns/cr

# sleep 5s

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

