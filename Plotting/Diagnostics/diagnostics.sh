#!/bin/bash

dir=v20240620_maarten_prod_WmassAnalysis
chan=WmassAnalysis_wplusmunu_MC_13TeV
var=MuCalibVar

usage() {
    echo
    echo "Usage $0: [-h] [-d dir] [-c channel] [-v variation]"
    echo
    echo "Example:"
    echo "./diagnostics.sh -d $dir -c $chan -v $var"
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

mkdir -p $HISTDIR/histograms/$dir/$chan/Diagnostics_${var}; cd $HISTDIR/histograms/$dir/$chan/Diagnostics_${var}
rm -f tmp_nominal.txt tmp_upvariations.txt tmp_dnvariations.txt tmp_qcdvariations.txt *.pdf

if [[ $chan =~ "wplusmunu" ]]; then
    path=WplusmunuSelection
    proc=wplus
elif [[ $chan =~ "wplusenu" ]]; then
    path=WplusenuSelection
    proc=wplus
elif [[ $chan =~ "wminusmunu" ]]; then
    path=WminusmunuSelection
    proc=wminus
elif [[ $chan =~ "wminusenu" ]]; then
    path=WminusenuSelection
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
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/plots_leptons.C("plots_MCP.tex", "MCP Calibration variations", "${path}/ptl_eta_cut0")'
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
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/plots_leptons.C("plots_EGamma.tex", "EGamma Calibration variations", "${path}/ptl_eta_cut0")'
	;;

#    PDFVar)
    PDFVar2)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*_var_.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	for aaa in `cat $WZDIR/Scripts/SystLists/qcd_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}.root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_qcdvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/plots_qcd.C'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/slides_qcd.C("plots_QCD.tex", "QCD variations", "plotlist.txt")'
	;;
    
    *)
	echo -n "unknown"
	;;

esac

cd -

