###################################
## plot all histos automatically ##
###################################

import argparse
parser = argparse.ArgumentParser(description='Compare template variations')
parser.add_argument('--input', dest='inputfile', metavar='FILE', type=str, default='/sps/atlas/groups/WMass//histograms/v20220201_echapon_prod_ZmassAnalysis/',
      help='input signal file')
parser.add_argument('--output', dest='outputdir', metavar='DIR', type=str, default='./plots_v20220201',
      help='output directory (where plots will be saved)')
parser.add_argument('--normvars', action='store_true', 
      help='Normalise all variation histograms to the same integral as nominal (default: false)')
args = parser.parse_args()

import ROOT as r
import os,sys
from plot_tools import *
r.gROOT.SetBatch(True)

inputfile = args.inputfile
outputdir = args.outputdir

plotThVariations(inputfile, outputdir, normvars=args.normvars)
