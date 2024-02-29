import ROOT
import re, math, sys

ROOT.gROOT.SetStyle("Plain")
ROOT.gStyle.SetPalette(1)
#ROOT.gStyle.SetPalette(ROOT.kThermometer)
ROOT.gStyle.SetOptTitle(0)
ROOT.gStyle.SetOptStat(0)
ROOT.gStyle.SetLabelSize(.05, "xyz")
ROOT.gStyle.SetTitleSize(.05, "xyz")
ROOT.gStyle.SetPadTopMargin(.02)
ROOT.gStyle.SetPadBottomMargin(.2)
ROOT.gStyle.SetPadLeftMargin(.12)
ROOT.gStyle.SetPadRightMargin(.05)

ROOT.gStyle.SetLabelOffset(.01, "y")
ROOT.gStyle.SetTitleOffset(1.2, "y")
ROOT.gStyle.SetTitleOffset(1.3, "x")

ROOT.gStyle.SetTitleW(1.)
ROOT.gStyle.SetTitleStyle(0)
ROOT.gStyle.SetTitleBorderSize(0)

ROOT.gStyle.SetLabelFont(42, "xyz")
ROOT.gStyle.SetTitleFont(42, "xyz")
ROOT.gStyle.SetTextFont(42)
ROOT.gStyle.SetLabelSize(.05, "xyz")
ROOT.gStyle.SetTitleSize(.05, "xyz")
ROOT.gStyle.SetLabelOffset(.01, "z")
ROOT.gStyle.SetTitleOffset(1.55, "z")

ROOT.gStyle.SetPadTickX(1)
ROOT.gStyle.SetPadTickY(1)

ROOT.gStyle.SetEndErrorSize(5)

mycols = [ROOT.kGreen + 1, ROOT.kRed - 3, ROOT.kBlack, ROOT.kRed, ROOT.kMagenta, ROOT.kBlue, ROOT.kOrange]
# fast plots, input data
xsec = {}
xsec["Zee_Data17_5TeV"] = (0.329, 0.002, 0., 0.)
xsec["Zmumu_Data17_5TeV"] = (0.325, 0.002, 0., 0.)
ez = 0.895
xsec["~Zll_Data15_5TeV"] = (0.3745 * ez, 0.0034 * ez, 0.0036 * ez, 0.007 * ez)
xsec["~~Zll_CT14_5TeV"] = (0.356 * ez, 0.009 * ez, 0.003 * ez, 0.001 * ez)
xsec["~~Zll_MMHT2014_5TeV"] = (0.363 * ez, 0.006 * ez, 0.003 * ez, 0.001 * ez)
xsec["~~Zll_NNPDF3.1_5TeV"] = (0.355 * ez, 0.007 * ez, 0.003 * ez, 0.001 * ez)
xsec["~~Zll_HERAPDF2.0_5TeV"] = (0.369 * ez, 0.011 * ez, 0.003 * ez, 0.001 * ez)

xsec["Wpenu_Data17_5TeV"] = (2.234, 0.004, 0., 0.)
xsec["Wpmunu_Data17_5TeV"] = (2.205, 0.004, 0., 0.)
xsec["Wmenu_Data17_5TeV"] = (1.392, 0.003, 0., 0.)
xsec["Wmmunu_Data17_5TeV"] = (1.366, 0.003, 0., 0.)
ew = 1 / 1.006
xsec["~Wplnu_Data15_5TeV"] = (2.266 * ew, 0.009 * ew, 0.029 * ew, 0.043 * ew)
xsec["~~Wplnu_CT14_5TeV"] = (2.203 * ew, 0.063 * ew, 0.017 * ew, 0.015 * ew)
xsec["~~Wplnu_MMHT2014_5TeV"] = (2.244 * ew, 0.040 * ew, 0.017 * ew, 0.015 * ew)
xsec["~~Wplnu_NNPDF3.1_5TeV"] = (2.186 * ew, 0.045 * ew, 0.017 * ew, 0.015 * ew)
xsec["~~Wplnu_HERAPDF2.0_5TeV"] = (2.291 * ew, 0.080 * ew, 0.017 * ew, 0.015 * ew)

