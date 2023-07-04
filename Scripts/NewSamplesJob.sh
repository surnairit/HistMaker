#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/RedoEntire2012 --chan Zee --ano 2012 --tree photon --dpdtag p1248 --dataset datamc --arefiles "
BKG=" --outfd /sps/atlas/b/blanchar/RedoEntire2012 --chan Zee --ano 2012 --tree physics --dpdtag p1248 --dataset mc --dataflag ZEE --arefiles  --listpath $WZDIR/JBdVList "
Fd="2012NewSample"
LData=" --mylist listData12v18allOneFile.txt "
LMc=" --mylist listmc12NS_s1586.txt "
TJob=" --ctlim 30000 --vmem 3000 --subjb 5 "
T2Job=" --ctlim 25000 --vmem 2500 --subjb 1 "
NJob=" --ctlim 25000 --vmem 1200 --subjb 1 "
INPUT=""
DOEC=""
COUT=" --files SelectorOutput.root,data12_ref.root,data12_sum.root "

while [ "$#" -gt "0" ]
do
    case $1 in
        --nosub)
            COMMON=$COMMON" --nosub";;
        --input)
            shift && INPUT=$1;;
        *)
            echo "Syntax Error : invalid option "$1 && exit 0;;
    esac
    shift
done

INPUTS=("AutoT" "Unifor" "UniMat" "UniCor" "Linear" "LinMat" "LinCor")
FOUND="no"
for ITER in $INPUTS 
do
    if [[ $INPUT == $ITER ]] ; then
	echo "[93mSelected input level is "$ITER"[0m"
	FOUND="yes"
	break
    fi
done

if [ -z $INPUT ]; then
    echo "Choose the level of analysis to be done: "&&
    echo """==> \"AutoT\": Produce AutoTemplate plots.
==> \"Unifor\": Produce raw data and templates.
==> \"UniMat\": Produce uniformity matrices.
==> \"UniCor\": Produce corrected plots for uniformity. 
==> \"Linear\": Produce linearity data and templates.
==> \"LinMat\": Produce Plots of scale vs pt.
==> \"LinCor\": Produce corrected plots for linearity.
""" 
    exit
fi

###  ============ Run AutoT jobs =============
if [[ $INPUT == "AutoT" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoT.yaml     --flag _data12_AutoT    $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoT.yaml       --flag _mc12_AutoT      $NJob   --files Selector.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "Uniforbkg" ]]; then 
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listData12v18allOneFile0.txt --yaml $Fd/refCFJBdV.yaml --flag _data12_CF $NJob $COUT
    # $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listv18t16r129680s1737r4829p1493tid5001.txt --yaml $Fd/refCFJBdV.yaml --flag _mc5001_CF $NJob $COUT
    # $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listv18t16r129680s1737r4829p1493tid5023.txt --yaml $Fd/refCFJBdV.yaml --flag _mc5023_CF $NJob $COUT
    # $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listv18t16r129680s1737r4829p1493tid4989.txt --yaml $Fd/refCFJBdV.yaml --flag _mc4989_CF $NJob $COUT
    # $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listv18t16r129680s1737r4829p1493tid4967.txt --yaml $Fd/refCFJBdV.yaml --flag _mc4967_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listWWr105985e1576s1499r3658p1344.txt --yaml $Fd/refCFJBdV2.yaml --flag WW_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listWZr105987e1576s1499r3658p1344.txt --yaml $Fd/refCFJBdV2.yaml --flag WZ_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listZZr105986e1576s1499r3658p1344.txt --yaml $Fd/refCFJBdV2.yaml --flag ZZ_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listtthadhadr105204e1305s1469r3542p1344roo.txt --yaml $Fd/refCFJBdV2.yaml --flag tthh_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listttlephadr105200e1193s1469r3542p1344.txt --yaml $Fd/refCFJBdV2.yaml --flag tthl_CF $NJob $COUT
    $DOEC ./BabySitterTest.sh $BKG --autosub  --mylist listttleplepr110001e1576s1499r3658p1344.txt --yaml $Fd/refCFJBdV2.yaml --flag ttll_CF $NJob  $COUT    
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "Unifor" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdata.yaml          --flag _data12_nom      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdata_noRecal.yaml  --flag _data12_noRecal  $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmc.yaml            --flag _mc12_Temp       $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "UnifornoMVA" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdatanoMVA.yaml     --flag _data12_nom_noMVA      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcnoMVA.yaml       --flag _mc12_Temp_noMVA       $TJob   --files mc12_ref.root,mc12_sum.root
fi

