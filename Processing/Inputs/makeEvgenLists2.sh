
rm -f jkretz*.list

# Evgen samples

for aaa in Samples_cern_eos_evgen/jkretz*txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in jkretz*.list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_evgen
mv *.list Lists_${HMSITE}_evgen
