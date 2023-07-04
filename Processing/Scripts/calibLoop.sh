#!/bin/bash

nevt=50000

HistMaker \
    --config ../Config/SigmaWanalysis/wplusenuanalysis_MC_5TeV.config \
    --inputs ../Inputs/cern_eos/mc16_5TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.txt \
    --outfile  outputs_Nominal.root --last $nevt \
    --reconf 'ELECCALIB_USR_SYSVAR  :  Nominal'
mv wplusenuanalysis_MC_5TeV_mod.config wplusenuanalysis_MC_5TeV_Nominal.config

for sysvar in scaleUp scaleDown; do

    for sysbin in {10..14}; do

	echo $sysvar $sysbin
	HistMaker \
	    --config ../Config/SigmaWanalysis/wplusenuanalysis_MC_5TeV.config \
	    --inputs ../Inputs/cern_eos/mc16_5TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.txt \
	    --outfile  outputs_${sysvar}_${sysbin}.root --last $nevt \
	    --reconf "ELECCALIB_USR_SYSVAR  :  ${sysvar};ELECCALIB_USR_SYSBIN  :  ${sysbin}"
	mv wplusenuanalysis_MC_5TeV_mod.config wplusenuanalysis_MC_5TeV_${sysvar}_${sysbin}.config

    done

done
