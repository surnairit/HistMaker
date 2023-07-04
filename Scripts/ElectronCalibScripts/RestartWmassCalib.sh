#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/RestartWmassCalib --chan Zee --ano 2011 --tree calibTree --dpdtag p1248 --dataset datamc --arefiles "
Fd="RestartWmassCalib"
LData=" --mylist Data11v19_2_Complete.txt "
LDataInc=" --mylist listData11v19_2.txt "
LMc=" --mylist mc11.129680.v19_2_DiLepton.txt "
LMcE=" --mylist mc11.129685.v19_2_ExactlyOneLepton.txt "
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
    # $DOEC ./BabySitterTest.sh $COMMON $LData    --yaml $Fd/refdataAutoT.yaml     --flag _data11_AutoT      $NJob   --files Selector.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData    --yaml $Fd/refdataAutoT1per.yaml --flag _data11_1perAutoT  $NJob   --files Selector.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc      --yaml $Fd/refmcAutoT.yaml       --flag _mc11_AutoT        $NJob   --files Selector.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE     --yaml $Fd/refmcAutoT.yaml       --flag _mc11E_AutoT       $NJob   --files Selector.root

    $DOEC ./BabySitterTest.sh $COMMON $LData    --yaml $Fd/refdataAutoT1per.yaml --flag _data11_3perAutoT  $NJob   --files Selector.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifor" ]]; then 
    ##### NOMINAL
    ###    Started on the the 10/07
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml      --flag _data11_nom         $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata1per.yaml  --flag _data11_1pernom     $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdatamed.yaml      --flag _data11_med      $NJob   --files data11_ref.root,data11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata1permed.yaml  --flag _data11_1permed  $NJob   --files data11_ref.root,data11_sum.root
    
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc.yaml        --flag _mc11_Temp       $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc.yaml        --flag _mc11E_Temp      $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc1per.yaml    --flag _mc11_1perTemp   $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc1per.yaml    --flag _mc11E_1perTemp  $TJob   --files mc11_ref.root,mc11_sum.root

    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcmed.yaml        --flag _mc11_medTemp       $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcmed.yaml        --flag _mc11E_medTemp      $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc1permed.yaml    --flag _mc11_1permedTemp   $TJob   --files mc11_ref.root,mc11_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc1permed.yaml    --flag _mc11E_1permedTemp  $TJob   --files mc11_ref.root,mc11_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata3per.yaml  --flag _data11_3pernom     $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata3permed.yaml  --flag _data11_3permed  $NJob   --files data11_ref.root,data11_sum.root
    
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc3per.yaml    --flag _mc11_3perTemp   $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc3per.yaml    --flag _mc11E_3perTemp  $TJob   --files mc11_ref.root,mc11_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc3permed.yaml    --flag _mc11_3permedTemp   $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc3permed.yaml    --flag _mc11E_3permedTemp  $TJob   --files mc11_ref.root,mc11_sum.root

fi


###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniResClos" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc10per.yaml        --flag _mc11PsD_10per       $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc20per.yaml        --flag _mc11PsD_20per       $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc30per.yaml        --flag _mc11PsD_30per       $NJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc1per_psd.yaml         --flag _mc11PsD_1per        $NJob   --files mc11_ref.root,mc11_sum.root
fi


###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatamed.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdata1per.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatamed1per.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdata3per.yaml
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatamed3per.yaml

    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitpsd1per.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitpsd10per.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitpsd20per.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitpsd30per.yaml

fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniCor" ]]; then 
    ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataSc.yaml   --flag _data11_Sc      $Njob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcSm.yaml     --flag _mc11_Sm        $Njob   --files mc11_ref.root,mc11_sum.root    
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcSm.yaml     --flag _mc11E_Sm       $Njob   --files mc11_ref.root,mc11_sum.root    
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatCor" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataCor.yaml        ##### NOMINAL
fi

###################################################################################
###################################################################################
###################################################################################
###################################################################################

###  ============ Run Normal jobs ============
if [[ $INPUT == "Linear" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetapt4D.yaml   --flag _data11_4D       $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetapt4D.yaml     --flag _mc11_4D         $T2Job  --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetapt4D.yaml     --flag _mc11E_4D        $T2Job  --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataetaptSum.yaml  --flag _data11_Sum      $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcetaptSum.yaml    --flag _mc11_Sum        $T2Job  --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE   --yaml $Fd/refmcetaptSum.yaml    --flag _mc11E_Sum       $T2Job  --files mc11_ref.root,mc11_sum.root
fi

###  =========== Produce plots only ==========
if [[ $INPUT == "LinMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2011.yamUmnR85Zq
l
    # $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2011.yaml
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etaptmat_2011_2.yaml
    #$DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fit_etapt_2011_2.yaml
    $DOEC cd $HOME/WMassCode/Processing/trunk/Scripts/
fi
