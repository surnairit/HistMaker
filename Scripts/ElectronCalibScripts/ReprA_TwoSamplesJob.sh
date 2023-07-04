#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/TwoSample_ReprA --chan Zee --ano 2012 --tree photon --dpdtag p1248 --dataset datamc --arefiles "
Fd="TwoSamplesReprA"
LData=" --mylist listData12v18allOneFile_ReprA.txt "
LMc=" --mylist listmc12NS_s1586_JBdV.txt "
LMcE=" --mylist ExactlyOne.list "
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

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml        ##### NOMINALFC
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatCor" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCor.yaml        ##### NOMINALFC
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCorSm.yaml        ##### NOMINALFC
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniCorLarge" ]]; then 
    ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScLarge.yaml   --flag _data12_ScLarge      $Njob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmLarge.yaml     --flag _mc12_SmLarge        $Njob   --files mc12_ref.root,mc12_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmLarge.yaml     --flag _mc12E_SmLarge       $Njob   --files mc12_ref.root,mc12_sum.root  
    $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewSmLarge.yaml     --flag _ewbkg_SmLarge       $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniCor" ]]; then 
    ##### NOMINAL
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc0.yaml   --flag _data12_Sc0      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc1.yaml   --flag _data12_Sc1      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc2.yaml   --flag _data12_Sc2      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc3.yaml   --flag _data12_Sc3      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc4.yaml   --flag _data12_Sc4      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc5.yaml   --flag _data12_Sc5      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc6.yaml   --flag _data12_Sc6      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc7.yaml   --flag _data12_Sc7      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc8.yaml   --flag _data12_Sc8      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc9.yaml   --flag _data12_Sc9      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc10.yaml   --flag _data12_Sc10      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc11.yaml   --flag _data12_Sc11      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc12.yaml   --flag _data12_Sc12      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc13.yaml   --flag _data12_Sc13      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc14.yaml   --flag _data12_Sc14      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc15.yaml   --flag _data12_Sc15      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc16.yaml   --flag _data12_Sc16      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc17.yaml   --flag _data12_Sc17      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc18.yaml   --flag _data12_Sc18      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc19.yaml   --flag _data12_Sc19      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc20.yaml   --flag _data12_Sc20      $Njob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSm.yaml     --flag _mc12_SmFC        $Njob   --files mc12_ref.root,mc12_sum.root    
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSm.yaml     --flag _mc12E_SmFC       $Njob   --files mc12_ref.root,mc12_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewSm.yaml     --flag _ewbkg            $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniSyst" ]]; then 

    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystLArCalibUp.yaml         --flag _mc12_SystLArCalibUp        $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystLArCalibUp.yaml         --flag _mc12E_SystLArCalibUp       $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystLArUnconvCalibUp.yaml   --flag _mc12_SystLArUnconvCalibUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystLArUnconvCalibUp.yaml   --flag _mc12E_SystLArUnconvCalibUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystLArElecCalibUp.yaml     --flag _mc12_SystLArElecCalibUp    $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystLArElecCalibUp.yaml     --flag _mc12E_SystLArElecCalibUp   $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystLArElecUnconvUp.yaml    --flag _mc12_SystLArElecUnconvUp   $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystLArElecUnconvUp.yaml    --flag _mc12E_SystLArElecUnconvUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystG4Up.yaml               --flag _mc12_SystG4Up              $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystG4Up.yaml               --flag _mc12E_SystG4Up             $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystPSUp.yaml               --flag _mc12_SystPSUp              $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystPSUp.yaml               --flag _mc12E_SystPSUp             $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystS12Up.yaml              --flag _mc12_SystS12Up             $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystS12Up.yaml              --flag _mc12E_SystS12Up            $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystMatIDUp.yaml            --flag _mc12_SystMatIDUp           $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystMatIDUp.yaml            --flag _mc12E_SystMatIDUp          $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystMatCryoUp.yaml          --flag _mc12_SystMatCryoUp         $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystMatCryoUp.yaml          --flag _mc12E_SystMatCryoUp        $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystMatCaloUp.yaml          --flag _mc12_SystMatCaloUp         $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystMatCaloUp.yaml          --flag _mc12E_SystMatCaloUp        $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystGainUp.yaml             --flag _mc12_SystGainUp            $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystGainUp.yaml             --flag _mc12E_SystGainUp           $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystNominal.yaml            --flag _mc12_SystNominal           $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystNominal.yaml            --flag _mc12E_SystNominal          $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystNone.yaml               --flag _mc12_SystNone              $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystNone.yaml               --flag _mc12E_SystNone             $NJob --files mc12_ref.root,mc12_sum.root   

    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmSamplingTermUp.yaml --flag _mc12_SystSmSamplingTermUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmSamplingTermUp.yaml --flag _mc12E_SystSmSamplingTermUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmMaterialIDUp.yaml --flag _mc12_SystSmMaterialIDUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmMaterialIDUp.yaml --flag _mc12E_SystSmMaterialIDUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmMaterialCaloUp.yaml --flag _mc12_SystSmMaterialCaloUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmMaterialCaloUp.yaml --flag _mc12E_SystSmMaterialCaloUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmMaterialCryoUp.yaml --flag _mc12_SystSmMaterialCryoUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmMaterialCryoUp.yaml --flag _mc12E_SystSmMaterialCryoUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmMaterialGapUp.yaml --flag _mc12_SystSmMaterialGapUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmMaterialGapUp.yaml --flag _mc12E_SystSmMaterialGapUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmPileUpUp.yaml --flag _mc12_SystSmPileUpUp  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmPileUpUp.yaml --flag _mc12E_SystSmPileUpUp $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmLastResolutionVariation.yaml --flag _mc12_SystSmLastResolutionVariation  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmLastResolutionVariation.yaml --flag _mc12E_SystSmLastResolutionVariation $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmNominal.yaml --flag _mc12_SystSmNominal  $NJob --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmNominal.yaml --flag _mc12E_SystSmNominal $NJob --files mc12_ref.root,mc12_sum.root
    
    $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystZeeAllUp.yaml --flag _mc12_SystZeeAllUp $NJob --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystZeeAllUp.yaml --flag _mc12E_SystZeeAllUp $NJob --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc  --yaml $Fd/refmcSystSmZSmearingUp.yaml --flag _mc12_SystSmZSmearingUp  $NJob --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE --yaml $Fd/refmcSystSmZSmearingUp.yaml --flag _mc12E_SystSmZSmearingUp $NJob --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifor" ]]; then 
    # ##### NOMINAL
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml          --flag _data12_nom         $NJob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcCalib.yaml       --flag _mc12_TempCalib     $TJob   --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcCalib.yaml       --flag _mc12E_TempCalib    $TJob   --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refewCalib.yaml       --flag _ewbkg              $NJob   --files mc12_ref.root,mc12_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc_Sm_1D.yaml       --flag _mc12_Temp_Sm_1D     $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc_Sm_1D.yaml       --flag _mc12E_Temp_Sm_1D    $TJob   --files mc12_ref.root,mc12_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc_1D.yaml       --flag _mc12_Temp_1D     $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc_1D.yaml       --flag _mc12E_Temp_1D    $TJob   --files mc12_ref.root,mc12_sum.root

