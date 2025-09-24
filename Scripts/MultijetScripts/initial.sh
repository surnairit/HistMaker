#!/bin/bash

inipath=`readlink -f .`
samplepath="/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20250915_backes_prod_WmassAnalysis_hadd"
array_ch=(wplusenu wminusenu wplusmunu wminusmunu) 
array_sqrt=(5 13)
cut_tight="cut7" # cut6 for original, cut7 for uT<25GeV
cut_loose="cut4" # cut4 default loose region(FR,CR1), cut5 includes the uT<25 cut

array_var_mu=(met mT Pt uT
        ptl_lEta1 ptl_lEta2 ptl_lEta3 ptl_lEta4
        ptl_uT1_lEta1 ptl_uT1_lEta2 ptl_uT1_lEta3 ptl_uT1_lEta4 
        ptl_uT2_lEta1 ptl_uT2_lEta2 ptl_uT2_lEta3 ptl_uT2_lEta4 
        ptl_uT3_lEta1 ptl_uT3_lEta2 ptl_uT3_lEta3 ptl_uT3_lEta4 
        ptl_uT4_lEta1 ptl_uT4_lEta2 ptl_uT4_lEta3 ptl_uT4_lEta4 
        ptl_uT5_lEta1 ptl_uT5_lEta2 ptl_uT5_lEta3 ptl_uT5_lEta4
        mT_lEta1 mT_lEta2 mT_lEta3 mT_lEta4 
        mT_uT1_lEta1 mT_uT1_lEta2 mT_uT1_lEta3 mT_uT1_lEta4 
        mT_uT2_lEta1 mT_uT2_lEta2 mT_uT2_lEta3 mT_uT2_lEta4 
        mT_uT3_lEta1 mT_uT3_lEta2 mT_uT3_lEta3 mT_uT3_lEta4 
        mT_uT4_lEta1 mT_uT4_lEta2 mT_uT4_lEta3 mT_uT4_lEta4 
        mT_uT5_lEta1 mT_uT5_lEta2 mT_uT5_lEta3 mT_uT5_lEta4
        met_lEta1 met_lEta2 met_lEta3 met_lEta4
        met_uT1_lEta1 met_uT1_lEta2 met_uT1_lEta3 met_uT1_lEta4 
        met_uT2_lEta1 met_uT2_lEta2 met_uT2_lEta3 met_uT2_lEta4 
        met_uT3_lEta1 met_uT3_lEta2 met_uT3_lEta3 met_uT3_lEta4 
        met_uT4_lEta1 met_uT4_lEta2 met_uT4_lEta3 met_uT4_lEta4 
        met_uT5_lEta1 met_uT5_lEta2 met_uT5_lEta3 met_uT5_lEta4
        uT_lEta1 uT_lEta2 uT_lEta3 uT_lEta4)


array_var_e=(met mT Pt uT
        ptl_lEta1 ptl_lEta2 ptl_lEta3 ptl_lEta4
        ptl_uT1_lEta1 ptl_uT1_lEta2 ptl_uT1_lEta3 ptl_uT1_lEta4 
        ptl_uT2_lEta1 ptl_uT2_lEta2 ptl_uT2_lEta3 ptl_uT2_lEta4 
        ptl_uT3_lEta1 ptl_uT3_lEta2 ptl_uT3_lEta3 ptl_uT3_lEta4 
        ptl_uT4_lEta1 ptl_uT4_lEta2 ptl_uT4_lEta3 ptl_uT4_lEta4 
        ptl_uT5_lEta1 ptl_uT5_lEta2 ptl_uT5_lEta3 ptl_uT5_lEta4
        mT_lEta1 mT_lEta2 mT_lEta3 mT_lEta4 
        mT_uT1_lEta1 mT_uT1_lEta2 mT_uT1_lEta3 mT_uT1_lEta4 
        mT_uT2_lEta1 mT_uT2_lEta2 mT_uT2_lEta3 mT_uT2_lEta4 
        mT_uT3_lEta1 mT_uT3_lEta2 mT_uT3_lEta3 mT_uT3_lEta4 
        mT_uT4_lEta1 mT_uT4_lEta2 mT_uT4_lEta3 mT_uT4_lEta4 
        mT_uT5_lEta1 mT_uT5_lEta2 mT_uT5_lEta3 mT_uT5_lEta4
        met_lEta1 met_lEta2 met_lEta3 met_lEta4
        met_uT1_lEta1 met_uT1_lEta2 met_uT1_lEta3 met_uT1_lEta4 
        met_uT2_lEta1 met_uT2_lEta2 met_uT2_lEta3 met_uT2_lEta4 
        met_uT3_lEta1 met_uT3_lEta2 met_uT3_lEta3 met_uT3_lEta4 
        met_uT4_lEta1 met_uT4_lEta2 met_uT4_lEta3 met_uT4_lEta4 
        met_uT5_lEta1 met_uT5_lEta2 met_uT5_lEta3 met_uT5_lEta4
        uT_lEta1 uT_lEta2 uT_lEta3 uT_lEta4) 


array_ptW=(1000.)	#array_ptW=(15. 20. 30. 1000.)	#only 15/20/30 avaibale, the ut cut in control and fit regions
len_ptW=${#array_ptW[@]}
len_iso=${#array_iso[@]}
len_ch=${#array_ch[@]}
len_dir=${#array_dir[@]}

dir="Merge"
subdir=$inipath/$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s#SAMPLEPATH#$samplepath#; " $inipath/Temp/merge_fitInput.sh > $subdir/merge.sh
chmod a+x $subdir/merge.sh

dir="MJfit"
subdir=$inipath/$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/; s/CUTTIGHT/($cut_tight)/; s/CUTLOOSE/($cut_loose)/; " $inipath/Temp/fitMJ.sh > $subdir/fitMJ.sh
chmod a+x $subdir/fitMJ.sh

dir="MJplot"
subdir=$inipath/$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; s/CUTTIGHT/($cut_tight)/;" $inipath/Temp/plotMJ.sh > $subdir/plotMJ.sh
chmod a+x $subdir/plotMJ.sh

