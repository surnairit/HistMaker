
rm -f ntuple*.list

# Evgen samples

for aaa in Samples_lyon_xrootd_evgen/ntuple*txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
    echo $aaa --\> $bbb
##    root -b -l -q 'treeEntries2.C('\"$aaa\",\"$bbb\"')'
done

### Count event numbers

##for file in ntuple*.list; do
#
#    ./getEventNumbers.sh $file
#
#done

#mkdir -p Lists_${HMSITE}_xrootd_evgen
#mv *.list Lists_${HMSITE}_xrootd_evgen
