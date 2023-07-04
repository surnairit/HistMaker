#! /bin/sh 

# =========================================================================
# Job submission code for MW framework based at Lyon (CCALI)
# All possible options detailled below (splitted by functionality)
# General explanation given along with CHECK option
# Questions: jean-baptiste.blanchard@cern.ch / nenad.vranjes@cern.ch
# =========================================================================

# =========================================================================
# Option that can be change in the following lines (or by command line)
# =========================================================================

OPTFILE="" #Superseeding option: putting a file that contain almost all variable. $WZDIR is used as starting point

YEAR="2011"                                    # 2011 or 2012 
DPDTAG="p1731"                                 # p833 (only for 2011), p1035 (only for mc11 WZ), p1248 
CHANNEL="Wenu"                                  # Wmunu, Wenu, Zmumu, Zee, JPsimumu, JPsiee
DFLAG="WENU"                                    # WMUNU, WEE, ZMUMU, ZEE, DYMUMU, DYEE
MCFLAG="LIGHT"                                 # for mc11: WZ, WENU, LIGHT;  mc12: LIGHT
MCTYPE="powheg"                              # mc11: powheg, pythia, mcatnlo, alpgen, sherpa, all; mc12: powheg, alpgen, sherpa
YAML=$WZDIR"/Stable/WenuControlPlots/wenuanalysis.yaml" # Path to the yaml file that you want to use
#YAML=$WZDIR"/Stable/Yaml/zeeanalysis.yaml" # Path to the yaml file that you want to use
#YAML=$WZDIR"/CorrectionChange/zeeanalysis_tight.yaml" # Path to the yaml file that you want to use
#YAML=$WZDIR"/2011_TwoSample/refdataetapt4D.yaml"             # Path to the yaml file that you want to use
LPATH=$WZDIR"/Lists/Lyon_xrootd"                      # Path to the folder that contain lists
DATASET="data"                               # What file to run on: data (meaning only data), mc, datamc (both data and mc)
#OUTFD="/sps/atlas/b/blanchar/MC11DWenuWmassCalib/"   # If the folder does not exist, it'll be created. Careful, log and root tuple will be stored there. Check available disk space !!
OUTFD="/sps/atlas/a/adimitri/Test/"   
CODE=$WZDIR                                    # Path to the place the code is stored
#MYLIST="data11_7TeV_physics_Muons_NTUP_SMZMUMU_p1248.list"
MYLIST="NO"
#MYLIST="mc11_7TeV.147406.PowhegPythia8_AZNLO_Zee.digit.NTUP_SMLIGHT.e2959_s1786_s1787_r5567_r4982_p1731.list"
#MYLIST="mc11_7TeV.147400.PowhegPythia8_AZNLO_Wplusenu.digit.NTUP_SMLIGHT.e2959_s1786_s1787_r5567_r4982_p1731.list,mc11_7TeV.147403.PowhegPythia8_AZNLO_Wminenu.digit.NTUP_SMLIGHT.e2959_s1786_s1787_r5567_r4982_p1731.list"
#MYLIST="mc11_7TeV.147412.PowhegPythia8_AZNLO_Wplustaunu_LeptonFilter.digit.NTUP_SMLIGHT.e2959_s1786_s1787_r5567_r4982_p1731.list,mc11_7TeV.147415.PowhegPythia8_AZNLO_Wmintaunu_LeptonFilter.digit.NTUP_SMLIGHT.e2959_s1786_s1787_r5567_r4982_p1731.list"
#MYLIST="mc11_7TeV.108304.PowHegZmuPythia.merge.NTUP_SMLIGHT.e825_s1372_s1370_r3043_r2993_p1248_2.list"
#MYLIST="JPsimumu_LIGHT_FSR7.list"
#MYLIST="Zmumu_Pythia_MCPsD.txt"                # If you do not want to use just put "NO" (if using a list of files see AREFILES option)
#MYLIST="Zmumu_allsample_p1248.txt"            # If you do not want to use just put "NO" (if using a list of files see AREFILES option)
#MYLIST="listmc12v18_s1586_C.txt"              # if you do not want to use just put "NO"
#MYLIST="Zee_PowHeg_mc12_LIGHT.list"           # if you do not want to use just put "NO"
#MYLIST="listData12v18allOneFile.txt"          # if you do not want to use just put "NO"
FLAG="_Wenu"                # Flag added to all config and output file names (with creation date) Needed for babysitting and concatenating files 
TREE="physics"                                 # Name of the tree to be read
FILES="SelectorOutput.root"        # Files to be kept at the end. If more than one, separate name with a coma and no blank
#FILES="data12_ref_etapt.root,data12_sum_etapt.root,SelectorOutput.root"      # Files to be kept at the end. If more than one, separate name with a coma and no blank
CTLIM="25000"                                  # CPU time limit (this is large for normal jobs)
VMEM="3000"                                    # Virtual memory limit (this is large for normal job). To be sure, test mem consumption via top interactively before submitting
SUBJB="5"                                     # Number of Subjobs (usually==1, unless doing very long job like escale/resol/mass template production)


