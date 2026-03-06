#!/bin/bash

sqrts=5
analysis=WmassAnalysis
channel=zmumu
NPERJOB=1000000

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-n nperjob]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (allowed values are zee, zmumu)"
    echo "nperjob = ${NPERJOB}"
    echo
    exit 0
}

while getopts "hs:a:c:n:" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
        a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
        n) NPERJOB=${OPTARG};;
    esac
done

decay=""
#RecCor_GenSysN_Sherpa_W13_minus_e.root
TailCalib="RecCor_GenSysN_Sherpa_${channel}_${sqrts}.root"
Gen_calib="HRCalib_genSys_${sqrts}TeV.root_fix_20220512.root" # only Sherpa done ATM
if [[ "$channel" == *"mu"* ]]; then
  decay="Muon"
elif [[ "$channel" == *"e"* ]]; then
  decay="Elec"
  Gen_calib="HRCalib_genSys_${sqrts}TeV_electron.root_fix_20220512.root" # only Sherpa done ATM
else
  echo "channel decay for $channel not recognized"
  exit 1
fi

aisrc_sherpa="Sherpa_${decay}_${sqrts}TeV"
ptysrc_sherpa="Sherpa_${decay}_${sqrts}TeV"
ptytarget_pow="Powheg_${decay}_${sqrts}TeV"

#if [[ $sqrts == 5 ]]; then
#  aisrc_sherpa="Sherpa"
#  ptysrc_sherpa="Sherpa_5TeV"
#fi

chan=`echo "${channel^}"`
echo $chan

# Sherpa_calib=""
# if [[ "$channel" == *"plus"* ]]; then
#   Sherpa_calib="wplus"
# elif [[ "$channel" == *"minus"* ]]; then
#   Sherpa_calib="wminus"
# elif [[ "$channel" == *"z"* ]]; then
#   Sherpa_calib="zmumu"
# fi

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



# Using old productions to evaluate systematics

python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_${sqrts}TeV.config -o /eos/user/b/backes/W/Zrecotest \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_sherpa_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -t GenSyst_Sherpa \
    -r "RECOILCALIB_EXPERT : true ; RECOILCALIB_GENSYS : true ; RECOILCALIB_GENERATOR : SHERPA ;  RECOILCALIBFILE_GENSYS : recoil/${Gen_calib} ; PTYM_REWEIGHT : 1 ; PTYM_CORRFILE : wzkin/PtY_ReweightInput_WZ.root ; PTYM_RWTMODE : Dim2_pTY ; PTYM_TARGET :  Powheg_${sqrts}TeV ; PTYM_SOURCE : ${ptysrc_sherpa} ; PVLEPWEIGHT_USR : 1 ; PVLEPWEIGHT_FILE : PvLepCorrection_${sqrts}TeV.root ; PVLEPWEIGHT_SOURCE : sherpa ; PVLEPWEIGHT_TARGET : powheg ; AI_REWEIGHT : 0 ; RECOILCALIBFILE_GENSYS_AFTERBURNER : recoil/gensys/${TailCalib}"

python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v prod_${analysis} \
    -n ${NPERJOB} -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0" -t GenSyst -o /eos/user/b/backes/W/Zrecotest




# Using newest production

#if [ $sqrts -eq 5 ]; then
#    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_${sqrts}TeV.config \
#        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10243.list -v prod_${analysis} \
#        -n ${NPERJOB} -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0" -t GenSyst -o /eos/user/b/backes/W/ZrecoFull
#fi


#if [ $sqrts -eq 13 ]; then
#    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_17_${sqrts}TeV.config \
#        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_10244.list -v prod_${analysis} \
#        -n ${NPERJOB} -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0" -t GenSyst -o /eos/user/b/backes/W/ZrecoFull

#    python3 ${WZDIR}/Scripts/submit_jobs.py -a RapidityCrossChecks/${channel}_MC_18_${sqrts}TeV.config \
#        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV_11165.list -v prod_${analysis} \
#        -n ${NPERJOB} -r " PVLEPWEIGHT_USR : 0 ; PTYM_REWEIGHT : 0 ; RECOILCALIB_USR : 0" -t GenSyst -o /eos/user/b/backes/W/ZrecoFull
#fi
