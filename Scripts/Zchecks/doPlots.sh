#!/bin/bash

# =========================================================================================================================================================

# Adjust your configuration here

array_cme=(5)  #(5 13)

array_process=(ee) # (ee mumu)

path=/eos/user/b/backes/W/Recoil_December_Wmass

# =========================================================================================================================================================

# Execute

if [ $sqrts -eq 5 ]; then
    if [ "$channel" = "ee" ]; then
        signal_mc="mc16_5TeV.603397.PhPy8EG_AZNLO_Zee_v2_r10243.root"
    fi
    if [ "$channel" = "mumu" ]; then
        signal_mc="mc16_5TeV.603398.PhPy8EG_AZNLO_Zmumu_v2_r10243.root"
    fi
fi

if [ $sqrts -eq 13 ]; then
    if [ "$channel" = "ee" ]; then
        signal_mc="mc16_13TeV.603397.PhPy8EG_AZNLO_Zee_v2_r10244_0.root"
    fi
    if [ "$channel" = "mumu" ]; then
        signal_mc="mc16_13TeV.603398.PhPy8EG_AZNLO_Zmumu_v2_r10244_0.root"
    fi
fi




for sqrts in ${array_cme[*]}
do
    for channel in ${array_process[*]}
    do

    hadd ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/data.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/*.root

    ${WZDIR}/Scripts/haddall.sh ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/
    hadd ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/*.root | grep -v ${signal_mc})
    cp ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/${signal_mc} ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/signal.root

    mkdir ${sqrts}TeV_Z${channel}_Plots


    python3 basic_Zplots.py -p ${path} -s ${sqrts} -c ${channel}

    done
done