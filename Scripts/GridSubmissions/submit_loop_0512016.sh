
#rm -f tarball.tar.gz

i=10

for aaa in `cat $1`; do
  
    (( i = $i + 1 ))
    export bbb=`echo $aaa | sed "s/group.perf-jets:group.perf-jets/user.boonekam/" | sed "s/group.phys-sm:group.phys-sm/user.boonekam/" | sed "s/TRUTH/TRUTH_plots_${i}/" | sed "s/_test.root//" | sed "s/fold10_004_//"`
    echo $aaa $bbb $i
    grid_submit_example.sh $aaa $bbb Stable/PtYAiReweightingStudy/wlnutruthanalysis.yaml truth

done
