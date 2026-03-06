import ROOT as root
import atlasplots as aplt
import argparse
from array import array
import math

aplt.set_atlas_style()
root.gROOT.SetBatch()
root.gErrorIgnoreLevel = root.kWarning

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_config = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_config.add_argument("-p", "--path", type=str, help="absolute path to samples", required=True)
args_config.add_argument("-s", "--sqrts", type=int, default=5, help="CME", required=True)
args_config.add_argument("-c", "--channel", type=str, default="mumu", help="Decay channel of the Z boson", required=True)
args_config.add_argument("-d", "--hlist", nargs='+', default=[], help="List of distributions that should be plotted", required=True)
args_config.add_argument("-r", "--recoSys", action="store_true", help="Include recoil systematics")

args = parser.parse_args()
path = args.path
sqrts = args.sqrts
channel = args.channel
hlist = args.hlist
recoSys = args.recoSys
sys_hist = 0

# =========================================================================================================================================================
# Loading the Data
# =========================================================================================================================================================

cut = "_cut6"  # _cut6 for nominal selection, _cut7 for additional uT<25GeV cut

file_DATA = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/data.root")
file_MC = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/signal.root")
file_bkg = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/bkg.root")

if recoSys:
    file_Powheg = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Powheg.root")
    file_Sherpa = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Sherpa.root")

#===================================================================================================================================================================================================================================================================================
# Plot function
#===================================================================================================================================================================================================================================================================================


