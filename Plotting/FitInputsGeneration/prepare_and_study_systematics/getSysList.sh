#!/bin/bash
echo "Reading list of systematics..."

input_path="${SystListPath:-$WZDIR/Scripts/SystLists}"

resummation="${resummation:-DYTURBO}"
PDF_set="${qcdPDF_set:-CT18NNLO}"

if [ "$PDF_set" = "NNPDF31" ]; then
    var_ext="NNPDF31_nnlo_as_0118_hessian"
elif [ "$PDF_set" = "NNPDF40" ]; then
    var_ext="NNPDF40_nnlo_hessian_pdfas"
elif [ "$PDF_set" = "MSHT20nnlo" ]; then
    var_ext="MSHT20nnlo_as118"
    PDF_set="MSHT20nnlo_ag"
else
    var_ext=$PDF_set
fi

# Pull start tag and number of eigenvectors from LHAPDF.info
read -r PDF_INDEX PDF_NEIG PDF_CL PDF_EXTRA PDF_NAME <<< "$(python $rel_path/PDFhelper.py "$HMDIR/Plotting/Validation/LHAPDF.info" "$var_ext")"
PDF_END=$((PDF_INDEX + PDF_NEIG - 1))


if [ "$PDF_set" = "NNPDF40" ]; then
    PDF_NEIG=51 #neglect the last 2 alpha_s (331600 has 52 + 1 in total)
fi

echo "  Resummation         : ${resummation}"
echo "  QCD PDF set         : ${PDF_set}"
echo "  QCD PDF set LHAPDF  : ${var_ext}"
echo "  PDF INDEX           : $PDF_INDEX"
echo "  HESSIAN/SYMMHESSIAM : $PDF_EXTRA"
echo "  CL                  : $PDF_CL"
echo "  EIGEN VECTORS       : $PDF_NEIG"

# --- Output YAML file name -------------------------------------------------
output_YAML="mWsyst_signal_${observable}_${PDF_set}_${resummation}.yaml"

# --- skip if YAML already exists ---------------------------------------------------
# if [ -f "$Output/summary/$output_YAML" ]; then
#     echo "File $output_YAML already exists at $Output/summary. Skipping generation."
#     return 0 2>/dev/null || exit 0
# fi

# ==================================================================================================================

# Prepare Input files

# ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

HR_input_file="$input_path/recoil_sysnames.txt"

# Arrays to collect filenames
HRstat5_files=()
HRstat13_files=()
HRsys_files=()

# Temporary associative arrays to pair UP/DOWN
declare -A nbins5
declare -A nbins13
declare -A has_up
declare -A has_down
declare -A kind   # "STAT" or "SYS" per base

