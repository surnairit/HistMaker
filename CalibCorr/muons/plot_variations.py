from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument('input', type=str, help='ROOT file with stat variations')
args = parser.parse_args()

import ROOT

imax = 30

systs = [
    "_Bkg", "_massDown", "_massUp", "_Smoothing", "_ptReso", "_ptScale",   # scale and resolution
    "Syst_Iso", "Syst_largeMassRange", "Syst_narrowMassRange" #, "Syst_CS" # sagitta
    ]
colors = [ROOT.kRed+1, ROOT.kBlue+1, ROOT.kGreen+1, ROOT.kMagenta+1, ROOT.kCyan+1, ROOT.kYellow+1,
          ROOT.kRed+1, ROOT.kBlue+1, ROOT.kGreen+1, ROOT.kMagenta+1]

tf = ROOT.TFile.Open(args.input)
c = ROOT.TCanvas()

histnames = [
    "SCALEBIAS", "MATLOSS",                                # scale
    "RESSCALESCAT", "RESSCALEINTRINSIC", "RESSCALEMCTERM", # resolution
    "SAGBIAS"                                              # sagitta
    ]

ROOT.gStyle.SetOptStat(0)
for hn in histnames:
    hnom = tf.Get(hn)
    if not hnom:
        continue
    hnom.SetLineColor(ROOT.kBlack)
    hnom.SetMarkerColor(ROOT.kBlack)
    hnom.SetTitle(hn)
    hnom.Draw()
    hnom.GetYaxis().SetTitleOffset(1)
    if hn == "SCALEBIAS" and hnom.GetYaxis().GetXmax()>0:
        hnom.GetYaxis().SetRangeUser(-1e-3,1e-3)
    elif hn == "MATLOSS":
        hnom.GetYaxis().SetRangeUser(-1e-2,1e-2)
    elif hn == "RESSCALESCAT":
        hnom.GetYaxis().SetRangeUser(-0.03,0.1)
    elif hn == "RESSCALEINTRINSIC":
        hnom.GetYaxis().SetRangeUser(-0.2,0.4)
    hnom.Draw()
    hvar = None
    for i in range(imax):
        hvar = tf.Get(hn + "_" + str(i))
        if not hvar: break
        hvar.SetLineColor(ROOT.kBlue)
        hvar.Draw("hist same")
    if hvar:
        hnom.Draw("same")
        c.SaveAs(hn + "_stat.pdf")

    # syst
    hnom.Draw()
    l = ROOT.TLegend(0.12,0.7,0.32,0.88)
    l.SetBorderSize(0)
    l.AddEntry(hnom, "Nominal", "LP")
    for i in range(len(systs)):
        s = systs[i]
        hsyst = tf.Get(hn + '_' + s)
        if not hsyst: continue
        hsyst.SetLineColor(colors[i])
        hsyst.Draw("hist same")
        l.AddEntry(hsyst, s, "L")
    hnom.Draw("same")
    l.Draw()
    c.SaveAs(hn + "_syst.pdf")


tf.Close()