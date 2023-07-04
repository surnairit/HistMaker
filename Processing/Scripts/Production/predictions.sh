#!/bin/bash

sqrts=13
analysis=pTWanalysis
channel=wplusenu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis]"
    echo
    echo  Default value:
    echo "sqrts = 13" 
    echo "analysis = pTWanalysis (should be a directory under Config/)"
    echo "channel = wminusenu (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo
    exit 0
}

while getopts "hs:a:c:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
	a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
    esac
done

NPERJOB=1000000
Chan=""
if [[ "$channel" == *"e"* ]]; then
  Chan="Elec"
elif [[ "$channel" == *"mu"* ]]; then
  Chan="Muon"
fi

genConfig.sh -c commands_${analysis}_ph7Check_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_PhH7_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegHerwig7 \
  -r "PVLEPWEIGHT_SOURCE : herwig ; PTYM_REWEIGHT : 0 ; AI_SOURCE : Herwig_${Chan}_${sqrts}TeV ; RECOILCALIB_USR : 0"

genConfig.sh -c commands_${analysis}_powhegCheck_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegPythia8 \
  -r "PTYM_REWEIGHT : 0"

if [[ "$sqrts" == "13" ]]; then
  genConfig.sh -c commands_${analysis}_powhegCheckShRew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DSherpa \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : Sherpa_${Chan}_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"
  
  genConfig.sh -c commands_${analysis}_sherpaCheck_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t Sherpa \
  -r "PVLEPWEIGHT_SOURCE : sherpa ; PTYM_REWEIGHT : 0 ; AI_SOURCE : Sherpa_${Chan}_${sqrts}TeV ; RECOILCALIB_USR : 0"
  
else

  genConfig.sh -c commands_${analysis}_powhegCheckShRew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DSherpa \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : Sherpa_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"
  
  genConfig.sh -c commands_${analysis}_sherpaCheck_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t Sherpa \
  -r "PVLEPWEIGHT_SOURCE : sherpa ; PTYM_REWEIGHT : 0 ; AI_SOURCE : Sherpa ; RECOILCALIB_USR : 0"
  
fi


genConfig.sh -c commands_${analysis}_powhegCheckPyRew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DPythia \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : Pythia8_AZ_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"
genConfig.sh -c commands_${analysis}_powhegCheckDyCT10Rew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DDyTurboCT10 \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : Dyturbo_CT10nlo_NNLL_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"

genConfig.sh -c commands_${analysis}_powhegCheckDyNNPDFRew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DDyTurboNNPDF30 \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : Dyturbo_NNPDF30_NNLL_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"

genConfig.sh -c commands_${analysis}_powhegCheckPh7Rew_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v predictions_${analysis}  -n ${NPERJOB} -t PowhegRew2DHerwig7 \
  -r "PTYM_REWEIGHT : 1 ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET : PowhegHerwig7_${Chan}_${sqrts}TeV ; PTYM_SOURCE : Powheg_${sqrts}TeV"

#launchConfig.sh -c commands_${analysis}_sherpaCheck_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_ph7Check_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_powhegCheck_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_powhegCheckShRew_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_powhegCheckPyRew_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_powhegCheckDyCT10Rew_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_powhegCheckDyNNPDFRew_${channel}_${sqrts}TeV.list
launchConfig.sh -c commands_${analysis}_powhegCheckPh7Rew_${channel}_${sqrts}TeV.list


