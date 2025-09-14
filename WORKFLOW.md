
## setup, from the main HistMaker directory

   source setup.sh

   mkdir /your/working/directory
   
   cd /your/working/directory

## Jobs (few days)

   $WZDIR/Processing/Scripts/mWscript_doAllElectrons.sh -s 5
   $WZDIR/Processing/Scripts/mWscript_doAllElectrons.sh -s 13

   $WZDIR/Processing/Scripts/mWscript_doAllMuons.sh -s 5
   $WZDIR/Processing/Scripts/mWscript_doAllMuons.sh -s 13

   TODO : add check_jobs bit
   
Results are found in $HISTDIR/histograms/OUTPUT_DIR

## Merging

   $WZDIR/Processing/Scripts/submit_jobmerger_CONDOR.sh --inputdir $HISTDIR/histograms/OUTPUT_DIR
   
Results are found in $HISTDIR/histograms/OUTPUT_DIR_merge

## Multijet background

   $WZDIR/../Scripts/MultijetScripts/runMJ.sh --inputdir $HISTDIR/histograms/OUTPUT_DIR_merge
   
Results are found in $HISTDIR/histograms/OUTPUT_DIR_merge/MultijetResults

## Systematics validation

   TODO
   
## Data/MC Control plots

   TODO
   
## Fit inputs

   TODO
   
## Fit

   TODO
