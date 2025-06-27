import ROOT as root
import atlasplots as aplt
import argparse

aplt.set_atlas_style()
root.gROOT.SetBatch()

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_config = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_config.add_argument("-p", "--path", type=str, help="absolute path to samples", required=True)
args_config.add_argument("-s", "--sqrts", type=int, default=5, help="CME", required=True)
args_config.add_argument("-c", "--channel", type=str, default="mumu", help="Decay channel of the Z boson", required=True)

args = parser.parse_args()

path = args.path
sqrts = args.sqrts
channel = args.channel

# =========================================================================================================================================================
# Loading the Data
# =========================================================================================================================================================

cut = "_cut6" # _cut6 for nominal selection, _cut7 for additional uT<25GeV cut

file_DATA = root.TFile.Open(str(sqrts) + "TeV_Z" + channel + "_Plots/data.root")
file_MC = root.TFile.Open(str(sqrts) + "TeV_Z" + channel + "_Plots/MC.root")

# =========================================================================================================================================================
# Plotting of standard deviation
# =========================================================================================================================================================

def sigma_plot (data, mc, xlabel, ylabel, sqrts, ymin, ymax, name, pt_bin=False):
    
    xmin, xmax = -2.5, 2.5
    if pt_bin:
        xmin, xmax = 0, 100

    if xlabel == "#bar{E}_{T}^{Z} [GeV]":
        xmin,xmax = 0,300
    
    number_of_bins = data.GetNbinsX()

    data_std = data.ProjectionX("data", 1, 1)
    mc_std = mc.ProjectionX("mc", 1, 1)


    for i in range(1,(number_of_bins+1)):
        data_hist = data.ProjectionY("data_hist", i, i)
        mc_hist = mc.ProjectionY("mc_hist", i, i)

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
    ax1.plot(err_band, "2", fillcolor=root.kBlue, fillstyle=3254, linewidth=0)


    data_graph = aplt.root_helpers.hist_to_graph(data_std)
    data_graph.SetLineColor(root.kBlue)
    data_graph.SetMarkerColor(root.kBlue)
    ax1.plot(data_graph, "P")
 
    ax2.set_xlim(ax1.get_xlim())
    line = root.TLine(xmin, 1, xmax, 1)
    ax2.plot(line)

    err_band_ratio = aplt.root_helpers.hist_to_graph(mc_std, show_bin_width=True, norm=True)
    ax2.plot(err_band_ratio, "2", fillcolor=root.kBlue, fillstyle=3254)

    ratio_hist = data_std.Clone("ratio_hist")
    ratio_hist.Divide(mc_std)
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ratio_graph.SetLineColor(root.kBlue)
    ratio_graph.SetMarkerColor(root.kBlue)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(0.95, 1.05)
    ax2.draw_arrows_outside_range(ratio_graph, fillcolor=root.kBlue, linecolor=root.kBlue)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data / Pred.", loc="centre")
    ax1.set_ylabel(ylabel)

    ax1.set_xlim(xmin, xmax)
    ax1.set_ylim(ymin, ymax)
    ax1.cd()

    aplt.atlas_label(text="Work in Progress", loc="upper left")
    ax1.text(0.2, 0.84, "#sqrt{s} = "+ str(sqrts) + " TeV, Z #rightarrow" + channel, size=22, align=13)

    legend = ax1.legend(
        loc=(0.73, 0.65, 1 - root.gPad.GetRightMargin() - 0.03, 1 - root.gPad.GetTopMargin() - 0.03),
        textsize=22
    )
    legend.AddEntry(data_graph, "Data" , "EP")
    legend.AddEntry(mc_std, "MC", "L")
    legend.AddEntry(err_band, "MC #sigma_{stat}", "F")

    fig.savefig(str(sqrts) + "TeV_Z" + channel + "_Plots/Recoil/" + name + "_std.pdf")


# =========================================================================================================================================================
# Plotting of Mean
# =========================================================================================================================================================

