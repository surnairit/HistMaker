#!/bin/bash

# ========== DEFAULT CONFIGURATION ==========
input_dir=""
output_dir=""
observables=("mT" "ptl")
processes=("minusenu5TeV" "plusenu5TeV" "minusmunu5TeV" "plusmunu5TeV" "minusenu13TeV" "plusenu13TeV" "minusmunu13TeV" "plusmunu13TeV")
resummation="DYTURBO"
pdfset="CT18ANNLO"


current_dir="$(pwd)"
FitInputsCodePATH=$current_dir
system="AlmaLinux9"
queue="tomorrow"

########################
# queue options on lxplus condor:
# espresso     = 20 minutes
# microcentury = 1 hour
# longlunch    = 2 hours
# workday      = 8 hours
# tomorrow     = 1 day
# testmatch    = 3 days
# nextweek     = 1 week

# ========== PARSE CLI ARGUMENTS ==========
while [[ $# -gt 0 ]]; do
  case $1 in
    --inputdir)
      input_dir="$2"; shift 2 ;;
    --outdir)
      output_dir="$2"; shift 2 ;;
    --observable|--observables)
      IFS=',' read -r -a observables <<< "$2"; shift 2 ;;
    --processes)
      IFS=',' read -r -a processes <<< "$2"; shift 2 ;;
    --resummation)
      resummation="$2"
      case $resummation in DYTURBO|SCETLIB) ;; *)
        echo "Invalid resummation: $resummation"; return 1 2>/dev/null || exit 1 ;;
      esac
      shift 2 ;;
    --pdfset|--PDFset)
      pdfset="$2"
      case $pdfset in CT18NNLO|CT18ANNLO|MSHT20nnlo|NNPDF31|NNPDF40) ;; *)
        echo "Invalid PDFset: $pdfset"; return 1 2>/dev/null || exit 1 ;;
      esac
      shift 2 ;;
    *)
      echo "Unknown option: $1"
      return 1 2>/dev/null || exit 1 ;;
  esac
done

if [[ -z "$input_dir" ]]; then
  echo "Error: --inputdir is required"
  return 1 2>/dev/null || exit 1
fi

condor_name="${input_dir##*/}"

WORKDIR="$current_dir/condor_output_${condor_name}_${resummation}_${pdfset}"

# ========== OUTPUT DIR ==========
if [[ -z "$output_dir" ]]; then
  output_dir="$(pwd)/FitInputs"
fi
mkdir -p "$WORKDIR/logs"
OUTDIR="$output_dir"

echo "INPUT DIR   : $input_dir"
echo "OUTPUT DIR  : $OUTDIR"
echo "CONDOR LOGS : $WORKDIR"
echo "OBSERVABLES : ${observables[@]}"
echo "PROCESSES   : ${processes[@]}"
echo "RESUMMATION : $resummation"
echo "PDF SET     : $pdfset"
echo "HMDIR       : $HMDIR"

# ========== CREATE CONDOR SUBMIT FILE ==========
cat > "$WORKDIR/submit" <<EOF
executable = run.sh
universe   = vanilla
log        = $WORKDIR/logs/job_\$(observable)_\$(process).log
output     = $WORKDIR/logs/job_\$(observable)_\$(process).out
error      = $WORKDIR/logs/job_\$(observable)_\$(process).err
initialdir = $current_dir

transfer_output       = true
transfer_error        = true
transfer_executable   = true
should_transfer_files = IF_NEEDED
when_to_transfer_output = ON_EXIT

+JobFlavour = "$queue"
requirements = (OpSysAndVer =?= "$system")

arguments = \$(observable) \$(process) $FitInputsCodePATH $input_dir $output_dir $resummation $pdfset $HMDIR

queue observable, process from (
EOF

# Generate all combinations
for obs in "${observables[@]}"; do
  for proc in "${processes[@]}"; do
    echo "$obs $proc" >> "$WORKDIR/submit"
  done
done
echo ")" >> "$WORKDIR/submit"

# ========== CREATE JOB RUNNER SCRIPT ==========
cat > "$WORKDIR/run.sh" <<'EOF'
#!/bin/bash

observable="$1"
process="$2"
FitInputsCodePATH="$3"
input_dir="$4"
output_dir="$5"
resummation="$6"
pdfset="$7"
HMDIR="$8"

echo "=== Condor Job ==="
echo "Observable : $observable"
echo "Process    : $process"
echo "Resummation: $resummation"
echo "PDF set    : $pdfset"
echo "Input dir  : $input_dir"
echo "Output dir : $output_dir"
echo "EOS path   : $FitInputsCodePATH"
echo "HMDIR      : $HMDIR"
echo "==================="

hostname
whoami
pwd

echo "cd $HMDIR"
cd "$HMDIR"
source setup.sh
echo "cd $FitInputsCodePATH"
cd "$FitInputsCodePATH"

source config_FitInputs.sh \
  --inputdir "$input_dir" \
  --outdir "$output_dir" \
  --observable "$observable" \
  --processes "$process" \
  --resummation "$resummation" \
  --PDFset "$pdfset"

echo "Job complete"
EOF

chmod +x "$WORKDIR/run.sh"

# ========== SUBMIT ==========
cd "$WORKDIR"
condor_submit submit
condor_q
cd "$current_dir"
