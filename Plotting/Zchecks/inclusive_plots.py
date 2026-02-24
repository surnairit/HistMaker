import ROOT as root
import atlasplots as aplt
import argparse
import math

aplt.set_atlas_style()
root.gROOT.SetBatch()
root.gErrorIgnoreLevel = root.kWarning

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_config = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_config.add_argument("-p", "--path", type=str, help="absolute path to samples", required=True)
args_config.add_argument("-s", "--sqrts", type=int, default=5, help="CME", required=True)
args_config.add_argument("-c", "--channel", type=str, default="mumu", help="Decay channel of the Z boson", required=True)
args_config.add_argument("-r", "--recoSys", action="store_true", help="Include recoil systematics")

args = parser.parse_args()
path = args.path
sqrts = args.sqrts
channel = args.channel
doRecoSys = args.recoSys
sys_hist = 0

# =========================================================================================================================================================
# Loading the Data
# =========================================================================================================================================================

cut = "_cut6" # _cut6 for nominal selection, _cut7 for additional uT<25GeV cut

file_DATA = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/data.root")
file_MC = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/MC.root")

if doRecoSys:
    file_Powheg = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Powheg.root")
    file_Sherpa = root.TFile.Open("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Sherpa.root")

# =========================================================================================================================================================
# Plotting of standard deviation
# =========================================================================================================================================================