def plot(data_hist, sig_hist, bkg_hist, xlabel, ylabel, xmin, xmax, name, additional=False, doRecoSys=False, sys_hist = 0):

    fig, (ax1, ax2) = aplt.ratio_plot(name="fig" + name, figsize=(800, 800), hspace=0.05)
    sig_hist.SetFillColor(root.kAzure + 1)
    sig_hist.SetLineWidth(0)
    bkg_hist.SetFillColor(root.kRed + 1)
    bkg_hist.SetLineWidth(0)
    
    sig_hist_fullUnc = sig_hist.Clone("backup")
    
    if doRecoSys:
        nbins = sig_hist.GetNbinsX()
        for j in range(1,(nbins+1)):
            sig_hist_fullUnc.SetBinError(j, sig_hist.GetBinError(j) + sys_hist.GetBinContent(j))
            sig_hist.SetBinError(j, sys_hist.GetBinContent(j))



    # Normalisation to the data
    mc_integral = bkg_hist.Integral()+sig_hist.Integral()
    bkg_hist.Scale(data_hist.Integral()/mc_integral)
    sig_hist.Scale(data_hist.Integral()/mc_integral)

    bkg_and_sig = root.THStack("bkg_and_sig", "")
    bkg_and_sig.Add(bkg_hist)
    bkg_and_sig.Add(sig_hist)
    ax1.plot(bkg_and_sig)

    h_sum = sig_hist.Clone("MC_sum") 
    h_sum.Reset()
    if doRecoSys: h_sum.Add(sig_hist_fullUnc)
    else: h_sum.Add(sig_hist)
    h_sum.Add(bkg_hist)

    # err_band = aplt.root_helpers.hist_to_graph(bkg_and_sig.GetStack().Last(), show_bin_width=True)
    # ax1.plot(err_band, "2", fillcolor=1, fillstyle=1001, linewidth=0)

    # ax1.set_yscale("log")

    data_graph = aplt.root_helpers.hist_to_graph(data_hist)
    ax1.plot(data_graph, "P")

    ax2.set_xlim(ax1.get_xlim())
    ax1.set_xlim(xmin, xmax)

    if doRecoSys:
        bkg_and_sig2 = root.THStack("bkg_and_sig", "")
        
        bkg_and_sig2.Add(bkg_hist)
        bkg_and_sig2.Add(sig_hist_fullUnc)
        err_band_ratio2 = aplt.root_helpers.hist_to_graph(bkg_and_sig2.GetStack().Last(), show_bin_width=True, norm=True)
        ax2.plot(err_band_ratio2, "2", fillcolor=41, fillstyle=1001)

    err_band_ratio = aplt.root_helpers.hist_to_graph(bkg_and_sig.GetStack().Last(), show_bin_width=True, norm=True)
    ax2.plot(err_band_ratio, "2", fillcolor=33, fillstyle=1001)
    line = root.TLine(xmin, 1, xmax, 1)
    ax2.plot(line)

    ratio_hist = divide_num_only(data_hist, bkg_and_sig.GetStack().Last())
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(0.81, 1.19)
    ax1.set_ylim(0.03, 4e6)
    ax1.set_yscale("log")
    ax2.draw_arrows_outside_range(ratio_graph)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data / Pred.", loc="centre")
    ax1.set_ylabel(ylabel)
    ax1.set_xlim(xmin, xmax)
    ax1.cd()

    aplt.atlas_label(text="Internal", loc="upper left")
    if "mu" in channel: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow #mu#mu", size=22, align=13)
    else: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow ee", size=22, align=13)
    if additional:
        ax1.text(0.2, 0.77,
                 str(additional[0]) + additional[3] + " < " + additional[2] + " < " + str(additional[1]) + additional[3],
                 size=22, align=13)

    legend = ax1.legend(loc=(0.68, 0.65, 1 - root.gPad.GetRightMargin() - 0.03, 1 - root.gPad.GetTopMargin() - 0.03), textsize=22)
    legend.AddEntry(data_graph, "Data", "EP")
    legend.AddEntry(sig_hist, "Signal", "F")
    legend.AddEntry(bkg_hist, "Background", "F")
    if doRecoSys:
        legend.AddEntry(err_band_ratio, "MC Syst. Unc.", "F")
        legend.AddEntry(err_band_ratio2, "MC Stat. Unc.", "F")
    else:
        legend.AddEntry(err_band_ratio, "MC Stat. Unc.", "F")

    show_chi2 = data_hist.Chi2Test(h_sum, "CHI2,UW")
    show_ndf =show_chi2 / (data_hist.Chi2Test(h_sum, "CHI2/NDF,UW")) +0.5
    aux_chi = root.TH1D()
    aux_chi.SetFillColor(0)
    aux_chi.SetLineColor(0)
    aux_chi.SetMarkerColor(0)
    legend.AddEntry(aux_chi, f"#chi^{{2}}/dof = {show_chi2:.0f}/{int(show_ndf)}", "")

    fig.savefig("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/" + name + ".pdf")



# =========================================================================================================================================================
# Help Functions
# =========================================================================================================================================================

def sysdiff (sys1_hist, sys2_hist):

    sys2_hist.Scale(sys1_hist.Integral()/sys2_hist.Integral())
    nbins = sys1_hist.GetNbinsX()
    sys_hist = sys1_hist.Clone("sys_hist")
    sys_hist.Reset()

    for i in range(1, nbins + 1):
        diff = abs(sys1_hist.GetBinContent(i) - sys2_hist.GetBinContent(i))
        sys_hist.SetBinContent(i, diff)

    return sys_hist

def divide_num_only(h_num, h_den, name="h_ratio"):

    if h_num.GetNbinsX() != h_den.GetNbinsX():
        raise ValueError("Histograms must have same number of bins")

    h_ratio = h_num.Clone(name)
    h_ratio.Reset()

    for i in range(1, h_num.GetNbinsX() + 1):
        N  = h_num.GetBinContent(i)
        D  = h_den.GetBinContent(i)
        eN = h_num.GetBinError(i)

        if D != 0:
            R  = N / D
            eR = eN / D
        else:
            R  = 0.0
            eR = 0.0

        h_ratio.SetBinContent(i, R)
        h_ratio.SetBinError(i, eR)

    return h_ratio


