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
parser.add_argument("--smooth", action='store_true', default=False, help="Use the average difference with nominal.")
parser.add_argument("--symmetrise", action='store_true', default=False, help="Symmetrise systs for +/- eta")

args = parser.parse_args()

import ROOT, os, sys
import numpy as np


## auxiliary functions
def avg_hist(h, hnom=None):
    diffs = []
    for i in range(1, h.GetNbinsX() + 1):
        if hnom:
            diffs.append(h.GetBinContent(i) - hnom.GetBinContent(i))
        else:
            diffs.append(h.GetBinContent(i))
    return np.mean(diffs)


def symmetrise(h, hnom=None):
    diffs = []
    for i in range(1, h.GetNbinsX() + 1):
        if hnom:
            diffs.append(h.GetBinContent(i) - hnom.GetBinContent(i))
        else:
            diffs.append(h.GetBinContent(i))
    # symmetrise
    n = int(len(diffs) / 2)
    for i in range(n):
        d = (diffs[i] + diffs[2 * n - i - 1]) / 2.
        if hnom:
            h.SetBinContent(i + 1, hnom.GetBinContent(i + 1) + d)
            h.SetBinContent(2 * n - i, hnom.GetBinContent(2 * n - i) + d)
        else:
            h.SetBinContent(i + 1, d)
            h.SetBinContent(2 * n - i, d)
    return h


# check what we have in the input
files = []

dirs = os.listdir(args.input)
dirs = [os.path.join(os.path.abspath(args.input), d) for d in dirs if os.path.isdir(os.path.join(os.path.abspath(args.input), d))]
if len(dirs) < 1 or len(dirs) > 3:
    print("ERROR: I expected 1 to 3 directories in the input " + args.input + ", but this is what I found:")
    print(" ".join(dirs))
    sys.exit(1)

