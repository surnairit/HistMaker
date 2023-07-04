#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/2011SmallBins --chan Zee --ano 2011 --tree calibTree --dpdtag p1248 --dataset datamc --arefiles "
Fd="2011SmallBins"
LData=" --mylist Data11v19_2_Complete.txt "
LMc=" --mylist mc11.129680.v19_2_DiLepton.txt "
LMcE=" --mylist mc11.129685.v19_2_ExactlyOneLepton.txt "
TJob=" --ctlim 30000 --vmem 3500 --subjb 5 "
T2Job=" --ctlim 25000 --vmem 2500 --subjb 3 "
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
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoT.yaml     --flag _data12_AutoT    $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoT.yaml       --flag _mc12_AutoT      $T2Job   --files Selector.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifor" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml     --flag _data11_nom    $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc.yaml       --flag _mc11_Temp     $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc.yaml       --flag _mc11E_Temp    $TJob   --files mc11_ref.root,mc11_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml        ##### NOMINALFC
fi

###  ============ Run AutoT jobs =============
if [[ $INPUT == "AutoTMed" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoTMed.yaml     --flag _data11Med_AutoT    $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoTMed.yaml       --flag _mc11Med_AutoT      $T2Job  --files Selector.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "UniforMed" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdataMed.yaml     --flag _data11Med_nom    $NJob   --files data11_ref.root,data11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcMed.yaml       --flag _mc11Med_Temp     $TJob   --files mc11_ref.root,mc11_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcMed.yaml       --flag _mc11MedE_Temp    $TJob   --files mc11_ref.root,mc11_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatMed" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNomMed.yaml        ##### NOMINALFC
fi

