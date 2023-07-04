
rm -f jkretz*set6*.list

# Evgen samples

for aaa in Samples_lyon_sps_evgen/jkretz*set6*txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in jkretz*set6*list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_evgen
mv *.list Lists_${HMSITE}_evgen
