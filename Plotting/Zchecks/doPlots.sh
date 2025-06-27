#!/bin/bash

# =========================================================================================================================================================

# Adjust your configuration here

# CME
array_cme=(5 13)  #(5 13)

# Z decay channels
array_process=(ee mumu) # (ee mumu)

# Path to your Z samples produced with HistMaker
path=/eos/user/b/backes/W/v20250621_prod_WmassAnalysis

# List of Histograms which should be produced, choose from ("SETUE" "pTll" "mll" "uperp" "upar" "bias") 
hlist=("SETUE" "pTll" "mll" "uperp" "upar" "bias") 

# Set to "true" if you want really detailed recoil cross-check plots
extensive_recoil_plots="true"

mkdir Z_Summary

# =========================================================================================================================================================

# Execute

for sqrts in ${array_cme[*]}
do
    for channel in ${array_process[*]}
    do

    mkdir ${sqrts}TeV_Z${channel}_Plots
    hadd ${sqrts}TeV_Z${channel}_Plots/data.root ${path}/RapidityCrossChecks_z${channel}_DATA_${sqrts}TeV/Nominal/*.root  

    if [ $sqrts -eq 5 ]; then
        hadd ${sqrts}TeV_Z${channel}_Plots/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/|")
        hadd ${sqrts}TeV_Z${channel}_Plots/signal.root ${path}/RapidityCrossChecks_z${channel}_MC_${sqrts}TeV/Nominal/*${channel}*
    fi
    if [ $sqrts -eq 13 ]; then
        hadd ${sqrts}TeV_Z${channel}_Plots/bkg.root $(ls ${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/|") $(ls ${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/|")
        hadd ${sqrts}TeV_Z${channel}_Plots/signal.root ${path}/RapidityCrossChecks_z${channel}_MC_17_${sqrts}TeV/Nominal/*${channel}* ${path}/RapidityCrossChecks_z${channel}_MC_18_${sqrts}TeV/Nominal/*${channel}*
    fi
    python3 basic_Zplots.py -p ${path} -s ${sqrts} -c ${channel} -d "${hlist[@]}"

    if [ "$extensive_recoil_plots" = "true" ]; then
        mkdir ${sqrts}TeV_Z${channel}_Plots/Recoil
        hadd ${sqrts}TeV_Z${channel}_Plots/MC.root ${sqrts}TeV_Z${channel}_Plots/signal.root ${sqrts}TeV_Z${channel}_Plots/bkg.root
        python3 inclusive_plots.py -p ${path} -s ${sqrts} -c ${channel}
        pdfunite ${sqrts}TeV_Z${channel}_Plots/*.pdf ${sqrts}TeV_Z${channel}_Plots/Recoil/*.pdf Z_Summary/Summary_${sqrts}TeV_Z${channel}.pdf
    else
        pdfunite ${sqrts}TeV_Z${channel}_Plots/*.pdf Z_Summary/Summary_${sqrts}TeV_Z${channel}.pdf
    fi

    done
done