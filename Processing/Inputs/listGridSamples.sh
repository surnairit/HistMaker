
# improve at some point, first listing the datasets from the SE or so...


##for aaa in `rucio ls user.jkretz:ntuple_\* --short`; do
##for aaa in `rucio ls user.jkretz:ntuple_\*esbos\* --short`; do
for aaa in `rucio ls user.jkretz:ntuple_\*minnlo\* --short`; do
##for aaa in `rucio ls user.jkretz:ntuple_\*set11\* --short`; do
##for aaa in `rucio ls user.jkretz:ntuple_\*v3 --short`; do

    bbb=`echo $aaa |cut -d ":" -f 2`
    echo $aaa --\> $bbb
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM ${aaa} > Samples_lyon_xrootd_evgen/${bbb}.txt

done
