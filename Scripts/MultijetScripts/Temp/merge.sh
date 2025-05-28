#! /bin/bash

curpath=`readlink -f .`
array_ch=ARRAYCH
array_sqrt=ARRAYSQRT
dirpath=SAMPLEPATH
prefix="MJ_Wmass"
len_ch=${#array_ch[@]}
len_sqrt=${#array_sqrt[@]}
i=0
while [ $i -lt $len_ch ]
do
j=0
while [ $j -lt $len_sqrt ]
do
    ch=${array_ch[$i]}
    sqrt=${array_sqrt[$j]}
	
		workpath="$curpath/MergeHist/${sqrt}TeV/$ch"
    mkdir -p $workpath
		subpath="$dirpath/${prefix}_${ch}_DATA_${sqrt}TeV"
    cd $workpath
                cp $subpath/Nominal/data.root .

		subpath="$dirpath/${prefix}_${ch}_MC_${sqrt}TeV/Nominal"
		#361100: 13 TeV W+enu, 361103: W-enu, 361101: 13 TeV W+munu, 361104: 13 TeV W-munu  
		if [ "$ch" = "wplusenu" ]; then
		  cp $subpath/*.361100*root  $workpath/W.root
		  cp $subpath/*.361103*root  $workpath/flip.root
		elif [ "$ch" = "wplusmunu" ]; then
		  cp $subpath/*.361101*root  $workpath/W.root
		  cp $subpath/*.361104*root  $workpath/flip.root
		elif [ "$ch" = "wminusenu" ]; then
		  cp $subpath/*.361103*root  $workpath/W.root
		  cp $subpath/*.361100*root  $workpath/flip.root
		else
		  cp $subpath/*.361104*root  $workpath/W.root
		  cp $subpath/*.361101*root  $workpath/flip.root
		fi

		subpath="$dirpath/${prefix}_${ch}_MC_${sqrt}TeV/Nominal"
		hadd -k -f Wtau.root  $subpath/*361102*.root     $subpath/*361105*.root
		hadd -k -f Z.root $subpath/*36110[6-8]*.root
		if [ $sqrt = 5 ]; then
		  hadd -k -f top.root $subpath/*5TeV.410*root 
		  hadd  -k -f dibo.root $subpath/*5TeV.3610*root
		else
		  hadd -k -f top.root  $subpath/*13TeV.410013*root $subpath/*13TeV.410014*root $subpath/*13TeV.410470*root $subpath/*13TeV.410642*root $subpath/*13TeV.410643*root $subpath/*13TeV.410644*root $subpath/*13TeV.410645*root 
		  hadd  -k -f dibo.root  $subpath/*13TeV.363*root   $subpath/*13TeV.364*root
		fi

    hadd -k -f ew.root W.root flip.root Wtau.root Z.root top.root dibo.root		#for quick test
j=$(( j+1 ))
done
i=$(( i+1 ))
done
cd $curpath
