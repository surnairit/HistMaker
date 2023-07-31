#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel] [-d]"
    echo
    echo  Default value:
    echo "sqrts = 5"
    echo "analysis = ${analysis} (should be a directory under Config/)"
    echo "channel = ${channel} (other allowed values wplusenu, wminusmunu, wplusmunu, zee, zmumu)"
    echo
    echo "If option -d is provided, jobs are not submitted"
    echo
    exit 0
}

while getopts "hs:a:c:d" option; do
    case "$option" in
        h) usage;;
        s) sqrts=${OPTARG};;
        a) analysis=${OPTARG};;
	c) channel=${OPTARG};;
   d) dryrun=true;;
    esac
done

NPERJOB=10000000

if [ $analysis = "ZmassAnalysis" ]; then
   HMSITE_orig=${HMSITE}
   HMSITE=LYON_xrootd
fi

## nominal
# genConfig.sh -c commands_${analysis}_mucalibNom_signal_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#     -s ${WZDIR}/Inputs/Lists_${HMSITE}/mc16_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.STDM3_v06.list -r "MUONCALIB_SAGCORR_SYSVAR : Nominal" \
#     -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
# launchConfig.sh -c commands_${analysis}_mucalibNom_signal_${channel}_${sqrts}TeV.list
genConfig.sh -c commands_${analysis}_nominal_sig_${channel}_${sqrts}TeV.list -i -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -f nominal -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_nominal_sig_${channel}_${sqrts}TeV.list
fi

# #CP systematics
# for iVar in MUON_SCALE__1up MUON_SCALE__1down MUON_ID__1up MUON_ID__1down MUON_MS__1up MUON_MS__1down; do 
#     genConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
#    -r "MUONPT_SYST_CP : $iVar"  -f var${iVar} -t MuCalibVar -v prod_${analysis}

#    if [ ! $dryrun ]; then
#       launchConfig.sh -c commands_${analysis}_mucalibVar_${iVar}_sig_${channel}_${sqrts}TeV.list
#    fi
# done

# radial and longitudinal bias
genConfig.sh -c commands_${analysis}_epsilonr_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONCALIB_EPSILONR : 0.0001"  -f epsilonr -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_epsilonz_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONCALIB_EPSILONZ : 0.0001"  -f epsilonz -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}

if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_epsilonr_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_epsilonz_sig_${channel}_${sqrts}TeV.list
fi

# material uncertainty
genConfig.sh -c commands_${analysis}_material_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONCALIB_ALPHASLOPE : -0.0018"  -f material -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_material_sig_${channel}_${sqrts}TeV.list
fi

# beta CURV
genConfig.sh -c commands_${analysis}_betanom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONMOMCORR_USR: 1; MUONCALIB_MOMCORR: muons/MuonCalib_dummy_beta_1.50e-04_1.50e-04_noalpha.root"  -f betanom -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_betabiasup_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONMOMCORR_USR: 1; MUONCALIB_MOMCORR: muons/MuonCalib_dummy_beta_1.55e-04_1.55e-04_noalpha.root"  -f betabiasup -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_betabiasdown_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONMOMCORR_USR: 1; MUONCALIB_MOMCORR: muons/MuonCalib_dummy_beta_1.45e-04_1.45e-04_noalpha.root"  -f betabiasdown -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_betastatup_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONMOMCORR_USR: 1; MUONCALIB_MOMCORR: muons/MuonCalib_dummy_beta_2.00e-04_2.00e-04_noalpha.root"  -f betastatup -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_betastatdown_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONMOMCORR_USR: 1; MUONCALIB_MOMCORR: muons/MuonCalib_dummy_beta_1.00e-04_1.00e-04_noalpha.root"  -f betastatdown -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_betanom_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_betabiasup_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_betabiasdown_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_betastatup_sig_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_betastatdown_sig_${channel}_${sqrts}TeV.list
fi

# sagitta bias
genConfig.sh -c commands_${analysis}_sagbias_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${HMSITE}/zmumu_signal_13TeV.list \
   -r "MUONCALIB_SAGCORR : muons/sagitta_20221208.root; MUONCALIB_ONDATA: 0"  -f sagbias -t MuCalibVar -v prod_${analysis} -n ${NPERJOB}
if [ ! $dryrun ]; then
   launchConfig.sh -c commands_${analysis}_sagbias_sig_${channel}_${sqrts}TeV.list
fi

# varList=( "statUp" "statDown" )

# varBins=( 48 48 )

# echo ${#varList[@]} ${#varBins[@]}

# ivar=0
# while [ $ivar -le ${#varList[@]} ]; do

#     ibin=1
#     
#     while [[ $ibin -le ${varBins[$ivar]} ]]; do

#    IOPT=""
#    if [ $ibin -eq 1 ]; then
#        IOPT="-i"
#    fi

#    echo $ivar ${varList[$ivar]} $ibin/${varBins[$ivar]} IOPT=$IOPT
#    
#    genConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list ${IOPT} \
#        -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/mc16_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.STDM3_v06.list \
#        -r "MUONCALIB_SAGCORR_SYSVAR : ${varList[$ivar]} ; MUONCALIB_SAGCORR_SYSBIN : ${ibin}" -f varSagittaBias${varList[$ivar]}bin${ibin} \
#        -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB}

#    ibin=$((ibin+1))

#     done
#     
#     if [ ! $dryrun ]; then
#        launchConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${varList[$ivar]}_signal_${channel}_${sqrts}TeV.list
#     fi

#     ivar=$((ivar+1))

# done

# varList=( "OffsetUp" "OffsetDown" )

# for ivar in ${varList[@]}; do 
#   genConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${ivar}_signal_${channel}_${sqrts}TeV.list ${IOPT} \
#        -a ${analysis}/${channel}_MC_${sqrts}TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/mc16_13TeV.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.STDM3_v06.list \
#        -r "MUONCALIB_SAGCORR_SYSVAR : $ivar" -f varSagittaBias$ivar \
#        -t MuCalibVar -v prod_${analysis}  -n ${NPERJOB}
#   if [ ! $dryrun ]; then
#      launchConfig.sh -c commands_${analysis}_mucalibVar_SagittaBias${ivar}_signal_${channel}_${sqrts}TeV.list
#   fi
# done


# restore things as they were before
if [ $analysis = "ZmassAnalysis" ]; then
   HMSITE=${HMSITE_orig}
fi
