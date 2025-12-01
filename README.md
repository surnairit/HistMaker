

# VERSIONS

### For next version

TODO : see #61

### v20250801

Histograms : 
/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250801

Updates : see #60

### v20250628

Histograms : 
/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250628

Updates : #57

### v20250621

Histograms : 
/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250621

Updates : #55

### v20250526

Histograms : 
/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/Official/v20250526

Updates : see #53

Nominal distributions only

### v20250510

Histograms : 
/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20250510

- signal MC; new minitrees
- post-processing checks : PDF and SF variations
- document commit, code, configuration used for a particular histogram production
- "Precision" release 21 calibrations (EGamma, MCP) (update submission scripts)
- DyTurbo predictions (pT, y, M, Ai)

### v20240629

Smooth efficiency scale factors.
Developments for post-processing checks : electron and muon calibdation

### v20240603

Version from Zhibo's thesis, migrated to new repository.
Added pTnu and 2D (pTl,mT), (pTl,pTn), (mT,pTn) histograms.


# COMPACT WORKFLOW

[HistMaker/WORKFLOW.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/WORKFLOW.md?ref_type=heads)

# DETAILED HOW-TO

### Running jobs

[HistMaker/Processing/Scripts/mWScripts/README.jobs](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Processing/Scripts/mWScripts/README.jobs?ref_type=heads)

### Multijet Estimation

[HistMaker/Scripts/MultijetScripts/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Scripts/MultijetScripts/README.md?ref_type=heads)

### Control plots W/Z

[HistMaker/Plotting/Wchecks/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Plotting/Wchecks/README.md?ref_type=heads)

[HistMaker/Plotting/Zchecks/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Plotting/Zchecks/README.md?ref_type=heads)

### Validation (systematic variations)

[HistMaker/Plotting/Validation/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Plotting/Validation/README.md?ref_type=heads)

### Merge 17 + 18 jobs at 13 TeV (Inluding 5TeV if)
[HistMaker/Plotting/Scripts/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Processing/Scripts/README.md?ref_type=heads)

### Fit inputs

[HistMaker/Plotting/Scripts/README.md](https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/-/blob/master/Plotting/FitInputsGeneration/README.md?ref_type=heads)

see #46

# INSTALLATION

## Setup ATLAS environment (not needed on lxlpus before setupATLAS):

```
export ATLAS_LOCAL_ROOT_BASE=/cvmfs/atlas.cern.ch/repo/ATLASLocalRootBase
alias setupATLAS='source ${ATLAS_LOCAL_ROOT_BASE}/user/atlasLocalSetup.sh'
export ALRB_localConfigDir=$HOME/localConfig
setupATLAS
```

## Setup GIT:

```
lsetup git
git config --global user.name "Your Name"
git config --global user.email "your.name@cern.ch"
git config --global push.default simple
git config --global http.postBuffer 1048576000
git config --global http.emptyAuth true # Required on CC7

# be nice with git LFS
git config --global lfs.concurrenttransfers 3
git config --global lfs.transfer.maxretries 3
```

## Create ssh key (if not done already):
```
ssh-keygen -t rsa -b 4096 -C "your.name@cern.ch"
```
presse Enter at each prompt. There should be a file namned '.ssh/id_rsa.pub' in your home
(or a different name if you chose another one), copy the content to the clipboard and connect to https://gitlab.cern.ch.
Click your user icon (top right), 'settings', then 'ssh Keys' (left-hand sidebar). Paste your key in the 'Key' field, put some title to it, click 'Add Key'.

If you used a different name than id_rsa.pub you will have to type, before using git (replace id_rsa with your custom name) :
```
eval $(ssh-agent -s)
ssh-add ~/id_rsa
```

## Check out the package:

```
mkdir MotorHead
cd MotorHead
git clone --recursive ssh://git@gitlab.cern.ch:7999/atlas-physics/sm/wz/mw-lowmu/HistMaker.git
```


## Setup:

```
cd HistMaker  
source setup.sh
```

Proceed to directories `Processing` and `Plotting`, which have further intstructions.

## Tips to develop with GIT

### Start a new project

Bring you local clone up-to-date with the main repository to see what
everybody else has been working on:

```
git fetch
```

Git isolates fetched content as a from existing local content, `git
fetch` has no effect on your local development work.

To create a branch to develop your changes based on another branch
(like EXISTING_BRANCH_NAME or master)
```
git checkout -b MY_BRANCH_NAME origin/master --no-track
``` 
or switch to an existing branch:
```
git branch -av
git checkout origin/EXISTING_BRANCH_NAME --track
```

* The `-a` option shows all local and remote branches.
* The `--track` command create a locally tracked branch that have a
  direct relationship to a remote branch. If you’re on a tracking
  branch and type `git pull`, Git automatically knows which server to
  fetch from and branch to merge into.
* If you want to switch to a local branch already tracked you don't need
  the `--track` command.


Now make your development...

* to list changed files in the working directory:
```
git status
``` 
* to show changes of tracked files not yet staged
```
git diff
``` 
* to upload changes on the server
```
git commit -m "commit message"
git push origin -u MY_BRANCH_NAME
```
  by specifying the option `-u`, the local branch is set up to track
  the newly created branch in the remote repository

When you finished your development and with to merge MY_BRANCH_NAME with master
* you can do this directly on the web page :
  https://gitlab.cern.ch/atlas-physics/sm/wz/mw-lowmu/HistMaker/branches and push on
  the bottom merge request
* or use the command line, see web page or
  https://confluence.atlassian.com/bitbucket/use-a-git-branch-to-merge-a-file-681902555.html
```
git checkout master
git merge MY_BRANCH_NAME
git push origin master
```
** Currently the master is protected, merges to it have to be requested and accepted by the maintainers **
If git found conflicts, you need to resolve them before commit and
merge your branch into master.

Eventually, delete the branch, either using web page (where you merged) or:
```
git branch -d MY_BRANCH_NAME
```
