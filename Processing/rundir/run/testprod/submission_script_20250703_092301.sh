#!/bin/bash
# Script created on /afs/cern.ch/user/m/mbiyabi/ANA_ZMASS/HistMaker/Processing/rundir/run/testprod
# with the following command: /afs/cern.ch/user/m/mbiyabi/ANA_ZMASS/HistMaker/Processing/Scripts/submit_jobs.py -a ZmassAnalysis/zmumu_MC_13TeV_SimFit.config -s /afs/cern.ch/user/m/mbiyabi/ANA_ZMASS/HistMaker/Processing/Inputs/Lists_CERN_xrootd_r22/zmumu_mc20e.list -v prod_ZmassAnalysis_SimFit -n 10000000 -m --isMC 1 --sqrts 13 -r MUONCALIB_SAGCORR: muons/Sagitta_Pseudomass_Run2_r22/etasag_L2_2018.root; MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22/SimFitCalib_250331_data18.root; MUONCALIB_SAGCORR_HISTONAME_SAG: SAGBIAS; MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS; DATAINTLUMI : 58790

# NJOBS=8

uname -a
date

# go to tmp directory
echo "PWD="$PWD
echo "TMPDIR="$TMPDIR
cd $TMPDIR

# extract archive
tar -xf $2

# prepare working directory
ln -s $PWD Processing

source setup.sh

rundir=$PWD
cd $rundir

# X509 stuff
export X509_USER_PROXY=/afs/cern.ch/user/m/mbiyabi/MYPROXY
echo "X509_USER_PROXY="$X509_USER_PROXY

echo "pwd: " $PWD
echo "ls pwd:"
ls $PWD
if [ $1 -eq 0 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=0; last=9999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_0.root;  fi
if [ $1 -eq 1 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=10000000; last=19999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_1.root;  fi
if [ $1 -eq 2 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=20000000; last=29999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_2.root;  fi
if [ $1 -eq 3 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=30000000; last=39999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_3.root;  fi
if [ $1 -eq 4 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=40000000; last=49999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_4.root;  fi
if [ $1 -eq 5 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=50000000; last=59999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_5.root;  fi
if [ $1 -eq 6 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=60000000; last=69999999; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_6.root;  fi
if [ $1 -eq 7 ]; then input=Inputs/Samples_cern_xrootd_r22/user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root.txt; first=70000000; last=76888687; OUTFILE=user.echapon.mc20.Zmumu.e3601_s3681_r13145_r13146_p6490_v20241220_skimmed_v6_outTree_skimmed.root_7.root;  fi

# Run HistMaker
./HistMaker --config Config/ZmassAnalysis/zmumu_MC_13TeV_SimFit.config --inputs ${input} --outfile ${OUTFILE} --confpath Config --reconf "MUONCALIB_SAGCORR: muons/Sagitta_Pseudomass_Run2_r22/etasag_L2_2018.root; MUONCALIB_MOMCORR: muons/SimFitScaleReso_Run2_r22/SimFitCalib_250331_data18.root; MUONCALIB_SAGCORR_HISTONAME_SAG: SAGBIAS; MUONCALIB_SAGCORR_HISTONAME_UNC: SAGBIAS; DATAINTLUMI : 58790" --first ${first} --last ${last} --isMC 1 --sqrts 13

# exit if the code did not succeed
if [ $? -ne 0 ]; then
  echo "Something went wrong! The exit code was $?"
  exit $?
fi

# move file to the correct place
cp ${OUTFILE} /eos/user/m/mbiyabi/SimFit_Calibration//histograms/v20250703_mbiyabi_prod_ZmassAnalysis_SimFit/ZmassAnalysis_zmumu_MC_13TeV_SimFit/Nominal/${OUTFILE}

echo "DONE!"
echo "pwd: " $PWD
echo "ls pwd:"
ls $PWD
   
exit 0