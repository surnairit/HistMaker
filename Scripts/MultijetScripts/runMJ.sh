#!/bin/bash

while [[ $# -gt 0 ]]; do
  case $1 in
    --inputdir)
      samplepath="$2"
      shift 2
      ;;
    *)
      echo "Unknown option: $1"
      echo "Usage: source initial.sh --inputdir <dir>"
      return 1 2>/dev/null || exit 1
      ;;
  esac
done

if [[ -z "$samplepath" ]]; then
  echo "Error: --inputdir is required"
  echo "Usage: source initial.sh --inputdir <dir>"
  return 1 2>/dev/null || exit 1
fi

## PREPARE

inipath=$WZDIR/../Scripts/MultijetScripts/
array_ch=(wplusenu wminusenu wplusmunu wminusmunu) 
array_sqrt=(5 13)


# array_var_e=(met mT Pt) 
# array_var_mu=(mT_uT4_lEta4 ) 

array_var_mu=(met mT Pt 
        mT_uT1_lEta1 mT_uT1_lEta2 mT_uT1_lEta3 mT_uT1_lEta4 
        mT_uT2_lEta1 mT_uT2_lEta2 mT_uT2_lEta3 mT_uT2_lEta4 
        mT_uT3_lEta1 mT_uT3_lEta2 mT_uT3_lEta3 mT_uT3_lEta4 
        mT_uT4_lEta1 mT_uT4_lEta2 mT_uT4_lEta3 #mT_uT4_lEta4 
        mT_uT5_lEta1 mT_uT5_lEta2 mT_uT5_lEta3 mT_uT5_lEta4
        ptl_uT1_lEta1 ptl_uT1_lEta2 ptl_uT1_lEta3 ptl_uT1_lEta4 
        ptl_uT2_lEta1 ptl_uT2_lEta2 ptl_uT2_lEta3 ptl_uT2_lEta4 
        ptl_uT3_lEta1 ptl_uT3_lEta2 ptl_uT3_lEta3 ptl_uT3_lEta4 
        ptl_uT4_lEta1 ptl_uT4_lEta2 ptl_uT4_lEta3 ptl_uT4_lEta4 
        ptl_uT5_lEta1 ptl_uT5_lEta2 ptl_uT5_lEta3 ptl_uT5_lEta4) 

array_var_e=(met mT Pt 
        mT_uT1_lEta1 mT_uT1_lEta2 mT_uT1_lEta3 
        mT_uT2_lEta1 mT_uT2_lEta2 mT_uT2_lEta3 
        mT_uT3_lEta1 mT_uT3_lEta2 mT_uT3_lEta3
        mT_uT4_lEta1 mT_uT4_lEta2 mT_uT4_lEta3
        mT_uT5_lEta1 mT_uT5_lEta2 mT_uT5_lEta3
        ptl_uT1_lEta1 ptl_uT1_lEta2 ptl_uT1_lEta3 
        ptl_uT2_lEta1 ptl_uT2_lEta2 ptl_uT2_lEta3
        ptl_uT3_lEta1 ptl_uT3_lEta2 ptl_uT3_lEta3
        ptl_uT4_lEta1 ptl_uT4_lEta2 ptl_uT4_lEta3
        ptl_uT5_lEta1 ptl_uT5_lEta2 ptl_uT5_lEta3 ) 

array_ptW=(1000.)				#array_ptW=(15. 20. 30. 1000.)	#only 15/20/30 avaibale, the ut cut in control and fit regions
len_ptW=${#array_ptW[@]}
len_iso=${#array_iso[@]}
len_ch=${#array_ch[@]}
len_dir=${#array_dir[@]}

dir="Merge"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s#SAMPLEPATH#$samplepath#; " $inipath/Temp/merge_new.sh > $subdir/merge.sh
chmod a+x $subdir/merge.sh

dir="MJfit"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/;" $inipath/Temp/fitMJ.sh > $subdir/fitMJ.sh
chmod a+x $subdir/fitMJ.sh

dir="MJplot"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; " $inipath/Temp/plotMJ.sh > $subdir/plotMJ.sh
chmod a+x $subdir/plotMJ.sh

## RUN

echo Merging...
cd Merge; ./merge.sh 2> merge.err | tee merge.log ; cd ..

echo Fitting...
cd MJfit; ./fitMJ.sh 2> fitmj.err | tee fitmj.log ; cd ..

echo Plotting...
cd MJplot; ./plotMJ.sh 2> plotmj.err | tee plotmj.log ; cd ..

## Move outputs

echo Moving...
mkdir -p $samplepath/MultijetResults
cp -R ./Merge $samplepath/MultijetResults
cp -R ./MJfit $samplepath/MultijetResults
cp -R ./MJplot $samplepath/MultijetResults

## Done

echo Done.
