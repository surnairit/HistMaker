#!/bin/bash

dir=v20251027_tmarsaul_prod_WmassAnalysis_hadd
chan=WmassAnalysis_wminusmunu_MC_13TeV
var=PDFVar

usage() {
    echo
    echo "Usage $0: [-h] [-d dir] [-c channel] [-v variation]"
    echo
    echo "Example:"
    echo "./validation.sh -d $dir -c $chan -v $var"
    echo
    echo "Allowed variations : MuCalibVar, ElCalibVar, PDFVar, PDF, ElecSF_id, ElecSF_iso, ElecSF_reco, ElecSF_trig, MuonSF_iso, MuonSF_reco, MuonSF_trig, MuonSF_ttva" # to be completed
    echo
    exit 0
}

echo "Starting validation plots for variation: $var in channel: $chan from directory: $dir"
while getopts "hd:c:v:" option; do
    case "$option" in
        h) usage;;
        d) dir=${OPTARG};;
        c) chan=${OPTARG};;
	v) var=${OPTARG};;
    esac
done

rm -rf Validation_${var}
mkdir -p Validation_${var}
cd Validation_${var}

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
    rtag=r10244_r11165
elif [[ $chan =~ "5TeV" ]]; then
    sqrts=5TeV
    rtag=r10243
fi

case $var in
    
    MuCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*CBnom*root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	for aaa in `cat $WZDIR/Scripts/SystLists/mucalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*CBvar*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_variations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Validation/validate_muons.C("plots_muons.tex", "Muon Calibration variations", "'${path}'Selection/ptl_eta_cut0")'
	;;

    ElCalibVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*${rtag}.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	for aaa in `grep 1up $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_upvariations.txt
	done
	for aaa in `grep 1down $WZDIR/Scripts/SystLists/ecalib_sysnames.txt`; do
	    bbb=`find $HISTDIR/histograms/$dir/$chan/$var/*${aaa}*root | grep \/ || echo "Missing"`
	    echo $aaa $bbb >> tmp_dnvariations.txt
	done
	root -b -l -q '$WZDIR/../Plotting/Validation/validate_electrons.C("plots_electrons.tex", "Electron Calibration variations", "'${path}'Selection/ptl_eta_cut0")'
	;;

    PDFVar)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*_var_NoQCD.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	echo OldQCD `find $HISTDIR/histograms/$dir/$chan/$var/*_var_OldQCD.root | grep \/ || echo "Not Found"` > tmp_oldqcd.txt

	# DYTURBO
	for aaa in CT18ANNLO CT18NNLO NNPDF31 NNPDF40 HERAPDF20; do
	    bbb=`cat $WZDIR/Scripts/SystLists/qcd_nominals_DYTURBO_${aaa}_${sqrts}.txt`
	    ccc=`find $HISTDIR/histograms/$dir/$chan/$var/*${bbb}.root | grep \/ || echo "Missing"`
	    echo $bbb $ccc  >  tmp_${aaa}_variations.txt
	    for ddd in `cat $WZDIR/Scripts/SystLists/qcd_sysnames_DYTURBO_${aaa}_${sqrts}.txt`; do
		eee=`find $HISTDIR/histograms/$dir/$chan/$var/*${ddd}.root | grep \/ || echo "Missing"`
		echo $ddd $eee >> tmp_${aaa}_variations.txt
	    done
	done

	# DYTURBO MSHT20 special treatment: separate alphaS and mass variations
	for aaa in MSHT20nnlo; do
	    bbb=`cat $WZDIR/Scripts/SystLists/qcd_nominals_DYTURBO_${aaa}_${sqrts}.txt`
	    ccc=`find $HISTDIR/histograms/$dir/$chan/$var/*${bbb}.root | grep \/ || echo "Missing"`
	    echo $bbb $ccc  >  tmp_${aaa}_ag_variations.txt
	    for ddd in `cat $WZDIR/Scripts/SystLists/qcd_sysnames_DYTURBO_${aaa}_ag_${sqrts}.txt`; do
		eee=`find $HISTDIR/histograms/$dir/$chan/$var/*${ddd}.root | grep \/ || echo "Missing"`
		echo $ddd $eee >> tmp_${aaa}_ag_variations.txt
	    done
	    echo $bbb $ccc  >  tmp_${aaa}_mq_variations.txt
	    for ddd in `cat $WZDIR/Scripts/SystLists/qcd_sysnames_DYTURBO_${aaa}_mq_${sqrts}.txt`; do
		eee=`find $HISTDIR/histograms/$dir/$chan/$var/*${ddd}.root | grep \/ || echo "Missing"`
		echo $ddd $eee >> tmp_${aaa}_mq_variations.txt
	    done
	done

	# SCETLib
	for aaa in CT18NNLO_as_0118 CT18ANNLO_as_0118 MSHT20nnlo_as_smallrange NNPDF40_nnlo_as_01180 NNPDF31_nnlo_as_0118; do
	    bbb=`cat $WZDIR/Scripts/SystLists/qcd_nominals_SCETLIB_${aaa}_${sqrts}.txt`
	    ccc=`find $HISTDIR/histograms/$dir/$chan/$var/*${bbb}.root | grep \/ || echo "Missing"`
	    echo $bbb $ccc  >  tmp_${aaa}_variations.txt
	    for ddd in `cat $WZDIR/Scripts/SystLists/qcd_sysnames_SCETLIB_${aaa}_${sqrts}.txt`; do
		eee=`find $HISTDIR/histograms/$dir/$chan/$var/*${ddd}.root | grep \/ || echo "Missing"`
		echo $ddd $eee >> tmp_${aaa}_variations.txt
	    done
	done

	root -b -l -q '$WZDIR/../Plotting/Validation/plots_qcd.C("'${path}'")'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/autoSlides.C("plots_QCD.tex", "QCD variations", "plotlist.txt")'
	;;
    
    PDF)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*${rtag}.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_pdf.C("'${path}'")'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/autoSlides.C("plots_PDF.tex", "PDF variations", "plotlist.txt")'
	;;

    ElecSF_id | ElecSF_iso | ElecSF_reco | ElecSF_trig)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*${rtag}.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_elsf.C("'${path}'","'${var}'")'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/autoSlides.C("plots_'${var}'.tex", "'${var}' variations", "plotlist.txt")'
	;;

    MuonSF_iso | MuonSF_reco | MuonSF_trig | MuonSF_ttva)
	echo Nominal `find $HISTDIR/histograms/$dir/$chan/$var/*${rtag}.root | grep \/ || echo "Not Found"` > tmp_nominal.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/plots_musf.C("'${path}'","'${var}'")'
	ls */*.pdf > plotlist.txt
	root -b -l -q '$WZDIR/../Plotting/Validation/autoSlides.C("plots_'${var}'.tex", "'${var}' variations", "plotlist.txt")'
	;;
    
    *)
	echo -n "unknown"
	;;

esac

cd -
