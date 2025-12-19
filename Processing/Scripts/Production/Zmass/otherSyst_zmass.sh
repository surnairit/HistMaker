#!/bin/bash

sqrts=13
analysis=ZmassAnalysis
channel=zmumu
listdir=${HMSITE}_xrootd_r22
dryrun=
force=

# MCP or SimFit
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
    echo "Usage $0: [-h] [-d] [-f] [-c MCP or SimFit]"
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
if [[ $calibtype != "MCP" && $calibtype != "SimFit" ]]; then
   echo "ERROR the calibration type (-c option) should be either MCP or SimFit"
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
   else
      res="MUONCALIB_SAGCORR: muons/Sagitta_Pseudomass_Run2_r22/etasag_L2_20${yy}.root; "
      res="${res}MUONCALIB_SAGCORR_STYLE : PseudoMass; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_SAG: SAGBIAS; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS; "
      res="${res}MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/Calib_data${yy}_L3_Phi_Data_merged.root "
      echo $res
   fi
}

# Switch off QED reweighting
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; PTYM_REWEIGHT: 0" -f "syst_noQEDRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; PTYM_REWEIGHT: 0" -f "syst_noQEDRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; PTYM_REWEIGHT: 0" -f "syst_noQEDRew"

# Z pT reweighting with USENORM = false
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; PTYM2_USENORM: 0" -f "syst_ZptRewNoNorm"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; PTYM2_USENORM: 0" -f "syst_ZptRewNoNorm"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; PTYM2_USENORM: 0" -f "syst_ZptRewNoNorm"

# Switch off Z pT reweighting
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; PTYM2_REWEIGHT: 0" -f "syst_noZptRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; PTYM2_REWEIGHT: 0" -f "syst_noZptRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; PTYM2_REWEIGHT: 0" -f "syst_noZptRew"

# Switch on ZAi reweighting
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; AI_REWEIGHT: 1" -f "syst_yesAiRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; AI_REWEIGHT: 1" -f "syst_yesAiRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; AI_REWEIGHT: 1" -f "syst_yesAiRew"

## PDF
# these jobs take a longer time
NPERJOB=$(($NPERJOB / 2))

# MC signal (by year)
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}_PDFvars.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}" -f "syst_PDFs"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}_PDFvars.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}" -f "syst_PDFs"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}_PDFvars.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}" -f "syst_PDFs"