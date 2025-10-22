#!/bin/bash

script=$WZDIR/../Scripts/merge_muon_simfit_syst_files.py

for y in 1516 17 18; do
   python $script Calib_data${y}_L3_Phi_Data_merged.root Calib_data${y}_L3_Phi_Data.root Calib_data${y}_L3_Phi_*_Data.root
   python $script Calib_data${y}_L4_SimFit_Data_merged.root Calib_data${y}_L4_SimFit_Data.root Calib_data${y}_L4_SimFit_*_Data.root
   python $script Calib_data${y}_L4_SimFit_MC_merged.root Calib_data${y}_L4_SimFit_MC.root Calib_data${y}_L4_SimFit_*_MC.root
done