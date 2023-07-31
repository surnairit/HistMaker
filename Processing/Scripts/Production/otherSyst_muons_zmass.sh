#!/bin/bash


sqrts=5
analysis=pTWanalysis
channel=wminusmunu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-d]"
    echo
    echo  Default value:
    echo "sqrts = 5"
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo "channel = wminusmunu (other allowed values wplusmunu, zmumu)"
    echo
    echo "If option -d is provided, jobs are not submitted"
    echo
    exit 0
}

while getopts "hs:a:c:" option; do
    case "$option" in
	h) usage;;
	s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
   d) dryrun=true;;
    esac
done

if [[ $analysis == "pTWanalysis" ]]; then
  BootStore_data="WpT_Reco"
  BootStore_mc="WpT_Reco,WpT_Truth_${sqrts}TeV"
  BootVeto_data="_sumEtUE,Truth"
  BootVeto_mc="_sumEtUE"
elif [[ $analysis == "pTZanalysis" ]]; then
  BootStore_data="ZpT_Reco,uT"
  BootStore_mc="ZpT_Reco,ZpT_Truth,uT"
  BootVeto_mc="_pred"
fi

# Variations
NPERJOB=10000000

if [ $sqrts -eq 13 ]; then
    genConfig.sh -c commands_${analysis}_bstr_data18_${channel}_${sqrts}TeV.list  -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -n ${NPERJOB} \
	-s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list \
	-r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_STORE : [${BootStore_data}] ; REWEIGHTERS_VETO : [${BootVeto_data}]" -t Bootstrap -v prod_${analysis}
fi

genConfig.sh -c commands_${analysis}_bstr_data_${channel}_${sqrts}TeV.list  -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -n ${NPERJOB} \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_STORE : [${BootStore_data}] ; REWEIGHTERS_VETO : [${BootVeto_data}]" -t Bootstrap -v prod_${analysis}

#################
##
#   Signal MC Bootstrap
#

genConfig.sh -c commands_${analysis}_bstr_sig_${channel}_${sqrts}TeV.list   -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -n ${NPERJOB} \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_SEL : [Event, Truth] ; REWEIGHTERS_STORE : [${BootStore_mc}] ; REWEIGHTERS_VETO : [${BootVeto_mc}]" -t Bootstrap -v prod_${analysis}



genConfig.sh -c commands_${analysis}_norm_bkg_${channel}_${sqrts}TeV.list   -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v prod_${analysis}

genConfig.sh -c commands_${analysis}_norm_sig_${channel}_${sqrts}TeV.list   -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v prod_${analysis}

#scale factors

genConfig.sh -c commands_${analysis}_SFtrig_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [trig]"  -t MuonSF_trig -v prod_${analysis}

genConfig.sh -c commands_${analysis}_SFttva_sig_${channel}_${sqrts}TeV.list   -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [ttva]"    -t MuonSF_ttva -v prod_${analysis}

genConfig.sh -c commands_${analysis}_SFiso_sig_${channel}_${sqrts}TeV.list  -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [iso]"   -t MuonSF_iso -v prod_${analysis}

genConfig.sh -c commands_${analysis}_SFreco_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [reco]"  -t MuonSF_reco -v prod_${analysis}

#muon calibration
# now done in mucalibsyst.sh
#for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
#    genConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#	-s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list \
#	-r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v prod_${analysis}
#done

# Submit

if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_bstr_data_${channel}_${sqrts}TeV.list -q huge
   launchConfig.sh -c commands_${analysis}_bstr_sig_${channel}_${sqrts}TeV.list -q huge
   launchConfig.sh -c commands_${analysis}_norm_bkg_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_norm_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_SFtrig_sig_${channel}_${sqrts}TeV.list -q huge
   launchConfig.sh -c commands_${analysis}_SFttva_sig_${channel}_${sqrts}TeV.list -q huge
   launchConfig.sh -c commands_${analysis}_SFiso_sig_${channel}_${sqrts}TeV.list -q huge
   launchConfig.sh -c commands_${analysis}_SFreco_sig_${channel}_${sqrts}TeV.list -q huge
   #
   if [ $sqrts -eq 13 ]; then
      echo "coucou"
      launchConfig.sh -c commands_${analysis}_bstr_data18_${channel}_${sqrts}TeV.list -q huge
   fi

   #muon calibration
   # now done in mucalibsyst.sh
   #for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
   #  launchConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list
   #done
fi


