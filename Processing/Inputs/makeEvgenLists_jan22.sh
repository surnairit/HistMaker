
rm -f ntuple*.list

# Evgen samples

for aaa in \
    Samples_lyon_xrootd_evgen/ntuple*set11_v3b.txt \
    Samples_lyon_xrootd_evgen/ntuple*set12_v3.txt \
    Samples_lyon_xrootd_evgen/ntuple*minnlo_7TeV_v6.txt \
    Samples_lyon_xrootd_evgen/ntuple*CDFResbos*80000.txt \
    Samples_lyon_xrootd_evgen/ntuple*CDFResbos*81000.txt \
    Samples_lyon_xrootd_evgen/ntuple*m80450_G2120.txt; do
    bbb=`basename $aaa | sed s/.txt/.list/`
    ls $aaa > $bbb
done

