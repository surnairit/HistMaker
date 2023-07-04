
rm -f data15*v05.list

# Evgen samples

for aaa in Samples_lyon_xrootd/data15*v05.txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

# Count event numbers

for file in data15*v05.list; do

    ./getEventNumbers.sh $file

done

