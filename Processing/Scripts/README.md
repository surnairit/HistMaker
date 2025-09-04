# Collection of scripts for batch submission and further processing

## Scripts for batch running
Batch job submission and monitoring is now handled with two python scripts, `submit_jobs.py` and `check_jobs.py`. They are designed to support both HTCondor and Slurm. The batch system is inferred from the value of the `HMSITE` environment variable. The interface (command-line options) to `submit-jobs.py` extends the one of the old `genConfig.sh` scripts, such that higher-level scripts (see e.g. `mWScripts` or the old `Production`) can be easily updated. There is no equivalent to the old `launchConfig.sh`, which is not needed anymore.

### Submitting jobs: `submit_jobs.py`
```
usage: submit_jobs.py [-h] -a ANALYSIS -s SAMPLES [SAMPLES ...] [-r RECONF] [-t VARTAG] [-o OUTPUT] [-v VERSIONTAG] [-n NEVTPERJOB] [-f OUTSUFF] [-m HMOPTS] [-c JOBDB] [-q QUEUE] [--flavour FLAVOUR]
                      [--jobtime JOBTIME] [--memory MEMORY] [--nCPU NCPU] [--maxretries MAXRETRIES] [-d] [--batch BATCH] [--archive ARCHIVE] [--script SCRIPT]

optional arguments:
  -h, --help            show this help message and exit

Job definition:
  Arguments for defining the contents of the jobs

  -a ANALYSIS, --analysis ANALYSIS
                        config file (relative to $WZDIR/Config) (default: pTWanalysis/ptwminusenu_DATA_5TeV.config)
  -s SAMPLES [SAMPLES ...], --samples SAMPLES [SAMPLES ...]
                        TXT list file containing samples (need to provide the full path) (default: nevt_signal_samples.txt)
  -r RECONF, --reconf RECONF
                        reconf string to be passed to the executable (default: )
  -t VARTAG, --vartag VARTAG
                        Vartiation tag (typically Nominal or some systematics) (default: Nominal)
  -o OUTPUT, --output OUTPUT
                        place where to write files (default: /sps/atlas/groups/WMass//histograms/v20250903_echapon)
  -v VERSIONTAG, --versiontag VERSIONTAG
                        Version tag (default: )
  -n NEVTPERJOB, --nEvtPerJob NEVTPERJOB
                        Number of events processed per job (default: 2500000)
  -f OUTSUFF, --outsuff OUTSUFF
                        Suffix to be added to output files (default: )
  -m HMOPTS, --hmopts HMOPTS
                        Additional arguments for HistMaker (default: )
  -c JOBDB, --commandfile JOBDB, --jobdb JOBDB
                        CSV used for job management (default: job_db_20250903_095823_1aedc255b4.csv)

Job submission:
  Arguments related to job submission

  -q QUEUE, --queue QUEUE
                        HTCondor queue (default: testmatch)
  --flavour FLAVOUR     job flavour (if "huge", request 10 GB memory) (default: )
  --jobtime JOBTIME     Requested job time (default: 0-08:00)
  --memory MEMORY       Requested memory (default: 4GB)
  --nCPU NCPU           Requested number of CPUs per job (default: 1)
  --maxretries MAXRETRIES
                        Automatic job resubmission (default: 0)
  -d, --dryrun          only create files, do not actually submit jobs (default: False)
  --batch BATCH         Batch system (default: SLURM)
  --archive ARCHIVE     Re-use existing archive and all submission scripts therein. Special cases: "latest" to re-use the latest archive. (default: latest)
  --script SCRIPT       Use this script instead of trying to create a new one (default: )
```

* The "Job definition" options are the same as from the ol `genConfig.sh` scripts.
* The "Job submission" options are dedicated to tuning the job time, memory, etc.
  * All required inputs (binaries, libraries, configuration files, `CalibCorr`) are shipped to the working nodes using an archive created by `submit_jobs.py`. The latest one found in the working directory will be re-used by default. A different one can be specified with the `--archive` option.
* Information about the submitted jobs (job ID, script, output file, archive, options...) will be save to a CSV file, which name can be configured using the `-c` option.


### Monitoring and re-submitting jobs: `check_jobs.py`
```
usage: check_jobs.py [-h] --jobdb JOBDB [JOBDB ...] [--jobdb_updated JOBDB_UPDATED] [--checkfiles] [--resubmit] [--yes] [--archive ARCHIVE]

optional arguments:
  -h, --help            show this help message and exit
  --jobdb JOBDB [JOBDB ...]
                        Path to job DB file(s) to check (in CSV format, created by submit_jobs.py) (default: None)
  --jobdb_updated JOBDB_UPDATED
                        Path to job DB file updated by this script (default: job_db_updated_20250903_105409.csv)
  --checkfiles, -cf     Check if output files are valid (default: False)
  --resubmit            Go ahead and resubmit failed jobs (default: False)
  --yes, -y             Do no ask for confirmation before resubmitting (default: False)
  --archive ARCHIVE     Overwrite archive with this one. Special cases: "latest" to re-use the latest archive. (default: )
```

This script will check the status of all jobs found in the provided CSV file(s), and create a new, updated CSV file. 
* If the `-cf` flag is provided, it will check if the output of completed jobs is present, and if it is non-empty (i.e. if it contains any cutflow histogram which first bin is nonzero).
* If the `--resubmit` flag is provided, failed jobs (or cancelled, or which output is found to be missing or empty) will be resubmitted, upon confirmation from the user. If the `--yes` or `-y` flag is also provided, no confirmation is required.


## Collecting the output
Some samples are too large to be processed in a single job. `haddall.sh` will automatically combine the outputs of different jobs for the same process. The original output will be kept in `Nominal_unmerged`, while the merged outputs will go to `Nominal` (and similarly for systematics).

Example usage:

```
cd ${HISTDIR}/histograms/v20250902_echapon_prod_WmassAnalysis
haddall.sh WmassAnalysis_wminusmunu_MC_5TeV
```

To do everything in one go:

```
cd ${HISTDIR}/histograms/v20250902_echapon_prod_WmassAnalysis
for dir in WmassAnalysis*; do haddall.sh $dir; done
```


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

