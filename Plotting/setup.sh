export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh
setupATLAS
lsetup "root 6.18.04-x86_64-centos7-gcc8-opt" 
#g++  rootlogon.C ChannelHistos.cxx  GetPlots.cxx -v -o GetPlots -I $ROOTSYS/include -L `root-config  --cflags --libs` -L $ROOTSYS/lib 