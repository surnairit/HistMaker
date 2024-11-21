#!/bin/bash

sqrts=5
analysis=pTWanalysis
channel=wplusmunu

usage() {
    echo
    echo "Usage $0: [-h] [-s sqrts] [-a analysis] [-c channel]"
    echo
    echo  Default value:
    echo "sqrts = 5" 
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

NPERJOB=2000000

# Nominal

#if [ $sqrts -eq 13 ]; then
#    genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
#        -s ${WZDIR}/Inputs/Lists_${HMSITE}/data18_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#        -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : false ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_USR : 0"

#fi

#genConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/data17_${sqrts}TeV.list -v OT_${analysis} -n ${NPERJOB} \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : false ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_USR : 0"


#genConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_ONNX : 1"

#genConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : false ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_USR : 0"

# Submit

#launchConfig.sh -c commands_${analysis}_nom_data_${channel}_${sqrts}TeV.list -q huge
#launchConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -q huge
#launchConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -q huge
#if [ $sqrts -eq 13 ]; then
#  launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -q huge
#fi

# No optimal transport
#genConfig.sh -c commands_${analysis}_nom_sigNoOT_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OTNoOT_${analysis}  -n ${NPERJOB} \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_ONNX : 0"


#launchConfig.sh -c commands_${analysis}_nom_sigNoOT_${channel}_${sqrts}TeV.list -q huge

### SETUE from classical but UT from OT -- this is done by hacking the code...

#genConfig.sh -c commands_${analysis}_nom_sigOTUT_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -t OTUT \
#    -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_499_gradient.onnx"

#launchConfig.sh -c commands_${analysis}_nom_sigOTUT_${channel}_${sqrts}TeV.list -q huge

# OCtober 2023 update ...

#genConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_324_gradient_testing_for_onnx_meta.onnx ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/cvx_potential_499_gradient_testing_for_onnx_meta.onnx"

#launchConfig.sh -c commands_${analysis}_nom_sig_${channel}_${sqrts}TeV.list -q huge

## End-of-Nobvember calib, just trying 4d first
## classical SETUE, needs code hacking

## Jan24 calib...

#genConfig.sh -c commands_${analysis}_nom_sigOTUT_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -t OTUT \
#    -r "USERANA_LIST : [MicroTreeMaker] ;  MICROTREE_BOSON : W ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection ; RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_191_gradient_testing_for_onnx_meta.onnx ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/sumETUE_calibration.onnx"
##    -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_298_4d.onnx"

#genConfig.sh -c commands_${analysis}_nom_sigOTUT_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
#    -t OTUT \
#    -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_499_April2024_gradient.onnx ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/sumETUE_calibration.onnx"
##    -r "RECOILCALIB_ONNX : 1 ; RECOILCALIB_ONNXMODEL : recoil/onnx/cvx_potential_298_4d.onnx"


#launchConfig.sh -c commands_${analysis}_nom_sigOTUT_${channel}_${sqrts}TeV.list -q huge

#October 2024

genConfig.sh -c commands_${analysis}_nom_sigOTUT_NoSETUEW_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_signal_${sqrts}TeV.list -v OT_${analysis}  -n ${NPERJOB} \
    -t OTUT_NoSETUEW \
    -r "USERANA_LIST : [MicroTreeMaker] ; RECOILCALIB_ONNX : 1 ;RECOILCALIB_ONNXMODEL : recoil/onnx/recoil_5TeV_massive_w_resample_no_trans_2024_Oct_29_11_27_14_943689_249_gradient_testing_for_onnx_meta.onnx ; RECOILCALIB_ONNXMODEL_SETUE : recoil/onnx/sumetue_5tev_2024_Oct_24_16_56_12_452450_499_gradient_testing_for_onnx_meta.onnx ;  MICROTREE_BOSON : W  ; MICROTREE_SIGNAL : true ;  USERANA_SEL : ${channel^}Selection"

launchConfig.sh -c commands_${analysis}_nom_sigOTUT_NoSETUEW_${channel}_${sqrts}TeV.list -q huge