def mean_plot (data, mc, xlabel, ylabel, sqrts, ymin, ymax, name, pt_bin=False):
    
    xmin, xmax = -2.5, 2.5
    if pt_bin:
        xmin, xmax = 0, 100

    if xlabel == "#bar{E}_{T}^{Z} [GeV]":
        xmin,xmax = 0,300

    number_of_bins = data.GetNbinsX()
    data_std = data.ProjectionX("data", 1, 1)
    mc_std = mc.ProjectionX("mc", 1, 1)
    hist_diff = mc.ProjectionX("hist_diff", 1, 1)

    for i in range(1,(number_of_bins+1)):
        data_hist = data.ProjectionY("data_hist", i, i)
        mc_hist = mc.ProjectionY("mc_hist", i, i)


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
    ax1.plot(err_band, "2", fillcolor=root.kBlue, fillstyle=3254, linewidth=0)

    data_graph = aplt.root_helpers.hist_to_graph(data_std)
    data_graph.SetLineColor(root.kBlue)
    data_graph.SetMarkerColor(root.kBlue)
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


    ax2.set_xlim(ax1.get_xlim())
    line = root.TLine(xmin, 0, xmax, 0)
    ax2.plot(line)

    err_band_ratio = aplt.root_helpers.hist_to_graph(hist_diff, show_bin_width=True)
    ax2.plot(err_band_ratio, "2", fillcolor=root.kBlue, fillstyle=3254)

    ratio_hist = data_std.Clone("ratio_hist")
    ratio_hist.Add(mc_std, -1.)
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ratio_graph.SetLineColor(root.kBlue)
    ratio_graph.SetMarkerColor(root.kBlue)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(-1.1,1.1)
    ax2.draw_arrows_outside_range(ratio_graph, fillcolor=root.kBlue, linecolor=root.kBlue)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data - Pred.", loc="centre")
    ax1.set_ylabel(ylabel)
    ax1.set_xlim(xmin, xmax)
    ax1.set_ylim(ymin, ymax)
    ax1.cd()

    aplt.atlas_label(text="Work in Progress", loc="upper left")
    ax1.text(0.2, 0.84, "#sqrt{s} = "+ str(sqrts) + " TeV, Z #rightarrow" + channel, size=22, align=13)

    legend = ax1.legend(
        loc=(0.73, 0.65, 1 - root.gPad.GetRightMargin() - 0.03, 1 - root.gPad.GetTopMargin() - 0.03),
        textsize=22
    )
    legend.AddEntry(data_graph, "Data", "EP")
    legend.AddEntry(mc_std, "MC", "L")
    legend.AddEntry(err_band, "MC #sigma_{stat}", "F")

    fig.savefig(str(sqrts) + "TeV_Z" + channel + "_Plots/Recoil/" + name + "_mean.pdf")






# =========================================================================================================================================================
# Zpt plots
# =========================================================================================================================================================    

data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKUperp_v_ZpT_Reco" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKUperp_v_ZpT_Reco" + cut) 

sigma_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 14, "Z_pt_uperp", pt_bin=True)
mean_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, "Z_pt_uperp", pt_bin=True)

data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKBias_v_ZpT_Reco" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKBias_v_ZpT_Reco" + cut) 

sigma_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, "Z_pt_bias", pt_bin=True)
mean_plot (data_hist, mc_hist, "p_{T}^{Z} [GeV]", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, "Z_pt_bias", pt_bin=True)


# =========================================================================================================================================================
# Zrapidity plots
# =========================================================================================================================================================    

data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKUperp_v_ZRap_Reco" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKUperp_v_ZRap_Reco" + cut)

sigma_plot (data_hist, mc_hist, "y^{Z}", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 14, "Z_eta_uperp", pt_bin=False)
mean_plot (data_hist, mc_hist, "y^{Z}", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, "Z_eta_uperp", pt_bin=False)


data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKBias_v_ZRap_Reco" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKBias_v_ZRap_Reco" + cut) 

sigma_plot (data_hist, mc_hist, "y^{Z}", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, "Z_eta_bias", pt_bin=False)
mean_plot (data_hist, mc_hist, "y^{Z}", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, "Z_eta_bias", pt_bin=False)



# =========================================================================================================================================================
# SumET-UT Plots
# =========================================================================================================================================================    


data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKUperp_v_SETUE" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKUperp_v_SETUE" + cut) 

