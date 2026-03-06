#!/bin/bash

# =========================================================================================================================================================

# Adjust your configuration here

# CME
array_cme=(5 13)

# Z decay channels
array_process=(mumu ee)

# Path to your Z samples produced with HistMaker
path=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20251201

# List of Histograms which should be produced, choose from ("SETUE" "pTll" "mll" "uperp" "upar" "bias") 
hlist=("SETUE" "pTll" "mll" "uperp" "upar" "bias" "SSmll")

# Set to "true" if you want really detailed recoil cross-check plots
extensive_recoil_plots="true"

# =========================================================================================================================================================

# Execute

for sqrts in ${array_cme[*]}
do
    for channel in ${array_process[*]}
    do
    echo "=========================================================================================================="
    echo "CME = ${sqrts} , channel = ${channel}"
    echo "=========================================================================================================="

    mkdir -p Results
    mkdir -p Results/${sqrts}TeV_Z${channel}_Plots

    if [ $sqrts -eq 5 ]; then
        hadd Results/${sqrts}TeV_Z${channel}_Plots/data.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/*.root
        hadd Results/${sqrts}TeV_Z${channel}_Plots/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/|")
        hadd Results/${sqrts}TeV_Z${channel}_Plots/signal.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/*${channel}*
        hadd Results/${sqrts}TeV_Z${channel}_Plots/Powheg.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/GenSyst/*${channel}*
        hadd Results/${sqrts}TeV_Z${channel}_Plots/Sherpa.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/GenSyst_Sherpa/*${channel}*

    fi
    if [ $sqrts -eq 13 ]; then
        hadd Results/${sqrts}TeV_Z${channel}_Plots/data.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/data17_WZ_lowMu_13TeV.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/data18_WZ_lowMu_13TeV.root
        hadd Results/${sqrts}TeV_Z${channel}_Plots/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/|")
        hadd Results/${sqrts}TeV_Z${channel}_Plots/signal.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/*${channel}* 
        hadd Results/${sqrts}TeV_Z${channel}_Plots/Powheg.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/GenSyst/*${channel}*
        hadd Results/${sqrts}TeV_Z${channel}_Plots/Sherpa.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/GenSyst_Sherpa/*${channel}*
        
        # Old 13TeV hadd (without merging 17 and 18 beforhand):
        # hadd Results/${sqrts}TeV_Z${channel}_Plots/data.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/*.root
        # hadd Results/${sqrts}TeV_Z${channel}_Plots/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/|") $(ls ${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/|")
        # hadd Results/${sqrts}TeV_Z${channel}_Plots/signal.root ${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/*${channel}* ${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/*${channel}*
        # hadd Results/${sqrts}TeV_Z${channel}_Plots/Powheg.root /eos/user/b/backes/W/ZrecoFinal_prod_WmassAnalysis/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/GenSyst/*${channel}* /eos/user/b/backes/W/ZrecoFull_prod_WmassAnalysis/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/GenSyst/*${channel}*
    fi
    python3 basic_Zplots.py -p ${path} -s ${sqrts} -c ${channel} -d "${hlist[@]}" -r

    if [ "$extensive_recoil_plots" = "true" ]; then
        mkdir -p Results/${sqrts}TeV_Z${channel}_Plots/Recoil
        hadd Results/${sqrts}TeV_Z${channel}_Plots/MC.root Results/${sqrts}TeV_Z${channel}_Plots/signal.root Results/${sqrts}TeV_Z${channel}_Plots/bkg.root
        python3 inclusive_plots.py -p ${path} -s ${sqrts} -c ${channel} -r
    fi

    done
done