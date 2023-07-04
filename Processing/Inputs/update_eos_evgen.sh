export pathname=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/minitree
export version=$1

mkdir -p Samples_cern_eos_evgen

for aaa in ${pathname}/${version}/*; do

    bbb=`basename $aaa | cut -d "." -f 5-7 | sed s/_EXT./.txt/`
    echo $aaa > Samples_cern_eos_evgen/$bbb
    
done