xsec["~Wmlnu_Data15_5TeV"] = (1.401 * ew, 0.007 * ew, 0.018 * ew, 0.027 * ew)
xsec["~~Wmlnu_CT14_5TeV"] = (1.379 * ew, 0.038 * ew, 0.012 * ew, 0.010 * ew)
xsec["~~Wmlnu_MMHT2014_5TeV"] = (1.393 * ew, 0.026 * ew, 0.012 * ew, 0.010 * ew)
xsec["~~Wmlnu_NNPDF3.1_5TeV"] = (1.344 * ew, 0.029 * ew, 0.012 * ew, 0.010 * ew)
xsec["~~Wmlnu_HERAPDF2.0_5TeV"] = (1.440 * ew, 0.035 * ew, 0.012 * ew, 0.010 * ew)

xsec["Zee_Data17_13TeV"] = (0.760, 0.002, 0., 0., 0.)
xsec["Zmumu_Data17_13TeV"] = (0.739, 0.002, 0., 0., 0.)
xsec["~Zll_Data15_13TeV"] = (0.777, 0.001, 0.003, 0.016)
xsec["~~Zll_CT14_13TeV"] = (0.751, 0.023, 0.005, 0.005)
xsec["~~Zll_MMHT2014_13TeV"] = (0.761, 0.014, 0.005, 0.005)
xsec["~~Zll_NNPDF3.0_13TeV"] = (0.740, 0.016, 0.005, 0.005)
xsec["~~Zll_HERAPDF2.0_13TeV"] = (0.781, 0.025, 0.005, 0.005)

xsec["Wpenu_Data1718_13TeV"] = (4.670, 0.004, 0., 0.)
xsec["Wpmunu_Data1718_13TeV"] = (4.584, 0.004, 0., 0.)
xsec["~Wplnu_Data15_13TeV"] = (4.53, 0.01, 0.09, 0.10)
xsec["~~Wplnu_CT14_13TeV"] = (4.42, 0.14, 0.03, 0.03)
xsec["~~Wplnu_MMHT2014_13TeV"] = (4.48, 0.07, 0.03, 0.03)
xsec["~~Wplnu_NNPDF3.0_13TeV"] = (4.39, 0.10, 0.03, 0.03)
xsec["~~Wplnu_HERAPDF2.0_13TeV"] = (4.72, 0.10, 0.03, 0.03)

xsec["Wmenu_Data1718_13TeV"] = (3.574, 0.004, 0., 0.)
xsec["Wmmunu_Data1718_13TeV"] = (3.455, 0.004, 0., 0.)
xsec["~Wmlnu_Data15_13TeV"] = (3.50, 0.01, 0.07, 0.07)
xsec["~~Wmlnu_CT14_13TeV"] = (3.40, 0.10, 0.02, 0.02)
xsec["~~Wmlnu_MMHT2014_13TeV"] = (3.43, 0.06, 0.02, 0.02)
xsec["~~Wmlnu_NNPDF3.0_13TeV"] = (3.33, 0.08, 0.02, 0.02)
xsec["~~Wmlnu_HERAPDF2.0_13TeV"] = (3.56, 0.065, 0.02, 0.02)

mytag = "Wp.*5TeV"
if len(sys.argv) > 1: mytag = sys.argv[1]
tag = re.compile(".*" + mytag)

if mytag.find("Z") >= 0:
    channel = [" Z #rightarrow ee (stat.)", " Z #rightarrow #mu#mu (stat.)", " Z #rightarrow ll", "", "", "", ""]
    xtitle = "#sigma^{fid}_{#scale[1.3]{Z/#gamma* #rightarrow l^{+}l^{-}}} [nb]"
elif mytag.find("Wp") >= 0:
    channel = [
        " W^{+} #rightarrow e^{+}#nu (stat.)", " W^{+} #rightarrow #mu^{+}#nu (stat.)", " W^{+} #rightarrow l^{+}#nu", "", "", "", ""
    ]
    xtitle = "#sigma^{fid}_{#scale[1.3]{W^{+} #rightarrow l^{+}#nu}} [nb]"