def sigma_plot (data, mc, xlabel, ylabel, sqrts, ymin, ymax, name, pt_bin=False, sys_hist=0):
    
    xmin, xmax = -2.5, 2.5
    if pt_bin:
        xmin, xmax = 0, 100
    
    number_of_bins = data.GetNbinsX()

    data_std = data.ProjectionX("data", 1, 1)
    mc_std = mc.ProjectionX("mc", 1, 1)
    if doRecoSys: mc_std_fullUnc = mc.ProjectionX("mc_fu", 1, 1)

    for i in range(1,(number_of_bins+1)):
        data_hist = data.ProjectionY("data_hist", i, i)
        mc_hist = mc.ProjectionY("mc_hist", i, i)
        if doRecoSys:
            mc_hist_fullUnc = mc.ProjectionY("mc_hist_fullUnc", i, i)
            nbins = mc_hist.GetNbinsX()
            for j in range(1,(nbins+1)):
                mc_hist_fullUnc.SetBinError(j, mc_hist.GetBinError(j) + sys_hist.GetBinContent(i,j))
                mc_hist.SetBinError(j, sys_hist.GetBinContent(i,j))
                
            mc_stddev_fu = mc_hist_fullUnc.GetStdDev()
            mc_stddev_error_fu = mc_hist_fullUnc.GetStdDevError() 
            mc_std_fullUnc.SetBinContent(i, mc_stddev_fu)
            mc_std_fullUnc.SetBinError(i, mc_stddev_error_fu)

        # for bins in range(1, 81): #81                     # needed for stddev of bias to cut off O(10) events at the edges
        #     data_hist.SetBinContent(bins,0)
        #     mc_hist.SetBinContent(bins,0)
        # for bins in range(151, 201): #131
        #     data_hist.SetBinContent(bins,0)
        #     mc_hist.SetBinContent(bins,0)

        data_mean = data_hist.GetMean()
        data_stddev = data_hist.GetStdDev()
        data_stddev_error = data_hist.GetStdDevError() 
        mc_mean = mc_hist.GetMean()
        mc_stddev = mc_hist.GetStdDev()
        mc_stddev_error = mc_hist.GetStdDevError() 
        data_std.SetBinContent(i, data_stddev)
        data_std.SetBinError(i, data_stddev_error)
        mc_std.SetBinContent(i, mc_stddev)
        mc_std.SetBinError(i, mc_stddev_error)


    fig, (ax1, ax2) = aplt.ratio_plot(name="fig_std_" + name, figsize=(800, 800), hspace=0.05)    
    
    mc_std.SetLineColor(root.kBlue)
    ax1.plot(mc_std)
    err_band = aplt.root_helpers.hist_to_graph(mc_std, show_bin_width=True)
    # ax1.plot(err_band, "2", fillcolor=root.kBlue, fillstyle=3254, linewidth=0)

    data_graph = aplt.root_helpers.hist_to_graph(data_std)
    data_graph.SetLineColor(root.kBlack)
    data_graph.SetMarkerColor(root.kBlack)
    ax1.plot(data_graph, "P")

    if doRecoSys:
        err_band_ratio2 = aplt.root_helpers.hist_to_graph(mc_std_fullUnc, show_bin_width=True, norm=True)
        ax2.plot(err_band_ratio2, "2", fillcolor=41, fillstyle=1001)

    err_band_ratio = aplt.root_helpers.hist_to_graph(mc_std, show_bin_width=True, norm=True)
    ax2.plot(err_band_ratio, "2", fillcolor=33, fillstyle=1001)

    ax2.set_xlim(ax1.get_xlim())
    line = root.TLine(xmin, 1, xmax, 1)
    ax2.plot(line)

    ratio_hist = divide_num_only(data_std, mc_std_fullUnc)
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ratio_graph.SetLineColor(root.kBlack)
    ratio_graph.SetMarkerColor(root.kBlack)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(0.95, 1.05)
    ax2.draw_arrows_outside_range(ratio_graph, fillcolor=root.kBlack, linecolor=root.kBlack)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data / Pred.", loc="centre")
    ax1.set_ylabel(ylabel)

    ax1.set_xlim(xmin, xmax)
    ax1.set_ylim(ymin, ymax)
    ax1.cd()

    aplt.atlas_label(text="Internal", loc="upper left")
    if "mu" in channel: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow #mu#mu", size=22, align=13)
    else: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow ee", size=22, align=13)

    legend = ax1.legend(
        loc=(0.63, 0.65, 1 - root.gPad.GetRightMargin() - 0.05, 1 - root.gPad.GetTopMargin() - 0.03),
        textsize=22
    )
    legend.AddEntry(data_graph, "Data" , "EP")
    legend.AddEntry(mc_std, "MC", "L")
    if doRecoSys:
        legend.AddEntry(err_band_ratio, "MC Syst. Unc.", "F")
        legend.AddEntry(err_band_ratio2, "MC Stat. Unc.", "F")
        show_chi2 = data_std.Chi2Test(mc_std_fullUnc, "CHI2,WW")
        show_ndf =show_chi2 / (data_std.Chi2Test(mc_std_fullUnc, "CHI2/NDF,WW")) +0.5
    else:
        legend.AddEntry(err_band_ratio, "MC Stat. Unc.", "F")
        show_chi2 = data_std.Chi2Test(mc_std, "CHI2,WW")
        show_ndf =show_chi2 / (data_std.Chi2Test(mc_std, "CHI2/NDF,WW")) +0.5
        
    aux_chi = root.TH1D()
    aux_chi.SetFillColor(0)
    aux_chi.SetLineColor(0)
    aux_chi.SetMarkerColor(0)
    legend.AddEntry(aux_chi, f"#chi^{{2}}/dof = {show_chi2:.0f}/{int(show_ndf)}", "")

    fig.savefig("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Recoil/" + name + "_std.pdf")


# =========================================================================================================================================================
# Plotting of Mean
# =========================================================================================================================================================

