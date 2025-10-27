#!/bin/bash

BATCHDIR=$(realpath $1)
cd $BATCHDIR
mkdir -p out

leptonChannels=( zee zmumu )
energies=( 5TeV 13TeV )
samples=( wminusenu wplusenu wminusmunu wplusmunu wminusenu_background wplusenu_background wminusmunu_background wplusmunu_background wlnu_background zee zmumu zee_background zmumu_background zbkg diboson top wtaunu)

for channel in "${leptonChannels[@]}"; do
  for energy in "${energies[@]}"; do
    echo "Processing ${channel} ${energy}..."
  
    # Find the directory that matches "*_${channel}_DATA_${energy}/"
    inputDirData=$(find . -maxdepth 1 -type d -name "*_${channel}_DATA_${energy}")
    cp ${inputDirData}/Nominal/merged_categories/total.root out/${channel}_DATA_${energy}.root

    inputDirMC=$(find . -maxdepth 1 -type d -name "*_${channel}_MC_${energy}")
    cp ${inputDirMC}/Nominal/merged_categories/total.root out/${channel}_MC_${energy}.root

    for sample in "${samples[@]}"; do
        # Only copy if exists
        if [ -f ${inputDirMC}/Nominal/merged_categories/${sample}.root ]; then
            cp ${inputDirMC}/Nominal/merged_categories/${sample}.root out/${sample}_${channel}_MC_${energy}.root
        fi
    done
  done
done