fi

if [[ $INPUT == "mcasData" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData.yaml          --flag _mc12Da          $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData_noMVA.yaml    --flag _mc12Da_noMVA    $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasDataSm.yaml        --flag _mc12DaSm        $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc   --yaml $Fd/refmcasData_noMVASm.yaml  --flag _mc12DaSm_noMVA  $TJob   --files mc12_ref.root,mc12_sum.root

fi

if [[ $INPUT == "Uniphi" ]]; then 
    # ##### PhiAll
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScPhiAll.yaml  --flag _data12_phiall       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmPhiAll.yaml    --flag _mc12_Temp_phiall    $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmPhiAll.yaml    --flag _mc12E_Temp_phiall   $TJob   --files mc12_ref.root,mc12_sum.root

    # ##### Phicentral
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScPhicentral.yaml  --flag _data12_phicentral       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmPhicentral.yaml    --flag _mc12_Temp_phicentral    $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmPhicentral.yaml    --flag _mc12E_Temp_phicentral   $TJob   --files mc12_ref.root,mc12_sum.root

    # ##### Phitransition
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScPhitransition.yaml  --flag _data12_phitransition       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmPhitransition.yaml    --flag _mc12_Temp_phitransition    $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmPhitransition.yaml    --flag _mc12E_Temp_phitransition   $TJob   --files mc12_ref.root,mc12_sum.root

    # ##### Phiendcap
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataScPhiendcap.yaml  --flag _data12_phiendcap       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSmPhiendcap.yaml    --flag _mc12_Temp_phiendcap    $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSmPhiendcap.yaml    --flag _mc12E_Temp_phiendcap   $TJob   --files mc12_ref.root,mc12_sum.root
fi

if [[ $INPUT == "fitphi" ]]; then 
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataScPhiall.yaml        ##### NOMINALFC
fi
### ============================================================================================
### ======================================= LINEARITY ==========================================
### ============================================================================================

###  ============ Run Normal jobs ============
if [[ $INPUT == "Linear" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4D.yaml   --flag _data12_4D       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D.yaml     --flag _mc12_4D         $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetapt4D.yaml     --flag _mc12E_4D        $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSum.yaml  --flag _data12_Sum      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum.yaml    --flag _mc12_Sum        $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetaptSum.yaml    --flag _mc12E_Sum       $T2Job  --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "LinearMore" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4DMore.yaml   --flag _data12_4DMore       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4DMore.yaml     --flag _mc12_4DMore         $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetapt4DMore.yaml     --flag _mc12E_4DMore        $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSumMore.yaml  --flag _data12_SumMore      $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSumMore.yaml    --flag _mc12_SumMore        $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetaptSumMore.yaml    --flag _mc12E_SumMore       $T2Job  --files mc12_ref.root,mc12_sum.root
 
    # $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4DMorenoGain.yaml   --flag _data12_4DMorenoGain       $NJob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSumMorenoGain.yaml  --flag _data12_SumMorenoGain      $NJob   --files data12_ref.root,data12_sum.root
fi

###  ============ Run Normal jobs ============
if [[ $INPUT == "LinearTest" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LMc4   --yaml $Fd/refmcetapt4D_psd.yaml       --flag _psd12_4D       $NJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D_Closure.yaml   --flag _mc12_4D_clo    $T2Job  --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc4   --yaml $Fd/refmcetaptSum_psd.yaml      --flag _psd12_Sum      $NJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum_Closure.yaml  --flag _mc12_Sum_clo   $T2Job  --files mc12_ref.root,mc12_sum.root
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
if [[ $INPUT == "LinMatMore" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmatMore_2012.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptMore_2012.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmatMore_2012_noGain.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptMore_2012_noGain.yaml
    $DOEC cd $HOME/WMassCode/Processing/trunk/Scripts/
fi

###  =========== Produce plots only ==========
if [[ $INPUT == "LinMatPhoMore" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmatPhoMore_2012.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptPhoMore_2012.yaml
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
