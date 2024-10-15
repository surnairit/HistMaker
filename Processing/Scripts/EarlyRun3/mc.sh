#!/bin/bash

sqrts=13p6
analysis=pTZanalysis
channel=zmumu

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

NPERJOB=500000

# Nominal

genConfig.sh -c commands_${analysis}_nom_mc23a_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_13p6TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_mc23a_signal_${sqrts}TeV_v11.list -v earlyRun3_${analysis}  -n ${NPERJOB} -m "--sqrts 13.6 --isMC true ; METALG : TSTMet_"
#launchConfig.sh -c commands_${analysis}_nom_mc23a_sig_${channel}_${sqrts}TeV.list

#genConfig.sh -c commands_${analysis}_nom_mc23c_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_13p6TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_mc23c_signal_${sqrts}TeV.list -v earlyRun3_${analysis}  -n ${NPERJOB} -m "--sqrts 13.6 --isMC true" -r "DATAINTLUMI : 27766.7"

#genConfig.sh -c commands_${analysis}_jer_mc23c_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_13p6TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_mc23c_signal_${sqrts}TeV.list -v earlyRun3_${analysis}  -n ${NPERJOB} -m "--sqrts 13.6 --isMC true" -r "DATAINTLUMI : 27766.7 ; JETPT_SYST_CP : JET_JER_EffectiveNP_1__1up" -t JERSys -f "sysJET_JER_EffectiveNP_1__1up"

#genConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_13TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_backgrounds_${sqrts}TeV.list -v prod_${analysis}  -n ${NPERJOB} -m "--sqrts 13.6 --isMC true"

#Nominal, MC23d
genConfig.sh -c commands_${analysis}_nom_mc23d_sig_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_13p6TeV.config \
    -s ${WZDIR}/Inputs/Lists_${HMSITE}/${channel}_mc23d_signal_${sqrts}TeV_v11.list -v earlyRun3_${analysis}  -n ${NPERJOB} -m "--sqrts 13.6 --isMC true" -r "DATAINTLUMI : 27766.7 ; METALG : TSTMet_" -t JERSys

#launchConfig.sh -c commands_${analysis}_nom_mc23d_sig_${channel}_${sqrts}TeV.list


# Submit

#launchConfig.sh -c commands_${analysis}_nom_mc23c_sig_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_jer_mc23c_sig_${channel}_${sqrts}TeV.list
#launchConfig.sh -c commands_${analysis}_nom_bkg_${channel}_${sqrts}TeV.list

