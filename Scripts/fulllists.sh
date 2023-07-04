if [ $# -ne 4 ]; then
  echo "Wrong number of args !"
  echo "usage : fulllist.sh dslist ptag d3pdtype d3pdtag"
  exit
fi

export DIR=$PWD
export RUNLIST=$1
export PREFIX=$2
export PARNAME=$3
export SUFIX=$4

echo "fajl" $DIR/$RUNLIST >  ${PARNAME}_out

echo $DIR/$RUNLIST
echo $PREFIX
echo $PARNAME
echo $SUFIX
   
for INDS in `cat $RUNLIST` ; do    
    INDStmp=`echo $INDS | sed 's/'$PREFIX'.//g'`  
    runnum=`echo ${INDStmp} | cut -c3-8` 
    echo $runnum  
    searchString1=`grep $runnum $RUNLIST | sed 's/\(.*\'$PARNAME'.\).*/\1/g'`  
    searchString2=`grep $runnum $RUNLIST | sed 's/'$searchString1'\(.*\)_tid\(.*\)/\1/g'`
    #echo "searchString1: " $searchString1
    #echo "searchString2: " $searchString2
    #some root stuff
    rm -rf run.cxx
    echo '{' > run.cxx
    echo 'TChain *c = new TChain("physics");' >> run.cxx
    #  
    if [[ ${INDS} = *"$PREFIX"*  && ${INDS} = *"$PARNAME"*  &&  $INDS =  *"$runnum"*  &&  $INDS =  *"$SUFIX"* ]] ; then
       #echo "INDS: " $INDS
       echo 'dcap://ccdcapatlas.in2p3.fr/pnfs/in2p3.fr/data/atlas/atlasgroupdisk/phys-sm/'$PREFIX'/'$PARNAME'/'$searchString2'/'$INDS'/' >> paths.list
       echo ' ' >> paths.list
       echo 'c->Add("dcap://ccdcapatlas.in2p3.fr/pnfs/in2p3.fr/data/atlas/atlasgroupdisk/phys-sm/'$PREFIX'/'$PARNAME'/'$searchString2'/'$INDS'/*root*");' >> run.cxx
       echo 'cout<<"run="<<'$runnum'<<" nev="<<physics->GetEntries()<<endl;' >> run.cxx  
    fi
    ##
    echo $INDS >> ${PARNAME}_out
    echo '}' >> run.cxx
    ### comment out to get file with number of events in each dataset at Lyon
    #root -l -q run.cxx >> ${PARNAME}_out
    #sed -i -e 's/Processing run.cxx...//g' ${PARNAME}_out
    #
    rm -rf tmp.txt
    ##
    ### comment out to get paths to each file:
    #dq2-ls -L IN2P3-CC_PHYS-SM -fp $INDS | sed 's/srm:\/\/ccsrm.in2p3.fr/dcap:\/\/ccdcapatlas.in2p3.fr/g' | grep root >> paths_full_lists.txt
    ##
    ### comment out to make structire of dirs for running 
    #mkdir $PREFIX_$PARNAME_$searchString2_$INDS
    #sed -i -e "s/dcap/..\/bin\/main -path dcap/g" paths.list
    #mv paths.list $PREFIX_$PARNAME_$searchString2_$INDS
    #mv paths_full_lists.txt $PREFIX_$PARNAME_$searchString1_$runnum_$INDS
done 
