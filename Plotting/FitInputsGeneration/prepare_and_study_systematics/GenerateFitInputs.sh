#!/bin/bash

#######################################################
echo "Configuration:"
echo "  Input dir                   : $input_dir"
echo "  Output dir                  : $output_dir"
echo "  Resummation                 : $resummation"
echo "  PDF set                     : $qcdPDF_set"
echo "  Observable                  : $observable"
echo "  Channels                    : ${processes[@]}"
echo -e "\033[42;1;37m  Nominal Histograms path     : ${path}\033[0m"
echo -e "\033[42;1;37m  Variations Histograms path  : ${path_syst}\033[0m"
echo -e "\033[42;1;37m  PDF variations path         : ${path_PDF}\033[0m"
echo -e "\033[42;1;37m  MJ Histograms path          : ${pathMJ}\033[0m"
echo -e "\033[42;1;37m  HistMaker SysList path      : ${SystListPath}\033[0m"
echo "  output path                 : ${Output}"
echo "PDF Options:"
echo "  PDF set                     : ${qcdPDF_set}"
echo "Systematics Options:"
echo "  includeHR                   : ${includeHR}"
echo "  includeCalib                : ${includeCalib}"
echo "  includeSF                   : ${includeSF}"
echo "  includePDF                  : ${includePDF}"
echo "  includeWpT                  : ${includeWpT}"
echo "  includeAi                   : ${includeAi}"
echo "  includeEW                   : ${includeEW}"
echo "  includeBKG                  : ${includeBKG}"
echo "  includeMJ                   : ${includeMJ}"

echo "Luminosity Options:"
echo "  includeLumi                 : ${includeLumi}"
echo "  LumiErr_5TeV                : ${LumiErr_5TeV}"
echo "  LumiErr_13TeV               : ${LumiErr_13TeV}"
######################################################

Output="${Output}/${observable}"
Output_inclusive="${Output}/${observable}_uTinclusive"

mkdir -p $Output
echo "$Output created"
mkdir -p "${Output}/summary"
echo "$Output/summary created"

# Define mapping from process names to channel indices
declare -A process_map=(
  [minusenu5TeV]=1
  [plusenu5TeV]=2
  [minusmunu5TeV]=3
  [plusmunu5TeV]=4
  [minusenu13TeV]=5
  [plusenu13TeV]=6
  [minusmunu13TeV]=7
  [plusmunu13TeV]=8
)

# channels array from the process names
channels=()
for proc in "${processes[@]}"; do
  channel=${process_map[$proc]}
  if [[ -n "$channel" ]]; then
    channels+=("$channel")
  else
    echo "Error: Unknown process '$proc'" >&2
    return 1 2>/dev/null || exit 1
  fi
done
######################################################
# Set fitting range based on observable
if [[ "$observable" == "ptl" ]]; then
  fitting_range=(30. 50.)
elif [[ "$observable" == "mT" ]]; then
  fitting_range=(60. 100.)
elif [[ "$observable" == "uT" ]]; then
  fitting_range=(0. 25.)
 elif [[ "$observable" == "ptn" ]]; then     # not ready yet, needs to be implemented in full production chain
   fitting_range=(30. 50.)
else
  echo "ERROR: Unknown observable '$observable'. Use 'ptl', 'mT', 'met' or 'uT'."
  return 1 2>/dev/null || exit 1
fi


min_x="${fitting_range[0]}"
max_x="${fitting_range[1]}"

#### Systematic list ######
source $rel_path/getSysList.sh
# output_YAML="mWsyst_signal_${observable}_${qcdPDF_set}_${resummation}.yaml"

# if [ ! -f "$Output/summary/$output_YAML" ]; then
#     source "$rel_path/getSysList.sh"
# else
#     echo "File $output_YAML already exists. Skipping getSysList.sh."
# fi

