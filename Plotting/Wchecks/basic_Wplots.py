import ROOT as root
import atlasplots as aplt
import argparse

aplt.set_atlas_style()
root.gROOT.SetBatch()

parser = argparse.ArgumentParser(formatter_class=argparse.ArgumentDefaultsHelpFormatter)
args_config = parser.add_argument_group("Job definition", "Arguments for defining the contents of the jobs")
args_config.add_argument("-p", "--path", type=str, help="absolute path to samples", required=True)
args_config.add_argument("-s", "--sqrts", type=int, default=5, help="CME", required=True)
args_config.add_argument("-c", "--channel", type=str, default="mumu", help="Decay channel of the W boson", required=True)
args_config.add_argument("-d", "--hlist", nargs='+', default=[], help="List of distributions that should be plotted", required=True)

args = parser.parse_args()

path = args.path
sqrts = args.sqrts
channel = args.channel
hlist = args.hlist

# =========================================================================================================================================================
# Loading the Data
# =========================================================================================================================================================

cut = "_cut7"  # _cut7 for nominal selection, _cut8 for additional uT<25GeV cut

file_DATA = root.TFile.Open("Results/" + str(sqrts) + "TeV_W" + channel + "_Plots/data.root")
file_MC = root.TFile.Open("Results/" + str(sqrts) + "TeV_W" + channel + "_Plots/signal.root")
file_bkg = root.TFile.Open("Results/" + str(sqrts) + "TeV_W" + channel + "_Plots/bkg.root")

#===================================================================================================================================================================================================================================================================================
# Plot function
#===================================================================================================================================================================================================================================================================================


def plot(data_hist, sig_hist, bkg_hist, xlabel, ylabel, xmin, xmax, name, additional=False):

    fig, (ax1, ax2) = aplt.ratio_plot(name="fig" + name, figsize=(800, 800), hspace=0.05)
    sig_hist.SetFillColor(root.kAzure + 1)
    sig_hist.SetLineWidth(0)
    bkg_hist.SetFillColor(root.kRed + 1)
    bkg_hist.SetLineWidth(0)

    bkg_and_sig = root.THStack("bkg_and_sig", "")
    bkg_and_sig.Add(bkg_hist)
    bkg_and_sig.Add(sig_hist)
    ax1.plot(bkg_and_sig)

    err_band = aplt.root_helpers.hist_to_graph(bkg_and_sig.GetStack().Last(), show_bin_width=True)
    ax1.plot(err_band, "2", fillcolor=1, fillstyle=3254, linewidth=0)

    ax1.set_yscale("log")

    data_graph = aplt.root_helpers.hist_to_graph(data_hist)
    ax1.plot(data_graph, "P")

    ax2.set_xlim(ax1.get_xlim())
    ax1.set_xlim(xmin, xmax)

    line = root.TLine(xmin, 1, xmax, 1)
    ax2.plot(line)

    err_band_ratio = aplt.root_helpers.hist_to_graph(bkg_and_sig.GetStack().Last(), show_bin_width=True, norm=True)
    ax2.plot(err_band_ratio, "2", fillcolor=1, fillstyle=3254)

    ratio_hist = data_hist.Clone("ratio_hist")
    ratio_hist.Divide(bkg_and_sig.GetStack().Last())
    ratio_graph = aplt.root_helpers.hist_to_graph(ratio_hist)
    ax2.plot(ratio_graph, "P0")

    ax2.set_xlim(xmin, xmax)
    ax1.add_margins(top=0.25)
    ax2.set_ylim(0.81, 1.19)
    ax1.set_ylim(3e-2, 4e6)
    ax2.draw_arrows_outside_range(ratio_graph)
    ax2.set_xlabel(xlabel, titleoffset=0)
    ax2.set_ylabel("Data / Pred.", loc="centre")
    ax1.set_ylabel(ylabel)
    ax1.set_xlim(xmin, xmax)
    ax1.cd()

    aplt.atlas_label(text="Work in Progress", loc="upper left")
    ax1.text(0.2, 0.84, "#sqrt{s} = " + str(sqrts) + " TeV, W #rightarrow" + channel, size=22, align=13)

    if additional:
        ax1.text(0.2,
                 0.77,
                 str(additional[0]) + additional[3] + " < " + additional[2] + " < " + str(additional[1]) + additional[3],
                 size=22,
                 align=13)

    legend = ax1.legend(loc=(0.68, 0.65, 1 - root.gPad.GetRightMargin() - 0.03, 1 - root.gPad.GetTopMargin() - 0.03), textsize=22)
    legend.AddEntry(data_graph, "Data", "EP")
    legend.AddEntry(sig_hist, "MC", "F")
    legend.AddEntry(bkg_hist, "Background", "F")
    legend.AddEntry(err_band, "MC Stat. Unc.", "F")

    fig.savefig("Results/" + str(sqrts) + "TeV_W" + channel + "_Plots/" + name + ".pdf")