#===================================================================================================================================================================================================================================================================================
# pt_ll
#===================================================================================================================================================================================================================================================================================

if "pTll" in hlist:
    data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKZpT_Reco_v_ZEta_Reco" + cut)
    sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKZpT_Reco_v_ZEta_Reco" + cut)
    bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKZpT_Reco_v_ZEta_Reco" + cut)

    data_hist = data_hist_2D.ProjectionY("data_hist")
    sig_hist = sig_hist_2D.ProjectionY("MC_hist")
    bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist")

    plot(data_hist, sig_hist, bkg_hist, r"p_{T}^{Z} [GeV]", "Number of Events", 0, 100, "Z_pt_ll" + cut)

#===================================================================================================================================================================================================================================================================================
# m_ll
#===================================================================================================================================================================================================================================================================================

if "mll" in hlist:
    data_hist = (file_DATA.Get("Z" + channel + "Selection/mllGeV" + cut)).Rebin(2)
    sig_hist = (file_MC.Get("Z" + channel + "Selection/mllGeV" + cut)).Rebin(2)
    bkg_hist = (file_bkg.Get("Z" + channel + "Selection/mllGeV" + cut)).Rebin(2)

    plot(data_hist, sig_hist, bkg_hist, r"m_{ll}^{Z} [GeV]", "Number of Events", 70, 110, "m_ll" + cut)

#==================================================================================================================================================================================================================================================================================
# m_ll SS 
#===================================================================================================================================================================================================================================================================================

if "SSmll" in hlist and channel=="ee":
    data_hist = (file_DATA.Get("Z" + channel + "SSSelection/mllGeV" + cut)).Rebin(5)
    sig_hist = (file_MC.Get("Z" + channel + "SSSelection/mllGeV" + cut)).Rebin(5)
    bkg_hist = (file_bkg.Get("Z" + channel + "SSSelection/mllGeV" + cut)).Rebin(5)

    plot(data_hist, sig_hist, bkg_hist, r"SS m_{ll}^{Z} [GeV]", "Number of Events", 71, 110, "SSm_ll" + cut)

#===================================================================================================================================================================================================================================================================================
# Uperp
#===================================================================================================================================================================================================================================================================================

if "uperp" in hlist:

    if recoSys:
        sys1_hist = file_Powheg.Get("Z"+ channel + "Selection/CHECKUperp" + cut) 
        sys2_hist = file_Sherpa.Get("Z"+ channel + "Selection/CHECKUperp" + cut) 
        sys_hist = sysdiff(sys1_hist, sys2_hist)

    data_hist = file_DATA.Get("Z" + channel + "Selection/CHECKUperp" + cut)
    sig_hist = file_MC.Get("Z" + channel + "Selection/CHECKUperp" + cut)
    bkg_hist = file_bkg.Get("Z" + channel + "Selection/CHECKUperp" + cut)

    plot(data_hist, sig_hist, bkg_hist, r"u_{#perp}  [GeV]", "Number of Events", -20, 20, "uperp" + cut, doRecoSys=recoSys, sys_hist=sys_hist)

#===================================================================================================================================================================================================================================================================================
# Recoil E_T
#===================================================================================================================================================================================================================================================================================

if "SETUE" in hlist:

    if recoSys:
        sys1_hist = file_Powheg.Get("Z"+ channel + "Selection/CHECKSETUE" + cut) 
        sys2_hist = file_Sherpa.Get("Z"+ channel + "Selection/CHECKSETUE" + cut) 
        sys_hist = sysdiff(sys1_hist, sys2_hist)

    data_hist = file_DATA.Get("Z" + channel + "Selection/CHECKSETUE" + cut)
    sig_hist = file_MC.Get("Z" + channel + "Selection/CHECKSETUE" + cut)
    bkg_hist = file_bkg.Get("Z" + channel + "Selection/CHECKSETUE" + cut)

    plot(data_hist, sig_hist, bkg_hist, r"#Sigma #bar{E}_{T}^{Z} [GeV]", "Number of Events", 0, 600, "ET_UE" + cut, doRecoSys=recoSys, sys_hist=sys_hist)

