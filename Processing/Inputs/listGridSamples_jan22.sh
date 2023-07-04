
# improve at some point, first listing the datasets from the SE or so...

for aaa in `rucio ls user.jkretz:ntuple_\*set11_v3b --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_\*set12_v3 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_\*minnlo_7TeV_v6 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_\*m80450_G2120 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_wpmunu_2TeV_CDFResbos_80000 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done

for aaa in `rucio ls user.jkretz:ntuple_wpmunu_2TeV_CDFResbos_81000 --short`; do
    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt
done
