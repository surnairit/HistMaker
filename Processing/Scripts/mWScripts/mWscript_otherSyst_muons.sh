#!/bin/bash

sqrts=5
signal_mc=powheg
analysis=WmassAnalysis
channel=wminusmunu
NPERJOB=2000000

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-mc signal_mc] [-a analysis] [-c channel] [-n nperjob]"
    echo
    echo  Default value:
    echo "sqrts = ${sqrts}"
    echo "signal_mc = ${signal_mc}"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo "nperjob = ${NPERJOB}"
    exit 0
}

while getopts "hbs:mc:a:c:n" option; do
    case "$option" in
        h) usage;;
        b) dobs="DOBS";;
        s) sqrts=${OPTARG};;
        mc) signal_mc=${OPTARG};;
	    a) analysis=${OPTARG};;
        c) channel=${OPTARG};;
        n) NPERJOB=${OPTARG};;
    esac
done

if [ $signal_mc=="minnlo" ]; then analysis=${analysis}_MiNNLO; fi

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

#if [ $sqrts -eq 13 ]; then
#    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -n ${NPERJOB} \
#	-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data18_WZ_lowMu_${sqrts}TeV.list \
#	-r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_STORE : [${BootStore_data}] ; REWEIGHTERS_VETO : [${BootVeto_data}]" -t Bootstrap -v prod_${analysis}
#fi

#python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_DATA_${sqrts}TeV.config -n ${NPERJOB} \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/data17_WZ_lowMu_${sqrts}TeV.list \
#    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_STORE : [${BootStore_data}] ; REWEIGHTERS_VETO : [${BootVeto_data}]" -t Bootstrap -v prod_${analysis}

#################
##
#   Signal MC Bootstrap
#

#python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV.list -n ${NPERJOB} \
#    -r "REWEIGHTERS : [Bootstrap] ; BOOTSTRAP_NTOY : 4000 ; REWEIGHTERS_SEL : [Event, Truth] ; REWEIGHTERS_STORE : [${BootStore_mc}] ; REWEIGHTERS_VETO : [${BootVeto_mc}]" -t Bootstrap -v prod_${analysis}



#python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_backgrounds_${sqrts}TeV.list \
#    -r "APPLY_NORMSYST : 1" -t Normalization -v prod_${analysis}

#python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV.list \
#    -r "APPLY_NORMSYST : 1" -t Normalization -v prod_${analysis}

#scale factors


if [ $sqrts -eq 5 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [trig] ; RECOILCALIB_POWHEGV2_5TeVPATCH : true"  -t MuonSF_trig -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [ttva] ; RECOILCALIB_POWHEGV2_5TeVPATCH : true"    -t MuonSF_ttva -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [iso] ; RECOILCALIB_POWHEGV2_5TeVPATCH : true"   -t MuonSF_iso -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10243.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [reco] ; RECOILCALIB_POWHEGV2_5TeVPATCH : true"  -t MuonSF_reco -v prod_${analysis} -n ${NPERJOB}
fi


if [ $sqrts -eq 13 ]; then
    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [trig]"  -t MuonSF_trig -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [ttva]"    -t MuonSF_ttva -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [iso]"   -t MuonSF_iso -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_17_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_10244.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [reco]"  -t MuonSF_reco -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [trig]"  -t MuonSF_trig -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [ttva]"    -t MuonSF_ttva -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [iso]"   -t MuonSF_iso -v prod_${analysis} -n ${NPERJOB}

    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_18_${sqrts}TeV.config \
        -s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_${signal_mc}_signal_${sqrts}TeV_11165.list \
        -r "REWEIGHTERS : [SF] ; MUONSF_USR_DOSYS : [reco]"  -t MuonSF_reco -v prod_${analysis} -n ${NPERJOB}
fi





#muon calibration
# now done in mucalibsyst.sh
#for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
#    python3 ${WZDIR}/Scripts/submit_jobs.py -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#	-s ${WZDIR}/Inputs/Lists_${HMSITE}_December2024/${channel}_powheg_signal_${sqrts}TeV.list \
#	-r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v prod_${analysis}
#done
