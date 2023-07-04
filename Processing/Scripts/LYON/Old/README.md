 Scripts to run analysis using Condor at CERN

## Basic usage


- launchMult.sh : performs all selections over all input samples. You have to set
 - 3 parameters in the script
 - a list of samples following the format of list_samples.txt 
Then run the script with
```
source launchMult.sh
```
This launches one set of jobs for each selection. Each job of the set runs over one sample

- launchSystSF.sh : performs whatever selection you want over whatever sample you want.
In addition, runs the lepton SF systematic you input. Given that running this potentially slows down the execution
the jobs are splitted in nEvents (settable parameter).One set of jobs corresponds then to one sample. **Look inside the script to see what should be set up before running**.
The list of samples is now a bit different : the file list should have a format like syst_samples.txt where a line is nTotEvents sampleName.

Exemple running below :
```
./launchSyst.sh ELECSF_USR_DOSYS reco
```

- launchSystCalib.sh : performs whatever selection you want over whatever sample you want.
In addition, runs the lepton calibration systematic you input. Here, the jobs are splitted in variations. One set of jobs still corresponds to one sample. **Look inside the script to see what should be set up before running**.
The file list format is again like syst_samples.txt where a line is nTotEvents sampleName.

Exemple running below :
```
./launchSystCalib.sh ELECCALIB_USR_SYSVAR
```