# remove Systematics from the list of dirs
dirs = [d for d in dirs if not d.endswith("Systematics")]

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
        # Systematic: 20% of the J/psi-Z difference = 20% of the 2nd step (extrapolation Z->W)
        hs_syst_up = ROOT.TH1D("scale2nd_syst_jpsizdiff_up", "Scale parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
        hs_syst_down = ROOT.TH1D("scale2nd_syst_jpsizdiff_down", "Scale parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
        avgdiff = avg_hist(hs2) if args.smooth else 0
        hs2_sym = hs2.Clone('hs2_sym')
        hs2_sym = symmetrise(hs2_sym)
        for i in range(nbins + 2):
            hs2_out.SetBinContent(i, hs2.GetBinContent(i))
            hs2_out.SetBinError(i, hds2.GetBinContent(i))
            if args.smooth:
                hs_syst_up.SetBinContent(i, hs2.GetBinContent(i) + avgdiff)
                hs_syst_down.SetBinContent(i, hs2.GetBinContent(i) - avgdiff)
            elif args.symmetrise:
                hs_syst_up.SetBinContent(i, hs2.GetBinContent(i) + 0.2 * hs2_sym.GetBinContent(i))
                hs_syst_down.SetBinContent(i, hs2.GetBinContent(i) - 0.2 * hs2_sym.GetBinContent(i))
            else:
                hs_syst_up.SetBinContent(i, 1.2 * hs2.GetBinContent(i))
                hs_syst_down.SetBinContent(i, 0.8 * hs2.GetBinContent(i))
            hs_syst_up.SetBinError(i, 0)
            hs_syst_down.SetBinError(i, 0)
        tf_out.WriteTObject(hs2_out)
        tf_out.WriteTObject(hs_syst_up)
        tf_out.WriteTObject(hs_syst_down)
        tf_out.WriteTObject(hds2cov, "scale2nd_cov")
        tf_out.WriteTObject(hds2cov, "scale2nd_cor")
        tf_s2.Close()

        # resolution, second step
        tf_r2 = ROOT.TFile.Open(d2nd + "/resolution2nd/root/" + f)
        hr2 = tf_r2.Get("POI_plots/Best_values")
        hdr2 = tf_r2.Get("POI_plots/Total_Unc")
        hdr2cov = tf_r2.Get("POI_plots/covariance_matrix")
        hdr2cor = tf_r2.Get("POI_plots/correlation_matrix")
        nbins = hr2.GetNbinsX()
        hr2_out = ROOT.TH1D("resolution2nd", "resolution parameter;#eta;resolution", nbins, ETAMIN, ETAMAX)
        # Systematic: 20% of the J/psi-Z difference = 20% of the 2nd step (extrapolation Z->W)
        hr_syst_up = ROOT.TH1D("resolution2nd_syst_jpsizdiff_up", "resolution parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
        hr_syst_down = ROOT.TH1D("resolution2nd_syst_jpsizdiff_down", "resolution parameter;#eta;scale", nbins, ETAMIN, ETAMAX)
        avgdiff = avg_hist(hr2) if args.smooth else 0
        hr2_sym = symmetrise(hr2)
        for i in range(nbins + 2):
            hr2_out.SetBinContent(i, hr2.GetBinContent(i))
            hr2_out.SetBinError(i, hdr2.GetBinContent(i))
            if args.smooth:
                hr_syst_up.SetBinContent(i, hr2.GetBinContent(i) + avgdiff)
                hr_syst_down.SetBinContent(i, hr2.GetBinContent(i) - avgdiff)
            elif args.symmetrise:
                hr_syst_up.SetBinContent(i, hr2.GetBinContent(i) + 0.2 * hr2_sym.GetBinContent(i))
                hr_syst_down.SetBinContent(i, hr2.GetBinContent(i) - 0.2 * hr2_sym.GetBinContent(i))
            else:
                hr_syst_up.SetBinContent(i, 1.2 * hr2.GetBinContent(i))
                hr_syst_down.SetBinContent(i, 0.8 * hr2.GetBinContent(i))
            hr_syst_up.SetBinError(i, 0)
            hr_syst_down.SetBinError(i, 0)
        tf_out.WriteTObject(hr2_out)
        tf_out.WriteTObject(hr_syst_up)
        tf_out.WriteTObject(hr_syst_down)
        tf_out.WriteTObject(hdr2cov, "resolution2nd_cov")
        tf_out.WriteTObject(hdr2cov, "resolution2nd_cor")
        tf_r2.Close()

    # additional correction factor
    if os.path.exists(d2nd + '/factor.txt'):
        track = f[:2]
        factor = -1
        lines = []
        with open(d2nd + '/factor.txt') as ff:
            lines = ff.readlines()
        for l in lines:
            if track in l:
                l = l.replace(';', '').strip()
                factor = float(l.split('=')[1])
        if factor > 0:
            hfactor.SetBinContent(1, factor)
            tf_out.WriteTObject(hfactor, "factor")

    # Systematics (if available)
    file_syst = args.input + '/Systematics/SystematicMassWindow_v0p0.root'
    if os.path.exists(file_syst):
        tf_syst_mw = ROOT.TFile.Open(file_syst)
        dir = f.split('/')[-1].replace('.root', '')
        # we get something like ID_17 but we need 17_ID
        dir = dir.split('_')
        dir = dir[1] + '_' + dir[0]
        if not args.smooth and not args.symmetrise:
            for hn in ['scale_MassWindow_75_105', 'scale_MassWindow_82_98', 'resolution_MassWindow_75_105', 'resolution_MassWindow_82_98']:
                h = tf_syst_mw.Get(dir + '/' + hn)
                # systs are for the 2nd step
                hname_syst = h.GetName().replace('scale_', 'scale2nd_').replace('resolution_', 'resolution2nd_')
                tf_out.WriteTObject(h, hname_syst)
        else:
            hs_nom = tf_syst_mw.Get(dir + '/' + 'scale_MassWindow_80_100')
            hs_up = tf_syst_mw.Get(dir + '/' + 'scale_MassWindow_75_105')
            hs_down = tf_syst_mw.Get(dir + '/' + 'scale_MassWindow_82_98')
            hr_nom = tf_syst_mw.Get(dir + '/' + 'resolution_MassWindow_80_100')
            hr_up = tf_syst_mw.Get(dir + '/' + 'resolution_MassWindow_75_105')
            hr_down = tf_syst_mw.Get(dir + '/' + 'resolution_MassWindow_82_98')
            if args.symmetrise:
                scale_diff_up = symmetrise(hs_up, hs_nom)
                scale_diff_down = symmetrise(hs_down, hs_nom)
                resolution_diff_up = symmetrise(hr_up, hs_nom)
                resolution_diff_down = symmetrise(hr_down, hs_nom)
            else:
                scale_diff_up = avg_hist(hs_up, hs_nom)
                scale_diff_down = avg_hist(hs_down, hs_nom)
                resolution_diff_up = avg_hist(hr_up, hs_nom)
                resolution_diff_down = avg_hist(hr_down, hs_nom)
                for i in range(1, hs_up.GetNbinsX()):
                    hs_up.SetBinContent(i, hs_nom.GetBinContent(i) + scale_diff_up)
                    hs_down.SetBinContent(i, hs_nom.GetBinContent(i) + scale_diff_down)
                for i in range(1, hr_up.GetNbinsX()):
                    hr_up.SetBinContent(i, hr_nom.GetBinContent(i) + resolution_diff_up)
                    hr_down.SetBinContent(i, hr_nom.GetBinContent(i) + resolution_diff_down)
            tf_out.WriteTObject(hs_up, 'scale2nd_MassWindow_75_105')
            tf_out.WriteTObject(hs_down, 'scale2nd_MassWindow_82_98')
            tf_out.WriteTObject(hr_up, 'resolution2nd_MassWindow_75_105')
            tf_out.WriteTObject(hr_down, 'resolution2nd_MassWindow_82_98')

    tf_out.Close()
    print("Done writing " + tf_out.GetName())
