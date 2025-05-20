###################################
## plot all histos automatically ##
###################################

import argparse
parser = argparse.ArgumentParser(description='Draw the effect of mu calib systematics on templates')
parser.add_argument('--nominal', dest='nomfile', metavar='FILE', type=str, default='/sps/atlas/groups/WMass//histograms/v20220114_echapon_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/Nominal/mc16_13TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e3601_e5984_s3126_r10244+r11165_r10210_p3665.root',
      help='nominal signal file')
parser.add_argument('--systdir', dest='systdir', metavar='DIR', type=str, default='/sps/atlas/groups/WMass//histograms/v20220223_echapon_prod_ZmassAnalysis/ZmassAnalysis_zmumu_MC_13TeV/MuCalibVar',
      help='directory with syst files')
parser.add_argument('--output', dest='outputdir', metavar='DIR', type=str, default='./plots_v20220201',
      help='output directory (where plots will be saved)')
parser.add_argument('--normvars', action='store_true', 
      help='Normalise all variation histograms to the same integral as nominal (default: false)')
args = parser.parse_args()

import ROOT as r
import os,sys
from plot_tools import *
r.gROOT.SetBatch(True)

nomfile = args.nomfile
systdir = args.systdir
outputdir = args.outputdir

plotMuCalibSys(nomfile, systdir, outputdir, normvars=args.normvars)
