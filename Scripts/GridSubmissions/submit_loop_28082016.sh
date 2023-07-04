
#rm -f tarball.tar.gz

for aaa in `cat $1`; do
    
    export bbb=`echo $aaa | sed 's/group.perf-jets:group.perf-jets/user.boonekam/' | sed 's/TRUTH/TRUTH_plots3/'`
    echo $aaa $bbb
    grid_submit_example.sh $aaa $bbb Stable/PtYAiReweightingStudy/wlnutruthanalysis.yaml truth

done