#===================================================================================================================================================================================================================================================================================
# Upar
#===================================================================================================================================================================================================================================================================================

if "upar" in hlist:

    if recoSys:
        sys1_hist = file_Powheg.Get("Z"+ channel + "Selection/CHECKUpar" + cut) 
        sys2_hist = file_Sherpa.Get("Z"+ channel + "Selection/CHECKUpar" + cut) 
        sys_hist = sysdiff(sys1_hist, sys2_hist)

    data_hist = file_DATA.Get("Z" + channel + "Selection/CHECKUpar" + cut)
    sig_hist = file_MC.Get("Z" + channel + "Selection/CHECKUpar" + cut)
    bkg_hist = file_bkg.Get("Z" + channel + "Selection/CHECKUpar" + cut)

    plot(data_hist, sig_hist, bkg_hist, r"u_{#parallel} [GeV]", "Number of Events", -100, 40, "upar" + cut, doRecoSys=recoSys, sys_hist=sys_hist)

#===================================================================================================================================================================================================================================================================================
# Bias
#===================================================================================================================================================================================================================================================================================

if "bias" in hlist:

    if recoSys:
        sys1_hist = file_Powheg.Get("Z"+ channel + "Selection/CHECKBias" + cut) 
        sys2_hist = file_Sherpa.Get("Z"+ channel + "Selection/CHECKBias" + cut) 
        sys_hist = sysdiff(sys1_hist, sys2_hist)

    data_hist = (file_DATA.Get("Z" + channel + "Selection/CHECKBias" + cut)).Rebin(4)
    sig_hist = (file_MC.Get("Z" + channel + "Selection/CHECKBias" + cut)).Rebin(4)
    bkg_hist = (file_bkg.Get("Z" + channel + "Selection/CHECKBias" + cut)).Rebin(4)

    plot(data_hist, sig_hist, bkg_hist, r"bias [GeV]", "Number of Events", -60, 60, "bias" + cut, doRecoSys=recoSys, sys_hist=sys_hist)

#===================================================================================================================================================================================================================================================================================
# bias_sliced in pt
#===================================================================================================================================================================================================================================================================================

# data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKBias_v_ZpT_Reco" + cut)
# sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKBias_v_ZpT_Reco" + cut)
# bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKBias_v_ZpT_Reco" + cut)
# x_axis = data_hist_2D.GetXaxis()

# for bin_number in range(1,19):
#     data_hist = data_hist_2D.ProjectionY("data_hist", bin_number, bin_number)
#     sig_hist = sig_hist_2D.ProjectionY("MC_hist", bin_number, bin_number)
#     bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist", bin_number, bin_number)

# plot(data_hist, sig_hist, bkg_hist, r"bias [GeV]", "Number of Events", -60,60, cut + "_Bias_pt_" + str(x_axis.GetBinLowEdge(bin_number)), [x_axis.GetBinLowEdge(bin_number),x_axis.GetBinUpEdge(bin_number),"p_{T}^{Z\mu\mu}", "GeV"])

#===================================================================================================================================================================================================================================================================================
# bias_sliced in rapidity
#===================================================================================================================================================================================================================================================================================

# data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKBias_v_ZRap_Reco" + cut)
# sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKBias_v_ZRap_Reco" + cut)
# bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKBias_v_ZRap_Reco" + cut)
# x_axis = data_hist_2D.GetXaxis()

# for bin_number in range(1,19):
#     data_hist = data_hist_2D.ProjectionY("data_hist", bin_number, bin_number)
#     sig_hist = sig_hist_2D.ProjectionY("MC_hist", bin_number, bin_number)
#     bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist", bin_number, bin_number)

