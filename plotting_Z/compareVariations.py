###################################
## plot all histos automatically ##
###################################

import argparse
parser = argparse.ArgumentParser(description='Compare all histos between different files')
parser.add_argument('files', metavar='FILE1,FILE2,...', type=str,
      help='comma-separated list of files')
parser.add_argument('tags', metavar='TAG1,TAG2,...', type=str,
      help='comma-separated list of tags')
parser.add_argument('--output', dest='outputdir', metavar='DIR', type=str,
      help='output directory (where plots will be saved)')
parser.add_argument('--normvars', action='store_true', 
      help='Normalise all variation histograms to the same integral as nominal (default: false)')
parser.add_argument('--ratiomax', type=float, help='Maximum of the ratio Y axis')
args = parser.parse_args()

import ROOT as r
import os,sys
from plot_tools import *
r.gROOT.SetBatch(True)

files = args.files
tags = args.tags
outputdir = args.outputdir

files = [f for f in files.split(',')]
tags = [t for t in tags.split(',')]

compareVariations(files, tags, outputdir, normvars=args.normvars, ratiomax=args.ratiomax)
