
rm tarball.tar.gz

for aaa in `cat $1`; do
    
    export bbb=`echo $aaa | sed s/group.phys-sm:group.phys-sm/user.boonekam/ | sed s/EXT0/EXT0_plots/`
    echo $aaa $bbb
    grid_submit_example.sh $aaa $bbb truthanalysis.yaml truth OfficialTools/BosonPtReweighting/WZBosonKinematicsReweight_FromScratch_SBins.root

done
