#!/bin/bash
# this script compares total # of events in a run with # of processed obtained from RunQuery
# events stored locally, in this example at IN2P3_CC 
# don't forget to source athena (this was tested in 17.3.1.1) 
# cmt co -r CoolRunQuery-00-04-05 Database/CoolRunQuery
# cmt co -r GoodRunsLists-00-00-97 DataQuality/GoodRunsLists
# cmt co -r LumiBlockComps-00-08-04 LumiBlock/LumiBlockComps
# cmt co -r GoodRunsListsUser-00-00-13 DataQuality/GoodRunsListsUser
# also need to have .asetup file in the running dir, see:
# https://twiki.cern.ch/twiki/bin/view/Main/DataAnalysisOnLxplusMachines#Selection_of_Good_Luminosity_Blo
# for IN2P3_CC don't forget to klog -cell cern.ch
# setup grid before setup athena!
# usage, eg: source check_numevents.sh tmp.runlist physics_Muons

if [ $# -ne 2 ]; then
  echo "Wrong number of args !"
  echo "usage : check_numevents.sh dslist stream"
  exit
fi

export DIR=$PWD
export RUNLIST=$1
export STREAM=$2
echo "fajl" $DIR/$RUNLIST

# this is needed to access files if athena is activated
##export LD_LIBRARY_PATH=/afs/cern.ch/sw/lcg/external/dcache_client/1.9.3p1/i686-slc5-gcc43-opt/dcap/lib:$LD_LIBRARY_PATH

rm -rf checkdatalist.txt
echo 'checking data stored locally...' > checkdatalist.txt

#
for INDS in `cat $DIR/$RUNLIST` ; do
    echo $INDS
    INDStmp=`echo $INDS | sed 's/data11_7TeV.//g'`  
    runnum=`echo ${INDStmp} | cut -c1-8`    
    echo $runnum 
    runnumtmp=`echo ${INDStmp} | cut -c3-8`    
    #echo $runnumtmp >> checkdatalist.txt
    rm -rf data
    AtlRunQuery.py find run $runnumtmp / show run and events
    cd data
    nbFilesInDS=`grep "$STREAM" MyLBCollection.xml |  awk '{print $3}' | cut -d '"' -f2`
    cd ../
    echo 'run='$runnumtmp 'nev='$nbFilesInDS >> checkdatalist.txt
done