# plot(data_hist, sig_hist, bkg_hist, r"bias [GeV]", "Number of Events", -60,60, cut + "_Bias_y_" + str(x_axis.GetBinLowEdge(bin_number)), [x_axis.GetBinLowEdge(bin_number),x_axis.GetBinUpEdge(bin_number),"y^{Z\mu\mu}", ""])

#===================================================================================================================================================================================================================================================================================
# uperp_sliced in pt
#===================================================================================================================================================================================================================================================================================

# data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKUperp_v_ZpT_Reco" + cut)
# sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKUperp_v_ZpT_Reco" + cut)
# bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKUperp_v_ZpT_Reco" + cut)
# x_axis = data_hist_2D.GetXaxis()

# for bin_number in range(1,19):
#     data_hist = data_hist_2D.ProjectionY("data_hist", bin_number, bin_number)
#     sig_hist = sig_hist_2D.ProjectionY("MC_hist", bin_number, bin_number)
#     bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist", bin_number, bin_number)

# plot(data_hist, sig_hist, bkg_hist, r"u_{#perp}  [GeV]", "Number of Events", -20,20, cut + "_uperp_pt_" + str(x_axis.GetBinLowEdge(bin_number)), [x_axis.GetBinLowEdge(bin_number),x_axis.GetBinUpEdge(bin_number),"p_{T}^{Z\mu\mu}", "GeV"])

#===================================================================================================================================================================================================================================================================================
# uperp_sliced in rapidity
#===================================================================================================================================================================================================================================================================================

# data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKUperp_v_ZRap_Reco" + cut)
# sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKUperp_v_ZRap_Reco" + cut)
# bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKUperp_v_ZRap_Reco" + cut)
# x_axis = data_hist_2D.GetXaxis()

# for bin_number in range(1,19):
#     data_hist = data_hist_2D.ProjectionY("data_hist", bin_number, bin_number)
#     sig_hist = sig_hist_2D.ProjectionY("MC_hist", bin_number, bin_number)
#     bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist", bin_number, bin_number)

# plot(data_hist, sig_hist, bkg_hist, r"u_{#perp}  [GeV]", "Number of Events", -20,20, cut + "_uperp_pt_" + str(x_axis.GetBinLowEdge(bin_number)), [x_axis.GetBinLowEdge(bin_number),x_axis.GetBinUpEdge(bin_number),"y^{Z\mu\mu}", ""])

#===================================================================================================================================================================================================================================================================================
# ET_UE sliced in rapidity
#===================================================================================================================================================================================================================================================================================

# data_hist_2D = file_DATA.Get("Z" + channel + "Selection/CHECKSETUE_v_ZRap_Reco" + cut)
# sig_hist_2D = file_MC.Get("Z" + channel + "Selection/CHECKSETUE_v_ZRap_Reco" + cut)
# bkg_hist_2D = file_bkg.Get("Z" + channel + "Selection/CHECKSETUE_v_ZRap_Reco" + cut)
# x_axis = data_hist_2D.GetXaxis()

# for bin_number in range(1,21):
#     data_hist = data_hist_2D.ProjectionY("data_hist", bin_number, bin_number)
#     sig_hist = sig_hist_2D.ProjectionY("MC_hist", bin_number, bin_number)
#     bkg_hist = bkg_hist_2D.ProjectionY("bkg_hist", bin_number, bin_number)

#     plot(data_hist, sig_hist, bkg_hist, r"#Sigma #bar{E}_{T}^{Z,#mu#mu} [GeV]", "Number of Events", 0, 600, cut + "_Et_eta_" + str(x_axis.GetBinLowEdge(bin_number)), [x_axis.GetBinLowEdge(bin_number),x_axis.GetBinUpEdge(bin_number),"y^{Z\mu\mu}", ""])

#===================================================================================================================================================================================================================================================================================
print("Basic Z Plots successfull.")