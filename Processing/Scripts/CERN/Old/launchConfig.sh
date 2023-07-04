####
#  simple script to launch all standard selections on all the samples
# the standard selections are in the usual Config/SigmaWanalysis and Config/SigmaZanalysis directories
#  you have to set :
#  -out : output directory
#  -samples : list of txt files, each line is a txt file name inside the Inputs/cern_eos directory (!!) see exemple file list_samples.txt
#  -hmpath : HistMaker path, where setup.sh is
####

out=/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v`date +%Y%m%d`_`whoami`
samples=list_samples.txt
cfgdir=SigmaWanalysis
analysis=wminusenuanalysis
vartag=Nominal
tag=""
reconf=""

usage() {
    echo
    echo "Usage $0: [-a analysis] [-s sampleList] [-d configDir] [-r reconf] [-t variationTag] [-o outputDir] [-v versionTag]"
    echo
    echo Default values: 
    echo " - analysis     = $analysis"
    echo " - sampleList   = $samples"
    echo " - configDir    = $cfgdir"
    echo " - reconf       = $reconf"
    echo " - variationTag = $vartag"
    echo " - outdir       = $out"
    echo " - versionTag   = $tag"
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

while getopts "ha:s:d:r:t:o:v:" option; do
    case "$option" in
        h) usage;;
        a) analysis=${OPTARG};;
	s) samples=${OPTARG};;
        d) cfgdir=${OPTARG};;
	r) reconf=${OPTARG};;
	t) vartag=${OPTARG};;
        o) out=${OPTARG};;
	v) tag=${OPTARG};;
    esac
done

if [ ${#tag} -ne 0 ]; then
    out=${out}_${tag}
fi

echo
echo "Parameters :"
echo " - analysis     = $analysis"
echo " - sampleList   = $samples"
echo " - configDir    = $cfgdir"
echo " - reconf       = $reconf"
echo " - variationTag = $vartag"
echo " - outdir       = $out"
echo " - versionTag   = $tag"
echo " - hmpath   = $hmpath"
echo
echo "Output directory : ${out}/${analysis}/${vartag}"
echo

curpath=`readlink -f .`

if [ ! -f templates/template_sub.sub ] || [ ! -f runHM_mult.sh ]; then
  echo "Missing file template_sub.sub or runHM_mult.sh not found!! Exiting"
  exit 10
fi
if [ ! -f ${samples} ]; then
  echo "File ${samples} not found!! Exiting"
  exit 10
fi

nsamples=`cat ${samples} | wc -l`
echo "Will run over ${nsamples} samples"

#create directories for condor output
mkdir -p output error log sub

# unique identifier to avoid overwrites
uuid=$(uuidgen)

# tune runHM
echo "Creating runHM_mult_${uuid}.sh, will use ${hmpath} installation"
sed -e "s#HMPATH#${hmpath}#g" runHM_mult.sh > sub/runHM_mult_${uuid}.sh
sed -i "s#CURPATH#${curpath}#g" sub/runHM_mult_${uuid}.sh
sed -i "s#SAMPLES#${samples}#g" sub/runHM_mult_${uuid}.sh
if [ -z "$reconf" ]; then
    sed -i "s#RECONF##g" sub/runHM_mult_${uuid}.sh
else
    sed -i "s#RECONF#--reconf \"${reconf}\"#g" sub/runHM_mult_${uuid}.sh
fi

echo "Prepare submission"
mkdir -p $out
jobflav=workday

# tune .sub file
subfile=${analysis}_${uuid}.sub
sed -e "s#SELECTION#${analysis}#g" templates/template_sub.sub > ${subfile}
sed -i "s#HMSCRIPT#sub/runHM_mult_${uuid}.sh#g" ${subfile}
sed -i "s#OUTDIR#${out}#g" ${subfile}
sed -i "s#CFGDIR#${cfgdir}#g" ${subfile}
sed -i "s#VARTAG#${vartag}#g" ${subfile}
sed -i "s#JOBFLAVOUR#${jobflav}#g" ${subfile}
sed -i "s#queue.*#queue ${nsamples}#g" ${subfile}
mv ${subfile} sub/
condor_submit sub/${subfile}

