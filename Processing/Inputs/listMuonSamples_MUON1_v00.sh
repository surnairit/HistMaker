
rm Samples_lyon_xrootd/*MUON1*v00.txt

echo "MC...."
for aaa in `rucio ls --short user.fballi.mc16\*MUON1\*_v00_outTree.root`; do
    bbb=`echo $aaa  | cut -d "." -f 4-6`_v00.txt
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/$bbb
done



echo "data15 MUON1..."
touch Samples_lyon_xrootd/data15_13TeV.AllYear.MUON1_Main_v00.txt
for aaa in `rucio ls --short user.fballi.data15\*AllYear\*Main.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data15_13TeV.AllYear.MUON1_Main_v00.txt
done

echo "data16 MUON1..."
touch Samples_lyon_xrootd/data16_13TeV.AllYear.MUON1_Main_v00.txt
for aaa in `rucio ls --short user.fballi.data16\*Main.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data16_13TeV.AllYear.MUON1_Main_v00.txt
done
touch Samples_lyon_xrootd/data16_13TeV.AllYear.MUON1_BphysDelayed_v00.txt
for aaa in `rucio ls --short user.fballi.data16\*BphysDelayed.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data16_13TeV.AllYear.MUON1_BphysDelayed_v00.txt
done

echo "data17 MUON1..."
touch Samples_lyon_xrootd/data17_13TeV.AllYear.MUON1_Main_v00.txt
for aaa in `rucio ls --short user.fballi.data17\*Main.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data17_13TeV.AllYear.MUON1_Main_v00.txt
done
touch Samples_lyon_xrootd/data17_13TeV.AllYear.MUON1_BphysLS_v00.txt
for aaa in `rucio ls --short user.fballi.data17\*BphysLS.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data17_13TeV.AllYear.MUON1_BphysLS_v00.txt
done

echo "data18 MUON1..."
touch Samples_lyon_xrootd/data18_13TeV.AllYear.MUON1_Main_v00.txt
for aaa in `rucio ls --short user.fballi.data18\*Main.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data18_13TeV.AllYear.MUON1_Main_v00.txt
done
touch Samples_lyon_xrootd/data18_13TeV.AllYear.MUON1_BphysLS_v00.txt
for aaa in `rucio ls --short user.fballi.data18\*BphysLS.MUON1\*_v00_outTree.root`; do
    rucio list-file-replicas --pfns --rse IN2P3-CC_PHYS-SM $aaa >> Samples_lyon_xrootd/data18_13TeV.AllYear.MUON1_BphysLS_v00.txt
done


