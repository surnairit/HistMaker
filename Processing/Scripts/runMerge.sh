#!/bin/bash

main_dir="$1"
output_dir="$2"
analysis_type="$3"
decay="$4"
mode="$5"
HM_Samples="$6"
hadd_output="$7"
run_haddall="$8"
run_merge="$9"
merge_5TeV="${10}" 
HMPATH="${11}"

echo "Received arguments:"
echo "  main_dir: $main_dir"
echo "  output_dir: $output_dir"
echo "  analysis_type: $analysis_type"
echo "  decay: $decay"
echo "  mode: $mode"
echo "  HM_Samples: $HM_Samples"
echo "  hadd_output: $hadd_output"
echo "  run_haddall: $run_haddall"
echo "  run_merge: $run_merge"
echo "  merge_5TeV: $merge_5TeV"
echo "  HM PATH: $HMPATH"

if [ "$run_haddall" = true ]; then
    echo "Running haddall.sh for mode: $mode"

    if [ "$mode" = "DATA" ]; then
        sample_path="$HM_Samples/${analysis_type}_${decay}_${mode}_13TeV"
        output_path="$hadd_output/${analysis_type}_${decay}_${mode}_13TeV"
        echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
        source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"

    elif [ "$mode" = "MC" ]; then
        for year in 17 18; do
            sample_path="$HM_Samples/${analysis_type}_${decay}_${mode}_${year}_13TeV"
            output_path="$hadd_output/${analysis_type}_${decay}_${mode}_${year}_13TeV"
            echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
            source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"
        done
    fi

    # run for 5TeV if enabled
    if [ "$merge_5TeV" = true ]; then
        echo "Running haddall.sh for 5TeV"
        sample_path="$HM_Samples/${analysis_type}_${decay}_${mode}_5TeV"
        output_path="${hadd_output}/${analysis_type}_${decay}_${mode}_5TeV"
        echo "  → source haddall.sh \"$sample_path\" \"$output_path\""
        source ${HMPATH}/Scripts/haddall.sh "$sample_path" "$output_path"
    fi
fi

if [ "$run_merge" = true ]; then
    echo "Running merge for analysis: $analysis_type, decay: $decay, mode: $mode"
    python ${HMPATH}/Scripts/mergeFiles_13TeV.py "$main_dir" "$output_dir" "$analysis_type" "$decay" "$mode"
fi