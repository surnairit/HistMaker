#!/bin/bash


HistMaker --config $WZDIR/Config/WmassAnalysis_Monica/wminusenu_MC_5TeV.config \
          --inputs ../Inputs/Samples_CERN_December2024/mc16_13TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r11165.txt \
          --outfile test_1.root \
          --last 1000 \
          --isMC 1 \
          --reconf "RECOILCALIB_POWHEGV2_5TeVPATCH : true"

