
rm -f ntuple*.list

# Evgen samples

for aaa in Samples_lyon_xrootd_evgen/ntuple*resbos*txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in ntuple*.list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_xrootd_evgen
mv ntuple*.list Lists_${HMSITE}_xrootd_evgen