while read -r line; do
    [[ -z "$line" || "$line" =~ ^# ]] && continue

    var_name=$(awk '{print $1}' <<< "$line")
    nbins_5tev=$(awk '{print $2}' <<< "$line")
    nbins_13tev=$(awk '{print $3}' <<< "$line")

    # Only keep lines with STAT or SYS
    if [[ "$var_name" != *STAT* && "$var_name" != *SYS* ]]; then
        continue
    fi

    # If NO _UP/_DOWN → emit exactly one entry: var{VARIABLE_NAME}bin1
    if [[ "$var_name" != *_UP && "$var_name" != *_DOWN ]]; then
        single="var${var_name}bin1"
        if [[ "$var_name" == *STAT* ]]; then
            HRstat5_files+=("$single")
            HRstat13_files+=("$single")
        else
            HRsys_files+=("$single")
        fi
        continue
    fi

    # From here on, handle paired _UP/_DOWN logic
    # Extract base name (without _UP/_DOWN)
    base_name=${var_name%_UP}
    base_name=${base_name%_DOWN}

    # Remember whether this base is STAT or SYS
    if [[ -z "${kind["$base_name"]}" ]]; then
        if [[ "$var_name" == *STAT* ]]; then
            kind["$base_name"]="STAT"
        else
            kind["$base_name"]="SYS"
        fi
    fi

    # Save nbins for each base
    nbins5["$base_name"]=$nbins_5tev
    nbins13["$base_name"]=$nbins_13tev

    # Track presence of UP/DOWN
    if [[ "$var_name" == *_UP ]]; then
        has_up["$base_name"]=1
    else
        has_down["$base_name"]=1
    fi

    # If both UP and DOWN exist, create alternating bins
    if [[ ${has_up["$base_name"]} && ${has_down["$base_name"]} ]]; then
        if [[ "${kind["$base_name"]}" == "STAT" ]]; then
            for ((i=1; i<=${nbins5["$base_name"]}; i++)); do
                HRstat5_files+=("var${base_name}_DOWNbin${i}")
                HRstat5_files+=("var${base_name}_UPbin${i}")
            done
            for ((i=1; i<=${nbins13["$base_name"]}; i++)); do
                HRstat13_files+=("var${base_name}_DOWNbin${i}")
                HRstat13_files+=("var${base_name}_UPbin${i}")
            done
        else # SYS
            for ((i=1; i<=${nbins5["$base_name"]}; i++)); do
                HRsys_files+=("var${base_name}_DOWNbin${i}")
                HRsys_files+=("var${base_name}_UPbin${i}")
            done
        fi

        # Clear so we don't repeat this base
        unset has_up["$base_name"]
        unset has_down["$base_name"]
        unset nbins5["$base_name"]
        unset nbins13["$base_name"]
        unset kind["$base_name"]
    fi
done < "$HR_input_file"




# ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

# Electron Calibration

Ecal_input_file="$input_path/ecalib_sysnames.txt"

# Ecal5_files=()
# Ecal13_files=()

# while read -r line; do
#   Ecal5_files+=("var_$line")
#   Ecal13_files+=("var_$line")
# done < "$Ecal_input_file"

Ecal5_files=()
Ecal13_files=()
Ecal513_files=()

while read -r line; do
  if [[ "$line" == *"ZEESTAT"* ]]; then
    Ecal5_files+=("var_$line")
    Ecal13_files+=("var_$line")
  else
    Ecal513_files+=("var_$line")
  fi
done < "$Ecal_input_file"

# ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

# Muon Calibration

Mucal_input_file="$input_path/mucalib_sysnames.txt"

Mucal_files=()

lines=()
while read -r line; do
  [[ -z "$line" || "$line" =~ ^# ]] && continue
  lines+=("$line")
done < "$Mucal_input_file"

# Reorder: swap every pair (up/down -> down/up)
for ((i=0; i<${#lines[@]}; i+=2)); do
  if (( i+1 < ${#lines[@]} )); then
    Mucal_files+=("CBvar_${lines[i+1]}")
    Mucal_files+=("CBvar_${lines[i]}")
  else
    # Odd number of entries: keep last as-is
    Mucal_files+=("CBvar_${lines[i]}")
  fi
done

# ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

# Physics Modeling

PM5_input_file="$input_path/qcd_sysnames_${resummation}_${PDF_set}_5TeV.txt"
echo "READING WpT 5TeV syst: $PM5_input_file"
PM13_input_file="$input_path/qcd_sysnames_${resummation}_${PDF_set}_13TeV.txt"
echo "READING WpT 13TeV syst: $PM13_input_file"

PM5_files=()
PM13_files=()

while read -r line; do
  PM5_files+=("var_$line")
done < "$PM5_input_file"

while read -r line; do
  PM13_files+=("var_$line")
done < "$PM13_input_file"

echo "WpT variations:"
echo "    --> 5TeV: ${PM5_files[@]}"
echo "    --> 13TeV: ${PM13_files[@]}"


# ==================================================================================================================

# Produce the Yaml file


{
  echo "# Indices connected to channels:"
  echo "# (1) 5 TeV W-enu, (2) 5 TeV W+enu, (3) 5 TeV W-munu, (4) 5 TeV W+munu"
  echo "# (5) 13 TeV W-enu, (6) 13 TeV W+enu, (7) 13 TeV W-munu, (8) 13 TeV W+munu "
  echo 
  echo "# Possible types of nuissance parameters (NPtype):"
  echo "# exp (for experimental systematics), theo (theoretical uncertainties), "
  echo "# bkgXsec (background cross-sections), bkgSyst (background variations e.g. multijet shape uncertainty) "
  echo
  echo
  
  # ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

  # Hadronic Recoil
  
  echo "# HADRONIC RECOIL"
  echo 
  
  # HR Systematics
  echo "HRsyst: #1"
  echo "  dirname: RecoilVar"
  echo "  NPtype: extrapo"
  echo "  array_correlation: [1,2,3,4,5,6,7,8]"
  echo "  array_sources: [  "
  indent="      "
  printf "%s" "$indent"

  for file in "${HRsys_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo "  singleVar: true"
  echo "  varname_to_fix: varSET_SYSbin1"
  echo "  varname_fixed_down: varSETSYSbin1_DOWN"
  echo "  varname_fixed_up: varSETSYSbin1_UP"
  echo

  # HR Statistics 5 TeV
  echo "HRstat5TeV: #2"
  echo "  dirname: RecoilVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2,3,4]"
  echo "  array_sources: [  "

  line_length=0
  printf "%s" "$indent"
  for file in "${HRstat5_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))

    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo

  # HR Statistics 13 TeV
  echo "HRstat13TeV: #3"
  echo "  dirname: RecoilVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [5,6,7,8]"
  echo "  array_sources: [  "

  line_length=0
  printf "%s" "$indent"
  for file in "${HRstat13_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))

    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo


  # ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

  # Electron + Muon Calibrations

  echo 
  echo "# LEPTON CALIBRATION COMMON"
  echo
  echo "ElCalibsyst: #4"
  echo "  dirname: ElCalibVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2,5,6]"
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${Ecal513_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo

  echo 
  echo "# LEPTON CALIBRATION"
  echo
  echo "ElCalibsyst5TeV: #4"
  echo "  dirname: ElCalibVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2]"
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${Ecal5_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo

  echo "ElCalibsyst13TeV: #5"
  echo "  dirname: ElCalibVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [5,6]"
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${Ecal13_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo


  echo "MuCalibsyst: #6"
  echo "  dirname: MuCalibVar"
  echo "  NPtype: exp"
  echo "  array_correlation: [3,4,7,8]"
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${Mucal_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo

  # ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

  # Lepton Scale Factor Uncertainties

  echo 
  echo "# LEPTON SCALE FACTOR UNCERTAINTIES"
  echo
  echo "ElecSF_reco: #7"
  echo "  dirname: ElecSF_reco #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2,5,6] #"
  echo "  array_sources: []"
  echo
  echo "ElecSF_id5TeV: #8"
  echo "  dirname: ElecSF_id #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2] #"
  echo "  array_sources: []"
  echo 
  echo "ElecSF_id13TeV: #9"
  echo "  dirname: ElecSF_id #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [5,6] #"
  echo "  array_sources: []"
  echo
  echo "ElecSF_iso5TeV: #10"
  echo "  dirname: ElecSF_iso #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2] #"
  echo "  array_sources: []"
  echo 
  echo "ElecSF_iso13TeV: #11"
  echo "  dirname: ElecSF_iso #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [5,6] #"
  echo "  array_sources: []"
  echo 
  echo "ElecSF_trig5TeV: #12"
  echo "  dirname: ElecSF_trig #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [1,2] #"
  echo "  array_sources: []"
  echo 
  echo "ElecSF_trig13TeV: #13"
  echo "  dirname: ElecSF_trig #the systematics file directory of a Histmaker production"
  echo "  NPtype: exp"
  echo "  array_correlation: [5,6] #"
  echo "  array_sources: []"
  echo 
  echo "# muon SF"
  echo "MuonSF_reco: #14"
  echo "  dirname: MuonSF_reco"
  echo "  NPtype: exp"
  echo "  array_correlation: [3,4,7,8]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_ttva5TeV: #15"
  echo "  dirname: MuonSF_ttva"
  echo "  NPtype: exp"
  echo "  array_correlation: [3,4]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_ttva13TeV: #16"
  echo "  dirname: MuonSF_ttva"
  echo "  NPtype: exp"
  echo "  array_correlation: [7,8]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_iso5TeV: #17"
  echo "  dirname: MuonSF_iso"
  echo "  NPtype: exp"
  echo "  array_correlation: [3,4]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_iso13TeV: #18"
  echo "  dirname: MuonSF_iso"
  echo "  NPtype: exp"
  echo "  array_correlation: [7,8]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_trig5TeV: #19"
  echo "  dirname: MuonSF_trig"
  echo "  NPtype: exp"
  echo "  array_correlation: [3,4]"
  echo "  array_sources: []"
  echo 
  echo "MuonSF_trig13TeV: #20"
  echo "  dirname: MuonSF_trig"
  echo "  NPtype: exp"
  echo "  array_correlation: [7,8]"
  echo "  array_sources: []"
  echo


  # ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

  # PDF Uncertainties (TODO: Load list from somewhere)

  echo 
  echo "# PDF UNCERTAINTIES"
  echo
  echo "PDF${PDF_INDEX}: #21"
  echo "  dirname: PDF"
  echo "  NPtype: theo"
  
  if [[ "$PDF_CL" == "68" ]]; then
    echo "  CLConv: False"
  elif [[ "$PDF_CL" == "90" ]]; then
    echo "  CLConv: True # ${PDF_set} needs the 90% -> 68% CL conversion!"
  else
    echo "  CLConv: False # Unknown CL=${PDF_CL}, defaulting"
  fi
  if [[ "$PDF_EXTRA" == "hessian" ]]; then
    echo "  isHessian: True"
  elif [[ "$PDF_EXTRA" == "symmhessian" || "$PDF_EXTRA" == "symmhessian+as" ]]; then
    echo "  isHessian: False" 
  else
    echo "  isHessian: True # "
  fi
  echo "  array_correlation: [1,2,3,4,5,6,7,8]"
  echo "  array_filenames: ["
  
  echo "      mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243,"
  echo "      mc16_5TeV.603391.PhPy8EG_AZNLO_Wplusenu_v2_r10243,"
  echo "      mc16_5TeV.603395.PhPy8EG_AZNLO_Wminusmunu_v2_r10243,"
  echo "      mc16_5TeV.603392.PhPy8EG_AZNLO_Wplusmunu_v2_r10243,"

  echo "      mc16_13TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10244_r11165,"
  echo "      mc16_13TeV.603391.PhPy8EG_AZNLO_Wplusenu_v2_r10244_r11165,"
  echo "      mc16_13TeV.603395.PhPy8EG_AZNLO_Wminusmunu_v2_r10244_r11165,"
  echo "      mc16_13TeV.603392.PhPy8EG_AZNLO_Wplusmunu_v2_r10244_r11165,"

  echo "  ]"
  echo "  array_sources: ["
  if [[ "$PDF_EXTRA" == "hessian" ]]; then
    # Nominal first (alone)
    echo "      MUR1_MUF1_PDF${PDF_INDEX},"
    # Variations in pairs: (PDF_INDEX+1, PDF_INDEX+2), (PDF_INDEX+3, PDF_INDEX+4), ...
    for ((i=PDF_INDEX+1; i<=PDF_END; i+=2)); do
      if (( i + 1 <= PDF_END )); then
        echo "      MUR1_MUF1_PDF${i}, MUR1_MUF1_PDF$((i+1)),"
      else
        # In case of an odd number of variations, print the last one alone
        echo "      MUR1_MUF1_PDF${i},"
      fi
    done

  elif [[ "$PDF_EXTRA" == "symmhessian" || "$PDF_EXTRA" == "symmhessian+as" ]]; then
    # Symmetric Hessian: nominal paired with each variation
    # Example (NNPDF-style): start..start+N-1, where 'start' is nominal
    #   (start, start+1), (start, start+2), ..., (start, start+N-1)
    echo "      MUR1_MUF1_PDF${PDF_INDEX},"
    for ((k=1; k<PDF_NEIG; k++)); do
      echo "      MUR1_MUF1_PDF${PDF_INDEX}, MUR1_MUF1_PDF$((PDF_INDEX + k)),"
    done

  else
    # Fallback: behave conservatively like plain list (nominal + all)
    echo "      MUR1_MUF1_PDF${PDF_INDEX},"
    for ((i=PDF_INDEX+1; i<=PDF_END; i++)); do
      echo "      MUR1_MUF1_PDF${i},"
    done
  fi

  echo "  ]"
  echo "  singleVar: false"
  echo "  varname_to_fix: MUR1_MUF1_PDF14257"
  echo "  varname_fixed_down: MUR1_MUF1_PDF14257_DOWN"
  echo "  varname_fixed_up: MUR1_MUF1_PDF14257_UP"
  echo


  # ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++

  # Wpt systematics

  echo 
  echo "# W pT SYSTEMATICS"
  echo
  echo "WpT5TeVminus:"
  echo "  dirname: PDFVar"
  echo "  NPtype: theo"
  echo "  array_correlation: [1,3] "
  #echo "  array_correlation: [1,2,3,4,5,6,7,8] "
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${PM5_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo
  echo "WpT5TeVplus:"
  echo "  dirname: PDFVar"
  echo "  NPtype: theo"
  echo "  array_correlation: [2,4] "
  #echo "  array_correlation: [1,2,3,4,5,6,7,8] "
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${PM5_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo
  echo "WpT13TeVminus:"
  echo "  dirname: PDFVar "
  echo "  NPtype: theo"
  echo "  array_correlation: [5,7] "
  #echo "  array_correlation: [1,2,3,4,5,6,7,8] "
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${PM13_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo
  echo "WpT13TeVplus:"
  echo "  dirname: PDFVar"
  echo "  NPtype: theo"
  echo "  array_correlation: [6,8] "
  #echo "  array_correlation: [1,2,3,4,5,6,7,8] "
  echo "  array_sources: ["

  line_length=0
  printf "%s" "$indent"
  for file in "${PM13_files[@]}"; do
    printf "%s, " "$file"
    line_length=$((line_length + ${#file} + 2))
    if (( line_length > 75 )); then
      echo
      printf "%s" "$indent"
      line_length=0
    fi
  done

  echo
  echo "  ]"
  echo

  echo "# EXTERNAL EW CORRECTION"
  echo
  echo "EWcorr:"
  echo "  dirname: EWcorr"
  echo "  NPtype: theo"
  echo "  array_correlation: [1,2,3,4,5,6,7,8]"
  echo "  array_sources: [EWcorr_DOWN, EWcorr_UP]"
  echo



#} > "$rel_path/$output_YAML"
} > "$Output/summary/$output_YAML"



echo "Syst. list finished: YAML written to $Output/summary/$output_YAML"
echo " "


