# Plotting_Z

This directory holds a collection of python scripts for plotting the output of HistMaker, specifically targetting the Z mass analysis.

**Important**: scripts in this page require sourcing `setup.sh` first. This works both for Lyon and CERN (lxplus).

Main scripts (some help can be obtained from all of them with `python3 script.py --help`):
- `plotAllAuto.py`: automatically crawls inside the HistMaker outputs and prints plots, putting data and MC together. See `--help` for a list of options. NB: it requires a JSON config file (`--config config.json`), formatted as the example one provided in this directory. You should adjust the list of files (histo files produced by HistMaker) and samples to your case.
- `plotMuSystVariations.py`: plot muon syst variations (scale, resolution...).
- `plotTemplateVariations.py`: plot template variations (i.e. mass and width reweightings of the Z mass).
- `plotThVariations.py`: plot theory variations (scales and PDFs).
  - This is using LHAPDF.

Additional files (not to be used directly):
- `plot_tools.py`: contains all the functions called by the scripts above.
- `MyCanvas.C`: help class (in C) with convenient generic plotting functions.
- `lhapdf_utils.h`: some functions for handling usual tasks using LHAPDF.
- `tdrstyle.C`: ROOT style used by `MyCanvas.C`.
