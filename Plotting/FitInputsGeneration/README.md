
# GETTING FIT INPUTS

To produce fit inputs the script ```config_FitInputs.sh``` can be used locally and ```submit_condor.sh``` for CONDOR LXPLUS. The only variable needed is the production directory name (Histograms from ```HistMaker```). 
```
source config_FitInputs.sh --inputdir vXXXXYYZZ_username_prod_WmassAnalysis
```
This will run the fit inputs for all the observables and categories available. The output will be saved in the same directory and option ```--outdir``` can be used to saved the result in another location. Options available are (default values)
```
--PDFset CT18ANNLO --resummation DYTURBO --observable mT --processes array
```
The processes below can be used comma separated process1,process2,...
```
processes=("minusenu5TeV" "plusenu5TeV" "minusmunu5TeV" "plusmunu5TeV" "minusenu13TeV" "plusenu13TeV" "minusmunu13TeV" "plusmunu13TeV")
```
By default, the code run over all of them.

#JOB SUBMISSION
Condor parallelized the job submission and only the ```--inputdir``` is needed. The option ```--outdir``` is optional, as well as the others. Condor jobs run over all the observables, flavours, CME and categories (2D and 1D).
```
source submit_condor.sh --inputdir vXXXXYYZZ_username_prod_WmassAnalysis
```

NOTE: CT18ANLLO is default one and tested, other PDF sets need a bit more of work as well as SCETLIB resummation.