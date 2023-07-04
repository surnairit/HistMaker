
# Evgen samples

for roots in 5TeV 13TeV; do

    for sets in set1 set2 set4; do

	for aaa in Samples_lyon_sps_evgen/jkretz*${roots}*${sets}*txt; do
	    bbb=`basename $aaa | sed s/.txt/.list/`
	    echo $roots $sets $aaa $bbb
	    ls $aaa > $bbb
	done

    done

done

# Count event numbers

for file in jkretz*list; do

    ./getEventNumbers.sh $file

done

mkdir -p Lists_${HMSITE}_evgen
mv *.list Lists_${HMSITE}_evgen
