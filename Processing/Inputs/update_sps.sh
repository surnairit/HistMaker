export pathname=/sps/atlas/f/fballi/minitree_lowmu_December2024/wz_bg
#export pathname=/sps/atlas/f/fballi/minitree_lowmu_December2024/wz_signal/user.fballi.minitree_lowmu_December2024_v00
#export pathname=/sps/atlas/f/fballi/minitree_lowmu_December2024/wz_signal
export version=$1

mkdir -p Samples_lyon_sps/${version}

rm -fr *.list
ls -d $pathname/mc*5TeV*  > listmc5TeV.list
ls -d $pathname/mc*13TeV* > listmc13TeV.list

# Read the list of directories from *list and create a .txt file in the Samples_lyon_sps/${version} directory
while IFS= read -r line; do
   output_file="Samples_lyon_sps/${version}/$(basename "$line" .root).txt"
   find "$line" -type f > "$output_file"
done < listmc5TeV.list

while IFS= read -r line; do
   output_file="Samples_lyon_sps/${version}/$(basename "$line" .root).txt"
   find "$line" -type f > "$output_file"
done < listmc13TeV.list 

if [[ $pathname == *signal* ]]; then
   ls $pathname/data17*5TeV*  > Samples_lyon_sps/${version}/data17_WZ_lowMu_5TeV.txt
   ls $pathname/data17*13TeV* > Samples_lyon_sps/${version}/data17_WZ_lowMu_13TeV.txt
   ls $pathname/data18*13TeV* > Samples_lyon_sps/${version}/data18_WZ_lowMu_13TeV.txt
fi
