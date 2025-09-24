#! /bin/bash

# Merge Script for the December production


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

	if [ $sqrt = 5 ]; then
		workpath="$curpath/MergeHist/${sqrt}TeV/$ch"
		mkdir -p $workpath
		subpath="$dirpath/${prefix}_${ch}_DATA_${sqrt}TeV"
		cd $workpath
		cp $subpath/Nominal/data17_WZ_lowMu_5TeV.root data.root 

		subpath="$dirpath/${prefix}_${ch}_MC_${sqrt}TeV/Nominal"
		#603391: 5 TeV W+enu, 603394: 5 TeV W-enu, 603392: 5 TeV W+munu, 603395: 5 TeV W-munu  
		if [ "$ch" = "wplusenu" ]; then
		  cp $subpath/*.603391*root  $workpath/W.root
		  cp $subpath/*.603394*root  $workpath/flip.root
		elif [ "$ch" = "wplusmunu" ]; then
		  cp $subpath/*.603392*root  $workpath/W.root
		  cp $subpath/*.603395*root  $workpath/flip.root
		elif [ "$ch" = "wminusenu" ]; then
		  cp $subpath/*.603394*root  $workpath/W.root
		  cp $subpath/*.603391*root  $workpath/flip.root
		else
		  cp $subpath/*.603395*root  $workpath/W.root
		  cp $subpath/*.603392*root  $workpath/flip.root
		fi

		subpath="$dirpath/${prefix}_${ch}_MC_${sqrt}TeV/Nominal"
		hadd -k -f Wtau.root  $subpath/*603393*.root     $subpath/*603396*.root
		hadd -k -f Z.root $subpath/*60339[7-9]*.root $subpath/*603400*.root $subpath/*603401*.root
		hadd -k -f top.root $subpath/*5TeV.410*root 
		hadd  -k -f dibo.root $subpath/*5TeV.604*root
	fi


	if [ $sqrt = 13 ]; then
		workpath="$curpath/MergeHist/${sqrt}TeV/$ch"
		mkdir -p $workpath
		subpath="$dirpath/${prefix}_${ch}_DATA_${sqrt}TeV"
		cd $workpath

		# hadd data.root $subpath/Nominal/data17_WZ_lowMu_13TeV.root $subpath/Nominal/data18_WZ_lowMu_13TeV.root
		cp  $subpath/Nominal/data17_18_WZ_lowMu_13TeV.root data.root

		subpath1="$dirpath/${prefix}_${ch}_MC_${sqrt}TeV/Nominal"
		# subpath1="$dirpath/${prefix}_${ch}_MC_17_${sqrt}TeV/Nominal"
		# subpath2="$dirpath/${prefix}_${ch}_MC_18_${sqrt}TeV/Nominal"

		#603391: 13 TeV W+enu, 603394: W-enu, 603392: 13 TeV W+munu, 603395: 13 TeV W-munu  
		if [ "$ch" = "wplusenu" ]; then
		  hadd $workpath/W.root $subpath1/*.603391*root # $subpath2/*.603391*root
		  hadd $workpath/flip.root $subpath1/*.603394*root # $subpath2/*.603394*root
		elif [ "$ch" = "wplusmunu" ]; then
		  hadd $workpath/W.root $subpath1/*.603392*root # $subpath2/*.603392*root 
		  hadd $workpath/flip.root $subpath1/*.603395*root # $subpath2/*.603395*root  
		elif [ "$ch" = "wminusenu" ]; then
		  hadd $workpath/W.root $subpath1/*.603394*root # $subpath2/*.603394*root 
		  hadd $workpath/flip.root $subpath1/*.603391*root # $subpath2/*.603391*root 
		else
		  hadd $workpath/W.root $subpath1/*.603395*root # $subpath2/*.603395*root 
		  hadd $workpath/flip.root $subpath1/*.603392*root # $subpath2/*.603392*root 
		fi

		hadd -k -f Wtau.root  $subpath1/*603393*.root     $subpath1/*603396*.root # $subpath2/*603393*.root     $subpath2/*603396*.root
		hadd -k -f Z.root $subpath1/*60339[7-9]*.root $subpath1/*603400*.root $subpath1/*603401*.root # $subpath2/*60339[7-9]*.root $subpath2/*603400*.root $subpath2/*603401*.root
		hadd -k -f top.root $subpath1/*13TeV.410*root $subpath1/*601352*.root $subpath1/*601355*.root # $subpath2/*13TeV.410*root $subpath2/*601352*.root $subpath2/*601355*.root 
		hadd  -k -f dibo.root $subpath1/*13TeV.604*root # $subpath2/*13TeV.604*root
	fi

    hadd -k -f ew.root W.root flip.root Wtau.root Z.root top.root dibo.root		#for quick test
j=$(( j+1 ))
done
i=$(( i+1 ))
done
cd $curpath
