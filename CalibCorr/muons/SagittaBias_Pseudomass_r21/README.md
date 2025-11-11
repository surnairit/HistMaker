# Sagitta bias correction with the pseudomass method
See https://indico.cern.ch/event/1556545/contributions/6570369/attachments/3096789/5486349/update2juillet.pdf

Results are available with or without accounting for $\Delta_0$, which is the sagitta bias in MC. 
Best agreement agreement with MCP results (varmin method) is found using **withDelta0** results.

## Important notice
Even though these corrections have been derived using the pseudomass method, **the correct setting to use for HistMaker 
is `MUONCALIB_SAGCORR_STYLE :   MCP`**, as opposed to what was indicated in a previous version of this file. This is because 
the correction is applied using the same formula as the one from MCP, derived using the varmin method. 
`MUONCALIB_SAGCORR_STYLE :   PseudoMass` should be reserved to the corrections used for the Z mass, which use a different definition
of the sagitta bias (using p instead of pt), and uses a two-step correction (2D in eta-phi, then 1D in eta).

## How to use these corrections
Corrections are available for several pseudomass fitting ranges: 40-180 (default), 55-140, 65-115.
Files now contain both withD0 and withoutD0 histograms, and are stored under withD0. withD0 histograms should be used.

Example config for 2017 and CB:
```
MUONCALIB_SAG_ONDATA	: 	1
MUONCALIB_SAGCORR_STYLE :       MCP
MUONCALIB_SAG_DIR	: 	# empty = default = $WZDIR/CalibCorr
MUONCALIB_SAG_FILE	: 	muons/SagittaBias_PseudoMass_r21/Data17_vs_mc16d_minimalVars.root
MUONCALIB_SAG_HIST	: 	dSagitta_withD0_CB_m40_180
MUONCALIB_SAGCORR_HISTONAME_UNC	: 	dSagittaErr_withD0_CB_m40_180
```