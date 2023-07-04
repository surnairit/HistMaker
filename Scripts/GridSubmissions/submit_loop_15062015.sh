
#rm -f tarball.tar.gz

for aaa in `cat $1`; do
    
    export bbb=`echo $aaa | sed 's/group.phys-sm:group.phys-sm/user.boonekam/' | sed 's/EXT0/EXT0_wdr000_moreplots3/'`
    echo $aaa $bbb
    grid_submit_example.sh $aaa $bbb Stable/TruthAnalysis/truthanalysis_testWithdamp_000.yaml truth OfficialTools/BosonPtReweighting/WZBosonKinematicsReweight_FromScratch_SBins.root,WMassTools/WithdampReweighter/*.root

done
