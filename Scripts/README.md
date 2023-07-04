# Sherpa split/merge script

Sherpa 13 TeV W and Z samples come currently with an inconvenient
usage:
* max(PT,HT) and b/c/light slicing creates 14 samples
* a handful of large weight events create spikes and need to be reset
  to unity weight by hand
* W samples merge W+ and W-

The `splitsherpa.py` script deals with all these issues by reading and
writing out with small changes the events and applying the following
modifications:
* W+ and W- events are written to different ntuples
* large-weight events are set to 1
* weights are renormalised such, that a full processing corresponds to the
  same equivalent luminosity
* the "mcChannelNumber" is increased by 100000(200000) for W+ and Z (W-) samples

Typical usage:
```
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/\*13TeV\*364\*Sherpa\*Wmunu\* --outputfile1 /scratch/jkretz/Sherpa_Wplusmunu --outputfile2 /scratch/jkretz/Sherpa_Wminmunu >& log_Wmunu &
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/\*13TeV\*364\*Sherpa\*Zmumu\* --outputfile1 /scratch/jkretz/Sherpa_Zmumu >& log_Zmumu &
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/\*13TeV\*364\*Sherpa\*Zee\* --outputfile1 /scratch/jkretz/Sherpa_Zee >& log_Zee &
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/\*13TeV\*364\*Sherpa\*Wenu\* --outputfile1 /scratch/jkretz/Sherpa_Wplusenu --outputfile2 /scratch/jkretz/Sherpa_Wminenu >& log_Wenu &
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/mc16_5TeV.364384.Sherpa_225_NNPDF30NNLO_Wenu.e7094_e5984_s3238_r10243_r10210_p3665.txt --outputfile1 /scratch/jkretz/Sherpa_Wplusenu_5TeV --outputfile2 /scratch/jkretz/Sherpa_Wminenu_5TeV >& log_Wenu_5TeV &
stdbuf -oL python ./splitsherpa.py --inputfiles ../Processing/Inputs/liverpool/April2019/mc16_5TeV.364385.Sherpa_225_NNPDF30NNLO_Wmunu.e7094_e5984_s3238_r10243_r10210_p3665.txt --outputfile1 /scratch/jkretz/Sherpa_Wplusmunu_5TeV --outputfile2 /scratch/jkretz/Sherpa_Wminmunu_5TeV >& log_Wmunu_5TeV &
```
Obviously, paths need to be adapted in case! The `stdbuf -oL` simply ensures
that the redirected output is flushed to the log file while the job runs.

Then, the resulting files can be merged via `hadd`, if desired (or,
they could be processed in one go, but different files), there is
a script (that requires manual changes) called `merge_splitsherpa.sh`.
