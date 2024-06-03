####
#  simple script to launch all standard selections on all the samples
# the standard selections are in the usual Config/SigmaWanalysis and Config/SigmaZanalysis directories
#  you have to set :
#  -out : output directory
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory (!!) see exemple file list_samples.txt
#  -hmpath : HistMaker path, where setup.sh is
####

cmdlist=commands.list
flavour=tomorrow
queue=long
jobtime="1-00:00"
mem="6G"
nCPU="1"

usage() {
    echo
    echo "Usage $0: [-h] [-c commandList] [-f jobFlavour] [-q queue] [-t time]"
    echo
    echo Default values: 
    echo " - cmdList      = $cmdlist"
    echo " - jobFlavour   = $flavour"
    echo " - jobQueue     = $queue"
    echo " - time         = $jobtime"
    echo "NB: time formatted as d-hh:mm"
    echo
    exit 0
}

while getopts "hc:f:q:t:" option; do
    case "$option" in
        h) usage;;
        c) cmdlist=${OPTARG};;
        f) flavour=${OPTARG};;
        q) queue=${OPTARG};;
        t) jobtime=${OPTARG};;
    esac
done

if [ -z ${WZDIR} ]; then
    echo "WZDIR not defined; please set up!"
    exit 10
fi

# translate job flavour into time
if [ "$flavour" != "workday" ] && [ "$jobtime" == "0-08:00" ] ; then
   case "$flavour" in
      espresso) time="0-00:20";;
      microcentury) time="0-01:00";;
      longlunch) time="0-02:00";;
      workday) time="0-08:00";;
      tomorrow) time="1-00:00";;
      testmatch) time="3-00:00";;
      nextweek) time="7-00:00";;
   esac
fi

#create directories for condor output
mkdir -p sub

cat ${cmdlist} | while read line
do
uuid=$(uuidgen)
	
cat > sub/commands_${uuid} <<EOF
#!/bin/bash
$line
EOF

cd ./sub
#qsub -P P_atlas -cwd -q $queue -l sps=1,xrootd=1 commands_${uuid}
if [[ "$queue" == "huge" ]]; then
  mem="10G"
fi

echo "sbatch -t $jobtime -n $nCPU --mem ${mem} commands_${uuid}"
sbatch -t $jobtime -n $nCPU --mem ${mem} -o slurm_${uuid}.out commands_${uuid}
cd ..
done



