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

if [[ -z "$input_dir" ]]; then
  echo "Error: --inputdir is required"
  echo "Usage: source submit_jobmerger.sh --inputdir <dir> [--outdir <dir>]"
  return 1 2>/dev/null || exit 1
fi

# ========== CONFIGURATION ==========
current_dir="$(pwd)"
system="AlmaLinux9"
queue="tomorrow"

########################
#queue on lxplus condor:
#espresso     = 20 minutes
#microcentury = 1 hour
#longlunch    = 2 hours
#workday      = 8 hours
#tomorrow     = 1 day
#testmatch    = 3 days
#nextweek     = 1 week

# haddall option for merging HistMaker output
run_haddall=true
merge_5TeV=true  #whether to run 5TeV haddall step
HM_raw_samples="$HISTDIR/histograms/$input_dir"
 
# merging 17+18 after haddall. Set the HM_hadd_samples to the output of haddall if you want to merge the previous step
#output_dir is the output path for final merge samples 
run_merge=true

# If outdir not provided, fallback to default
if [[ -z "$output_dir" ]]; then
  output_dir="${HISTDIR}/histograms/"
fi

output_dir=$output_dir/${input_dir}_merge
hadd_output=$output_dir #output for hadd samples (17 at 5TeV, 17 at 13TeV and 18 at 13TeV)
HM_hadd_samples=$hadd_output #samples that passed through hadd

WORKDIR="$(pwd)/condor_output_$input_dir"


# ==================== CONFIG ====================
echo "TUPLES TO MERGE: $HM_raw_samples"
echo "OUTPUT DIRECTORY: $output_dir"
echo "CONDOR LOGS OUTPUT: $WORKDIR"
# ==================================================

# Analysis types to process
analysis_types=("WmassAnalysis" "MJ_Wmass" "RapidityCrossChecks")
# Modes to process
modes=("MC" "DATA")
# W decay modes to process
decays=("wplusenu" "wminusenu" "wplusmunu" "wminusmunu" "zmumu" "zee")

# ========== SETUP ==========
mkdir -p "$WORKDIR/logs"

# ========== Condor Submit File ==========
cat > "$WORKDIR/submit" <<EOF
executable              = run.sh
universe                = vanilla
log                     = logs/\$(decay)_\$(mode)_\$(analysis_type).log
output                  = logs/\$(decay)_\$(mode)_\$(analysis_type).out
error                   = logs/\$(decay)_\$(mode)_\$(analysis_type).err
initialdir              = $WORKDIR

transfer_output         = true
transfer_error          = true
transfer_executable     = true
should_transfer_files   = IF_NEEDED
when_to_transfer_output = ON_EXIT

+JobFlavour = "$queue"
requirements = (OpSysAndVer =?= "$system")

arguments = $HM_hadd_samples $output_dir $current_dir \$(decay) \$(mode) \$(analysis_type) $HM_raw_samples $hadd_output $run_haddall $run_merge $merge_5TeV $WZDIR
queue decay, mode, analysis_type from (
EOF

for decay in "${decays[@]}"; do
    for mode in "${modes[@]}"; do
        for analysis_type in "${analysis_types[@]}"; do
            echo "$decay $mode $analysis_type" >> "$WORKDIR/submit"
        done
    done
done

echo ")" >> "$WORKDIR/submit"

# ========== Job Runner Script ==========
cat > "$WORKDIR/run.sh" <<'EOF'
#!/bin/bash

# Parse arguments
HM_hadd_samples="$1"
output_dir="$2"
current_dir="$3"
decay="$4"
mode="$5"
analysis_type="$6"
HM_raw_samples="$7"
hadd_output="$8"
run_haddall="$9"
run_merge="${10}"
merge_5TeV="${11}"
HMPATH="${12}"

echo "=== Condor Job ==="
echo "Decay: $decay"
echo "Mode: $mode"
echo "Analysis type: $analysis_type"
echo "Run haddall: $run_haddall"
echo "Run merge: $run_merge"
echo "Merge 5TeV: $merge_5TeV"
echo "==================="

hostname
whoami
pwd

# Load environment
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh --quiet
lsetup "root 6.32.06-x86_64-el9-gcc13-opt"

# Run haddall if enabled
if [ "$run_haddall" = true ]; then
    echo "Running haddall.sh for mode: $mode"

    if [ "$mode" = "DATA" ]; then
        sample_path="$HM_raw_samples/${analysis_type}_${decay}_${mode}_13TeV"
        output_path="$hadd_output/${analysis_type}_${decay}_${mode}_13TeV"
        echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
        source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"

    elif [ "$mode" = "MC" ]; then
        for year in 17 18; do
            sample_path="$HM_raw_samples/${analysis_type}_${decay}_${mode}_${year}_13TeV"
            output_path="$hadd_output/${analysis_type}_${decay}_${mode}_${year}_13TeV"
            echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
            source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"
        done
    fi

    # run for 5TeV if enabled
    if [ "$merge_5TeV" = true ]; then
        echo "Running haddall.sh for 5TeV"
        sample_path="$HM_raw_samples/${analysis_type}_${decay}_${mode}_5TeV"
        output_path="${hadd_output}/${analysis_type}_${decay}_${mode}_5TeV"
        echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
        source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"
    fi
fi

# Run mergeFiles_13TeV.py if enabled
if [ "$run_merge" = true ]; then
    echo "Running merge for analysis: $analysis_type, decay: $decay, mode: $mode"
    python ${HMPATH}/Scripts/mergeFiles_13TeV.py "$HM_hadd_samples" "$output_dir" "$analysis_type" "$decay" "$mode"
fi

echo "Job for $decay $mode $analysis_type completed."
EOF

chmod +x "$WORKDIR/run.sh"

# ========== Submit to Condor ==========
cd "$WORKDIR"
condor_submit submit
condor_q
cd ..
