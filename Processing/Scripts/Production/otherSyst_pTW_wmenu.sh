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
genConfig.sh -c commands_bstr_data18_wmenu_${sqrts}TeV.list  -a pTWanalysis/ptwminusenu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations
fi
genConfig.sh -c commands_bstr_data_wmenu_${sqrts}TeV.list  -a pTWanalysis/ptwminusenu_DATA_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations
genConfig.sh -c commands_bstr_sig_wmenu_${sqrts}TeV.list   -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 400" -t Bootstrap -v pTWvariations

genConfig.sh -c commands_norm_bkg_wmenu_${sqrts}TeV.list   -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_backgrounds_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v pTWvariations
genConfig.sh -c commands_norm_sig_wmenu_${sqrts}TeV.list   -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "APPLY_NORMSYST : 1" -t Normalization -v pTWvariations

genConfig.sh -c commands_SFtrig_sig_wmenu_${sqrts}TeV.list -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [trig]"  -t ElecSF_trig -v pTWvariations
genConfig.sh -c commands_SFid_sig_wmenu_${sqrts}TeV.list   -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [id]"    -t ElecSF_id -v pTWvariations
genConfig.sh -c commands_SFiso_sig_wmenu_${sqrts}TeV.list  -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [iso]"   -t ElecSF_iso -v pTWvariations
genConfig.sh -c commands_SFreco_sig_wmenu_${sqrts}TeV.list -a pTWanalysis/ptwminusenu_MC_${sqrts}TeV.config   -s ${WZDIR}/Inputs/Lists_${HMSITE}/wminusenu_signal_${sqrts}TeV.list \
    -r "REWEIGHTERS : [SF] ; ELECSF_USR_DOSYS : [reco]"  -t ElecSF_reco -v pTWvariations

# Submit

launchConfig.sh -c commands_bstr_data_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_bstr_sig_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_norm_bkg_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_norm_sig_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_SFtrig_sig_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_SFid_sig_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_SFiso_sig_wmenu_${sqrts}TeV.list
launchConfig.sh -c commands_SFreco_sig_wmenu_${sqrts}TeV.list

if [ $sqrts -eq 13 ]; then
  launchConfig.sh -c commands_bstr_data18_wmenu_${sqrts}TeV.list
fi

