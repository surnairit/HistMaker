###################################
## plot all histos automatically ##
###################################

import argparse,sys
parser = argparse.ArgumentParser(description='Plot all histos automatically')
parser.add_argument('--input', dest='inputdir', metavar='DIR', type=str, default='/sps/atlas/groups/WMass//histograms/v20220201_echapon_prod_ZmassAnalysis/',
      help='input directory with ROOT files')
parser.add_argument('--output', dest='outputdir', metavar='DIR', type=str, default='./plots_v20220201',
      help='output directory (where plots will be saved)')
parser.add_argument('--normfactor', dest='normfactor', metavar='FLOAT', type=float, default=-1,
      help='normalisation factor to be applied to MC (default: -1 = normalise MC to data)')
parser.add_argument('--config', dest='configfile', metavar='FILE', type=str, 
      help='path to config file')
args = parser.parse_args()

if len(sys.argv)==1:
   parser.print_help()
   sys.exit(0)

import json
import ROOT as r
import os
from plot_tools import *
r.gROOT.SetBatch(True)

inputdir = args.inputdir
outputdir = args.outputdir
normfactor = args.normfactor

with open(args.configfile) as f:
   config = json.load(f)

files = [inputdir+'/'+f for f in config["files"]]
tfiles = [r.TFile.Open(f) for f in files]
labels = config["labels"]
histfornorm = config["histfornorm"]

### check that inputs are consistent
if len(files) != len(labels) or len(files)==0:
   print("ERROR inconsistent list sizes")
   sys.exit(-1)

### compute normfactor if requested
# normfactor = 46.9/139. # 2017
#normfactor = 60.6/139. # 2018
if normfactor<0:
   # data
   ndata = 0
   tf = tfiles[0]
   hdata = tf.Get(histfornorm)
   print("The histpo is ",hdata)
   ndata = hdata.Integral()
   # MC
   nmc = 0
   for tf in tfiles[1:]:
      hmc = tf.Get(histfornorm)
      nmc = nmc + hmc.Integral()
   # norm factor
   #normfactor = ndata/nmc
   #print("normfactor: %.3f" % normfactor)

### crawl inside the first file, which should be data
crawl(tfiles[0], tfiles, labels, normfactor,outputdir)