#===================================================================================================================================================================================================================================================================================
# Recoil E_T
#===================================================================================================================================================================================================================================================================================

if "SETUE" in hlist:
    data_hist = file_DATA.Get("W" + channel + "Selection/SETUE" + cut)
    sig_hist = file_MC.Get("W" + channel + "Selection/SETUE" + cut)
    bkg_hist = file_bkg.Get("W" + channel + "Selection/SETUE" + cut)

    plot(data_hist, sig_hist, bkg_hist, r"#Sigma #bar{E}_{T}^{W} [GeV]", "Number of Events", 0, 600, "ET_UE" + cut)


#===================================================================================================================================================================================================================================================================================
# uT
#===================================================================================================================================================================================================================================================================================

if "uT" in hlist:
    data_hist = file_DATA.Get("W" + channel + "Selection/uT" + cut)
    sig_hist = file_MC.Get("W" + channel + "Selection/uT" + cut)
    bkg_hist = file_bkg.Get("W" + channel + "Selection/uT" + cut)

    plot(data_hist, sig_hist, bkg_hist, r"u_{T}  [GeV]", "Number of Events", 0, 50, "uT" + cut)


#===================================================================================================================================================================================================================================================================================
# mT
#===================================================================================================================================================================================================================================================================================

if "mT" in hlist:
    data_hist = file_DATA.Get("W" + channel + "Selection/mT" + cut).Rebin(2)
    sig_hist = file_MC.Get("W" + channel + "Selection/mT" + cut).Rebin(2)
    bkg_hist = file_bkg.Get("W" + channel + "Selection/mT" + cut).Rebin(2)

    plot(data_hist, sig_hist, bkg_hist, r"m_{T}  [GeV]", "Number of Events", 50, 200, "mT" + cut)



#===================================================================================================================================================================================================================================================================================
# lepton pT
#===================================================================================================================================================================================================================================================================================

if "pTl" in hlist:
    var = "muPt" if "mu" in channel else "elPt"
    data_hist = file_DATA.Get("W" + channel + "Selection/" + var + cut).Rebin(2)
    sig_hist = file_MC.Get("W" + channel + "Selection/" + var + cut).Rebin(2)
    bkg_hist = file_bkg.Get("W" + channel + "Selection/" + var + cut).Rebin(2)
    plot(data_hist, sig_hist, bkg_hist, r"p_{T}^{l}  [GeV]", "Number of Events", 25, 100, var + cut)


#===================================================================================================================================================================================================================================================================================
# lepton eta
#===================================================================================================================================================================================================================================================================================

if "Eta" in hlist:
    var = "muEta" if "mu" in channel else "elEta"
    data_hist = file_DATA.Get("W" + channel + "Selection/" + var + cut)
    sig_hist = file_MC.Get("W" + channel + "Selection/" + var + cut)
    bkg_hist = file_bkg.Get("W" + channel + "Selection/" + var + cut)
    plot(data_hist, sig_hist, bkg_hist, r"#eta", "Number of Events", -2.47, 2.47, var + cut)