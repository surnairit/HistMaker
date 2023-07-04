# HistMaker Plotting

## GetHistos

Hereafter is the description of v0.1 of GetPlots utility. It is intended to get plots (and some other things) from the HistMaker output. 

```
Setup
```
* Run `setup.sh` (not necessary if HistMaker setup was done before).
* Compile with `compile.sh`.

```
Options
```
By default the script picks the files from /eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/pTWvariations_2019_v02.7/
and puts the control plots with all the systematics plots into /Production/ for all channels, energies and observables. 
The options allow you to change these parameters:
* `--in` defines the input position assuming that the internal folder structure is the same as in default 
* `--out` where the output goes.
* `--channel` allows to pick one or several channels. Should look like `plusenu,minusenu,plusmunu,minusmunu`, separated by comma if many channels are added. All the channels are included by default.
* `--sqrts` - 5 or 13 (both by default).
* `--obs` Picks a specific observable. Should be separated by comma if several observables are picked: `lPt_cut7,SET_cut7,SETUE_cut7,lEta_cut7,mT_cut7,met_cut7,WpT_Reco_cut7`. All the histos are included by default.
* `--mode` Three modes are possible. `dobkg` - produces root files with background-subtracted data histos and variations. `donom` - produces control plots without systematics uncertainties (way quicker). `dosys` - control plots with systematics + systematic breakdown plots (default option).  

Examples: 

```
./GetPlots --out Production/ --obs WpT_Reco_cut7  
```
Gets inputs from the default folder and produces uT control plots with systematics for all channels and energies.
```
./GetPlots --out /eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/for_Nancy --mode dobkg
```
Produces background-subtracted data variation histos for unfolding studies.

```
./GetPlots --in /eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20191115_maarten_pTWvariations --out Production/ --channel minusenu,plusmunu --sqrts 5 --obs WpT_Reco_cut7,mT_cut7 --mode donom 
```


Please send any bugreports, comments and suggestions to mykola.khandoga@cern.ch