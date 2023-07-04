####
#  simple script to launch all standard selections on all the samples
# the standard selections are in the usual Config/SigmaWanalysis and Config/SigmaZanalysis directories
#  you have to set :
#  -out : output directory
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory (!!) see exemple file list_samples.txt
#  -hmpath : HistMaker path, where setup.sh is
####

cmdlist=commands.list
flavour=workday

usage() {
    echo
    echo "Usage $0: [-h] [-c commandList] [-f jobFlavour]"
    echo
    echo Default values: 
    echo " - cmdList      = $cmdlist"
    echo " - jobFlavour   = $flavour"
    echo
    exit 0
}

while getopts "hc:f:" option; do
    case "$option" in
        h) usage;;
        c) cmdlist=${OPTARG};;
        f) flavour=${OPTARG};;
    esac
done

if [ -z ${WZDIR} ]; then
    echo "WZDIR not defined; please set up!"
    exit 10
fi


#create directories for condor output
mkdir -p sub

cat ${cmdlist} | while read line
do
uuid=$(uuidgen)
	cat > sub/commands_${uuid} <<EOF
#/bin/bash

$line
EOF
cd ./sub
qsub -P P_atlas -cwd   -l sps=1 commands_${uuid}
cd ..
done



