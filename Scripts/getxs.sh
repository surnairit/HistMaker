#!/bin/bash
## login on lxplus
## at another terminal, but the same lxplus node:
#source /afs/cern.ch/project/gd/LCG-share/current/etc/profile.d/grid_env.sh
#voms-proxy-init -voms atlas
##at the 'working' terminal
#asetup 16.6.8.3,here
#makeAMICommandList
#source ./aliasMaker.sh
##

if [ $# -ne 1 ]; then
  echo "Wrong number of args !"
  echo "usage : getxs.sh dslist"
  exit
fi

export RUNLIST=$1
#export PARNAME=$2
#export VERSION=$3
export DIR=`pwd`
echo $DIR
echo "fajl" $DIR/$RUNLIST

searchString1=mc11_7TeV
searchString2=EVNT
echo '{' > xsections.h
for INDS in `cat $DIR/$RUNLIST` ; do
    if [[ ${INDS} = *"$searchString1"*  && ${INDS} = *"$searchString2"* ]] ; then
       INDStmp=`echo $INDS | sed "s/$searchString1\.//g"`  
       runnum=`echo ${INDStmp} | cut -c1-6`
       INDStmp1=`echo $INDStmp | sed "s/$runnum\.//g"` 
       name=${INDStmp1%%.*}
       #echo $INDStmp
       #echo $runnum
       #echo $name
       #echo '**' 
       rm -rf tmp.txt
       amiGetDatasetEVNTInfo ${INDS} > tmp.txt
       xs=`grep crossSection_mean tmp.txt | awk '{print $2}'`
       fe=`grep GenFiltEff_mean tmp.txt | awk '{print $2}'`
       xs1=$((xs))
       fe1=$((fe))
       w=$((xs1*fe1*1000))
       w1=`echo $w | cut -c1-10`
       echo $runnum , $w1  '; //' $name >> xsec.C
    else echo "check dataset, not EVGEN" ${INDS}            
    fi
done
echo '}' >>xsections.C
