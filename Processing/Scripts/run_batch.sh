# arguments
CONFIG=$1
INPUTS=$2

# list

echo
echo Working directory:
cp /afs/cern.ch/user/b/boonekam/Atlas/HistMaker/Processing/Config/* .
cp /afs/cern.ch/user/b/boonekam/Atlas/HistMaker/Processing/bin/HistMaker .
cp $CONFIG .
cp $INPUTS .
ls -l

# setup


echo
echo Setup: 
pwd
cd /afs/cern.ch/user/b/boonekam/Atlas/HistMaker
pwd
source ./setup.sh
cd -
pwd

echo
echo Config file:
cat $CONFIG

echo
echo Input file:
cat $INPUTS

echo
echo Running HistMaker
./HistMaker --config $CONFIG --inputs $INPUTS --isMC 0

pwd
ls -ltr

mkdir -p /afs/cern.ch/work/b/boonekam/HistMaker2
ls -l /afs/cern.ch/work/b/boonekam/HistMaker2

cp output.root /afs/cern.ch/work/b/boonekam/HistMaker2/`basename ${INPUTS}`.root
ls -l /afs/cern.ch/work/b/boonekam/HistMaker2

