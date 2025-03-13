#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=emu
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

while getopts "hd" option; do
    case "$option" in
        h) usage;;
        d) dryrun="true";;
        ?) usage; exit 1;;
    esac
done

NPERJOB=10000000

# Nominal

script="python ${WZDIR}/Scripts/submit_jobs.py"
if [ $dryrun ]; then
   script="${script} --dryrun"
fi

# Data opposite sign
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18_emu.list -v prod_${analysis}  -n ${NPERJOB}

# Data same-sign
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17_emu.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18_emu.list -v prod_${analysis}  -n ${NPERJOB}




# MC backgrounds (per year)
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20a_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20d_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20e_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20d_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20e_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20a_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20d_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20e_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20a_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20d_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20e_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

# MC signal (full Run2)
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   # -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13"

# MC signal (by year) -- not needed for emu!
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
#    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e_emu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

