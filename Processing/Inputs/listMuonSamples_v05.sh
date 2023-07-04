for aaa in `rucio ls --short user.fballi.data1\*_v05_outTree.root`; do
    echo $bbb
    bbb=`echo $aaa | sed s/_outTree.root/.txt/`
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa > $bbb
done