def mean_plot (data, mc, xlabel, ylabel, sqrts, ymin, ymax, name, pt_bin=False, sys_hist=0):
    
    xmin, xmax = -2.5, 2.5
    if pt_bin:
        xmin, xmax = 0, 100

    number_of_bins = data.GetNbinsX()
    data_std = data.ProjectionX("data", 1, 1)
    mc_std = mc.ProjectionX("mc", 1, 1)
    hist_diff = mc.ProjectionX("hist_diff", 1, 1)
    if doRecoSys: 
        mc_std_fullUnc = mc.ProjectionX("mc_fu", 1, 1)
        hist_diff_fullUnc = mc.ProjectionX("hist_diff_fulluncertainty", 1, 1)

    for i in range(1,(number_of_bins+1)):
        data_hist = data.ProjectionY("data_hist", i, i)
        mc_hist = mc.ProjectionY("mc_hist", i, i)

        if doRecoSys:
            mc_hist_fullUnc = mc.ProjectionY("mc_hist_fullUnc", i, i)
            nbins = mc_hist.GetNbinsX()
            for j in range(1,(nbins+1)):
                mc_hist_fullUnc.SetBinError(j, mc_hist.GetBinError(j) + sys_hist.GetBinContent(i,j))
                mc_hist.SetBinError(j, sys_hist.GetBinContent(i,j))
                
            mc_mean_fu = mc_hist_fullUnc.GetMean()
            mc_mean_error_fu = mc_hist_fullUnc.GetMeanError() 
            mc_std_fullUnc.SetBinContent(i, mc_mean_fu)
            mc_std_fullUnc.SetBinError(i, mc_mean_error_fu)
            hist_diff_fullUnc.SetBinContent(i, 0)
            hist_diff_fullUnc.SetBinError(i, mc_mean_error_fu)

        data_mean = data_hist.GetMean()
        data_stddev = data_hist.GetStdDev()
        data_mean_error = data_hist.GetMeanError() 
        mc_mean = mc_hist.GetMean()
        mc_stddev = mc_hist.GetStdDev()
        mc_mean_error = mc_hist.GetMeanError() 
        data_std.SetBinContent(i, data_mean)
        data_std.SetBinError(i, data_mean_error)
        mc_std.SetBinContent(i, mc_mean)
        mc_std.SetBinError(i, mc_mean_error)

        hist_diff.SetBinContent(i, 0.)
        hist_diff.SetBinError(i, mc_mean_error)

    fig, (ax1, ax2) = aplt.ratio_plot(name="fig_mean_" + name, figsize=(800, 800), hspace=0.05)    
    
    mc_std.SetLineColor(root.kBlue)
    ax1.plot(mc_std)
    err_band = aplt.root_helpers.hist_to_graph(mc_std, show_bin_width=True)
    # ax1.plot(err_band, "2", fillcolor=root.kBlue, fillstyle=3254, linewidth=0)

    data_graph = aplt.root_helpers.hist_to_graph(data_std)
    data_graph.SetLineColor(root.kBlack)
    data_graph.SetMarkerColor(root.kBlack)
    ax1.plot(data_graph, "P")

    #===========================
    # For Ratios in the bottom panel

    # ax2.set_xlim(ax1.get_xlim())
    # line = root.TLine(xmin, 1, xmax, 1)
    # ax2.plot(line)

    # err_band_ratio = aplt.root_helpers.hist_to_graph(mc_std, show_bin_width=True, norm=True)
    # ax2.plot(err_band_ratio, "2", fillcolor=root.kBlue, fillstyle=3254)

    # ratio_hist = data_std.Clone("ratio_hist")
    # ratio_hist.Divide(mc_std)
    # ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    # ratio_graph.SetLineColor(root.kBlue)
    # ratio_graph.SetMarkerColor(root.kBlue)
    # ax2.plot(ratio_graph, "P0")

    # ax2.set_xlim(xmin, xmax)
    # ax1.add_margins(top=0.25)
    # ax2.set_ylim(0.95, 1.05)
    # ax2.draw_arrows_outside_range(ratio_graph, fillcolor=root.kBlue, linecolor=root.kBlue)
    # ax2.set_xlabel(xlabel, titleoffset=0)
    # ax2.set_ylabel("Data / Pred.", loc="centre")
    # ax1.set_ylabel(ylabel)

    #===========================

    if doRecoSys:
        err_band_ratio2 = aplt.root_helpers.hist_to_graph(hist_diff_fullUnc, show_bin_width=True)
        ax2.plot(err_band_ratio2, "2", fillcolor=41, fillstyle=1001)

    err_band_ratio = aplt.root_helpers.hist_to_graph(hist_diff, show_bin_width=True)
    ax2.plot(err_band_ratio, "2", fillcolor=33, fillstyle=1001)

    ax2.set_xlim(ax1.get_xlim())
    line = root.TLine(xmin, 0, xmax, 0)
    ax2.plot(line)

    ratio_hist = subtract_first_only(data_std, mc_std_fullUnc)
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ratio_graph.SetLineColor(root.kBlack)
    ratio_graph.SetMarkerColor(root.kBlack)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(-1.1,1.1)
    ax2.draw_arrows_outside_range(ratio_graph, fillcolor=root.kBlack, linecolor=root.kBlack)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data - Pred.", loc="centre")
    ax1.set_ylabel(ylabel)
    ax1.set_xlim(xmin, xmax)
    ax1.set_ylim(ymin, ymax)
    ax1.cd()

    aplt.atlas_label(text="Internal", loc="upper left")
    if "mu" in channel: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow #mu#mu", size=22, align=13)
    else: ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, Z #rightarrow ee", size=22, align=13)

    legend = ax1.legend(
        loc=(0.63, 0.65, 1 - root.gPad.GetRightMargin() - 0.05, 1 - root.gPad.GetTopMargin() - 0.03),
        textsize=22
    )
    legend.AddEntry(data_graph, "Data", "EP") 
    legend.AddEntry(mc_std, "MC", "L")
    if doRecoSys:
        legend.AddEntry(err_band_ratio, "MC Syst. Unc.", "F") #sigma_{stat}
        legend.AddEntry(err_band_ratio2, "MC Stat. Unc.", "F")
        show_chi2 = data_std.Chi2Test(mc_std_fullUnc, "CHI2,WW")
        show_ndf =show_chi2 / (data_std.Chi2Test(mc_std_fullUnc, "CHI2/NDF,WW")) +0.5
    else:
        legend.AddEntry(err_band_ratio, "MC Stat. Unc.", "F")
        show_chi2 = data_std.Chi2Test(mc_std, "CHI2,WW")
        show_ndf =show_chi2 / (data_std.Chi2Test(mc_std, "CHI2/NDF,WW")) +0.5

    aux_chi = root.TH1D()
    aux_chi.SetFillColor(0)
    aux_chi.SetLineColor(0)
    aux_chi.SetMarkerColor(0)
    legend.AddEntry(aux_chi, f"#chi^{{2}}/dof = {show_chi2:.0f}/{int(show_ndf)}", "")

    fig.savefig("Results/" + str(sqrts) + "TeV_Z" + channel + "_Plots/Recoil/" + name + "_mean.pdf")


