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
      res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS "
      res="${res}MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/Calib_data${yy}_L3_Phi_Data_merged.root; "
      echo $res
   fi
}

## physics modeling: QED

for o in HO NLO; do
   ptym_reconf="PTYM_CORRFILE: wzkin/ZBosonKinematicsReweight_13TeV_Powheg_EW_June24_PtY_data_FullRun2.root; PTYM_SOURCE: PtY_MC_13TeV_M_Powheg_EW_AZNLO_13TeV; PTYM_TARGET: PtY_Data_13TeV_M_Powheg_EW_${o}EW_13TeV; PTYM_RWTMODE: Dim3_pTYM"

   # MC signal (by year)
   $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
      -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
      -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; ${ptym_reconf}" -f "syst_qed_${o}"
   $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
      -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
      -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; ${ptym_reconf}" -f "syst_qed_${o}"
   $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
      -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
      -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; ${ptym_reconf}" -f "syst_qed_${o}"
done

# Switch off Z pT reweighting
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 16); DATAINTLUMI : ${lumi1516}; PTYM_REWEIGHT: 0" -f "syst_noZptRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 17); DATAINTLUMI : ${lumi17}; PTYM_REWEIGHT: 0" -f "syst_noZptRew"
$script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
   -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
   -r "$(reconf_opt 18); DATAINTLUMI : ${lumi18}; PTYM_REWEIGHT: 0" -f "syst_noZptRew"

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