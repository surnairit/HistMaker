
rm -rf evgen*.list

# Evgen samples

ls Samples_cern_eos_evgen/*1p96TeV*W*   > evgen_combi_2TeV_W.list
ls Samples_cern_eos_evgen/*1p96TeV*Z*   > evgen_combi_2TeV_Z.list

ls Samples_cern_eos_evgen/*5*W*         > evgen_combi_5TeV_W.list
ls Samples_cern_eos_evgen/*5*Z*         > evgen_combi_5TeV_Z.list

ls Samples_cern_eos_evgen/*7TeV*W*      > evgen_combi_7TeV_W.list
ls Samples_cern_eos_evgen/*7TeV*Z*      > evgen_combi_7TeV_Z.list

ls Samples_cern_eos_evgen/*13TeV*W*     > evgen_combi_13TeV_W.list
ls Samples_cern_eos_evgen/*13TeV*Z*     > evgen_combi_13TeV_Z.list



# Count event numbers

for file in evgen*.list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_evgen
mv *.list Lists_${HMSITE}_evgen
