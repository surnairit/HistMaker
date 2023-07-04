#!/bin/bash

####
#  simple script to launch all standard selections on all the samples
# the standard selections are in the usual Config/SigmaWanalysis and Config/SigmaZanalysis directories
#  you have to set :
#  -out : output directory
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory (!!) see exemple file list_samples.txt
#  -hmpath : HistMaker path, where setup.sh is
####

out=${HISTDIR}/histograms/v`date +%Y%m%d`_`whoami`
samples=nevt_signal_samples.txt
analysis=pTWanalysis/ptwminusenu_DATA_5TeV.config
vartag=Nominal
tag=""
reconf=""
outsuff=""
nperjob=2500000
cmdlist=commands.list
hmopts=""
init=""

usage() {
    echo
    echo "Usage $0: [-h] [i] [-a analysis] [-s sampleList] [-r reconf] [-t variationTag] [-o outputDir] [-v versionTag] [-n nEvtPerJob] [-c cmdList] [-f outputSuffix] [-m histMakerOpts]"
    echo
    echo "-h : print this help and exit"
    echo "-i : re-initialize command list"
    echo
    echo "Default values of further arguments:"
    echo " - analysis       = $analysis"
    echo " - sampleList     = $samples"
    echo " - reconf         = $reconf"
    echo " - variationTag   = $vartag"
    echo " - outdir         = $out"
    echo " - outputSuffix   = $outsuff"
    echo " - versionTag     = $tag"
    echo " - nEvtPerJob     = $nperjob"
    echo " - cmdList        = $cmdlist"
    echo " - histMakerOpts  = $hmopts"
    echo
    if [ ${#tag} -ne 0 ]; then
	echo "Default output directory : ${out}_${tag}/${analysis}/${vartag}"
    else
	echo "Default output directory : ${out}/${analysis}/${vartag}"
    fi
    echo
    exit 0
}

if [ -z $WZDIR ]; then
    echo "WZDIR not defined; please set up!"
    exit 10
fi
hmpath=${WZDIR}/..

while getopts "hia:s:r:t:o:v:n:c:f:m:" option; do
    case "$option" in
        h) usage;;
	i) init="yes";;
        a) analysis=${OPTARG};;
	s) samples=${OPTARG};;
	r) reconf=${OPTARG};;
	t) vartag=${OPTARG};;
        o) out=${OPTARG};;
	v) tag=${OPTARG};;
	n) nperjob=${OPTARG};;
	c) cmdlist=${OPTARG};;
	f) outsuff=${OPTARG};;
	m) hmopts=${OPTARG};;

    esac
done

if [ ${#tag} -ne 0 ]; then
    out=${out}_${tag}
fi

# sanity checks
if [ ! -f ${samples} ]; then
  echo "File ${samples} not found!! Exiting"
  exit 10
fi

if [ ${cmdlist} ]; then
    echo "inizialize file lisT ?"
    if [ ${#init} -ne 0 ]; then  
	rm -f ${cmdlist}
    fi    
fi

#output directory
anadir=`echo $analysis | sed 's#\/#_#g' | sed 's#.config##'`
OUTDIR=${out}/${anadir}/${vartag}
mkdir -p $OUTDIR

echo
echo "genConfig Parameters :"
echo " - analysis     = $analysis"
echo " - sampleList   = $samples"
echo " - reconf       = $reconf"
echo " - variationTag = $vartag"
echo " - outdir       = $out"
echo " - outputSuffix = $outsuff"
echo " - versionTag   = $tag"
echo " - nEvtPerJob   = $nperjob"
echo " - cmdList      = $cmdlist"
echo " - hmpath       = $hmpath"
echo " - hmopts       = $hmopts"
echo
echo "Output directory : ${out}/${anadir}/${vartag}"
echo

# loop over samples
while read -r line; do

    line=( $line )

    input=${line[0]} 
    output=`basename $input | awk -F '.txt' '{print $1}'`

    # slice jobs
    nevt=${line[1]}
    first=0
    idx=0
    while [ $first -lt $nevt ]; do

	last=$((first+nperjob-1))
	if [ $last -ge $nevt ]; then
	    last=$((nevt-1))
	fi

	OUTFILE=${output}_${idx}.root 
	if [ ${#outsuff} -ne 0 ]; then
	    OUTFILE=${output}_${outsuff}_${idx}.root 
	fi

	echo HistMaker \
	    --config   ${WZDIR}/Config/${analysis} \
	    --inputs   ${WZDIR}/Inputs/${input} \
	    --outfile  ${OUTDIR}/${OUTFILE} \
	    --confpath ${WZDIR}/Config  \
	    --reconf   \"$reconf\" \
	    --first ${first} --last ${last} \
	    ${hmopts} \
	    >> ${cmdlist}

	first=$((first+nperjob))
	idx=$((idx+1))
	
    done

done < "$samples"