# =========================================================================
# Option that should only be changed by command line (NOT IN THIS SCRIPT)
# =========================================================================
AREFILES="no"                                  # Is a list of files or a list of path to dcap ? (DONT CHANGE IT HERE, USE ONLY --arefiles OPTION)
NOSUB=""                                       # Only creates the submission files but don't submit it yet. Recommended to check manually what's ongoing. (DONT CHANGE IT HERE, USE ONLY --nosub OPTION)
PERCON="false"                                 # Use concatenation per period for data. Else will do one single file. (DONT CHANGE IT HERE, USE ONLY --percon OPTION)
AUTOSUB=""                                     # Submit the job but dont babysit. Usefull to resubmit many babysitters (see CHECK). (DONT CHANGE IT HERE, USE ONLY --autosub OPTION)

# =========================================================================
# Other interesting option (do -h to get description DONT CHANGE ANYTHING)
# =========================================================================
# Every Submetter is created with NAME_remaining.txt and NAME_retriedlist.txt if babysitter has submitted at least once. In the former there is a list of jobid and job-output file. The latter lists the jobs retried. If a job has been retried more than twice, the babysitter stops and send you a mail to complain. 
# In case you want to check an already done submetter (if a bug has been found for instance), you should get rid of previous round of tuple (copy them somewhere if you want, or relete them if useless) and delete the NAME_remaining.txt and NAME_retriedlist.txt. Use python RegenerateRemainingList.py to get fresh new NAME_remaining.txt and use check option.
CHECK=""; TOBECHECK=""                         # Check option to relaunch an already started job (or not started but produced with --nosub option)
STANDCONCAT=""                                 # Launch the concatenation of the output files... Precise the outputtuple path and the flag (=DATE_FLAG). Related option: PERCON
HELP=""                                        # Only here to konw whether user has requested help dumper (with -h or --help)

# =========================================================================
# Variables needed by the code (Nothing to be done below this)
# =========================================================================
THESUBFILE=""
FINALFLAG=""
TUPLEPATH=""

while [ "$#" -gt "0" ]
do
    case $1 in
	--optfile)
	    shift && OPTFILE=$1;;
        --ano)
            shift && YEAR=$1;;
        --dpdtag)
            shift && DPDTAG=$1;;
        --chan)
	    shift && CHANNEL=$1;;
        --dataflag)
            shift && DFLAG=$1;;
        --mcflag)
            shift && MCFLAG=$1;;
	--percon)
            PERCON="true";;
	--listpath)
            shift && LPATH=$1;;
        --tree)
            shift && TREE=$1;;
        --dataset)
            shift && DATASET=$1;;
        --mctype)
            shift && MCTYPE=$1;;
        --files)
            shift && FILES=$1;;
        --outfd)
            shift && OUTFD=$1;;
        --ctlim)
            shift && CTLIM=$1;;
        --vmem)
            shift && VMEM=$1;;
        --code)
            shift && CODE=$1;;
	--flag)
            shift && FLAG=$1;;
	--autosub)
            AUTOSUB="yes";;
	--subjb)
            shift && SUBJB=$1;;
        --mylist)
            shift && MYLIST=$1;;
	--arefiles)
            AREFILES="yes";;
	--check)
            shift && CHECK=$1 && TOBECHECK="yes";;
        --yaml)
	    shift && YAML=$1;;
	--standconcat)
            STANDCONCAT="yes" && shift && TUPLEPATH=$1 && shift && FINALFLAG=$1;;
        --nosub)
	    NOSUB="yes";;
        -h|--help)
	    HELP="yes";;
        *)
            echo "Syntax Error : invalid option "$1 && exit 0;;
    esac
    shift
