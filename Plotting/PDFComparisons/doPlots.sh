#!/bin/bash

# Center of mass energy
array_cme=(5 13)        # Options: 5 13

# W channels
array_wchannel=(minusmunu plusmunu minusenu plusenu)          # Options: minusmunu plusmunu minusenu plusenu

# Path to your W samples produced with HistMaker Make sure that the folder PDFVar is accessible
path=/eos/user/b/backes/W/v20250621_prod_WmassAnalysis/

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

        mkdir ${sqrts}TeV_W${channel}_Plots

        hadd ${sqrts}TeV_W${channel}_Plots/data.root ${path}/WmassAnalysis_w${channel}_DATA_${sqrts}TeV/Nominal/*.root
        
        if [ $sqrts -eq 5 ]; then

            hadd ${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/Nominal/|")

            # Signal including PTYM reweighting
            for ptym in ${array_ptym_5[*]}
            do
                hadd ${sqrts}TeV_W${channel}_Plots/${ptym}.root ${path}/WmassAnalysis_w${channel}_MC_${sqrts}TeV/PDFVar/*${ptym}*.root
            done

            python3 plotting.py -p ${path} -s ${sqrts} -c ${channel} -l "${array_ptym_5[@]}" -i ${indices[@]}

        fi
        

        if [ $sqrts -eq 13 ]; then
            # Background
            hadd ${sqrts}TeV_W${channel}_Plots/bkg.root $(ls ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/Nominal/|") $(ls ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | grep -v "tautau" | sed "s|^|${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/Nominal/|")

            # Signal including PTYM reweighting
            for ptym in ${array_ptym_13[*]}
            do
                hadd ${sqrts}TeV_W${channel}_Plots/${ptym}.root ${path}/WmassAnalysis_w${channel}_MC_17_${sqrts}TeV/PDFVar/*${ptym}*.root ${path}/WmassAnalysis_w${channel}_MC_18_${sqrts}TeV/PDFVar/*${ptym}*.root
            done

            python3 plotting.py -p ${path} -s ${sqrts} -c ${channel} -l "${array_ptym_13[@]}" -i ${indices[@]}

        fi

        

    done
done


# Keep this maybe for later



    #====================================================================================================================================================================================================================
    # Z
    #====================================================================================================================================================================================================================
    
    # for channel in ${array_zchannel[*]}
    # do

    #     if [ $sqrts -eq 5 ]; then

    #         # Nominal Data and Background
    #         hadd -f DYReweightingChecks_z${channel}_DATA_${sqrts}TeV/data.root DYReweightingChecks_z${channel}_DATA_${sqrts}TeV/Nominal/*.root
    #         hadd -f DYReweightingChecks_z${channel}_MC_${sqrts}TeV/bkg.root $(ls DYReweightingChecks_z${channel}_MC_${sqrts}TeV/Nominal/ | grep -v "${channel}" | grep -v "bb" | grep -v "cc" | sed "s|^|DYReweightingChecks_z${channel}_MC_${sqrts}TeV/Nominal/|")

    #         # Signal including PTYM reweighting
    #         for ptym in ${array_ptym_5[*]}
    #         do  
    #             hadd -f DYReweightingChecks_z${channel}_MC_${sqrts}TeV/${ptym}_sig.root DYReweightingChecks_z${channel}_MC_${sqrts}TeV/${ptym}/*${channel}*
    #         done

    #     fi

    # done