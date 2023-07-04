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

for file in ${WZDIR}/Scripts/CERN/template.sub ${cmdlist}; do
    if [ ! -f ${file} ]; then
	echo "File ${file} not found!! Exiting"
	exit 10
    fi
done

#create directories for condor output
mkdir -p output error log sub

# unique identifier to avoid overwrites
uuid=$(uuidgen)

# how many jobs?
njobs=`grep HistMaker ${cmdlist} | wc -l`
cp ${cmdlist} sub/commands_${uuid}.list

# tune .sub file
subfile=condorjobs_${uuid}.sub
sed -e "s#COMMANDLIST#`pwd`/sub/commands_${uuid}.list#g" ${WZDIR}/Scripts/CERN/template.sub > ${subfile}
sed -i "s#SETUPDIR#${WZDIR}#g" ${subfile}
sed -i "s#JOBFLAVOUR#\"${flavour}\"#g" ${subfile}
sed -i "s#QUEUE#${njobs}#g" ${subfile}
mv ${subfile} sub/${subfile} 

condor_submit sub/${subfile}

