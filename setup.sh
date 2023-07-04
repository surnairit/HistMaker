# setup ATLAS software

export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh

# setup recent git version

lsetup git

# setup recent gcc version and boost libraries

lsetup "gcc gcc620_x86_64_slc6"
lsetup "root 6.12.06-x86_64-slc6-gcc62-opt"
lsetup "boost boost-1.66.0-python2.7-x86_64-slc6-gcc62"
export BOOST_ROOT=$ALRB_BOOST_ROOT

# LHAPDF data

export LHAPDF_DATA_PATH=/cvmfs/sft.cern.ch/lcg/external/lhapdfsets/current/
export LHAPATH=$LHAPDF_DATA_PATH

# HistMaker specifics

if [[ ! -z "`uname -a | grep cca`" ]]; then
    export HMSITE=LYON
    export HISTDIR=/sps/atlas/groups/WMass/
elif [[ ! -z "`uname -a | grep lxplus`" ]]; then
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
export LDADD=${WZDIR}/lib
export LD_LIBRARY_PATH=${LDADD}:${LD_LIBRARY_PATH}
export PATHADD=${WZDIR}/Inputs:${WZDIR}/Scripts:${WZDIR}/Scripts/${HMSITE}:${WZDIR}/Scripts/Production:${WZDIR}/bin
export PATH=${PATHADD}:${PATH}
export WZCONF=`pwd`/Config

ln -sf ${WZDIR}/Config/Correction_PathTag_${HMSITE}.config ${WZDIR}/Config/Correction_PathTag.config

echo
echo "Site :                  " $HMSITE
echo "Code location :         " $WZDIR
echo "Configuration files :   " $WZCONF
echo "Default output area :   " $HISTDIR
echo
echo "PATH added              " $PATHADD
echo
echo "LD_LIBRARY_PATH added   " $LDADD
echo
