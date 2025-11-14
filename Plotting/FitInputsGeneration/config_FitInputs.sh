#!/bin/bash

# --- DEFAULT CONFIGURATION ---
output_dir=""
input_dir=""

processes=("minusenu5TeV" "plusenu5TeV" "minusmunu5TeV" "plusmunu5TeV" "minusenu13TeV" "plusenu13TeV" "minusmunu13TeV" "plusmunu13TeV")

observable="mT"         # mT, ptl, or uT
resummation="DYTURBO"   # DYTURBO or SCETLIB
qcdPDF_set="CT18ANNLO"  # Default PDF set

# --- SYSTEMATICS AND LUMINOSITY OPTIONS ---
includeHR=true
includeCalib=true
includeSF=true
includePDF=true
includeWpT=true
includeAi=false
includeEW=false
includeBKG=true
includeMJ=true

includeLumi=true
LumiErr_5TeV=0.01
LumiErr_13TeV=0.0092

# --- Parse command line arguments ---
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
    --resummation)
      resummation="$2"
      case $resummation in
        DYTURBO|SCETLIB) ;;
        *)
          echo "Invalid resummation: $resummation"
          echo "Allowed values: DYTURBO, SCETLIB"
          return 1 2>/dev/null || exit 1
          ;;
      esac
      shift 2
      ;;
    --processes)
      # Expect a comma-separated list: --processes p1,p2,p3
      IFS=',' read -r -a processes <<< "$2"
      shift 2
      ;;
    --observable)
      observable="$2"
      case $observable in
        mT|ptl|uT|ptn) ;;
        *)
          echo "Invalid observable: $observable"
          echo "Allowed values: mT, ptl, uT, ptn"
          return 1 2>/dev/null || exit 1
          ;;
      esac
      shift 2
      ;;
    --PDFset)
      qcdPDF_set="$2"
      case $qcdPDF_set in
        CT18NNLO|CT18ANNLO|MSHT20nnlo|NNPDF31|NNPDF40) ;;
        *)
          echo "Invalid PDFset: $qcdPDF_set"
          echo "Allowed values: CT18NNLO, CT18ANNLO, MSHT20nnlo, NNPDF31, NNPDF40"
          return 1 2>/dev/null || exit 1
          ;;
      esac
      shift 2
      ;;
    *)
      echo "Unknown option: $1"
      echo "Usage: $0 --inputdir <dir> [--outdir <dir>] [--resummation <DYTURBO|SCETLIB>] [--observable <mT|ptl|uT|ptn>] [--PDFset <CT18NNLO|CT18ANNLO|MSHT20nnlo|NNPDF31|NNPDF40>] [--processes p1,p2,...]"
      return 1 2>/dev/null || exit 1
      ;;
  esac
done

# --- Sanity checks ---
if [[ -z "$input_dir" ]]; then
  echo "Error: --inputdir is required"
  return 1 2>/dev/null || exit 1
fi

# --- Paths ---
SystListPath=$HMDIR/Processing/Scripts/SystLists #path to systematic list from HistMaker
path=$HISTDIR/histograms/$input_dir #path to nominal samples
path_syst=$HISTDIR/histograms/$input_dir #path to syst. variations
path_PDF=$HISTDIR/histograms/$input_dir #path to PDF variations
pathMJ=$HISTDIR/histograms/Official/v20250801/MultijetResults/MJplot #path to MJ

# If outdir not provided, fallback to default
if [[ -z "$output_dir" ]]; then
  output_dir="$(pwd)/FitInputs/"
fi

input_dir="${input_dir##*/}"

output_dir=$output_dir/${input_dir}_FitInputs_${resummation}_${qcdPDF_set}_$USER
Output=$output_dir

# --- Source downstream script ---
rel_path="$(pwd)/prepare_and_study_systematics"
echo "FIT INPUTS PATH: $rel_path"
source "$rel_path/GenerateFitInputs.sh"
