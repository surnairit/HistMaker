export inds=${1}
export outds=${2}
export yaml=${3}
export tree=${4}

extfile=
for aaa in `find . -name "*root" -print`; do
    if [[ -z $extfile ]]; then
	extfile=$aaa
    else
	extfile=$aaa,$EXTFILE
    fi
done


#echo "Setting up"
#source setup.sh
#localSetupPandaClient

echo "Submitting. Parameters:"
echo "Input:   " $inds
echo "Output:  " $outds
echo "Yaml:    " $yaml
echo "Tree:    " $tree

cp $yaml .
cat ./Scripts/grid_exec.sh | sed s/YAML/`basename $yaml`/g | sed s/TREE/$tree/g > ./grid_exec.sh


if [[ -e tarball.tar.gz ]]; then
    
    prun --exec "source ./grid_exec.sh %IN $inds" --bexec "source ./Scripts/grid_compile.sh" \
	--inDS=$inds --outDS=$outds \
	--outputs=SelectorOutput.root,AiMoments_wplus.root,AiMoments_wminus.root,AiMoments_zloose.root \
	--extFile=$extfile \
	--inTarBall=tarball.tar.gz \
	--nFilesPerJob=100

else

    prun --exec "source ./grid_exec.sh %IN $inds" --bexec "source ./Scripts/grid_compile.sh" \
	--inDS=$inds --outDS=$outds \
	--outputs=SelectorOutput.root,AiMoments_wplus.root,AiMoments_wminus.root,AiMoments_zloose.root \
	--extFile=$extfile \
	--outTarBall=tarball.tar.gz \
	--nFilesPerJob=100

fi
    
