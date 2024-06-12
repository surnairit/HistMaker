#!/bin/bash

# MC
mcs="user.echapon.mc20_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.PHYS.e3601_s3681_r13144_r13146_p5855_v20240513_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.PHYS.e3601_s3681_r13145_r13146_p5855_v20240513_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.PHYS.e3601_s3681_r13167_r13146_p5855_v20240513_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PhPy8EG_A14_ttbar_hdamp258p75_allhad.PHYS.e6337_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PhPy8EG_A14_ttbar_hdamp258p75_dil.PHYS.e6348_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PhPy8EG_A14_ttbar_hdamp258p75_nonallhad.PHYS.e6337_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPy8EG_CT10nloME_AZNLOCTEQ6L1_WWlvlv.PHYS.e4616_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPy8EG_CT10nloME_AZNLOCTEQ6L1_WZlvll_mll4.PHYS.e4475_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPy8EG_CT10nloME_AZNLOCTEQ6L1_ZZllll_mll4.PHYS.e4475_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPy8EG_CT10nloME_AZNLOCTEQ6L1_ZZvvll_mll4.PHYS.e4475_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Ztautau.PHYS.e3601_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.Pythia8B_A14_NNPDF23LO_bbTomu15.PHYS.e3878_s3681_r13145_r13146_p5855_v20240328_outTree.root"
mcs=${mcs}" user.echapon.mc20_13TeV.Pythia8B_A14_NNPDF23LO_ccTomu15.PHYS.e3878_s3681_r13145_r13146_p5855_v20240328_outTree.root"

for dsin in ${mcs}; do
   dsout=`echo $dsin | sed 's/_13TeV//g' | sed 's/outTree.root/skimmed_v3/g' | sed 's/\.PHYS//g' | sed 's/PowhegPythia8EvtGen_AZNLOCTEQ6L1_//g' | sed 's/PhPy8EG_A14_ttbar_hdamp258p75/ttbar/g' | sed 's/PowhegPy8EG_CT10nloME_AZNLOCTEQ6L1_//g' | sed 's/Pythia8B_A14_NNPDF23LO_//g'`
   echo $dsin $dsout
   prun --exec "source run.sh %IN" --inDS $dsin --outDS $dsout --output outTree_skimmed.root
done

# data
datas="user.echapon.data15_13TeV.periodAllYear.physics_Main.PHYS.grp15_v01_p5631_v03_outTree.root"
datas=${datas}" user.echapon.data16_13TeV.periodAllYear.physics_Main.PHYS.grp16_v01_p5631_v03_outTree.root"
datas=${datas}" user.echapon.data18_13TeV.periodAllYear.physics_Main.PHYS.grp18_v01_p5631_v03_outTree.root"
datas=${datas}" user.echapon.data17_13TeV.periodAllYear.physics_Main.PHYS.grp17_v01_p5631_v02_outTree.root"

for dsin in $datas; do
   dsout=`echo $dsin | sed 's/outTree.root/skimmed_v3/g'`
   echo $dsin $dsout
   prun --exec "source run.sh %IN" --inDS $dsin --outDS $dsout --output outTree_skimmed.root
done