mean_plot (data_hist, mc_hist, "#bar{E}_{T}^{Z} [GeV]", r"Mean^{RMS}(u_{#perp}  ) [GeV]",  sqrts, -3, 5, "Z_SumEt_uperp")
sigma_plot (data_hist, mc_hist, "#bar{E}_{T}^{Z} [GeV]", r"#sigma^{RMS}(u_{#perp}  ) [GeV]",  sqrts, 0, 18, "Z_SumEt_uperp")


data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKBias_v_SETUE" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKBias_v_SETUE" + cut) 

mean_plot (data_hist, mc_hist, "#bar{E}_{T}^{Z} [GeV]", r"Mean^{RMS}(bias) [GeV]",  sqrts, -3, 30, "Z_SumEt_bias")
sigma_plot (data_hist, mc_hist, "#bar{E}_{T}^{Z} [GeV]", r"#sigma^{RMS}(bias) [GeV]",  sqrts, 0, 18, "Z_SumEt_bias")





# =========================================================================================================================================================
# Plot SumET-UT vs Zeta
# =========================================================================================================================================================    


data_hist = file_DATA.Get("Z"+ channel + "Selection/CHECKSETUE_v_ZRap_Reco" + cut) 
mc_hist = file_MC.Get("Z"+ channel + "Selection/CHECKSETUE_v_ZRap_Reco" + cut) 

mean_plot (data_hist, mc_hist, "y^{Z} [GeV]", r"Mean^{RMS}(#Sigma #bar{E}_{T}^{Z,#mu#mu}) [GeV]",  sqrts, 0, 200, "Z_SumEt")







# # =========================================================================================================================================================
# # Plots for Zmumu Zpt
# # =========================================================================================================================================================    

# # Zmumu uperp

# data_hist = file_zmumu_DATA.Get("ZmumuSelection/BACKESUperp_v_ZpT_Reco" + cut) 
# mc_hist = file_zmumu_MC.Get("ZmumuSelection/BACKESUperp_v_ZpT_Reco" + cut) 

# sigma_plot (data_hist, mc_hist, "p_{T}^{Z,#mu#mu} [GeV]", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 14, cut + "_Zmumu_pt_uperp", pt_bin=True)
# mean_plot (data_hist, mc_hist, "p_{T}^{Z,#mu#mu} [GeV]", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, cut + "_Zmumu_pt_uperp", pt_bin=True)


# # Zmumu bias

# data_hist = file_zmumu_DATA.Get("ZmumuSelection/BACKESBias_v_ZpT_Reco" + cut) 
# mc_hist = file_zmumu_MC.Get("ZmumuSelection/BACKESBias_v_ZpT_Reco" + cut) 

# # sigma_plot (data_hist, mc_hist, "p_{T}^{Z,#mu#mu} [GeV]", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, cut + "_Zmumu_pt_bias", pt_bin=True)
# # mean_plot (data_hist, mc_hist, "p_{T}^{Z,#mu#mu} [GeV]", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, cut + "_Zmumu_pt_bias", pt_bin=True)



# # =========================================================================================================================================================
# # Plots for Zmumu ZEta
# # =========================================================================================================================================================    

# # Zmumu u_perp

# data_hist = file_zmumu_DATA.Get("ZmumuSelection/BACKESUperp_v_ZRap_Reco" + cut) 
# mc_hist = file_zmumu_MC.Get("ZmumuSelection/BACKESUperp_v_ZRap_Reco" + cut)

# sigma_plot (data_hist, mc_hist, "y^{Z,#mu#mu}", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 14, cut + "_Zmumu_eta_uperp", pt_bin=False)
# mean_plot (data_hist, mc_hist, "y^{Z,#mu#mu}", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, cut + "_Zmumu_eta_uperp", pt_bin=False)


# # Zmumu bias

# data_hist = file_zmumu_DATA.Get("ZmumuSelection/BACKESBias_v_ZRap_Reco" + cut) 
# mc_hist = file_zmumu_MC.Get("ZmumuSelection/BACKESBias_v_ZRap_Reco" + cut) 

# # sigma_plot (data_hist, mc_hist, "y^{Z,#mu#mu}", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, cut + "_Zmumu_eta_bias", pt_bin=False)
# # mean_plot (data_hist, mc_hist, "y^{Z,#mu#mu}", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, cut + "_Zmumu_eta_bias", pt_bin=False)




