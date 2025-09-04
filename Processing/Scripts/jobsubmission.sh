#!/bin/bash

# Define job parameters in case we need more time, memory or CPU
jobtime="1-00:00"
mem="6G"
nCPU="1"

####if you want to run haddall only
#haddall
# New: define HM_Samples and hadd_output
run_haddall=false
merge_5TeV=true  # add this if you want to include the 5TeV too
HM_Samples="/sps/atlas/groups/WMass/histograms/v20250628_maarten_prod_WmassAnalysis"
hadd_output="/sps/atlas/a/apintopi/MergeHistMaker13TeV/MergeHadd" #path before merging 17+18

#if you want to merge after haddall set to true
#step to merge 17+18 TeV
#set the path main_dir to the output of haddall
run_merge=true
main_dir=/sps/atlas/groups/WMass/histograms/v20250902_maarten_prod_WmassAnalysis #$hadd_output
output_dir="/sps/atlas/a/apintopi/ForMaarten/MergeFiles/" #This is the final directory where all merged files will be saved

analysis_types=("WmassAnalysis" "MJ_Wmass")
decays=("wplusenu" "wminusenu" "wplusmunu" "wminusmunu")
modes=("MC") #"DATA")

job_dir="slurmout"
job_script="runMerge"


# Get the current directory
current_path=$(pwd)

# Create the output directory if it doesn't exist
mkdir -p "$current_path/$job_dir"
mkdir -p $output_dir
mkdir -p $hadd_output

# Install ATLAS
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh --quiet
lsetup "root 6.32.06-x86_64-el9-gcc13-opt"

for analysis in "${analysis_types[@]}"; do
    for decay in "${decays[@]}"; do
        for mode in "${modes[@]}"; do
            sbatch_command="sbatch -t $jobtime -n $nCPU --mem=${mem} \
              -o $current_path/$job_dir/slurm_${job_script}_${analysis}_${decay}_${mode}.out \
              $current_path/$job_script.sh \
              $main_dir $output_dir $analysis $decay $mode \
              $HM_Samples $hadd_output $run_haddall $run_merge $merge_5TeV"

            echo "Submitting job: analysis=$analysis, decay=$decay, mode=$mode"
            echo "Command: $sbatch_command"
            eval "$sbatch_command"
        done
    done
done