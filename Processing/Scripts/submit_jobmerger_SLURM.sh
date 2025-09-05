#!/bin/bash

# ========== ARGUMENT PARSING ==========
# defaults
output_dir=""
input_dir=""

while [[ $# -gt 0 ]]; do
  case $1 in
    --inputdir)
      input_dir="$2"
      shift 2
      ;;
    --outdir)
      output_dir="$2"
      shift 2
      ;;
    *)
      echo "Unknown option: $1"
      echo "Usage: source submit_jobmerger.sh --inputdir <dir> [--outdir <dir>]"
      return 1 2>/dev/null || exit 1
      ;;
  esac
done

# Define job parameters in case we need more time, memory or CPU
jobtime="1-00:00"
mem="6G"
nCPU="1"

####if you want to run haddall only
#haddall
# New: define HM_Samples and hadd_output
run_haddall=true
merge_5TeV=true  # add this if you want to include the 5TeV too
HM_Samples="$HISTDIR/histograms/$input_dir"
hadd_output="${HM_Samples}_hadd" #path before merging 17+18

#if you want to merge after haddall set to true
#step to merge 17+18 TeV
#set the path main_dir to the output of haddall
run_merge=true
main_dir=$hadd_output #$hadd_output
output_dir="${HM_Samples}_hadd"  #This is the final directory where all merged files will be saved

analysis_types=("WmassAnalysis" "MJ_Wmass")
decays=("wplusenu" "wminusenu" "wplusmunu" "wminusmunu")
modes=("MC" "DATA")

job_dir="slurmout_RapidityCrossChecks_$input_dir"
job_script="runMerge"

# ==================== CONFIG ====================
echo "TUPLES TO MERGE: $HM_Samples"
echo "OUTPUT DIRECTORY: $output_dir"
echo "SLURMOUT: $job_script"
# ==================================================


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