###### preparing inputs #####
for index_CH in ${channels[*]}
do
  config_CH="${Output}/summary/ChannelConfig_ch${index_CH}_${observable}.yaml"
  cp $rel_path/ChannelConfig.yaml ${config_CH}
  sed -i "s/channel:.*/channel: "${index_CH}"/g" ${config_CH}
  sed -i "s|^  variable:.*|  variable: ${observable}|" ${config_CH}
  sed -i "s|^  path:.*|  path: ${path}/|" ${config_CH}
  sed -i "s|^  path_syst:.*|  path_syst: ${path_syst}/|" ${config_CH}
  sed -i "s|^  path_PDF:.*|  path_PDF: ${path_PDF}/|" ${config_CH}
  sed -i "s|^  pathMJ:.*|  pathMJ: ${pathMJ}/|" ${config_CH}
  sed -i "s|^  Output:.*|  Output: ${Output}/|" ${config_CH}
  sed -i "s/^  min_xRange:.*/  min_xRange: ${min_x}/" "${config_CH}"
  sed -i "s/^  max_xRange:.*/  max_xRange: ${max_x}/" "${config_CH}"
  
  # ---- Replace IncludeSyst values ----
  sed -i "s/^  includeHR:.*/  includeHR: ${includeHR}/" "${config_CH}"
  sed -i "s/^  includeCalib:.*/  includeCalib: ${includeCalib}/" "${config_CH}"
  sed -i "s/^  includeSF:.*/  includeSF: ${includeSF}/" "${config_CH}"
  sed -i "s/^  includePDF:.*/  includePDF: ${includePDF}/" "${config_CH}"
  sed -i "s/^  includeWpT:.*/  includeWpT: ${includeWpT}/" "${config_CH}"
  sed -i "s/^  includeAi:.*/  includeAi: ${includeAi}/" "${config_CH}"
  sed -i "s/^  includeEW:.*/  includeEW: ${includeEW}/" "${config_CH}"
  sed -i "s/^  includeBKG:.*/  includeBKG: ${includeBKG}/" "${config_CH}"
  sed -i "s/^  includeMJ:.*/  includeMJ: ${includeMJ}/" "${config_CH}"

  # ---- Replace Luminosity block values ----
  sed -i "s/^  includeLumi:.*/  includeLumi: ${includeLumi}/" "${config_CH}"
  sed -i "s/^  LumiErr_5TeV:.*/  LumiErr_5TeV: ${LumiErr_5TeV}/" "${config_CH}"
  sed -i "s/^  LumiErr_13TeV:.*/  LumiErr_13TeV: ${LumiErr_13TeV}/" "${config_CH}"
  echo "YAML FILE FOR CHANNEL $index_CH: ${config_CH}"

  python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
  if [[ "$observable" != "uT" ]]; then
    python "$rel_path/WriteInput.py" 800 "$config_CH" "$index_CH" "${Output}/summary" "False" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
  fi
  python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"

  new_eta_list="1 2 3 4"
  
  for new_eta in $new_eta_list; do

    eta_Output="${Output}/Eta${new_eta}"

    mkdir -p "${eta_Output}"
    echo "$eta_Output created"

    new_enu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}_cut8"
    new_munu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}_cut8"
    if [[ "$observable" == "uT" ]]; then
      new_enu_list="${observable}_lEta${new_eta}_cut8"
      new_munu_list="${observable}_lEta${new_eta}_cut8"
    fi

    sed -i "s|^  Output:.*|  Output: ${eta_Output}/|" ${config_CH}
    new_enu_list="[ ${new_enu_list} ]"
    new_munu_list="[ ${new_munu_list} ]"
    sed -i "s/^  histname_core_part_${observable}_enu:.*/  histname_core_part_${observable}_enu: ${new_enu_list}/" "${config_CH}"
    sed -i "s/^  histname_core_part_${observable}_munu:.*/  histname_core_part_${observable}_munu: ${new_munu_list}/" "${config_CH}"

    python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
    if [[ "$observable" != "uT" ]]; then
      python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "False" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
    fi
    python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"

    sed -i "s/Name=\"mW\"/Name=\"mW${new_eta}\"/" ${eta_Output}/config_CH${index_CH}_${observable}.xml
    sed -i "s/Name=\"mW\"/Name=\"mW${new_eta}\"/" ${eta_Output}/config_CH${index_CH}_${observable}_uTinclusive.xml
  done
  

  ############################################################################################################################
  
  # Adding positive and negative eta instead of only considering absolute eta (comment out if not needed)

  for new_eta in $new_eta_list; do

    eta_Output="${Output}/Eta${new_eta}pm"

    mkdir -p "${eta_Output}"
    echo "$eta_Output created"

    new_enu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}p_cut8, ${observable}_lEta${new_eta}m_cut8"
    new_munu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}p_cut8, ${observable}_lEta${new_eta}m_cut8"

    sed -i "s|^  Output:.*|  Output: ${eta_Output}/|" ${config_CH}
    new_enu_list="[ ${new_enu_list} ]"
    new_munu_list="[ ${new_munu_list} ]"
    sed -i "s/^  histname_core_part_${observable}_enu:.*/  histname_core_part_${observable}_enu: ${new_enu_list}/" "${config_CH}"
    sed -i "s/^  histname_core_part_${observable}_munu:.*/  histname_core_part_${observable}_munu: ${new_munu_list}/" "${config_CH}"

    python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
    python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
    sed -i "s/Name=\"mW\"/Name=\"mW${new_eta}\"/" ${eta_Output}/config_CH${index_CH}_${observable}_uTinclusive.xml
  done

  for new_eta in $new_eta_list; do

    eta_Output="${Output}/Eta${new_eta}p"

    mkdir -p "${eta_Output}"
    echo "$eta_Output created"

    new_enu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}p_cut8"
    new_munu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}p_cut8"

    sed -i "s|^  Output:.*|  Output: ${eta_Output}/|" ${config_CH}
    new_enu_list="[ ${new_enu_list} ]"
    new_munu_list="[ ${new_munu_list} ]"
    sed -i "s/^  histname_core_part_${observable}_enu:.*/  histname_core_part_${observable}_enu: ${new_enu_list}/" "${config_CH}"
    sed -i "s/^  histname_core_part_${observable}_munu:.*/  histname_core_part_${observable}_munu: ${new_munu_list}/" "${config_CH}"

    python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
    python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
    sed -i "s/Name=\"mW\"/Name=\"mW${new_eta}\"/" ${eta_Output}/config_CH${index_CH}_${observable}_uTinclusive.xml
  done

  for new_eta in $new_eta_list; do

    eta_Output="${Output}/Eta${new_eta}m"

    mkdir -p "${eta_Output}"
    echo "$eta_Output created"

    new_enu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}m_cut8"
    new_munu_list="${observable}_uT1_lEta${new_eta}_cut8, ${observable}_uT2_lEta${new_eta}_cut8, ${observable}_uT3_lEta${new_eta}_cut8, ${observable}_uT4_lEta${new_eta}_cut8, ${observable}_uT5_lEta${new_eta}_cut8, ${observable}_lEta${new_eta}m_cut8"

    sed -i "s|^  Output:.*|  Output: ${eta_Output}/|" ${config_CH}
    new_enu_list="[ ${new_enu_list} ]"
    new_munu_list="[ ${new_munu_list} ]"
    sed -i "s/^  histname_core_part_${observable}_enu:.*/  histname_core_part_${observable}_enu: ${new_enu_list}/" "${config_CH}"
    sed -i "s/^  histname_core_part_${observable}_munu:.*/  histname_core_part_${observable}_munu: ${new_munu_list}/" "${config_CH}"

    python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
    python $rel_path/WriteInput.py 800 "$config_CH" "${index_CH}" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
    sed -i "s/Name=\"mW\"/Name=\"mW${new_eta}\"/" ${eta_Output}/config_CH${index_CH}_${observable}_uTinclusive.xml
  done

done

echo "Fit inputs are saved in: ${Output}"


