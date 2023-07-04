
rm -f ntuple*minnlo*.list

# Evgen samples

for aaa in Samples_lyon_xrootd_evgen/ntuple*minnlo*txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in ntuple*minnlo*list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_evgen
mv *.list Lists_${HMSITE}_evgen
