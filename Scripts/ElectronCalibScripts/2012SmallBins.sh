#! /bin/sh 

### ============================================================================================
### ====================================== UNIFORMITY ==========================================
### ============================================================================================

COMMON=" --outfd /sps/atlas/b/blanchar/SmallBinsTwoSampleReprA --chan Zee --ano 2012 --tree photon --dpdtag p1248 --dataset datamc --arefiles "
Fd="2012SmallBins"
LData=" --mylist listData12v18allOneFile_ReprA.txt "
LMc=" --mylist listmc12NS_s1586_JBdV.txt "
LMcE=" --mylist ExactlyOne_s1741.list "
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
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoT.yaml     --flag _data12_AutoT    $NJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoT.yaml       --flag _mc12_AutoT      $NJob   --files Selector.root
fi

###  ============ Run AutoT jobs =============
if [[ $INPUT == "AutoTfbrem" ]]; then 
    $DOEC ./BabySitterTest.sh $COMMON $LData  --yaml $Fd/refdataAutoTfbrem.yaml     --flag _data12_fbremAutoT    $TJob   --files Selector.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc    --yaml $Fd/refmcAutoTfbrem.yaml       --flag _mc12_fbremAutoT      $TJob   --files Selector.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifor" ]]; then 
    # ##### NOMINAL
    # $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdata.yaml     --flag _data12_nom    $NJob   --files data12_ref.root,data12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmc.yaml       --flag _mc12_Temp     $TJob   --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmc.yaml       --flag _mc12E_Temp    $TJob   --files mc12_ref.root,mc12_sum.root

    # $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcLarge.yaml       --flag _mc12Larg_Temp     $TJob   --files mc12_ref.root,mc12_sum.root
    # $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcLarge.yaml       --flag _mc12ELarg_Temp    $TJob   --files mc12_ref.root,mc12_sum.root

    $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refew.yaml       --flag _ewbkg         $NJob   --files mc12_ref.root,mc12_sum.root
fi


###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Unifbrem" ]]; then 
    # ##### NOMINAL
    $DOEC ./BabySitterTest.sh $COMMON $LData   --yaml $Fd/refdatafbrem.yaml     --flag _data12_fbrem       $NJob   --files data12_ref.root,data12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcfbrem.yaml       --flag _mc12fbrem_Temp     $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcfbrem.yaml       --flag _mc12Efbrem_Temp    $TJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Run Normal jobs and variations ============
if [[ $INPUT == "Uniclos" ]]; then 

    $DOEC ./BabySitterTest.sh $COMMON $LMc     --yaml $Fd/refmcClos.yaml       --flag _mc12Clos_Temp     $TJob   --files mc12_ref.root,mc12_sum.root
    $DOEC ./BabySitterTest.sh $COMMON $LMcE    --yaml $Fd/refmcClos.yaml       --flag _mc12EClos_Temp    $TJob   --files mc12_ref.root,mc12_sum.root

    # $DOEC ./BabySitterTest.sh $COMMON $LEW     --yaml $Fd/refew.yaml       --flag _ewbkg         $NJob   --files mc12_ref.root,mc12_sum.root
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMat" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataNom.yaml        ##### NOMINALFC
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatEW" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataEWSUB.yaml        ##### NOMINALFC
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatclos" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitmcClos.yaml        ##### NOMINALFC
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatfbrem" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdatafbrem.yaml        ##### NOMINALFC
fi

###  ============ Produce matrices ===========
if [[ $INPUT == "UniMatMeWi" ]]; then
    $DOEC cd $HOME/WMassCode/Plotting/trunk/ScaleResolFit/
    $DOEC ./bin/runFit -yaml $HOME/WMassCode/Processing/trunk/$Fd/fitdataMeWi.yaml        ##### NOMINALFC
fi