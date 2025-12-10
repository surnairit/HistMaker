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

syst_suff() {
  isyst=$1

   if [[ $calibtype == "MCP" ]]; then
      if [[ $isyst == 1 ]]; then
        echo "up"
      elif [[ $isyst == 2 ]]; then
        echo "down"
      fi
   else
      if [[ $isyst == 1 ]]; then
        echo "_Smoothing"
      elif [[ $isyst == 2 ]]; then
        echo "_massDown"
      elif [[ $isyst == 3 ]]; then
        echo "_massUp"
      elif [[ $isyst == 4 ]]; then
        echo "_Bkg"
      elif [[ $isyst == 5 ]]; then
        echo "_ptScale"
      elif [[ $isyst == 6 ]]; then
        echo "_ptReso"
      elif [[ $isyst == 7 ]]; then
        echo "_sagbias_Iso_up"
      elif [[ $isyst == 8 ]]; then
        echo "_sagbias_Iso_down"
      elif [[ $isyst == 9 ]]; then
        echo "_sagbias_largeMassRange_up"
      elif [[ $isyst == 10 ]]; then
        echo "_sagbias_largeMassRange_down"
      elif [[ $isyst == 11 ]]; then
        echo "_sagbias_narrowMassRange_up"
      elif [[ $isyst == 12 ]]; then
        echo "_sagbias_narrowMassRange_down"
      fi
   fi
}

# reconf string
reconf_opt() {
   # 1 argument expected: the year (2 last digits, e.g. 15)
   yy=$1
   isyst=$2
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
      res=${res}"MUONCALIB_MOMCORR:  muons/MCP_Jpsi/rec_mcp_20${yy2}.root; "

      # syst
      res=${res}"MUONCALIB_SYST_SUFFIX: $(syst_suff $isyst)"

      echo $res
   else
      res="MUONCALIB_SAGCORR: muons/Sagitta_Pseudomass_Run2_r22/etasag_L2_20${yy}.root; "
      res="${res}MUONCALIB_SAGCORR_STYLE : PseudoMass; "
      res="${res}MUONCALIB_SAGCORR_HISTONAME_SAG: SAGBIAS; "
      res="${res}MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/Calib_data${yy}_L3_Phi_Data_merged.root; "

      # if isyst is smaller or equal than 6
      if [[ $isyst -le 6 ]]; then
         # scale and resolution syst
         res="${res}MUONCALIB_SYST_SUFFIX: $(syst_suff $isyst)"
      else
         # sagitta bias syst
         if [[ $isyst == 7 ]]; then
            systsuffix="Syst_Iso"
            sysvar="OffsetUp"
         elif [[ $isyst == 8 ]]; then
            systsuffix="Syst_Iso"
            sysvar="OffsetDown"
         elif [[ $isyst == 9 ]]; then
            systsuffix="Syst_largeMassRange"
            sysvar="OffsetUp"
         elif [[ $isyst == 10 ]]; then
            systsuffix="Syst_largeMassRange"
            sysvar="OffsetDown"
         elif [[ $isyst == 11 ]]; then
            systsuffix="Syst_narrowMassRange"
            sysvar="OffsetUp"
         elif [[ $isyst == 12 ]]; then
            systsuffix="Syst_narrowMassRange"
            sysvar="OffsetDown"
         fi
         res="${res}MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS_${systsuffix}; MUONCALIB_SAGCORR_SYSVAR: ${sysvar}"
      fi
      # TODO statistical variations. With eigen vectors?

      echo $res
   fi
}

imax=12 # 6 systs for scale and resolution, 3*2 (up and down) for sagitta bias
if [[ $calibtype == "MCP" ]]; then
   imax=2
fi

for isyst in `seq 1 $imax`; do
  # MC signal (by year)
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "$(reconf_opt 16 $isyst); DATAINTLUMI : ${lumi1516}" -f "mucalib_syst_$(syst_suff $isyst)"
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "$(reconf_opt 17 $isyst); DATAINTLUMI : ${lumi17}" -f "mucalib_syst_$(syst_suff $isyst)"
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "$(reconf_opt 18 $isyst); DATAINTLUMI : ${lumi18}" -f "mucalib_syst_$(syst_suff $isyst)"
done

# stat variations (SimFIt only)
istatmax=29
for istat in `seq 0 $istatmax`; do
  # MC signal (by year)
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20a.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/stat/Calib_data1516_L3_Phi_Data.root; MUONCALIB_SYST_SUFFIX: ${istat}; DATAINTLUMI : ${lumi1516}" \
    -f "mucalib_stat_${istat}"
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20d.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/stat/Calib_data17_L3_Phi_Data.root; MUONCALIB_SYST_SUFFIX: ${istat}; DATAINTLUMI : ${lumi17}" \
    -f "mucalib_stat_${istat}"
  $script -a ${analysis}/${channel}_MC_${sqrts}TeV_${calibtype}.config \
    -s ${WZDIR}/Inputs/Lists_${listdir}/zmumu_mc20e.list -v prod_${analysis}_${calibtype}  -n ${NPERJOB} -m "--isMC 1 --sqrts 13" \
    -r "MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22_2025-09-18/stat/Calib_data18_L3_Phi_Data.root; MUONCALIB_SYST_SUFFIX: ${istat}; DATAINTLUMI : ${lumi18}" \
    -f "mucalib_stat_${istat}"
done
