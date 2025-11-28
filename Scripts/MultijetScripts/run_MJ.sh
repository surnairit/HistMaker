#!/bin/bash

#========================================================================================================================================
## SETTINGS
#========================================================================================================================================

# Channels
array_ch=(wplusenu wminusenu wplusmunu wminusmunu) 
array_sqrt=(5 13)

# Cuts
cut_tight="cut7" # cut6 for original, cut7 for uT<25GeV
cut_loose="cut4" # cut4 default loose region(FR,CR1), cut5 includes the uT<25 cut

# Muon Observables
array_var_mu=(ptn mT Pt uT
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
        ptn_lEta1 ptn_lEta2 ptn_lEta3 ptn_lEta4
        ptn_uT1_lEta1 ptn_uT1_lEta2 ptn_uT1_lEta3 ptn_uT1_lEta4 
        ptn_uT2_lEta1 ptn_uT2_lEta2 ptn_uT2_lEta3 ptn_uT2_lEta4 
        ptn_uT3_lEta1 ptn_uT3_lEta2 ptn_uT3_lEta3 ptn_uT3_lEta4 
        ptn_uT4_lEta1 ptn_uT4_lEta2 ptn_uT4_lEta3 ptn_uT4_lEta4 
        ptn_uT5_lEta1 ptn_uT5_lEta2 ptn_uT5_lEta3 ptn_uT5_lEta4
        uT_lEta1 uT_lEta2 uT_lEta3 uT_lEta4
        uParLepton uPerpLepton WpT_Reco muPhi muEta muEtaSF SET SETUE)

# Electron Observables
array_var_e=(ptn mT Pt uT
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
        ptn_lEta1 ptn_lEta2 ptn_lEta3 ptn_lEta4
        ptn_uT1_lEta1 ptn_uT1_lEta2 ptn_uT1_lEta3 ptn_uT1_lEta4 
        ptn_uT2_lEta1 ptn_uT2_lEta2 ptn_uT2_lEta3 ptn_uT2_lEta4 
        ptn_uT3_lEta1 ptn_uT3_lEta2 ptn_uT3_lEta3 ptn_uT3_lEta4 
        ptn_uT4_lEta1 ptn_uT4_lEta2 ptn_uT4_lEta3 ptn_uT4_lEta4 
        ptn_uT5_lEta1 ptn_uT5_lEta2 ptn_uT5_lEta3 ptn_uT5_lEta4
        uT_lEta1 uT_lEta2 uT_lEta3 uT_lEta4
        uParLepton uPerpLepton WpT_Reco elPhi elEta elEtaSF SET SETUE)



#========================================================================================================================================
## RUN
#========================================================================================================================================

# Definitions

inipath=$WZDIR/../Scripts/MultijetScripts/
doPlotBook=false

while [[ $# -gt 0 ]]; do
  case $1 in
    --inputdir)
      samplepath="$2"
      shift 2
      ;;
    --doPlotBook)
      doPlotBook=true
      shift
      ;;
    *)
      echo "Unknown option: $1"
      echo "Usage: ./run_MJ.sh --inputdir <dir> [--doPlotBook]"
      return 1 2>/dev/null || exit 1
      ;;
  esac
done

if [[ -z "$samplepath" ]]; then
  echo "Error: --inputdir is required"
  echo "Usage: ./run_MJ.sh --inputdir <dir> [--doPlotBook]"
  return 1 2>/dev/null || exit 1
fi

array_ptW=(1000.)				#array_ptW=(15. 20. 30. 1000.)	#only 15/20/30 avaibale, the ut cut in control and fit regions
len_ptW=${#array_ptW[@]}
len_iso=${#array_iso[@]}
len_ch=${#array_ch[@]}
len_dir=${#array_dir[@]}

# Preparation

dir="MultijetResults/Merge"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s#SAMPLEPATH#$samplepath#; " $inipath/Temp/merge_fitInput.sh > $subdir/merge.sh
chmod a+x $subdir/merge.sh

dir="MultijetResults/MJfit"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/; s/CUTTIGHT/($cut_tight)/; s/CUTLOOSE/($cut_loose)/; " $inipath/Temp/fitMJ.sh > $subdir/fitMJ.sh
chmod a+x $subdir/fitMJ.sh

dir="MultijetResults/MJplot"
subdir=./$dir
mkdir -p $subdir
sed -e "s/ARRAYCH/(${array_ch[*]})/; s/ARRAYSQRT/(${array_sqrt[*]})/; s/ARRAYVARE/(${array_var_e[*]})/; s/ARRAYVARMU/(${array_var_mu[*]})/; s/ARRAYPTW/(${array_ptW[*]})/; s/CUTTIGHT/($cut_tight)/; " $inipath/Temp/plotMJ.sh > $subdir/plotMJ.sh
chmod a+x $subdir/plotMJ.sh


# Execution

echo Merging...
cd MultijetResults/Merge; ./merge.sh 2> merge.err | tee merge.log ; cd ..

echo Fitting...
cd MJfit; ./fitMJ.sh 2> fitmj.err | tee fitmj.log ; cd ..

echo Generating Fit Inputs...
cd MJplot; ./plotMJ.sh 2> plotmj.err | tee plotmj.log ; cd ..


# Make summary books

if [ "$doPlotBook" = true ]; then
  echo "Plot book will be generated."
  cp ../MJ_book.tex .
  pdflatex MJ_book.tex .
  cp ../FR_book.tex .
  pdflatex FR_book.tex .
fi


## Done

echo Done.
