from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument('files', nargs='+', type=str, help='Calibration file for different years')
parser.add_argument('--labels', nargs='+', type=str, help='Labels for the calibration files')
args = parser.parse_args()

import ROOT

histnames = ["SCALEBIAS", "MATLOSS", "RESSCALESCAT", "RESSCALEINTRINSIC", "RESSCALEMCTERM"]

colors = [ROOT.kBlack, ROOT.kRed+1, ROOT.kBlue+1]

tfs = []
for filename in args.files:
    print(filename)
    tfs.append(ROOT.TFile.Open(filename))

for hn in histnames:
    histos = []
    for i in range(len(tfs)):
        h = tfs[i].Get(hn)
        if not h:
            continue
        h.SetTitle(hn)
        histos.append(h)
    if len(histos) < len(tfs): 
        continue

    c = ROOT.TCanvas()
    ROOT.gStyle.SetOptStat(0)
    l = ROOT.TLegend(0.12,0.7,0.32,0.88)
    l.SetBorderSize(0)
    for i in range(len(histos)):
        h = histos[i]
        h.SetLineColor(colors[i])
        h.SetMarkerColor(colors[i])
        if i ==0:
            h.Draw()
            if h.GetName() == 'MATLOSS':
                h.GetYaxis().SetRangeUser(-3e-3,3e-3)
            elif h.GetName() == 'SCALEBIAS' and 'L4' in tfs[0].GetName():
                h.GetYaxis().SetRangeUser(-5e-4,5e-4)
            h.Draw()
        else:
            h.Draw("same")
        l.AddEntry(h, args.labels[i], "lp")
    l.Draw()
    c.SaveAs(hn + ".pdf")


for tf in tfs:
    tf.Close()