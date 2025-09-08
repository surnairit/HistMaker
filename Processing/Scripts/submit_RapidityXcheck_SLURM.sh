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
# New: define HM_raw_samples and hadd_output
run_haddall=true
merge_5TeV=true  # add this if you want to include the 5TeV too
HM_raw_samples="$HISTDIR/histograms/$input_dir"

# merging 17+18 after haddall. Set the HM_hadd_samples to the output of haddall if you want to merge the previous step
#output_dir is the output path for final merge samples 
run_merge=true

# If outdir not provided, fallback to default
if [[ -z "$output_dir" ]]; then
  output_dir="${HISTDIR}/histograms/"
fi

output_dir=$output_dir/${input_dir}_hadd
hadd_output=$output_dir #output for hadd samples (17 at 5TeV, 17 at 13TeV and 18 at 13TeV)
HM_hadd_samples=$hadd_output #samples that passed through hadd

analysis_types=("RapidityCrossChecks")
decays=("zmumu" "zee")
modes=("MC" "DATA")

job_dir="$output_dir/slurmout_RapidityCrossChecks_$input_dir"
job_script="runMerge"

# ==================== CONFIG ====================
echo "TUPLES TO MERGE: $HM_raw_samples"
echo "OUTPUT DIRECTORY: $output_dir"
echo "SLURM LOGS OUTPUT: $job_dir"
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
              $HM_hadd_samples $output_dir $analysis $decay $mode \
              $HM_raw_samples $hadd_output $run_haddall $run_merge $merge_5TeV $WZDIR"

            echo "Submitting job: analysis=$analysis, decay=$decay, mode=$mode"
            echo "Command: $sbatch_command"
            eval "$sbatch_command"
        done
    done
done