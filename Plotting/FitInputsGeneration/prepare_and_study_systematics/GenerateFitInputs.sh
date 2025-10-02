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
else
  echo "ERROR: Unknown observable '$observable'. Use 'ptl', 'mT', or 'uT'."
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

  echo python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$output_YAML"
  python $rel_path/ReadChannel.py "${config_CH}" "${Output}/summary" "PDF$PDF_INDEX" "$rel_path" "$output_YAML"
done

channel_list_str=$(IFS=, ; echo "${channels[*]}")
python $rel_path/WriteInput.py 800 "$config_CH" "$channel_list_str" "${Output}/summary" "False" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"
python $rel_path/WriteInput.py 800 "$config_CH" "$channel_list_str" "${Output}/summary" "True" "$rel_path" "PDF$PDF_INDEX" "$output_YAML"

echo "Fit inputs are saved in: ${Output}"

#rsync -ah --remove-source-files --progress summary*${observable}* "${Output}/summary"
#rsync -ah --remove-source-files --progress Matrices*${observable}* "${Output}/summary"
#rsync -ah --remove-source-files --progress ChannelConfig_ch*${observable}.yaml "${Output}/summary"

# Move root files for each process
# for proc in "${processes[@]}"; do
#   rsync -ah --remove-source-files --progress summary_*_W${proc}_2Dcategorization_${observable}.root "${Output}/summary/"
#   rsync -ah --remove-source-files --progress MatricesFile_*_W${proc}_${observable}.root "${Output}/summary/"
# done

# # Move YAML files for each channel
# for index_CH in "${channels[@]}"; do
#   rsync -ah --remove-source-files --progress "ChannelConfig_ch${index_CH}_${observable}.yaml" "${Output}/summary/"
# done