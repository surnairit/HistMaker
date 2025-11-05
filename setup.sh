# setup ATLAS software

export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh || echo 'setupATLAS : ignore'

# setup recent git version

lsetup git || echo 'git : ignore'

# setup recent cmake version

lsetup cmake || echo 'cmake : ignore'

# setup recent gcc version and boost libraries

###source /cvmfs/sft.cern.ch/lcg/views/LCG_92/x86_64-centos7-gcc62-opt/setup.sh
if [[ ! -z "`grep 'release 9' /etc/redhat-release`" ]]; then #Alma9
   lsetup "views LCG_108 x86_64-el9-gcc13-opt" || echo 'localSetupROOT : ignore'
elif [[ ! -z "`grep 'release 7' /etc/redhat-release`" ]]; then #Centos7
   lsetup "views LCG_104c x86_64-centos7-gcc11-opt" || echo 'localSetupROOT : ignore'
else
   echo "This seems to be neiter CentOS7 nor Alma9... assuming ROOT is already setup..."
fi

# LHAPDF data (should not be required... but there as a safety net)
if [[ -z "$LHAPDF_DATA_PATH" ]]; then
   # export LHAPDF_DATA_PATH=/cvmfs/sft.cern.ch/lcg/external/lhapdfsets/current/:`lhapdf-config --datadir`
   export LHAPDF_DATA_PATH=`lhapdf-config --datadir`
   export LHAPATH=$LHAPDF_DATA_PATH
fi

# HistMaker specifics

if [[ ! -z "`uname -a | grep cca`" ]]; then
    export HMSITE=LYON
    export HISTDIR=/sps/atlas/groups/WMass/
elif [[ ! -z "`uname -a | grep lxplus`" ]]; then
    export HMSITE=CERN
    export HISTDIR=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/
elif [[ ! -z "`uname -a | grep 'Linux runner'`" ]]; then
    export HMSITE=CERN
    export HISTDIR=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/
elif [[ ! -z "`uname -a | grep ph.liv.ac.uk`" ]]; then
    export HMSITE=LIVERPOOL
    export HISTDIR=`pwd`/Processing/run/farmjobs/
else # default to CERN
    export HMSITE=CERN
    export HISTDIR=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/
fi

export WZDIR=`pwd`/Processing
export LDADD=${WZDIR}/lib:${WZDIR}/Corrections/onnx/lib
export LD_LIBRARY_PATH=${LDADD}:${LD_LIBRARY_PATH}
export PATHADD=${WZDIR}/Inputs:${WZDIR}/Scripts:${WZDIR}/Scripts/${HMSITE}:${WZDIR}/Scripts/Production:${WZDIR}/bin
export PATH=${PATHADD}:${PATH}
export WZCONF=`pwd`/Config
export X509_USER_PROXY=~/MYPROXY

# Fetch the commit hash, but ignore if WZDIR is not a git
# This is relevant in batch jobs where the versioning info is not present
GIT_REPO_COMMIT=`
if git -C ${WZDIR} rev-parse --git-dir > /dev/null 2>&1; then
    git -C ${WZDIR} rev-parse --abbrev-ref HEAD
else
    echo "Code location is not a git repository"
fi
`

# Fetch the commit hash, but ignore if WZDIR is not a git
# This is relevant in batch jobs where the versioning info is not present
GIT_REPO_COMMIT=`
if git -C ${WZDIR} rev-parse --git-dir > /dev/null 2>&1; then
    git -C ${WZDIR} rev-parse --abbrev-ref HEAD
else
    echo "Code location is not a git repository"
fi
`

echo "CALIBCORRPATH : `pwd`/" > ${WZDIR}/Config/Correction_PathTag.config
echo "CALIBCORRTAG : CalibCorr/" >> ${WZDIR}/Config/Correction_PathTag.config

RED='\033[0;31m'
NC='\033[0m' # No Color
echo -e $RED
echo "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"
echo "!!!     PLEASE CHECK THE INFORMATION BELOW     !!!"
echo "!!!    AND UPDATE THE ENVIRONMENT VARIABLES    !!!"
echo "!!!               IF NOT CORRECT               !!!"
echo "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!"
echo 
echo "Site :                 HMSITE = " $HMSITE
echo "Code location :         WZDIR = " $WZDIR
echo "Configuration files :  WZCONF = " $WZCONF
echo "Default output area : HISTDIR = " $HISTDIR
echo -e $NC
echo "PATH added              " $PATHADD
echo "Full PATH               " $PATH
echo
echo "LD_LIBRARY_PATH added   " $LDADD
echo "Full LD_LIBRARY_PATH    " $LD_LIBRARY_PATH
echo
echo "X509_USER_PROXY         " $X509_USER_PROXY

# check X509 proxy (except for CI)
if [ $USER != 'root' ]; then
   proxy_timeleft=`voms-proxy-info | grep timeleft | awk -F ' : ' '{print $2}'`
   if [ -z $proxy_timeleft -o $proxy_timeleft = "00:00:00" ]; then
      echo "Warning, your X509 proxy ($X509_USER_PROXY) does not exist or credentials have expired. Please issue \"voms-proxy-init --voms atlas\" if you intend to run on files through XROOTD."
   else
      echo "Remaining time for X509 proxy ($X509_USER_PROXY): $proxy_timeleft"
   fi
fi
echo "Current git branch :    " $GIT_REPO_COMMIT
echo
