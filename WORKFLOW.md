
## setup, from the main HistMaker directory
```
   source setup.sh
   export WORKDIR=/your/working/directory
   mkdir -p $WORKDIR
   cd $WORKDIR
```
## Jobs (few days)
```
   $WZDIR/Processing/Scripts/mWscript_doAllElectrons.sh -s 5
   $WZDIR/Processing/Scripts/mWscript_doAllElectrons.sh -s 13

   $WZDIR/Processing/Scripts/mWscript_doAllMuons.sh -s 5
   $WZDIR/Processing/Scripts/mWscript_doAllMuons.sh -s 13

   TODO : add check_jobs bit
```
Results are in $HISTDIR/histograms/OUTPUTDIR

## Merging (few hours)
```
   $WZDIR/Processing/Scripts/submit_jobmerger_CONDOR.sh --inputdir $HISTDIR/histograms/OUTPUT_DIR
```   
Results are in $HISTDIR/histograms/OUTPUTDIR_merge

## Multijet background (<one hour)
```
   cd $WORKDIR
   ln -s $HISTDIR/histograms/OUTPUT_DIR_merge .
   $WZDIR/../Scripts/MultijetScripts/runMJ.sh --inputdir ./OUTPUTDIR_merge
```   
Results are in $WORKDIR/OUTPUTDIR_merge/MultijetResults

## Systematics validation
```
   TODO
```
Results are in $WORKDIR/OUTPUTDIR_merge/Validation

## Data/MC Control plots
```
   TODO
```
Results are in $WORKDIR/OUTPUTDIR_merge/ControlPlots

## Fit inputs
```
   TODO
```  
Results are in $WORKDIR/OUTPUTDIR_merge/FitInputs

## Fit
```
   TODO
```
Results are in $WORKDIR/OUTPUTDIR_merge/FitResults

## Move to Official area (careful!!)

TODO