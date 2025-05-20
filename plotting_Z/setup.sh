#!/bin/bash

export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh || echo 'setupATLAS : ignore'

if [[ ! -z "`grep 'release 9' /etc/redhat-release`" ]]; then #Alma9
   lsetup "views LCG_104c x86_64-el9-gcc13-opt" || echo 'localSetupROOT : ignore'
elif [[ ! -z "`grep 'release 7' /etc/redhat-release`" ]]; then #Centos7
   lsetup "views LCG_104c x86_64-centos7-gcc11-opt" || echo 'localSetupROOT : ignore'
else
   echo "This seems to be neiter CentOS7 nor Alma9... assuming ROOT is already setup..."
fi

# if [[ ! -z "`uname -a | grep lxplus`" ]]; then
#    echo "We are at CERN"
#    # # we need python3 and ROOT!
#    # export PYTHONPATH=""
#    # export PYTHONHOME=""
#    # lsetup "python 3.8.8-x86_64-centos7"
#    # lsetup "root 6.22.00-python3-x86_64-centos7-gcc8-opt" 

#    ## LHAPDF
#    source /afs/cern.ch/work/e/echapon/public/LHAPDF/6.2.3/setup.sh
# else # default to CC
#    echo "We are at LYON"
#    # # we need python3 and ROOT!
#    # export PYTHONPATH=""
#    # export PYTHONHOME=""
#    # ccenv python
#    # ccenv root

#    ## LHAPDF
#    # source /pbs/home/e/echapon/throng_atlas/LHAPDF-6.4.0/setup.sh
#    # ccenv lhapdf 6.1.6 # deprecated
#    module load Libraries/lhapdf/6.1.6
# fi
export LHAPDF_INCDIR=`lhapdf-config --incdir`
export C_INCLUDE_PATH=${C_INCLUDE_PATH}:${MYLHAPDF}/include
export CPLUS_INCLUDE_PATH=${C_INCLUDE_PATH}:${MYLHAPDF}/include
