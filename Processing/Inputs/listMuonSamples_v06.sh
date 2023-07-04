

echo "MC...."
for aaa in `rucio ls --short user.fballi.mc16\*_v06_outTree.root`; do
    bbb=`echo $aaa  | cut -d "." -f 4-6`_v06.txt
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/$bbb
done



echo "data15 STDM12..."
touch Samples_lyon_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.txt
for aaa in `rucio ls --short user.fballi.data15\*STDM12\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.txt
done

echo "data16 STDM12..."
touch Samples_lyon_xrootd/data16_13TeV.AllYear.STDM12_BphysLS_v06.txt
for aaa in `rucio ls --short user.fballi.data16\*STDM12\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data16_13TeV.AllYear.STDM12_BphysLS_v06.txt
done

echo "data17 STDM12..."
touch Samples_lyon_xrootd/data17_13TeV.AllYear.STDM12_BphysLS_v06.txt
for aaa in `rucio ls --short user.fballi.data17\*STDM12\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data17_13TeV.AllYear.STDM12_BphysLS_v06.txt
done

echo "data18 STDM12..."
touch Samples_lyon_xrootd/data18_13TeV.AllYear.STDM12_BphysLS_v06.txt
for aaa in `rucio ls --short user.fballi.data18\*STDM12\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data18_13TeV.AllYear.STDM12_BphysLS_v06.txt
done




echo "data15 STDM3..."
touch Samples_lyon_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
for aaa in `rucio ls --short user.fballi.data15\*STDM3\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
done

echo "data16 STDM3..."
touch Samples_lyon_xrootd/data16_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
for aaa in `rucio ls --short user.fballi.data16\*STDM3\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data16_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
done

echo "data17 STDM3..."
touch Samples_lyon_xrootd/data17_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
for aaa in `rucio ls --short user.fballi.data17\*STDM3\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data17_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
done

echo "data18 STDM3..."
touch Samples_lyon_xrootd/data18_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
for aaa in `rucio ls --short user.fballi.data18\*STDM3\*_v06_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data18_13TeV.AllYear.STDM3_PhysicsMain_v06.txt
done

