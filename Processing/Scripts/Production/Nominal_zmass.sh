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

while getopts "hd" option; do
    case "$option" in
        h) usage;;
        d) dryrun="true";;
        ?) echo "Usage: $(basename $0) [-a] [-b] [-c]"; exit 1;;
    esac
done

NPERJOB=10000000

# Nominal

script="python ${WZDIR}/Scripts/submit_jobs.py"
if [ $dryrun ]; then
   script="${script} --dryrun"
fi

# Data_oposite sign
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}  -n ${NPERJOB}



# Data_samesign
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}  -n ${NPERJOB}
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}  -n ${NPERJOB}



# MC backgrounds (per year)
# deactivate muon SF systs for backgrounds
extra="MUONSF_USR_DOSYS: []"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}; ${extra}"

# MC signal (full Run2)
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   # -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13"

# MC signal (by year)
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi1516}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" -r "DATAINTLUMI : ${lumi18}"

