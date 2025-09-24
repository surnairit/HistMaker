#!/bin/bash

# =========================================================================================================================================================

# Adjust your configuration here

# CME
array_cme=(5 13)

# W decay channels
array_process=(minusmunu plusmunu minusenu plusenu)

# Path to your W samples produced with HistMaker
path=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250801

# List of Histograms which should be produced, choose from ("SETUE" "mT" "uT" "pTl") 
hlist=("SETUE" "mT" "uT" "pTl" "Eta") 


# =========================================================================================================================================================

# Execute

for sqrts in ${array_cme[*]}
do
    for channel in ${array_process[*]}
    do
    mkdir -p Results
    mkdir -p Results/${sqrts}TeV_W${channel}_Plots

    if [ $sqrts -eq 5 ]; then
        hadd Results/${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/*.root
        hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/|")
        hadd Results/${sqrts}TeV_W${channel}_Plots/signal.root ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/*${channel}*
    fi
    if [ $sqrts -eq 13 ]; then
        hadd Results/${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/data17_WZ_lowMu_13TeV.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/data18_WZ_lowMu_13TeV.root
        hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/|")
        hadd Results/${sqrts}TeV_W${channel}_Plots/signal.root ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/*${channel}*
    
        # Old 13 TeV hadd:
        # hadd Results/${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/*.root
        # hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/|") $(ls ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/|")
        # hadd Results/${sqrts}TeV_W${channel}_Plots/signal.root ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/*${channel}* ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/*${channel}*
    fi
    python3 basic_Wplots.py -p ${path} -s ${sqrts} -c ${channel} -d "${hlist[@]}"

    done
done