elif mytag.find("Wm") >= 0:
    channel = [
        " W^{-} #rightarrow e^{-}#bar{#nu} (stat.)", " W^{-} #rightarrow #mu^{-}#bar{#nu} (stat.)", " W^{-} #rightarrow l^{-}#bar{#nu}", "",
        "", "", "", ""
    ]
    xtitle = "#sigma^{fid}_{#scale[1.3]{W^{-} #rightarrow l^{-}#bar{#nu}}} [nb]"

init = True
b = []
l = []
g = []
g2 = []
g3 = []

can = ROOT.TCanvas("cR", "", 900, 600)
can.SetLeftMargin(0.05)

mylist = []
for x in xsec:
    if tag.match(x) != None: mylist.append(x)
mylist.sort()

xmean = (xsec[mylist[0]][0] + xsec[mylist[1]][0] + xsec[mylist[2]][0]) / 3
i = -1

for x in mylist:
    i += 1
    print i, x, xsec[x]

    if init:
        histo_frame = ROOT.TH1F("histo_frame", "", 1, 0.85 * xmean, 1.05 * xmean)
        histo_frame.GetXaxis().SetTitle(xtitle)
        histo_frame.GetYaxis().SetTickLength(0.0)
        histo_frame.GetYaxis().SetLabelSize(0)
        histo_frame.SetMaximum(1.)
        histo_frame.GetXaxis().SetLabelSize(0.06)
        histo_frame.GetXaxis().SetTitleSize(0.075)
        histo_frame.GetXaxis().SetTitleOffset(0.9)

        histo_frame.Draw()
        ymin = histo_frame.GetMinimum()
        ymax = histo_frame.GetMaximum()

        leg = ROOT.TLegend(0.08, 0.25, 0.5, 0.6, x.split("_")[2], "NDC")
        leg.SetBorderSize(0)
        leg.SetFillStyle(0)
        init = False

    if x.find("17") >= 0:
        xmin = xsec[x][0] - math.sqrt(xsec[x][1]**2 + xsec[x][2]**2 + xsec[x][3]**2)
        xmax = xsec[x][0] + math.sqrt(xsec[x][1]**2 + xsec[x][2]**2 + xsec[x][3]**2)
        b.append(ROOT.TBox(xmin, ymin, xmax, ymax))
        b[-1].SetFillColor(mycols[i])
        b[-1].SetLineColor(mycols[i])
        b[-1].Draw()
        l.append(ROOT.TLine(xsec[x][0], ymin, xsec[x][0], ymax))
        l[-1].SetLineWidth(2)
        l[-1].SetLineColor(ROOT.kBlue)
        l[-1].Draw()
        leg.AddEntry(b[-1], x.split("_")[1] + channel[i], "f")
    else:
        g.append(ROOT.TGraphErrors(1))
        g2.append(ROOT.TGraphErrors(1))
        g3.append(ROOT.TGraphErrors(1))
        ypos = ymax - (ymax - ymin) * 0.15 * (i)
        marker = 20 + (i - 2)
        g[-1].SetPoint(0, xsec[x][0], ypos)
        g[-1].SetPointError(0, xsec[x][1], 0)
        g2[-1].SetPoint(0, xsec[x][0], ypos)
        g2[-1].SetPointError(0, math.sqrt(xsec[x][1]**2 + xsec[x][2]**2), 0)
        g3[-1].SetPoint(0, xsec[x][0], ypos)
        g3[-1].SetPointError(0, math.sqrt(xsec[x][1]**2 + xsec[x][2]**2 + xsec[x][3]**2), 0)
        for gg in [g[-1], g2[-1], g3[-1]]:
            gg.SetMarkerStyle(marker)
            gg.SetMarkerColor(mycols[i])
            gg.SetLineColor(mycols[i])
            gg.SetMarkerSize(1.5)
            gg.SetLineWidth(2)
            gg.Draw("p")
        leg.AddEntry(g[-1], x.split("_")[1] + channel[i], "pe")

leg.Draw()
can.SaveAs(mylist[0] + ".pdf")
