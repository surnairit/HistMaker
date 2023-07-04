
rm -f *v06.list

for aaa in Samples_lyon_xrootd/*v06.txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in *v06.list; do

    ./getEventNumbers.sh $file

done