# =========================================================================================================================================================
# Help Functions
# =========================================================================================================================================================

def sysdiff_2D(sys1_hist, sys2_hist):

    sys2_hist.Scale(sys1_hist.Integral() / sys2_hist.Integral())
    nbins_x = sys1_hist.GetNbinsX()
    nbins_y = sys1_hist.GetNbinsY()
    sys_hist = sys1_hist.Clone("sys_hist")
    sys_hist.Reset()

    for ix in range(1, nbins_x + 1):
        for iy in range(1, nbins_y + 1):
            diff = abs(sys1_hist.GetBinContent(ix, iy) - sys2_hist.GetBinContent(ix, iy))
            sys_hist.SetBinContent(ix, iy, diff)

    return sys_hist

def GetHists(namestring):

    data_hist = file_DATA.Get("Z"+ channel + "Selection/" + namestring + cut) 
    mc_hist = file_MC.Get("Z"+ channel + "Selection/" + namestring + cut) 

    if doRecoSys:
        sys1_hist = file_Powheg.Get("Z"+ channel + "Selection/" + namestring + cut) 
        sys2_hist = file_Sherpa.Get("Z"+ channel + "Selection/" + namestring + cut) 
        sys_hist = sysdiff_2D(sys1_hist, sys2_hist)
        return data_hist, mc_hist, sys_hist
    else:
        return data_hist, mc_hist, 0
    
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

