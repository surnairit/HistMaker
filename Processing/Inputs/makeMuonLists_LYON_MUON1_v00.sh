
rm -f *v00.list

for aaa in Samples_lyon_xrootd/*MUON1*v00.txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in *v00.list; do

    ./getEventNumbers.sh $file

done

