#!/bin/bash
sqrts=5

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts]"
    echo
    echo  Default value:
    echo "sqrts = 5" 
    echo
    exit 0
}

while getopts "hs:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
    esac
done

# Variations

if [ $sqrts -eq 13 ]; then
  genConfig.sh -c commands_bstr_data18_wmmunu_${sqrts}TeV.list  -a pTWanalysis/ptwminusmunu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations

fi
genConfig.sh -c commands_bstr_data_wmmunu_${sqrts}TeV.list  -a pTWanalysis/ptwminusmunu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations
genConfig.sh -c commands_bstr_sig_wmmunu_${sqrts}TeV.list   -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations

genConfig.sh -c commands_norm_bkg_wmmunu_${sqrts}TeV.list   -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_backgrounds_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v pTWvariations
genConfig.sh -c commands_norm_sig_wmmunu_${sqrts}TeV.list   -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v pTWvariations

#scale factors
genConfig.sh -c commands_SFtrig_sig_wmmunu_${sqrts}TeV.list -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [trig]"  -t MuonSF_trig -v pTWvariations
genConfig.sh -c commands_SFttva_sig_wmmunu_${sqrts}TeV.list   -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [ttva]"    -t MuonSF_ttva -v pTWvariations
genConfig.sh -c commands_SFiso_sig_wmmunu_${sqrts}TeV.list  -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [iso]"   -t MuonSF_iso -v pTWvariations
genConfig.sh -c commands_SFreco_sig_wmmunu_${sqrts}TeV.list -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [reco]"  -t MuonSF_reco -v pTWvariations

#muon calibration
for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
  genConfig.sh -c commands_mucalibVar_${iVar}_sig_wmmunu_${sqrts}TeV.list -a pTWanalysis/ptwminusmunu_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusmunu_signal_${sqrts}TeV.list \
    -r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v pTWvariations
done

# Submit

launchConfig.sh -c commands_bstr_data_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_bstr_sig_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_norm_bkg_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_norm_sig_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_SFtrig_sig_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_SFttva_sig_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_SFiso_sig_wmmunu_${sqrts}TeV.list
launchConfig.sh -c commands_SFreco_sig_wmmunu_${sqrts}TeV.list

if [ $sqrts -eq 13 ]; then
  echo "coucou"
  launchConfig.sh -c commands_bstr_data18_wmmunu_${sqrts}TeV.list
fi

#muon calibration
for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
  launchConfig.sh -c commands_mucalibVar_${iVar}_sig_wmmunu_${sqrts}TeV.list
done


