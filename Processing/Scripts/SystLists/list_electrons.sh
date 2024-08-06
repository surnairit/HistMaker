#!/bin/bash

HistMaker \
    --config /pbs/home/m/maarten/Atlas/LowMu/HistMaker_NEW/Processing/Config/WmassAnalysis/wplusenu_MC_13TeV.config \
    --inputs /pbs/home/m/maarten/Atlas/LowMu/HistMaker_NEW/Processing/Scripts/Production/test2_electrons.txt \
    --outfile /tmp/list_electrons.root --confpath /pbs/home/m/maarten/Atlas/LowMu/HistMaker_NEW/Processing/Config \
    --reconf "WRITESYSNAMESFILES : 1 ; SYSNAMESFILE_PATH : minitree_syst_el.txt" --first 0 --last 100000 --sqrts 13 --isMC 1
