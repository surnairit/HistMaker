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

## Merging HistMaker jobs 5TeV and 13TeV (17 + 18)
This file is in charge of merging the samples obtained from HistMaker. It runs ```haddall.sh``` internally. The only script to be used is ```submit_jobmerger_CONDOR.sh``` if you are running in CONDOR LXPLUS or ```submit_jobmerge_SLURM.sh``` if CC IN2P3 (LYON). The script should be use as:
```
source submit_jobmerger_CONDOR.sh --inputdir vXXXXYYZZ_username_prod_WmassAnalysis
```
Samples should be located in the ```atlasgroupdisk```. The final merged files will be localted in the same disk, in a directory  ```vXXXXYYZZ_username_prod_WmassAnalysis_hadd``` (_hadd added at the end). In case the files need to be saved in another path, the option ```--outdir``` can be used.
```
source submit_jobmerger_CONDOR.sh --inputdir vXXXXYYZZ_username_prod_WmassAnalysis --outdir /my/output/path/
```
Inside the outdir a directory ```vXXXXYYZZ_username_prod_WmassAnalysis_hadd``` will be created. For Rapidity Cross Checks the scripts ```submit_RapidityXcheck_CONDOR(SLURM).sh``` are available using the same format.