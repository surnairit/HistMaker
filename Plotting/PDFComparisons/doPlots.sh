#!/bin/bash

# Center of mass energy
array_cme=(5 13)        # Options: 5 13

# W channels
array_wchannel=(minusmunu plusmunu minusenu plusenu)          # Options: minusmunu plusmunu minusenu plusenu

# Path to your W samples produced with HistMaker Make sure that the folder PDFVar is accessible
path=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250801

# Full PTYM list
array_ptym_5=(NoQCD OldQCD DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.5_as_0118 DYTURBO_NNLL_NNPDF40_5TeV_g1_0.5_as_01180 DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.3_as_0118)
array_ptym_13=(NoQCD OldQCD DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118 DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01180 DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118)

# Which ptym to plot. Possible indices with the array_ptyms above: (0,1,2,3,4). You cannot choose more than 3.
indices=(2 3 4)


for sqrts in ${array_cme[*]}
do

    #====================================================================================================================================================================================================================
    # W
    #====================================================================================================================================================================================================================
    
    for channel in ${array_wchannel[*]}
    do

        # Nominal Data

        mkdir -p Results
        mkdir -p Results/${sqrts}TeV_W${channel}_Plots
        
        if [ $sqrts -eq 5 ]; then
            
            # Data
            hadd Results/${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/*.root
          
            # Background
            hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/|")

            # Signal including PTYM reweighting
            for ptym in ${array_ptym_5[*]}
            do
                hadd Results/${sqrts}TeV_W${channel}_Plots/${ptym}.root ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/PDFVar/*${ptym}*.root
            done

            python3 plotting.py -p ${path} -s ${sqrts} -c ${channel} -l "${array_ptym_5[@]}" -i ${indices[@]}

        fi
        

        if [ $sqrts -eq 13 ]; then

            # Data
            hadd Results/${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/data17_WZ_lowMu_13TeV.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/data18_WZ_lowMu_13TeV.root

            # Background
            hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/|") 

            # Signal including PTYM reweighting
            for ptym in ${array_ptym_13[*]}
            do
                hadd Results/${sqrts}TeV_W${channel}_Plots/${ptym}.root ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/PDFVar/*${ptym}*.root
            done

            python3 plotting.py -p ${path} -s ${sqrts} -c ${channel} -l "${array_ptym_13[@]}" -i ${indices[@]}

        fi

    done
done


    # Old 13 TeV adding script

    # # Background
    # hadd Results/${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/|") $(ls ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/|")

    # # Signal including PTYM reweighting
    # for ptym in ${array_ptym_13[*]}
    # do
    #     hadd Results/${sqrts}TeV_W${channel}_Plots/${ptym}.root ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/PDFVar/*${ptym}*.root ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/PDFVar/*${ptym}*.root
    # done