done

# execute options file if specified

if [[ -n $OPTFILE ]]; then
    source $WZDIR/$OPTFILE
fi

# define configuration

CONFIG=" --ano $YEAR --dpdtag $DPDTAG --chan $CHANNEL --dataflag $DFLAG --mcflag $MCFLAG --mctype $MCTYPE --listpath $LPATH --dataset $DATASET --outfd $OUTFD --code $CODE --yaml $YAML --flag $FLAG --files $FILES --mylist $MYLIST --tree $TREE --ctlim $CTLIM --vmem $VMEM --subjb $SUBJB --percon $PERCON --arefiles $AREFILES"

# help flag

if [[ -n $HELP ]] ; then
    echo ""
    python $WZDIR/Scripts/CreateListOfJobs_xrootd.py $CONFIG -h
    echo ""
    exit
fi

# Standalone concatenation                                    

if [[ -n $STANDCONCAT ]] ; then
    echo ""
    python $WZDIR/Scripts/CreateListOfJobs_xrootd.py --standconcat $TUPLEPATH $FINALFLAG --percon $PERCON
    echo ""
    exit
fi


function executethescript
{
    if [[ -z $NOSUB ]]; then
	echo "Execute the script $1 that use the tag $2" 
	THEFILE=$1
	THEFLAG=$2
	NBJOBS=`ls $(dirname $THEFILE)/job/*$2* | wc -l `
	if [[ -z $CHECK  ]]; then
    	    source $THEFILE
	fi	

	while [ $NBJOBS != "0" ]
	do
    	    THEOUTPUT=`python $WZDIR/Scripts/CreateListOfJobs_xrootd.py --babysit $THEFILE $THEFLAG`
    	    if [[ $THEOUTPUT =~ "ERROR:" ]]; then
    		echo $THEOUTPUT	
    		exit
    	    fi
    	    set -- $THEOUTPUT
    	    while [ $1 != "REMAINING:" ] 
    	    do  
    		shift 
    	    done
    	    shift && NBJOBS=$1
    	    echo "There are $NBJOBS remaining"
	    if [[ -n $AUTOSUB ]] ; then
		exit
	    fi
    	    sleep 300
	done
	python $WZDIR/Scripts/CreateListOfJobs_xrootd.py $CONFIG --concatenate  $THEFILE --finalflag $THEFLAG --percon $PERCON
	echo "The script $1 is executed"	
    else 
	echo "Generating the script $1 that use the tag $2" 
    fi
    
}

#Options used to check only status of a previously defined jobs, without recreating the submitters...
if [[ -n $TOBECHECK ]]; then
    if [[ -e $CHECK ]]; then
	echo "checking status of jobs submitted with $CHECK"
	#Will check that config files are still the same, else it would end the job...
	export ISCHECKED=`python $WZDIR/Scripts/CreateListOfJobs_xrootd.py  $CONFIG --check $CHECK`
	if [[ $ISCHECKED =~ "ERROR:" ]]; then
	    echo "The comparison of config files has failed"
	    echo $ISCHECKED
	    exit
	fi
	#If it comes here then it means everything has worked
	set -- $ISCHECKED
	while [ $1 != "TAG:" ] 
	do  
	    shift 
	done
	shift && FINALFLAG=$1
	executethescript $CHECK $FINALFLAG	
    else #the file requested to be checked doesn't exist
	echo "The file $CHECK is not existing, check can't be done."
	exit
    fi
else #Job is not to check previous job
    echo "Generating new job submetter "
    export ISCREATED=`python $WZDIR/Scripts/CreateListOfJobs_xrootd.py $CONFIG`
    if [[ $ISCREATED =~ "ERROR:" ]]; then
	echo "The creation of folder and submetters has failed"
	echo $ISCREATED
	exit
    else #No errors in the generation of submetter files
	set -- $ISCREATED
	while [ $1 != "KEYSandTAG:" ]
	do  
	    shift 
	done
	shift && THESUBFILE=$1 && shift && FINALFLAG=$1
	echo "The File to be read is $THESUBFILE"
	executethescript $THESUBFILE $FINALFLAG	
    fi
fi