# ###  ============ Run Normal jobs ============
# if [[ $INPUT == "UniforBkg" ]]; then 
#     $DOEC ./BabySitterTest.sh $BKG   --yaml $Fd/refbkg.yaml     --flag _mc12_bkg      $NJob   --files data12_ref.root,data12_sum.root,SelectorOutput.root
# fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "UniMVA18" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdata_Rug.yaml     --flag _data12_nom_Rug      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmc_Rug.yaml       --flag _mc12_Temp_Rug       $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "Unitight" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdata_tight.yaml     --flag _data12_nom_tight      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmc_tight.yaml       --flag _mc12_Temp_tight       $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "UnifornoLS" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcnoLS.yaml        --flag _mc12_Temp_noLS  $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "UnifornoSF" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcnoSF.yaml        --flag _mc12_Temp_noSF  $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatanoR.yaml    
    $DOEC cd $HOME/WMassCode/Processing/trunk/
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection.root
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_noRecal.root
    $DOEC cd Scripts/    
fi


###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatSpec" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatanoMVA.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatanoLS.yaml    
    $DOEC cd $HOME/WMassCode/Processing/trunk/
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_noMVA.root
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_noLS.root
    $DOEC cd Scripts/    
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatMVAtight" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatatight.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataMVA18.yaml    
    $DOEC cd $HOME/WMassCode/Processing/trunk/
    #$DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_tight.root
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_Rug.root
    $DOEC cd Scripts/    
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatnoSF" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatanoSF.yaml    
    $DOEC cd $HOME/WMassCode/Processing/trunk/
    $DOEC ln -s $HOME/WMassCode/Plotting/trunk/ScaleResolFit/FinalCorrection_noSF.root
    $DOEC cd Scripts/    
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCor" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataSc.yaml        --flag _data12_ScNom    $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScnoR.yaml     --flag _data12_ScNoR    $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSm.yaml          --flag _mc12_Sm         $NJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmnoR.yaml       --flag _mc12_SmNoR      $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCorComp" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScComp.yaml    --flag _data12_ScComp   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmComp.yaml      --flag _mc12_SmComp     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCorSmWi" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScSmWi.yaml    --flag _data12_ScSmWi   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmSmWi.yaml      --flag _mc12_SmSmWi     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCornoMVA" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScnoMVA.yaml    --flag _data12_ScnoMVA   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmnoMVA.yaml      --flag _mc12_SmnoMVA     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCornoSF" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScnoSF.yaml    --flag _data12_ScnoSF   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmnoSF.yaml      --flag _mc12_SmnoSF     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCortight" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataSctight.yaml    --flag _data12_Sctight   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmtight.yaml      --flag _mc12_Smtight     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCorMVA18" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScRug.yaml    --flag _data12_ScRug   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmRug.yaml      --flag _mc12_SmRug     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCornoLS" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataScnoLS.yaml    --flag _data12_ScnoLS   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSmnoLS.yaml      --flag _mc12_SmnoLS     $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "UniCor60120" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataSc60120.yaml    --flag _data12_Sc60120   $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSm60120.yaml      --flag _mc12_Sm60120     $NJob   --files mc12_ref.root,mc12_sum.root
fi

### ============================================================================================
### ======================================= LINEARITY ==========================================
### ============================================================================================

###  ============ Run Normal jobs ============
if [[ $INPUT == "Linear" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4D.yaml   --flag _data12_4D       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D.yaml     --flag _mc12_4D         $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSum.yaml  --flag _data12_Sum      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum.yaml    --flag _mc12_Sum        $T2Job  --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "LinOneBin" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4D_1b.yaml   --flag _data12_4D_1b       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D_1b.yaml     --flag _mc12_4D_1b         $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSum_1b.yaml  --flag _data12_Sum_1b      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum_1b.yaml    --flag _mc12_Sum_1b        $T2Job  --files mc12_ref.root,mc12_sum.root
fi

###  =========== Produce plots only ==========
if [[ $INPUT == "LinMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2012.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2012.yaml
    $DOEC cd $HOME/WMassCode/Processing/trunk/Scripts/
fi

###  =========== Produce plots only ==========
if [[ $INPUT == "LinMatOneBin" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2012_1b.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2012_1b.yaml
    $DOEC cd $HOME/WMassCode/Processing/trunk/Scripts/
fi

###  ========== Run Corrected jobs ===========
if [[ $INPUT == "LinCor" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataSc4D.yaml      --flag _data12_Sc4D     $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcSm4D.yaml        --flag _mc12_Sm4D       $NJob   --files mc12_ref.root,mc12_sum.root
fi
