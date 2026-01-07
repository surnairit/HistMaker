# Control plots for mZ

This directory contains a script to produce control plots for mZ and producing 3 sets of slides (one per year) with the most relevant ones. These control plots include some data-MC comparisons (mumu and emu regions) as well as MC-MC comparisons for systematic uncertainties.

```
Usage:
source ${WZDIR}/Scripts/controlplots_Zmass/controlplots_mz.sh <location of HistMaker output> <output directory for plots>

Example:
source ${WZDIR}/Scripts/controlplots_Zmass/controlplots_mz.sh /histograms/v20251219_echapon_prod_ZmassAnalysis_SimFit /pbs/home/e/echapon/private/HistMaker/Processing/controlplots_mz
```

**IMPORTANT**: it is mandatory to use absolute paths for both arguments.