# =========================================================================================================================================================
# Plots for Zee Zpt
# =========================================================================================================================================================    

# Zee uperp

# data_hist = file_zee_DATA.Get("ZeeSelection/BACKESUperp_v_ZpT_Reco" + cut) 
# mc_hist = file_zee_MC.Get("ZeeSelection/BACKESUperp_v_ZpT_Reco" + cut) 

# sigma_plot (data_hist, mc_hist, "p_{T}^{Z,ee} [GeV]", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 12, cut + "_Zee_pt_uperp", pt_bin=True)
# mean_plot (data_hist, mc_hist, "p_{T}^{Z,ee} [GeV]", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, cut + "_Zee_pt_uperp", pt_bin=True)


# Zee bias

# data_hist = file_zee_DATA.Get("ZeeSelection/BACKESBias_v_ZpT_Reco" + cut) 
# mc_hist = file_zee_MC.Get("ZeeSelection/BACKESBias_v_ZpT_Reco" + cut) 

# sigma_plot (data_hist, mc_hist, "p_{T}^{Z,ee} [GeV]", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, cut + "_Zee_pt_bias", pt_bin=True)
# mean_plot (data_hist, mc_hist, "p_{T}^{Z,ee} [GeV]", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, cut + "_Zee_pt_bias", pt_bin=True)



# =========================================================================================================================================================
# Plots for Zee ZEta
# =========================================================================================================================================================    

# Zee u_perp

# data_hist = file_zee_DATA.Get("ZeeSelection/BACKESUperp_v_ZRap_Reco" + cut) 
# mc_hist = file_zee_MC.Get("ZeeSelection/BACKESUperp_v_ZRap_Reco" + cut)

# sigma_plot (data_hist, mc_hist, "y^{Z,ee}", "#sigma^{RMS}(u_{#perp}  ) [GeV]", sqrts, 0, 12, cut + "_Zee_eta_uperp", pt_bin=False)
# mean_plot (data_hist, mc_hist, "y^{Z,ee}", "Mean^{RMS}(u_{#perp}  ) [GeV]", sqrts, -3, 5, cut + "_Zee_eta_uperp", pt_bin=False)

# Zee bias

# data_hist = file_zee_DATA.Get("ZeeSelection/BACKESBias_v_ZRap_Reco" + cut) 
# mc_hist = file_zee_MC.Get("ZeeSelection/BACKESBias_v_ZRap_Reco" + cut) 

# sigma_plot (data_hist, mc_hist, "y^{Z,ee}", "#sigma^{RMS}(bias) [GeV]", sqrts, 0, 12, cut + "_Zee_eta_bias", pt_bin=False)
# mean_plot (data_hist, mc_hist, "y^{Z,ee}", "Mean^{RMS}(bias) [GeV]", sqrts, -3, 30, cut + "_Zee_eta_bias", pt_bin=False)



# =========================================================================================================================================================
# Plot SumET-UT vs Zeta
# =========================================================================================================================================================    

# Zmumu

# data_hist = file_zmumu_DATA.Get("ZmumuSelection/BACKESSETUE_v_ZRap_Reco" + cut) 
# mc_hist = file_zmumu_MC.Get("ZmumuSelection/BACKESSETUE_v_ZRap_Reco" + cut) 

# mean_plot (data_hist, mc_hist, "y^{Z,#mu#mu} [GeV]", r"Mean^{RMS}(#Sigma #bar{E}_{T}^{Z,#mu#mu}) [GeV]",  sqrts, 115, 145, cut + "_Zmumu_SumEt")

# Zee

# data_hist = file_zee_DATA.Get("ZeeSelection/BACKESSETUE_v_ZRap_Reco" + cut) 
# mc_hist = file_zee_MC.Get("ZeeSelection/BACKESSETUE_v_ZRap_Reco" + cut) 

# mean_plot (data_hist, mc_hist, "y^{Z,ee} [GeV]", r"Mean^{RMS}(#Sigma #bar{E}_{T}^{Z,ee}) [GeV]",  sqrts, 115, 145, cut + "_Zee_SumEt")

