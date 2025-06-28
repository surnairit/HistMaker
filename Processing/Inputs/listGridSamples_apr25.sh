
# improve at some point, first listing the datasets from the SE or so...

for aaa in `rucio ls user.jkretz:ntuple_\*set14_v3 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_\*_v4\* --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done
