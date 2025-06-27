import ROOT as root
import atlasplots as aplt
import argparse
import os
aplt.set_atlas_style()
root.gROOT.SetBatch()


#===================================================================================================================================================================================================================================================================================
# Settings
#===================================================================================================================================================================================================================================================================================

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_config = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_config.add_argument("-p", "--path", type=str, help="absolute path to samples", required=True)
args_config.add_argument("-s", "--sqrts", type=int, default=5, help="CME", required=True)
args_config.add_argument("-c", "--channel", type=str, default="mumu", help="Decay channel of the W boson", required=True)
args_config.add_argument("-l", "--hlist", nargs='+', default=[], help="List of ptym reweightings", required=True)
args_config.add_argument("-i", "--ptymIndices", nargs='+', default=[], help="Indices of distributions that should be plotted", required=True)

args = parser.parse_args()

path = args.path
sqrts = args.sqrts
channel = args.channel
full_ptym_list = args.hlist

args.ptymIndices = list(map(int, args.ptymIndices))


ptym_indices = args.ptymIndices

print(ptym_indices)

# sqrts_list = [5]
# zchannel_list = [] #["mumu", "ee"]
# wchannel_list = ["minusmunu", "plusenu"]

# ptym_indices = [1,2,3]


# path = "/eos/user/b/backes/W/v20250621_prod_WmassAnalysis/"

# full_ptym_list_5 = ["NoQCD", 
#                   "OldQCD", 
#                   "DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.5_as_0118", 
#                   "DYTURBO_NNLL_NNPDF40_5TeV_g1_0.5_as_01180", 
#                   "DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.3_as_0118"]

# full_sig_hist_labels_5 = ["No QCD reweighting",
#                    "Old QCD reweighting",
#                    "DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.5_as_0118", 
#                    "DYTURBO_NNLL_NNPDF40_5TeV_g1_0.5_as_01180", 
#                    "DYTURBO_NNLL_CT18NNLO_5TeV_g1_0.3_as_0118"]

# full_ptym_list_13 = ["NoQCDReweighting", 
#                   "OldQCDReweighting", 
#                   "DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118", 
#                   "DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01180", 
#                   "DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118"]

# full_sig_hist_labels_13 = ["PowHeg",
#                    "Old QCD reweighting",
#                    "DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118", 
#                    "DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01180", 
#                    "DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118"]


#===================================================================================================================================================================================================================================================================================
# Plot function
#===================================================================================================================================================================================================================================================================================

color = [root.kBlue, root.kRed, root.kGreen]
fillstyle = [3254,3244,3225]
markerstyle = [23,21,34]


def plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels, xlabel, ylabel, xmin, xmax, name):

    fig, (ax1, ax2, ax3) = aplt.subplots(nrows=3, ncols=1, name="fig" + name, figsize=(800, 800)) 

    ax1.pad.SetBottomMargin(0.01)
    ax2.pad.SetTopMargin(0.05)
    ax2.pad.SetBottomMargin(0.01)
    ax3.pad.SetTopMargin(0.05)
    ax3.pad.SetBottomMargin(0.25)

    legend = ax1.legend(
        loc=(0.18, 0.25, 1 - root.gPad.GetRightMargin() - 0.03, 1 - root.gPad.GetTopMargin() - 0.03-0.2),
        textsize=15
    )
    legend.SetFillColorAlpha(root.kWhite, 0.5)
    ax1.set_yscale("log")  

    data_hist.SetMinimum(1e-3)
    bkg_hist.SetMinimum(1e-3)

    for i, sig in enumerate(sig_hist_list):

        sig_hist_1 = sig_hist_list[i].Clone(str(i))
        sig_hist_1.SetMinimum(1e-3)
        sig_hist_1.SetMarkerStyle(markerstyle[i])
        sig_hist_1.SetMarkerColor(color[i])
        sig_hist_1.SetLineColor(color[i])
        sig_hist_1.Add(bkg_hist)
        ax1.plot(sig_hist_1)

        err_band = aplt.root_helpers.hist_to_graph(
            sig_hist_1.Clone("xx"),
            show_bin_width=True
        )
        ax1.plot(err_band, "2", fillcolor=color[i], fillstyle=fillstyle[i])

    data_graph = aplt.root_helpers.hist_to_graph(data_hist)
    ax1.plot(data_graph, "P")
    legend.AddEntry(data_graph, "Data", "EP")

    ax1.set_xlim(xmin, xmax)
    line = root.TLine(xmin, 1, xmax, 1)
    ax2.plot(line)
    ax3.plot(line)

    err_band_ratio = aplt.root_helpers.hist_to_graph(
        data_hist,
        show_bin_width=True,
        norm=True
    )
    ax2.plot(err_band_ratio, "P")
    ax3.plot(err_band_ratio, "P")

    ratio_graphs = []
    for i, sig in enumerate(sig_hist_list):
        ratio_hist_1 = sig.Clone("ratio_hist" + str(i))
        ratio_hist_1.Add(bkg_hist)
        ratio_hist_1.Divide(data_hist)
        ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist_1, show_bin_width=True)
        ratio_graph.SetName(f"ratio_graph_{i}")
        ratio_graph.SetMarkerStyle(markerstyle[i])
        ratio_graph.SetMarkerColor(color[i])
        ratio_graph.SetLineColor(color[i])
        ratio_graphs.append(ratio_graph)
        ax2.plot(ratio_graph, "P2", fillcolor=color[i],alpha=0.5, fillstyle=fillstyle[i])
        ax2.draw_arrows_outside_range(ratio_graph)

        legend.AddEntry(ratio_graph.Clone(str(i)), sig_hist_labels[i], "F")
    
    ratio_graphs2 = []
    for i, sig in enumerate(sig_hist_list):
        ratio_hist_2 = sig.Clone("ratio_hist" + str(i))
        
        ratio_hist_2.Add(bkg_hist)
        ratio_hist_2.Scale(1.0/ratio_hist_2.Integral())
        norm_data_hist = data_hist.Clone("norm_data_hist")
        norm_data_hist.Scale(1.0 / norm_data_hist.Integral())
        ratio_hist_2.Divide(norm_data_hist)
        
        # ratio_hist_2.Add(bkg_hist)
        # ratio_hist_2.Scale(data_hist.Integral()/ratio_hist_2.Integral())
        # norm_data_hist = data_hist.Clone("norm_data_hist")
        # ratio_hist_2.Divide(norm_data_hist)

        ratio_graph2 = aplt.root_helpers.hist_to_graph(ratio_hist_2, show_bin_width=True)
        ratio_graph2.SetName(f"ratio_graph_{i}")
        ratio_graph2.SetMarkerStyle(markerstyle[i])
        ratio_graph2.SetMarkerColor(color[i])
        ratio_graph2.SetLineColor(color[i])
        ratio_graphs2.append(ratio_graph2)
        ax3.plot(ratio_graph2, "P2", fillcolor=color[i],alpha=0.5, fillstyle=fillstyle[i])
        ax3.draw_arrows_outside_range(ratio_graph2)

    ax2.set_xlim(xmin,xmax)
    ax3.set_xlim(xmin,xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(0.81, 1.19)
    ax3.set_ylim(0.81, 1.19)
    ymin=3 if boson=="Z" else 3e2
    ax1.set_ylim(ymin, 4e6)
    ax3.set_xlabel(xlabel, titleoffset=1)
    ax2.set_ylabel("Pred. / Data", loc="centre", titleoffset=1.7)
    ax3.set_ylabel("Norm. Ratio", loc="centre", titleoffset=1.7)
    ax1.set_ylabel(ylabel, titleoffset=1.7)
    ax1.set_xlim(xmin,xmax)
    ax1.cd()

    legend.Draw()
    aplt.atlas_label(text="Work in Progress", loc="upper left")
    ax1.text(0.2, 0.8, "#sqrt{s} = "+ str(sqrts) + " TeV, " + boson + " #rightarrow" + channel, size=22, align=13)
    
    fig.savefig(name + ".pdf")






# =========================================================================================================================================================
# Executing
# =========================================================================================================================================================

# ptym_list = [full_ptym_list_5[i] for i in ptym_indices] if sqrts==5 else [full_ptym_list_13[i] for i in ptym_indices]
# sig_hist_labels = [full_sig_hist_labels_5[i] for i in ptym_indices] if sqrts==5 else [full_sig_hist_labels_13[i] for i in ptym_indices]


ptym_list = [full_ptym_list[i] for i in ptym_indices] 
sig_hist_labels = ptym_list #[full_sig_hist_labels[i] for i in ptym_indices]

# outdirZ = "Plots_" + str(sqrts) + "TeV/Z/"
# os.makedirs(outdirZ, exist_ok=True) 
# outdirW = "Plots_" + str(sqrts) + "TeV/W/"
# os.makedirs(outdirW, exist_ok=True) 

#===================================================================================================================================================================================================================================================================================
    # Z
#===================================================================================================================================================================================================================================================================================

    # cut = "_cut6" # _cut6 for nominal selection, _cut7 for additional uT<25GeV cut
    # boson="Z"

    # for channel in zchannel_list:

    #     file_DATA = root.TFile.Open("DYReweightingChecks_z" + channel + "_DATA_5TeV/data.root")  
    #     file_bkg = root.TFile.Open("DYReweightingChecks_z" + channel + "_MC_5TeV/bkg.root")

    #     file_MC_list = []
    #     for ptym in ptym_list:
    #         file_MC_list.append(root.TFile.Open("DYReweightingChecks_z" + channel + "_MC_5TeV/" + ptym +"_sig.root"))


    #     # uT
    #     data_hist = file_DATA.Get(boson + channel + "Selection/uT" + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/uT" + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uT" + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{T} [GeV]", "Number of Events", 0, 50, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_ut")


    #     # uPerp
    #     data_hist = file_DATA.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{#perp}  [GeV]", "Number of Events", -50, 50, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_uperp")

    #     # uPar
    #     data_hist = file_DATA.Get(boson + channel + "Selection/uPar" + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/uPar" + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uPar" + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{||}  [GeV]", "Number of Events", -50, 50, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_upar")

    #     # leptonPt
    #     lep_str = "mu" if "mu" in channel else "e"
    #     data_hist = file_DATA.Get(boson + channel + "Selection/pT" + lep_str + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/pT" + lep_str + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/pT" + lep_str + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"p_{T}^{l}  [GeV]", "Number of Events", 25, 100, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_"+lep_str+"pt")

    #     # Z boson rapidity
    #     lep_str = "mu" if "mu" in channel else "el"
    #     data_hist = file_DATA.Get(boson + channel + "Selection/y"+ channel + "_fineBins" + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/y"+ channel + "_fineBins" + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/y"+ channel + "_fineBins" + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"y^{Z}", "Number of Events", 0, 2.4, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_Zrapidity")

    #     # Z boson pT
    #     lep_str = "mu" if "mu" in channel else "el"
    #     data_hist = file_DATA.Get(boson + channel + "Selection/pT"+ channel + cut).Rebin(2)
    #     bkg_hist = file_bkg.Get(boson + channel + "Selection/pT"+ channel + cut).Rebin(2)
    #     sig_hist_list = []
    #     for file_MC in file_MC_list:
    #         sig_hist_list.append(file_MC.Get(boson + channel + "Selection/pT"+ channel + cut).Rebin(2))
    #     plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"p_{T}^{Z}  [GeV]", "Number of Events", 0, 100, "Plots_" + str(sqrts) + "TeV/" + boson +"/" + boson +channel + "_Zpt")


#===================================================================================================================================================================================================================================================================================
    # W
#===================================================================================================================================================================================================================================================================================

cut = "_cut7" # _cut7 for nominal selection, _cut8 for additional uT<25GeV cut
boson="W"


file_DATA = root.TFile.Open(str(sqrts) + "TeV_W" + channel + "_Plots/data.root")  
file_bkg = root.TFile.Open(str(sqrts) + "TeV_W" + channel + "_Plots/bkg.root")

file_MC_list = []
for ptym in ptym_list:
    file_MC_list.append(root.TFile.Open(str(sqrts) + "TeV_W" + channel + "_Plots/" + ptym + ".root"))

# uT
data_hist = file_DATA.Get(boson + channel + "Selection/uT" + cut).Rebin(2)
bkg_hist = file_bkg.Get(boson + channel + "Selection/uT" + cut).Rebin(2)
sig_hist_list = []
for file_MC in file_MC_list:
    sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uT" + cut).Rebin(2))
plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{T} [GeV]", "Number of Events", 0, 50, str(sqrts) + "TeV_W" + channel + "_Plots/" + boson +channel + "_ut")



# mT
data_hist = file_DATA.Get(boson + channel + "Selection/mT" + cut).Rebin(2)
bkg_hist = file_bkg.Get(boson + channel + "Selection/mT" + cut).Rebin(2)
sig_hist_list = []
for file_MC in file_MC_list:
    sig_hist_list.append(file_MC.Get(boson + channel + "Selection/mT" + cut).Rebin(2))
plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"m_{T} [GeV]", "Number of Events", 50, 200, str(sqrts) + "TeV_W" + channel + "_Plots/" + boson +channel + "_mt")


