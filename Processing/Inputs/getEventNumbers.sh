#!/bin/bash                                                                                                                                                                                                          
list=$1

rm -f tmp.list

for aaa in `cat ${list}`; do

    ntot=0
    echo
    echo Initial $aaa : $ntot

    for bbb in `cat $WZDIR/Inputs/$aaa`; do
	
	root -b -l -q $bbb ${WZDIR}/Inputs/treeEntries.C >/dev/null 2>&1
	ls -l entries.tmp
	cat entries.tmp
	nevt=`cat entries.tmp`; rm -f entries.tmp
	ntot=$((ntot+nevt))
	echo "     $bbb : $nevt -> $ntot"

    done

    echo Final   $aaa : $ntot
    echo $aaa $ntot >> tmp.list

done

mv tmp.list ${list}
