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

mkdir -p $HISTDIR/histograms/$dir/$chan/Diagnostics; cd $HISTDIR/histograms/$dir/$chan/Diagnostics
rm -f tmp_nominal.txt tmp_upvariations.txt tmp_dnvariations.txt

case $var in
    
    MuCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*CPCalib*root | grep \/ || echo "Not Found"` > tmp_nominal.txt |
	for aaa in `grep 1up $WZDIR/Scripts/SystLists/mucalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_upvariations.txt
	done
	for aaa in `grep 1down $WZDIR/Scripts/SystLists/mucalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_dnvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/plots_leptons.C("plots_MCP.tex", "MCP Calibration variations", "WplusmunuSelection/ptl_eta_cut0")'
	;;

    ElCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*CPCalib*root | grep \/ || echo "Not Found"` > tmp_nominal.txt |
	for aaa in `grep 1up $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_upvariations.txt
	done
	for aaa in `grep 1down $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_dnvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Diagnostics/plots_leptons.C("plots_EGamma.tex", "EGamma Calibration variations", "WplusenuSelection/ptl_eta_cut0")'
	;;

    *)
	echo -n "unknown"
	;;

esac

cd -