# # uPerp
# data_hist = file_DATA.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2)
# bkg_hist = file_bkg.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2)
# sig_hist_list = []
# for file_MC in file_MC_list:
#     sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uPerp" + cut).Rebin(2))
# plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{#perp}  [GeV]", "Number of Events", -50, 50, str(sqrts) + "TeV_W" + channel + "_Plots/" + boson +channel + "_uperp")

# # uPar
# data_hist = file_DATA.Get(boson + channel + "Selection/uPar" + cut).Rebin(2)
# bkg_hist = file_bkg.Get(boson + channel + "Selection/uPar" + cut).Rebin(2)
# sig_hist_list = []
# for file_MC in file_MC_list:
#     sig_hist_list.append(file_MC.Get(boson + channel + "Selection/uPar" + cut).Rebin(2))
# plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"u_{||}  [GeV]", "Number of Events", -50, 50, str(sqrts) + "TeV_W" + channel + "_Plots/" + boson +channel + "_upar")

# leptonPt
lep_str = "mu" if "mu" in channel else "el"
data_hist = file_DATA.Get(boson + channel + "Selection/" + lep_str +"Pt" + cut).Rebin(2)
bkg_hist = file_bkg.Get(boson + channel + "Selection/" + lep_str +"Pt" + cut).Rebin(2)
sig_hist_list = []
for file_MC in file_MC_list:
    sig_hist_list.append(file_MC.Get(boson + channel + "Selection/" + lep_str +"Pt" + cut).Rebin(2))
plot(data_hist, bkg_hist, sig_hist_list, sig_hist_labels , r"p_{T}^{l}  [GeV]", "Number of Events", 25, 100, str(sqrts) + "TeV_W" + channel + "_Plots/" + boson +channel + "_"+lep_str+"pt")

