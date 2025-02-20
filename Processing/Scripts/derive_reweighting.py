from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument("--data", type=str, help="Path to data histo file", required=True)
parser.add_argument("--mcsig", type=str, help="Path to MC signal histo file", required=True)
parser.add_argument("--mcbkg", type=str, help="Path to MC background histo files", required=True, nargs="+")
parser.add_argument("--histoname", type=str, help="Name of the histogram to use", default="ZmumuSelection/ZpT_y_Reco_2GeVBin_cut7")
parser.add_argument("--output", type=str, help="Output file", default="output.root")
parser.add_argument("--output_opt", type=str, help="Option of writing output (for TFile: RECREATE or UPDATE)", default="RECREATE")
parser.add_argument("--output_suf",
                    type=str,
                    help="Suffix for directories inside output file (suggestions: 15, 16, 17, 18, 13TeV)",
                    default="13TeV")
args = parser.parse_args()

import ROOT


def removeNegativeBins(h):
    for i in range(h.GetNbinsX() * h.GetNbinsY() + 2):
        if h.GetBinContent(i) < 0:
            h.SetBinContent(i, 0)
    return h


tfdata = ROOT.TFile.Open(args.data)
tfmcsig = ROOT.TFile.Open(args.mcsig)
tfmcbkg = []
for f in args.mcbkg:
    tfmcbkg.append(ROOT.TFile.Open(f))

hdata = tfdata.Get(args.histoname)
hdata.SetName("hdata")
# print(args.data, str(hdata.Integral()))
hmcsig = tfmcsig.Get(args.histoname)
hmcsig.SetName("hmcsig")
# print(args.mcsig, str(hmcsig.Integral()))
hmcbkg = []
for tf in tfmcbkg:
    hmcbkg.append(tf.Get(args.histoname))
    # subtract from data
    hdata.Add(hmcbkg[-1], -1)
    # print(tf.GetName(), str(hmcbkg[-1].Integral()))

# sanity check: if background-subtracted data is negative anywhere, force to 0
hdata = removeNegativeBins(hdata)

# save output
tfout = ROOT.TFile.Open(args.output, args.output_opt)
dirdata = tfout.mkdir("Data_" + args.output_suf)
dirdata.cd()
hdata.Write("ptyzloose")
dirmc = tfout.mkdir("MC_" + args.output_suf)
dirmc.cd()
hmcsig.Write("ptyzloose")

# make plots of 1D projections
ROOT.gStyle.SetOptStat(0)
c = ROOT.TCanvas()
hdatapt = hdata.ProjectionX()
hmcsigpt = hmcsig.ProjectionX()
rp = ROOT.TRatioPlot(hdatapt, hmcsigpt)
rp.Draw()
tl = ROOT.TLegend(0.7, 0.7, 0.9, 0.9)
tl.AddEntry(hdata, "Data-bkg", "LE")
tl.AddEntry(hmcsig, "Z #rightarrow #mu#mu MC", "L")
tl.Draw()
c.SaveAs("datamc_pt.pdf")
hdatarap = hdata.ProjectionY()
hmcsigrap = hmcsig.ProjectionY()
rp = ROOT.TRatioPlot(hdatarap, hmcsigrap)
rp.Draw()
tl.Draw()
c.SaveAs("datamc_y.pdf")

# close output before leaving
tfout.Close()