import ROOT

def subtract_first_only(h1, h2, name="h_diff"):

    if h1.GetNbinsX() != h2.GetNbinsX():
        raise ValueError("Histograms must have same number of bins")

    h_diff = h1.Clone(name)
    h_diff.Reset()
    h_diff.Sumw2()

    for i in range(1, h1.GetNbinsX() + 1):
        A  = h1.GetBinContent(i)
        B  = h2.GetBinContent(i)
        eA = h1.GetBinError(i)

        R  = A - B
        eR = eA 

        h_diff.SetBinContent(i, R)
        h_diff.SetBinError(i, eR)

    return h_diff


# =========================================================================================================================================================
# Zpt plots
# =========================================================================================================================================================    

data_hist, mc_hist, sys_hist = GetHists("CHECKUperp_v_ZpT_Reco")
mean_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#LT u_{#perp}  #GT [GeV]", sqrts, -3, 5, "Z_pt_uperp", pt_bin=True, sys_hist=sys_hist)
sigma_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#sigma (u_{#perp}  ) [GeV]", sqrts, 0, 14, "Z_pt_uperp", pt_bin=True, sys_hist=sys_hist)

data_hist, mc_hist, sys_hist = GetHists("CHECKBias_v_ZpT_Reco")
mean_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#LT bias #GT [GeV]", sqrts, -3, 30, "Z_pt_bias", pt_bin=True, sys_hist=sys_hist)
sigma_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#sigma (bias) [GeV]", sqrts, 0, 30, "Z_pt_bias", pt_bin=True, sys_hist=sys_hist)

# Not yet ready in v20261201
# data_hist, mc_hist, sys_hist = GetHists("CHECKSETUE_v_ZpT_Reco")
# mean_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]",  r"#LT #Sigma #bar{E}_{T}^{Z} #GT [GeV]",  sqrts, 0, 200, "Z_pt_SumEt", sys_hist=sys_hist)
# sigma_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]",  r"#sigma (#Sigma #bar{E}_{T}^{Z} ) [GeV]",  sqrts, 0, 200, "Z_pt_SumEt", sys_hist=sys_hist)


# =========================================================================================================================================================
# Zrapidity plots
# =========================================================================================================================================================    

data_hist, mc_hist, sys_hist = GetHists("CHECKUperp_v_ZRap_Reco")
mean_plot (data_hist, mc_hist, "y^{Z}", "#LT u_{#perp}  #GT [GeV]", sqrts, -3, 5, "Z_eta_uperp", pt_bin=False, sys_hist=sys_hist)
sigma_plot (data_hist, mc_hist, "y^{Z}", "#sigma (u_{#perp}  ) [GeV]", sqrts, 0, 14, "Z_eta_uperp", pt_bin=False, sys_hist=sys_hist)

data_hist, mc_hist, sys_hist = GetHists("CHECKBias_v_ZRap_Reco")
mean_plot (data_hist, mc_hist, "y^{Z}", "#LT bias #GT [GeV]", sqrts, -3, 30, "Z_eta_bias", pt_bin=False, sys_hist=sys_hist)
sigma_plot (data_hist, mc_hist, "y^{Z}", "#sigma (bias) [GeV]", sqrts, 0, 20, "Z_eta_bias", pt_bin=False, sys_hist=sys_hist)

data_hist, mc_hist, sys_hist = GetHists("CHECKSETUE_v_ZRap_Reco")
mean_plot (data_hist, mc_hist, "y^{Z} [GeV]", r"#LT #Sigma #bar{E}_{T}^{Z} #GT [GeV]",  sqrts, 0, 200, "Z_eta_SumEt", sys_hist=sys_hist)
sigma_plot (data_hist, mc_hist, "y^{Z} [GeV]", r"#sigma (#Sigma #bar{E}_{T}^{Z} ) [GeV]",  sqrts, 0, 200, "Z_eta_SumEt", sys_hist=sys_hist)


# =========================================================================================================================================================    
print("Extended recoil plots sucessfull.")