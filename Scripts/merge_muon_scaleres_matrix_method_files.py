#!/bin/env python3

# This script will merge the files from Andrés' matrix method into a single one which can be used by HistMaker.

## constants
ETAMIN = -2.5
ETAMAX = 2.5

## main part of the script
from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument(
    "input",
    type=str,
    help='Path to the matrix method inputs. ' +
    'Expect to have one or two sub-directories ("Jpsicorrection", "Zcorrection"), each with "resolution", "scale" or "resolution2nd", "scale2nd" sub-directories.'
)
parser.add_argument("output",
                    type=str,
                    help="Path where the output files will be written (one per track type and year as found in the output)")

args = parser.parse_args()

import ROOT, os, sys

# check what we have in the input
files = []

dirs = os.listdir(args.input)
dirs = [os.path.join(os.path.abspath(args.input), d) for d in dirs if os.path.isdir(os.path.join(os.path.abspath(args.input), d))]
if len(dirs) < 1 or len(dirs) > 2:
    print("ERROR: I expected 1 or 2 directories in the input " + args.input + ", but this is what I found:")
    print(" ".join(dirs))
    sys.exit(1)

# check what files we have at the bottom
d1st = ""
for d in dirs:
    d1st = d
    d2 = d1st + "/scale/root"
    if not os.path.isdir(d2): continue
    files = os.listdir(d2)
    files = [f for f in files if f.endswith(".root") and os.path.isfile(os.path.join(os.path.abspath(d2), f))]
    if len(files) > 0: break
if len(files) == 0:
    print("ERROR could not find any ROOT file in " + args.input + "/*/scale. Exiting")
    sys.exit(1)

d2nd = ""
if len(dirs) == 2:
    d2nd = [d for d in dirs if d != d1st][0]

# create output
if not os.path.isdir(args.output):
    os.makedirs(args.output, exist_ok=True)

# for storing the final correction factor
hfactor = ROOT.TH1D("factor", "factor", 1, 0, 1)

# Now loop over the files we found
for f in files:
    print("Preparing " + f)
    tf_out = ROOT.TFile.Open(args.output + "/" + f, "RECREATE")

    # scale, first step
    tf_s1 = ROOT.TFile.Open(d1st + "/scale/root/" + f)
    hs1 = tf_s1.Get("POI_plots/Best_values")
    hds1 = tf_s1.Get("POI_plots/Total_Unc")
    hds1cov = tf_s1.Get("POI_plots/covariance_matrix")
    hds1cor = tf_s1.Get("POI_plots/correlation_matrix")
    nbins = hs1.GetNbinsX()
    hs1_out = ROOT.TH1D("scale", "Scale parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
    for i in range(nbins + 2):
        hs1_out.SetBinContent(i, hs1.GetBinContent(i))
        hs1_out.SetBinError(i, hds1.GetBinContent(i))
    tf_out.WriteTObject(hs1_out)
    tf_out.WriteTObject(hds1cov, "scale_cov")
    tf_out.WriteTObject(hds1cov, "scale_cor")
    tf_s1.Close()

    # resolution, first step
    tf_r1 = ROOT.TFile.Open(d1st + "/resolution/root/" + f)
    hr1 = tf_r1.Get("POI_plots/Best_values")
    hdr1 = tf_r1.Get("POI_plots/Total_Unc")
    hdr1cov = tf_r1.Get("POI_plots/covariance_matrix")
    hdr1cor = tf_r1.Get("POI_plots/correlation_matrix")
    nbins = hr1.GetNbinsX()
    hr1_out = ROOT.TH1D("resolution", "resolution parameter;#eta;resolution", nbins, ETAMIN, ETAMAX)
    for i in range(nbins + 2):
        hr1_out.SetBinContent(i, hr1.GetBinContent(i))
        hr1_out.SetBinError(i, hdr1.GetBinContent(i))
    tf_out.WriteTObject(hr1_out)
    tf_out.WriteTObject(hdr1cov, "resolution_cov")
    tf_out.WriteTObject(hdr1cov, "resolution_cor")
    tf_r1.Close()

    # scale, 2nd step (if available)
    if d2nd != "":
        # scale, second step
        tf_s2 = ROOT.TFile.Open(d2nd + "/scale2nd/root/" + f)
        hs2 = tf_s2.Get("POI_plots/Best_values")
        hds2 = tf_s2.Get("POI_plots/Total_Unc")
        hds2cov = tf_s2.Get("POI_plots/covariance_matrix")
        hds2cor = tf_s2.Get("POI_plots/correlation_matrix")
        nbins = hs2.GetNbinsX()
        hs2_out = ROOT.TH1D("scale2nd", "Scale parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
        for i in range(nbins + 2):
            hs2_out.SetBinContent(i, hs2.GetBinContent(i))
            hs2_out.SetBinError(i, hds2.GetBinContent(i))
        tf_out.WriteTObject(hs2_out)
        tf_out.WriteTObject(hds2cov, "scale2nd_cov")
        tf_out.WriteTObject(hds2cov, "scale2nd_cor")
        tf_s2.Close()

        # resolution, first step
        tf_r2 = ROOT.TFile.Open(d2nd + "/resolution2nd/root/" + f)
        hr2 = tf_r2.Get("POI_plots/Best_values")
        hdr2 = tf_r2.Get("POI_plots/Total_Unc")
        hdr2cov = tf_r2.Get("POI_plots/covariance_matrix")
        hdr2cor = tf_r2.Get("POI_plots/correlation_matrix")
        nbins = hr2.GetNbinsX()
        hr2_out = ROOT.TH1D("resolution2nd", "resolution parameter;#eta;resolution", nbins, ETAMIN, ETAMAX)
        for i in range(nbins + 2):
            hr2_out.SetBinContent(i, hr2.GetBinContent(i))
            hr2_out.SetBinError(i, hdr2.GetBinContent(i))
        tf_out.WriteTObject(hr2_out)
        tf_out.WriteTObject(hdr2cov, "resolution2nd_cov")
        tf_out.WriteTObject(hdr2cov, "resolution2nd_cor")
        tf_r2.Close()

    # additional correction factor
    if os.path.exists(d2nd + '/factor.txt'):
        track = f[:2]
        factor = -1
        lines = []
        with open(d2nd + '/factor.txt') as f:
            lines = f.readlines()
        for l in lines:
            if track in l:
                l = l.replace(';', '').strip()
                factor = float(l.split('=')[1])
        if factor > 0:
            hfactor.SetBinContent(1, factor)
            tf_out.WriteTObject(hfactor, "factor")

    tf_out.Close()
    print("Done writing " + tf_out.GetName())
