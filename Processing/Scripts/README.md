# Collection of scripts for batch submission and further processing

## Batch running with systematics at CERN

See runHTCondorAtCern

## First-stage merging of sys output jobs

The files produced by runHTCondorAtCern will be split into several
slices for processing reasons. It relies on a directory structure such as:
```
$base/Bootstrap/data17_WZ_lowMu_13TeV_0.root
$base/Bootstrap/data17_WZ_lowMu_13TeV_1.root
...
$base/Bootstrap/data17_WZ_lowMu_13TeV_NN.root
$base/Bootstrap/data18_WZ_lowMu_13TeV_0.root
$base/Bootstrap/data18_WZ_lowMu_13TeV_1.root
...
$base/Bootstrap/mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu_0.root
$base/Bootstrap/mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu_1.root
...
$base/Nominal/data17_WZ_lowMu_13TeV_0.root
...
$base/Nominal/mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu_0.root
```
which will be merged to
```
$target/Bootstrap/data17_WZ_lowMu_13TeV.root
$target/Bootstrap/data18_WZ_lowMu_13TeV.root
...
$target/Bootstrap/mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.root
...
$target/Nominal/data17_WZ_lowMu_13TeV.root
...
$target/Nominal/mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.root
```


 The script (haddall.sh) will traverse
the directory structure and perform the appropriate **hadd** actions.

Example usages:
```
./haddall.sh /eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190131_boonekam_pTWvariations/ptwminusenu /tmp/jkretz/ptwminusen
```
This will write the output to `/tmp/jkretz/ptwminusenu`.
If you have write permission to eos and want to write the output directly there, just do
```
./haddall.sh /eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190131_boonekam_pTWvariations/ptwminusenu
```
This processing can easily take a hour or so, so better grab a cup of
coffee and do something else in between :-) Note that we may need
another loop one level above to process multiple selections.


## Batch running at Liverpool

Look at runBatch_Liverpool.py and carefully adjust options as necessary

## Merging 13TeV jobs (17 + 18) (Inluding 5TeV if needed)
This file is in charge of merging the samples obtained from HistMaker. It runs ```haddall.sh``` internally. The only script should touch is ```submit_jobmerger.sh```. The parameters below should be adjusted.

```
queue="tomorrow" #choose between the available options in condor lxplus. Consider enough time to merge everything including 17 + 18 at 13TeV

run_haddall=true #this runs the original haddal.sh

merge_5TeV=true  #whether to run 5TeV haddall step (since 5TeV is only 17, no need to more than haddal.sh)
HM_raw_samples="/raw/histmaker/output/path/" #path to raw HistMaker samples (before using haddall.sh)
hadd_output="/haddall/output/samples/" #samples after hadd

# merging 17+18 after haddall. Set the HM_hadd_samples to the output of haddall if you want to merge the previous step
#output_dir is the output path for final merge samples 

run_merge=true #run the code to merge 17 + 18 at 13TeV
HM_hadd_samples="/path/to/samples/that/passed/haddall/" #samples that passed through haddall.sh (17 and 18 are not merged).
output_dir="/final/merged/samples/output/path/" #final merged samples with 13 (17+18)

# Analysis types to process
analysis_types=("WmassAnalysis" "MJ_Wmass") #merges the analysis types Wmass and MJ
# Modes to process
modes=("MC" "DATA") #merges MC and DATA
# W decay modes to process
decays=("wplusenu" "wminusenu" "wplusmunu" "wminusmunu") #mW channels to consider
```
No other parameters should be modified. In principle, ```outdir``` should point to the ```atlasgroupdisk``` but not everybody can write on it. To use the script is enough to source the shell script as,
```
source submit_jobmerger.sh
```

In the case of LYON CC IN2P3, a similar script ```jobsubmission.sh``` is also available. Parameters are similar, but the sbatch specifics default are (should be more than enough):
```
jobtime="1-00:00"
mem="6G"
nCPU="1"
```
For the Rapidity cross check studies, similar scripts are provided.