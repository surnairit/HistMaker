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
cd HistMaker
git checkout ana_zmass

# setup the environment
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
mkdir -p run/full_prod
cd run/full_prod

# nominal
$WZDIR/Scripts/Production/Zmass/Nominal_zmass.sh -c ${calibtype}
$WZDIR/Scripts/Production/Zmass/Nominal_zmass_emu.sh -c ${calibtype}

# systs
$WZDIR/Scripts/Production/Zmass/mucalibSyst_zmass.sh -c ${calibtype}
$WZDIR/Scripts/Production/Zmass/otherSyst_zmass.sh -c ${calibtype}

# wait for the jobs to finish...
# check output
python $WZDIR/Scripts/check_jobs.py -cf
# move all the scripts and log files to the output directory
python $WZDIR/Scripts/gather_jobs_output.py --mv

# location for the output of HistMaker (replace "v20240101_jdoe_prod_ZmassAnalysis" with the output of your jobs, which you can find in $HISTDIR)
prod_output=${HISTDIR}/v20240101_jdoe_prod_ZmassAnalysis

# hadd output
for dir in ${prod_output}/*; do
   haddall.sh $dir
done
```

## Make plots
```
cd ${WZDIR}/../Plotting_Z
source setup.sh
mkdir plots_full_prod
cp config.json plots_full_prod

# edit the config to fit your needs:
# - there should be as many items in "files" as in "labels"
# - paths are relative to the "--input" option provided in the next step to plotAllAuto.py
# - "histfornorm" will be used for normalisation if "--normfactor" is not provided (i.e. normalise MC to data)
vim plots_full_prod/config.json

# make plots
python plotAllAuto.py --config plots_full_prod/config.json --input ${prod_output}/ --output plots_full_prod
```

## HM2TRF
Step which converts the HistMaker output into inputs to TRExFitter.

```
cd ${WZDIR}/HM2TRF

# rename and re-organise output files to make it easier to handle downstream
python rename_inputs.py ${prod_output}

# prepare the config file for TRExFitter (need to do it separately for each Z pt bin and each for now)
# Z pt bin (from 0 to 5 included)
bin=1
# year (1516, 17, or 18)
year=18
# trexfitter_rundir (where to write the output of HM2TRF, which will be the input to TRExFitter)
trexfitter_rundir=$WZDIR/HM2TRF/testfit
python buildinputs.py -a ZmassAnalysis -c zmumu --suffix _SimFit -i ${trexfitter_rundir} -o $PWD/test --year ${year} --bin ${bin}
```

## TRExFitter
Actual statistical analysis

```
# in a fresh terminal and in a different directory:
setupATLAS
asetup StatAnalysis,0.4,latest

# go to the place where you put the HM2TRF output
cd ${trexfitter_rundir}

trex-fitter h mzFit.config
trex-fitter t mzFit.config # templates
trex-fitter w mzFit.config
trex-fitter f mzFit.config
trex-fitter f mzFit.config StatOnlyFit=TRUE
trex-fitter r mzFit.config # rankings
trex-fitter i mzFit.config # impacts
```
