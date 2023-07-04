export pathname=/sps/atlas/groups/WMass/minitrees
export version=$1

mkdir -p Samples_lyon_sps/${version}
cd Samples_lyon_sps; ln -s ${version} current; cd -

ls $pathname/${version}/data/data17*5TeV*  > Samples_lyon_sps/${version}/data17_WZ_lowMu_5TeV.txt
ls $pathname/${version}/data/data17*13TeV* > Samples_lyon_sps/${version}/data17_WZ_lowMu_13TeV.txt
ls $pathname/${version}/data/data18*13TeV* > Samples_lyon_sps/${version}/data18_WZ_lowMu_13TeV.txt

for aaa in $pathname/${version}/mc/*/*; do
    bbb=`basename $aaa | sed s/\.root/\.txt/`
    if [[ $bbb == *_0.txt ]]; then
       echo $aaa > Samples_lyon_sps/${version}/${bbb/_0/} 
    elif [[ $bbb =~ _[1-9].txt ]]; then
       echo $aaa >> Samples_lyon_sps/${version}/${bbb/_?.txt/.txt} 
    else
       echo $aaa > Samples_lyon_sps/${version}/${bbb}
    fi
done
