export pathname=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/minitree
export version=$1

mkdir -p Samples_cern_eos/${version}
cd Samples_cern_eos; ln -s ${version} current; cd -

ls $pathname/${version}/data_repro/data17*5TeV*  > Samples_cern_eos/${version}/data17_WZ_lowMu_5TeV.txt
ls $pathname/${version}/data_repro/data17*13TeV* > Samples_cern_eos/${version}/data17_WZ_lowMu_13TeV.txt
ls $pathname/${version}/data/data18*13TeV* > Samples_cern_eos/${version}/data18_WZ_lowMu_13TeV.txt

for aaa in $pathname/${version}/mc/*/*; do
    bbb=`basename $aaa | sed s/\.root/\.txt/`
    if [[ $bbb == *_0.txt ]]; then
       echo $aaa > Samples_cern_eos/${version}/${bbb/_0/} 
    elif [[ $bbb =~ _[1-9].txt ]]; then
       echo $aaa >> Samples_cern_eos/${version}/${bbb/_?.txt/.txt} 
    else
       echo $aaa > Samples_cern_eos/${version}/${bbb}
    fi
done
