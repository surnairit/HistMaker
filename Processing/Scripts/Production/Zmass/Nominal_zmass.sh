#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu
listdir=${HMSITE}_xrootd_r22
dryrun=
force=

# MCP or SimFit or Matrix or nocalib
calibtype=SimFit

lumi1516=36640
lumi17=44630
lumi18=58790

if [[ "${BASH_SOURCE[0]}" != "${0}" ]]; then
  echo "Script is being sourced. Please don't do that and execute it instead."
  return
fi

usage() {
    echo
    echo "Usage $0: [-h] [-d] [-f] [-c MCP or SimFit or Matrix or nocalib]"
    echo
    echo "If option -d is provided, jobs are not submitted"
    echo "If option -f is provided, \"--force\" is passed to submit_jobs.py"
    echo
    exit 0
}

while getopts "hdfc:" option; do
    case "$option" in
        h) usage;;
        d) dryrun="true";;
        f) force="--force";;
        c) calibtype=${OPTARG};;
        ?) usage; exit 1;;
    esac
done

# check calibtype
if [[ $calibtype != "MCP" && $calibtype != "SimFit" && $calibtype != "Matrix" && $calibtype != "nocalib" ]]; then
   echo "ERROR the calibration type (-c option) should be either MCP or SimFit or Matrix or nocalib"
   exit 0
fi

NPERJOB=10000000

# Nominal

script="python ${WZDIR}/Scripts/submit_jobs.py ${force}"
if [ $dryrun ]; then
   script="${script} --dryrun"
fi

# reconf string
reconf_opt() {
   # 1 argument expected: the year (2 last digits, e.g. 15)
   yy=$1
   if [[ $yy == 15 || $yy == 16 ]]; then
      yy=1516
   fi

   if [ $calibtype = "MCP" ]; then
      res="MUONCALIB_SAGCORR: muons/varmin_Data${yy}.root; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_SAG: deltas_GeV_varmin_Data${yy}_ID; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: deltas_GeV_varmin_Data${yy}_ID; "
      # temporary fix for calibration since the 2017 one is incomplete
      yy2=${yy}
      if [[ $yy == 17 ]]; then
         yy2=18
      fi
      res=${res}"MUONCALIB_MOMCORR:  muons/MCP_Jpsi/rec_mcp_20${yy2}.root"
      echo $res
   elif [ $calibtype == "Matrix" ]; then
      # Matrix has different files for 15 and 16
      yy2=$1

      # use the official MCP sagitta bias maps
      res="MUONCALIB_SAGCORR: muons/varmin_Data${yy}.root; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_SAG: deltas_GeV_varmin_Data${yy}_ID; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: deltas_GeV_varmin_Data${yy}_ID; "

      res=${res}"MUONCALIB_MOMCORR:  muons/MatrixScaleResolutionJpsiR22/Jpsicorrection/ID_${yy2}.root; "

      # weak modes
      res=${res}"MUONCALIB_WEAKMODE_FILE: muons/WeakModes_Run2_r22/Maps_BR/ID_${yy2}_Map.root "
      echo $res
   elif [ $calibtype == "nocalib" ]; then
      # no correction at all
      res="MUONCALIB_USR: 0; MUONCALIB_USR_SCALE_RES: 0"
      echo $res
   else
      res="MUONCALIB_SAGCORR: muons/Sagitta_Pseudomass_Run2_r22/etasag_L2_20${yy}.root; "
      res="${res}MUONCALIB_SAGCORR_STYLE : PseudoMass; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_SAG: SAGBIAS; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS; "
      res="${res}MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/Calib_data${yy}_L3_Phi_Data_merged.root "
      echo $res
   fi
}

# Data_oposite sign
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 15)"
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 16)"
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 17)"
$script -a ${analysis}/${channel}_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 18)"



# Data_samesign
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data15.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 15)"
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data16.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 16)"
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data17.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 17)"
$script -a ${analysis}/${channel}_ss_DATA_${sqrts}TeV_${calibtype}.config \
  -s ${WZDIR}/Inputs/Lists_${listdir}/data18.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} \
  -r "$(reconf_opt 18)"



# MC backgrounds (per year)
# deactivate muon SF systs for backgrounds
extra="MUONSF_USR_DOSYS: []"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/diboson_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/hfjets_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ttbar_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; ${extra}"

$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; ${extra}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/ztautau_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; ${extra}"

# MC signal (full Run2)
# $script -a ${analysis}/${channel}_MC_${sqrts}TeV.config \
   # -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13"

# MC signal (by year)
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}"

