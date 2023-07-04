#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/2011_TwoSample --chan Zee --ano 2011 --tree calibTree --dpdtag p1248 --dataset datamc --arefiles "
Fd="2011_TwoSample"
LData=" --mylist listData11v19_2.txt "
LData2=" --mylist Data11v19_2_Complete.txt "
LMc=" --mylist listmc11_v19_2_DiLepton.txt "
LMcE=" --mylist listmc11_v19_2_ExactlyOneLepton.txt "
LEW=" --mylist listWWr105985e1576s1499r3658p1344.txt,listWZr105987e1576s1499r3658p1344.txt,listZZr105986e1576s1499r3658p1344.txt,listtthadhadr105204e1305s1469r3542p1344.txt,listttlephadr105200e1193s1469r3542p1344.txt,listttleplepr110001e1576s1499r3658p1344.txt"
TJob=" --ctlim 30000 --vmem 3500 --subjb 5 "
T2Job=" --ctlim 25000 --vmem 2500 --subjb 1 "
NJob=" --ctlim 25000 --vmem 1800 --subjb 1 "
INPUT=""
DOEC=""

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

###  ============ Run AutoT jobs =============
if [[ $INPUT == "AutoT" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoT.yaml     --flag _data11_AutoT   $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoT.yaml       --flag _mc11_AutoT       $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcAutoT.yaml       --flag _mc11E_AutoT      $NJob   --files Selector.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifor" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData2   --yaml $Fd/refdata.yaml      --flag _data11_nom      $NJob   --files data11_ref.root,data11_sum.root
#$DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml      --flag _data11_nom      $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc.yaml        --flag _mc11_Temp       $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc.yaml        --flag _mc11E_Temp      $TJob   --files mc11_ref.root,mc11_sum.root
    #$DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewCalib.yaml       --flag _ewbkg              $NJob   --files mc11_ref.root,mc11_sum.root

    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcClos.yaml        --flag _mc11_TempClos       $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcClos.yaml        --flag _mc11E_TempClos      $TJob   --files mc11_ref.root,mc11_sum.root

#    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml      --flag _data11_NareiUp      $NJob   --files data11_ref.root,data11_sum.root
    #$DOEC ./BabySitterTest.sh $COMMON $LData2   --yaml $Fd/refdataScNarei.yaml      --flag _data11_NareiClos      $NJob   --files data11_ref.root,data11_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniforClos" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc_1D.yaml        --flag _mc11_Temp_1D       $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc_1D.yaml        --flag _mc11E_Temp_1D      $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc_Sm1D.yaml      --flag _mc11_Temp_Sm1D     $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc_Sm1D.yaml      --flag _mc11E_Temp_Sm1D    $NJob   --files mc11_ref.root,mc11_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "fitClos" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataClos.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCor_1D.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCor_Sm1D.yaml        ##### NOMINAL
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNomNarei.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNomNareiClos.yaml        ##### NOMINAL
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdata2Nom.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNomTest.yaml        ##### NOMINAL
fi

# ###  ============ Run Normal jobs and variations ============
# if [[ $INPUT == "UniSyst" ]]; then 
    
    
# fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniCor" ]]; then 
    ##### NOMINAL
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScOff.yaml   --flag _data11_ScOff        $Njob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSm.yaml     --flag _mc11_Sm        $Njob   --files mc11_ref.root,mc11_sum.root    
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSm.yaml     --flag _mc11E_Sm       $Njob   --files mc11_ref.root,mc11_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc.yaml   --flag _data11_Sc        $Njob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData2  --yaml $Fd/refdataSc.yaml   --flag _data11_2_Sc      $Njob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSm.yaml     --flag _mc11_Sm        $Njob   --files mc11_ref.root,mc11_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSm.yaml     --flag _mc11E_Sm       $Njob   --files mc11_ref.root,mc11_sum.root    
    # $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewSm.yaml     --flag _ewbkg            $NJob   --files mc11_ref.root,mc11_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniCorLarge" ]]; then 
    ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScLarge.yaml   --flag _data11_ScLarge      $Njob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmLarge.yaml     --flag _mc11_SmLarge        $Njob   --files mc11_ref.root,mc11_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmLarge.yaml     --flag _mc11E_SmLarge       $Njob   --files mc11_ref.root,mc11_sum.root  
    #$DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewSmLarge.yaml     --flag _ewbkg_SmLarge       $NJob   --files mc11_ref.root,mc11_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatCor" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCor.yaml        ##### NOMINAL
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCorSm.yaml        ##### NOMINAL
fi

if [[ $INPUT == "mcasData" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData.yaml          --flag _mc11Da          $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData_noMVA.yaml    --flag _mc11Da_noMVA    $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasDataSm.yaml        --flag _mc11DaSm        $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData_noMVASm.yaml  --flag _mc11DaSm_noMVA  $TJob   --files mc11_ref.root,mc11_sum.root

fi

### ============================================================================================
### ======================================= LINEARITY ==========================================
### ============================================================================================

###  ============ Run Normal jobs ============
if [[ $INPUT == "Linear" ]]; then 
    # $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4D.yaml   --flag _data11_4D       $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D.yaml     --flag _mc11_4D         $T2Job  --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetapt4D.yaml     --flag _mc11E_4D        $T2Job  --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSum.yaml  --flag _data11_Sum      $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum.yaml    --flag _mc11_Sum        $T2Job  --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetaptSum.yaml    --flag _mc11E_Sum       $T2Job  --files mc11_ref.root,mc11_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LData2  --yaml $Fd/refdataetapt4D.yaml   --flag _data11_4D       $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData2  --yaml $Fd/refdataetaptSum.yaml  --flag _data11_Sum      $NJob   --files data11_ref.root,data11_sum.root
fi

###  =========== Produce plots only ==========
if [[ $INPUT == "LinMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2011.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2011.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2011_2.yaml
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2011_2.yaml
    $DOEC cd $HOME/WMassCode/Processing/trunk/Scripts/
fi
