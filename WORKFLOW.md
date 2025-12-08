
## setup, from the main HistMaker directory
```
   source setup.sh
   cd Processing; source ./compile.sh
   export WORKDIR=/your/working/directory
   mkdir -p $WORKDIR
   cd $WORKDIR
```
## Processing (few days)

Nominal distributions (W, Z, MJ):
```
   $WZDIR/Scripts/mWScripts/mWscript_doAllNominal.sh -s 5
   $WZDIR/Scripts/mWScripts/mWscript_doAllNominal.sh -s 13
```
All jobs, includding systematic variations:
```
   $WZDIR/Scripts/mWScripts/mWscript_doAllElectrons.sh -s 5
   $WZDIR/Scripts/mWScripts/mWscript_doAllElectrons.sh -s 13
   $WZDIR/Scripts/mWScripts/mWscript_doAllMuons.sh -s 5
   $WZDIR/Scripts/mWScripts/mWscript_doAllMuons.sh -s 13
```
Check jobs during and after execution:
```
   TODO : add check_jobs example
```
Results are in \$HISTDIR/histograms/\$OUTDIR, eg.
```
   OUTDIR=v20250822_boonekam_prod_WmassAnalysis
```

## Merging (few hours)
```
   $WZDIR/Scripts/submit_jobmerger_CONDOR.sh --inputdir $OUTDIR
```   
The histograms from `$HISTDIR/histograms/$OUTDIR` will be merged. 
Make sure that `$OUTDIR` is the path to histograms, relative to `$HISTDIR/historams`, with no trailing `/`.
Results will be in `$HISTDIR/histograms/${OUTDIR}_merge`.

## Multijet background (<one hour)
```
   cd $WORKDIR
   $HMDIR/Scripts/MultijetScripts/run_MJ.sh --inputdir $HISTDIR/histograms/${OUTDIR}_merge
```   

Use "--doPlotBook" to produce summary plot books of the Fit Region and the Signal Region. 

Results are in \$WORKDIR/MultijetResults


## Systematics validation
```
   cd $WORKDIR
   $HMDIR/Plotting/Validation/validation.sh -d ${OUTDIR}_merge -c CHANNEL -v VARIATION
```
where
```
   CHANNEL=WmassAnalysis_wplusenu_MC_13TeV, etc
   VARIATION=MuCalibVar, ElCalibVar, PDFVar, PDF # to be completed : Recoil, SFs
```
Use "-h" for examples and options.

Results are in $WORKDIR/Validation_VARIATION


## Data/MC Control plots (<one hour)
```
   $HMDIR/Plotting/runControlPlots.sh --inputdir $HISTDIR/histograms/${OUTDIR}_merge
```
Results are in $WORKDIR/ControlPlots

## Fit inputs
```
   $HMDIR/Plotting/FitInputsGeneration/submit_CONDOR.sh --inputdir ${OUTDIR}_merge
```  
Results are in $WORKDIR/FitInputs
```
$HMDIR/Plotting/FitInputsGeneration/submit_CONDOR.sh --inputdir ${OUTDIR}_merge --outdir FITDIR
```
Results are in FITDIR

## Fit
```
   TODO
```
Results are in $WORKDIR/FitResults

## Move to Official area (careful!!)

TODO