# A step-by-step tutorial of running HistMaker (for the Z mass analysis with full Run 2)
Based on the tutorial at the [2024 mini-workshop](https://indico.cern.ch/event/1380656/)

## Install
```
# Environment setup
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
alias setupATLAS='source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh'
export ALRB_localConfigDir=$HOME/localConfig
setupATLAS

lsetup git

# check out the code
mkdir Zmass
cd Zmass
git clone --recursive ssh://git@gitlab.cern.ch:7999/atlas-physics/sm/wz/mw-lowmu/HistMaker.git

# check out the Z mass branch
git checkout ana_zmass

# setup the environment
cd HistMaker
source setup.sh

# if at CERN, you may want to have HISTDIR (default destination for batch jobs)
# point to another place, e.g. your personal EOS
export HISTDIR=/eos/user/j/jdoe/somewhere

# also setup X509
# export X509_USER_PROXY=~/MYPROXY # this is now done inside setup.sh
voms-proxy-init --voms atlas

# compile
cd Processing
source compile.sh
```

## Interactive test run
```
mkdir -p run/test_interactive
cd run/test_interactive
if [ $HMSITE = "LYON" ]; then
   inputfile=${WZDIR}/Inputs/Samples_lyon_xrootd_r22/user.echapon.data17_13TeV.periodAllYear.physics_Main.PHYS.grp17_v01_p5631_v02_skimmed_v3_outTree_skimmed.root.txt
else # CERN
   inputfile=${WZDIR}/Inputs/Samples_cern_xrootd_r22/user.echapon.data17_13TeV.periodAllYear.physics_Main.PHYS.grp17_v01_p5631_v02_skimmed_v3_outTree_skimmed.root.txt
fi
HistMaker --config ${WZDIR}/Config/ZmassAnalysis/zmumu_DATA_13TeV.config \
--inputs $inputfile \
--outfile ${PWD}/output_test.root --confpath ${WZDIR}/Config \
--first 0 --last 10000
```

## Process all samples on batch
```
cd ${WZDIR}
mkdir -p run/test_batch
cd run/test_batch
source Scripts/Production/Nominal_zmass.sh

# ... wait for jobs to finish...

# hadd output
haddall.sh ${HISTDIR}/v20240101_jdoe_prod_ZmassAnalysis/ZmassAnalysis_zmumu_DATA_13TeV
haddall.sh ${HISTDIR}/v20240101_jdoe_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV
```

## Make plots
```
cd ${WZDIR}/../Plotting_Z
source setup.sh
mkdir plots_test_batch
cp config.json plots_test_batch

# edit the config to fit your needs:
# - there should be as many items in "files" as in "labels"
# - paths are relative to the "--input" option provided in the next step to plotAllAuto.py
# - "histfornorm" will be used for normalisation if "--normfactor" is not provided (i.e. normalise MC to data)
vim plots_test_batch/config.json

# make plots
python plotAllAuto.py --config plots_test_batch/config.json --input ${HISTDIR}/v20240101_jdoe_prod_ZmassAnalysis/ --output plots_test_batch
```

## HM2TRF
Step which converts the HistMaker output into inputs to TRExFitter.

```
cd ${WZDIR}/HM2TRF
```

## TRExFitter
Actual statistical analysis

```
# in a fresh terminal and in a different directory:
setupATLAS
asetup StatAnalysis,0.4,latest

# go to the place where you put the HM2TRF output

trex-fitter h mzFit.config
trex-fitter t mzFit.config # templates
trex-fitter w mzFit.config
trex-fitter f mzFit.config
trex-fitter f mzFit.config StatOnlyFit=TRUE
trex-fitter r mzFit.config # rankings
trex-fitter i mzFit.config # impacts
```
