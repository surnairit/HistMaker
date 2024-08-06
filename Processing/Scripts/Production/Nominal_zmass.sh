#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu
listdir=${HMSITE}_xrootd_r22
dryrun=

lumi1516=36640
lumi17=44630
lumi18=58790

usage() {
    echo
    echo "Usage $0: [-h] [-d]"
    echo
    echo "If option -d is provided, jobs are not submitted"
    echo
    exit 0
}

while getopts "hs:a:c:d" option; do
    case "$option" in
        h) usage;;
   d) dryrun=true;;
    esac
done

NPERJOB=10000000

# Nominal


# Data_oposite sign
genConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data17_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}  -n ${NPERJOB}



# Data_samesign
genConfig.sh -c commands_${analysis}_nom_data15_ss_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data16_ss_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data17_ss_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}  -n ${NPERJOB}
genConfig.sh -c commands_${analysis}_nom_data18_ss_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}  -n ${NPERJOB}



# MC backgrounds (per year)
genConfig.sh -c commands_${analysis}_nom_diboson_mc20a_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
genConfig.sh -c commands_${analysis}_nom_diboson_mc20d_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
genConfig.sh -c commands_${analysis}_nom_diboson_mc20e_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

genConfig.sh -c commands_${analysis}_nom_hfjets_mc20d_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
genConfig.sh -c commands_${analysis}_nom_hfjets_mc20e_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

genConfig.sh -c commands_${analysis}_nom_ttbar_mc20a_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
genConfig.sh -c commands_${analysis}_nom_ttbar_mc20d_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
genConfig.sh -c commands_${analysis}_nom_ttbar_mc20e_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

genConfig.sh -c commands_${analysis}_nom_ztautau_mc20a_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
genConfig.sh -c commands_${analysis}_nom_ztautau_mc20d_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
genConfig.sh -c commands_${analysis}_nom_ztautau_mc20e_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

# MC signal (full Run2)
# genConfig.sh -c commands_${analysis}_nom_zmumu_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   # -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13"

# MC signal (by year)
genConfig.sh -c commands_${analysis}_nom_zmumu_mc20a_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
genConfig.sh -c commands_${analysis}_nom_zmumu_mc20d_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
genConfig.sh -c commands_${analysis}_nom_zmumu_mc20e_${channel}_${sqrts}TeV.list -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"


# Submit

if [ ! $dryrun ]; then
   echo "Submitting jobs..."
   launchConfig.sh -c commands_${analysis}_nom_data15_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data16_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data17_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data18_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data15_ss_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data16_ss_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data17_ss_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_data18_ss_${channel}_${sqrts}TeV.list
   # launchConfig.sh -c commands_${analysis}_nom_zmumu_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_zmumu_mc20a_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_zmumu_mc20d_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_zmumu_mc20e_${channel}_${sqrts}TeV.list
   # launchConfig.sh -c commands_${analysis}_nom_diboson_${channel}_${sqrts}TeV.list
   # launchConfig.sh -c commands_${analysis}_nom_hfjets_${channel}_${sqrts}TeV.list
   # launchConfig.sh -c commands_${analysis}_nom_ttbar_${channel}_${sqrts}TeV.list
   # launchConfig.sh -c commands_${analysis}_nom_ztautau_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_diboson_mc20a_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ttbar_mc20a_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ztautau_mc20a_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_diboson_mc20d_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_hfjets_mc20d_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ttbar_mc20d_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ztautau_mc20d_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_diboson_mc20e_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_hfjets_mc20e_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ttbar_mc20e_${channel}_${sqrts}TeV.list
   launchConfig.sh -c commands_${analysis}_nom_ztautau_mc20e_${channel}_${sqrts}TeV.list
fi
