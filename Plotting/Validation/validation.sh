#!/bin/bash

dir=v20240620_maarten_prod_WmassAnalysis
chan=WmassAnalysis_wplusmunu_MC_13TeV
var=MuCalibVar

usage() {
    echo
    echo "Usage $0: [-h] [-d dir] [-c channel] [-v variation]"
    echo
    echo "Example:"
    echo "./validation.sh -d $dir -c $chan -v $var"
    echo
    echo "Allowed variations : MuCalibVar, ElCalibVar, .." # to be completed
    echo
    exit 0
}

while getopts "hd:c:v:" option; do
    case "$option" in
        h) usage;;
        d) dir=${OPTARG};;
        c) chan=${OPTARG};;
	v) var=${OPTARG};;
    esac
done

mkdir -p $HISTDIR/histograms/$dir/$chan/Validation_${var};
cd $HISTDIR/histograms/$dir/$chan/Validation_${var}
rm -f tmp_nominal.txt tmp_upvariations.txt tmp_dnvariations.txt tmp_qcdvariations.txt *.pdf

if [[ $chan =~ "wplusmunu" ]]; then
    path=Wplusmunu
    proc=wplus
elif [[ $chan =~ "wplusenu" ]]; then
    path=Wplusenu
    proc=wplus
elif [[ $chan =~ "wminusmunu" ]]; then
    path=Wminusmunu
    proc=wminus
elif [[ $chan =~ "wminusenu" ]]; then
    path=Wminusenu
    proc=wminus
fi

if [[ $chan =~ "13TeV" ]]; then
    sqrts=13TeV
elif [[ $chan =~ "5TeV" ]]; then
    sqrts=5TeV
fi

case $var in
    
    MuCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*CPCalib*root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	for aaa in `grep 1up $WZDIR/Scripts/SystLists/mucalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_upvariations.txt
	done
	for aaa in `grep 1down $WZDIR/Scripts/SystLists/mucalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_dnvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_leptons.C("plots_MCP.tex", "MCP Calibration variations", "${path}Selection/ptl_eta_cut0")'
	;;

    ElCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*CPCalib*root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	for aaa in `grep 1up $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_upvariations.txt
	done
	for aaa in `grep 1down $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_dnvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_leptons.C("plots_EGamma.tex", "EGamma Calibration variations", "${path}Selection/ptl_eta_cut0")'
	;;

    PDFVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*_var_NoQCD.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	echo OldQCD `find $HISTDIR/histograms/$dir/$chan/$var/*_var_OldQCD.root | grep \/ || echo "Not Found"` > tmp_oldqcd.txt
	for aaa in `cat $WZDIR/Scripts/SystLists/qcd_sysnames_${sqrts}.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}.root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_qcdvariations.txt
	done
	for aaa in CT18ANNLO CT18NNLO NNPDF31 NNPDF40; do
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_0118 >  tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_0116 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_0120 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.3_as_0118 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.7_as_0118 >> tmp_${aaa}_variations.txt
	done
	for aaa in HERAPDF20; do
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_118 >  tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_116 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_120 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.3_as_118 >> tmp_${aaa}_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.7_as_118 >> tmp_${aaa}_variations.txt
	done
	for aaa in MSHT20nnlo; do
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118 | grep -v _mem   >  tmp_${aaa}_ag_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_mem9                   >> tmp_${aaa}_ag_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_mem12                  >> tmp_${aaa}_ag_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.3_as_as118                  >> tmp_${aaa}_ag_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.7_as_as118                  >> tmp_${aaa}_ag_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118 | grep -v _mem   >  tmp_${aaa}_mq_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118_mb_mem1          >> tmp_${aaa}_mq_variations.txt    
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118_mb_mem6          >> tmp_${aaa}_mq_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118_mc_mem1          >> tmp_${aaa}_mq_variations.txt
	    grep $aaa tmp_qcdvariations.txt  | grep g1_0.5_as_as118_mc_mem8          >> tmp_${aaa}_mq_variations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_qcd.C("'${path}'")'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/slides_qcd.C("plots_QCD.tex", "QCD variations", "plotlist.txt")'
	;;
    
    *)
	echo -n "unknown"
	;;

esac

cd -

