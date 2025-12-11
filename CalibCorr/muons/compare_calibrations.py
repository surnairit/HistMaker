import os
from array import array
import ROOT
from ROOT import gROOT
from argparse import ArgumentParser

# import ATLAS style
WZDIR = os.environ.get("WZDIR")
atlasrootstyle = os.path.join(WZDIR, "../Plotting/atlasrootstyle")
print(atlasrootstyle)
# gROOT.SetMacroPath(os.pathsep.join([gROOT.GetMacroPath(), os.path.dirname(os.path.realpath(__file__))]))
gROOT.SetMacroPath(atlasrootstyle)
gROOT.LoadMacro("AtlasStyle.C")
gROOT.LoadMacro("AtlasUtils.C")


def prepare_total_uncert_hist(h_nominal, h_sys_list):
    """
    - h_nominal: TH1F with nominal values and statistical errors
    - h_sys_list: list of TH1F with systematic variations
    """
    # Step 1: Clone the nominal histogram to store total uncertainties
    h_total = h_nominal.Clone(h_nominal.GetName() + "_total")

    # Step 2: Compute total uncertainty (quadratic sum of all systematics + stats)
    for i in range(1, h_nominal.GetNbinsX() + 1):
        stat_err = h_nominal.GetBinError(i)
        sys_err_squared = 0
        for h_sys in h_sys_list:
            sys_err = abs(h_sys.GetBinContent(i) - h_nominal.GetBinContent(i))
            sys_err_squared += sys_err**2
        total_err = (stat_err**2 + sys_err_squared)**0.5
        h_total.SetBinError(i, total_err)

    return h_total

def multiply_1D(hvec):
    """
    Return an histogram where each bin content is the product of the bin contents of the histos in hvec

    Argument:
    - hvec: list of 1D histograms with identical binning
    """
    if not hvec:
        return None
    
    hret = hvec[0].Clone("hret")

    for i in range(1, hret.GetNbinsX() + 1):
        bin_content = 1
        bin_error = 0
        for h in hvec:
            bin_content *= h.GetBinContent(i)
            bin_error += (h.GetBinError(i) / h.GetBinContent(i))**2
        hret.SetBinContent(i, bin_content)
        hret.SetBinError(i, bin_content * (bin_error**0.5))
    
    return hret

def multiply_2D(heta, hphi):
    """
    Return a 2D histo (eta, phi) which each bin content is the product of the corresponding bins of the eta and phi histos.

    Arguments:
    - heta: 1D histogram as function of eta
    - hphi: 1D histogram as function of phi
    """
    if heta is None or hphi is None:
        return None

    # If both inputs are 2D histograms, build a finer-bin 2D product:
    if hasattr(heta, "InheritsFrom") and hasattr(hphi, "InheritsFrom") and heta.InheritsFrom("TH2") and hphi.InheritsFrom("TH2"):
        a = heta
        b = hphi

        # get edges for X from both histograms
        na = a.GetNbinsX()
        nb = b.GetNbinsX()
        if na > nb:
            xedges = [a.GetXaxis().GetBinLowEdge(i) for i in range(1, na + 2)]
        else:
            xedges = [b.GetXaxis().GetBinLowEdge(i) for i in range(1, nb + 2)]

        # get edges for Y from both histograms
        na_y = a.GetNbinsY()
        nb_y = b.GetNbinsY()
        if na_y > nb_y:
            yedges = [a.GetYaxis().GetBinLowEdge(i) for i in range(1, na_y + 2)]
        else:
            yedges = [b.GetYaxis().GetBinLowEdge(i) for i in range(1, nb_y + 2)]

        # convert to array('d')
        xarr = array('d', xedges)
        yarr = array('d', yedges)

        nx_new = len(xarr) - 1
        ny_new = len(yarr) - 1

        h2 = ROOT.TH2D(heta.GetName() + "_times_" + hphi.GetName(), "", nx_new, xarr, ny_new, yarr)
        h2.SetDirectory(0)
        h2.Sumw2()
        # copy axis titles (prefer the first histogram's labels)
        h2.GetXaxis().SetTitle(a.GetXaxis().GetTitle())
        h2.GetYaxis().SetTitle(a.GetYaxis().GetTitle())

        # fill new histogram: for each fine bin use the original histograms' bin that contains the bin center
        for ix in range(1, nx_new + 1):
            xlow = xarr[ix - 1]
            xhigh = xarr[ix]
            xcenter = 0.5 * (xlow + xhigh)
            for iy in range(1, ny_new + 1):
                ylow = yarr[iy - 1]
                yhigh = yarr[iy]
                ycenter = 0.5 * (ylow + yhigh)

                # find corresponding bins in original histos (axis FindBin handles edges)
                iax = a.GetXaxis().FindBin(xcenter)
                iay = a.GetYaxis().FindBin(ycenter)
                ibx = b.GetXaxis().FindBin(xcenter)
                iby = b.GetYaxis().FindBin(ycenter)

                aval = a.GetBinContent(iax, iay)
                aerr = a.GetBinError(iax, iay)
                bval = b.GetBinContent(ibx, iby)
                berr = b.GetBinError(ibx, iby)

                # product and propagated uncertainty
                c = (1 + aval) * (1 + bval) - 1
                ec = ((aerr * (1+bval))**2 + ((1+aval) * berr)**2)**0.5

                h2.SetBinContent(ix, iy, c)
                h2.SetBinError(ix, iy, ec)

        return h2
    
    else:
        nx = heta.GetNbinsX()
        ny = hphi.GetNbinsX()

        # build bin-edge arrays (handles variable bin widths)
        xedges = array('d', [heta.GetBinLowEdge(i) for i in range(1, nx + 2)])
        yedges = array('d', [hphi.GetBinLowEdge(i) for i in range(1, ny + 2)])

        # create TH2D with the same binning
        h2 = ROOT.TH2D(heta.GetName() + "_times_" + hphi.GetName(), "", nx, xedges, ny, yedges)
        h2.SetDirectory(0)
        h2.Sumw2()

        # copy axis titles
        h2.GetXaxis().SetTitle(heta.GetXaxis().GetTitle())
        h2.GetYaxis().SetTitle(hphi.GetXaxis().GetTitle())

        # fill contents and propagate errors: for product C = A * B
        # sigma_C = sqrt( (sigma_A * B)^2 + (A * sigma_B)^2 )
        for ix in range(1, nx + 1):
            a = heta.GetBinContent(ix)
            ea = heta.GetBinError(ix)
            for iy in range(1, ny + 1):
                b = hphi.GetBinContent(iy)
                eb = hphi.GetBinError(iy)

                c = (1 + a) * (1 + b) - 1
                ec = ( (ea * (1+b))**2 + ((1+a) * eb)**2 )**0.5

                h2.SetBinContent(ix, iy, c)
                h2.SetBinError(ix, iy, ec)
        
        return h2

"""
TODO
* get the inputs for MCP, MatrixMethod, SimFit
* multiply the 1D inputs in eta, phi for MCP and SimFit (and for Matrix, we need to multiply with B from WeakMode)
* combine stat and syst
* do plots projected along eta and phi
  - phi-averaged vs eta
  - eta-averaged vs phi
* use ATLAS style!
* do this for 1516, 17, 18
"""

def compare_calibrations(file_MCP, file_weakmode, file_matrix, file_simfit_L3, file_simfit_L4):
    # Step 1: get the inputs
    ## MCP
    scale_MCP, tf_MCP = None, None
    try: 
        tf_MCP = ROOT.TFile.Open(file_MCP)
    except Exception as e:
        print(e)
    if tf_MCP and tf_MCP.IsOpen():
        alpha_MCP = tf_MCP.Get("alpha")
        alpha_lvl2_MCP = tf_MCP.Get("alpha_lvl2")
        # MCP has no bin-by-bin uncertainties, need to read the uncertainty histograms
        alpha_up_MCP = tf_MCP.Get("alpha_up")
        alpha_down_MCP = tf_MCP.Get("alpha_down")
        for i in range(1, alpha_MCP.GetNbinsX()+1):
            nom = alpha_MCP.GetBinContent(i)
            ep = alpha_up_MCP.GetBinContent(i)
            em = alpha_down_MCP.GetBinContent(i)
            alpha_MCP.SetBinError(i, 1, ((ep-nom)**2 + (nom-em)**2)**0.5)
        # set error to 0 for lvl2
        for i in range(1, alpha_lvl2_MCP.GetNbinsY()+1):
            alpha_lvl2_MCP.SetBinError(1, i, 0)
        scale_MCP = multiply_2D(alpha_MCP, alpha_lvl2_MCP)

    ## Matrix
    scale_matrix, tf_matrix = None, None
    try: 
        tf_matrix = ROOT.TFile.Open(file_matrix)
    except Exception as e:
        print(e)
    if tf_matrix and tf_matrix.IsOpen():
        alpha_matrix = tf_matrix.Get()

    ## SimFit (ErrorScaling)
    systs = ["nominal"]
    # systs = ["nominal", "Bkg", "massUp", "massDown", "Smoothing"]
    alpha_L3_dict, alpha_L4_dict = {}, {}
    scale_simfit, tf_simfit_L3, tf_simfit_L4 = None, None, None
    try: 
        tf_simfit_L3 = ROOT.TFile.Open(file_simfit_L3)
        tf_simfit_L4 = ROOT.TFile.Open(file_simfit_L4)
    except Exception as e:
        print(e)
    if tf_simfit_L3 and tf_simfit_L3.IsOpen() and tf_simfit_L4 and tf_simfit_L4.IsOpen():
        for s in systs:
            print(s)
            suf = "__" + s if s != "nominal" else ""
            alpha_L3_dict[s] = tf_simfit_L3.Get("SCALEBIAS"+suf)
            if alpha_L3_dict[s]:
                alpha_L3_dict[s] = alpha_L3_dict[s].Clone("SCALEBIAS_L3"+s)
            else:
                alpha_L3_dict[s] = alpha_L3_dict["nominal"].Clone("SCALEBIAS_L3"+s)
            alpha_L4_dict[s] = tf_simfit_L4.Get("SCALEBIAS"+suf).Clone("SCALEBIAS_L4"+s)
            if alpha_L4_dict[s]:
                alpha_L4_dict[s] = alpha_L4_dict[s].Clone("SCALEBIAS_L4"+s)
            else:
                alpha_L4_dict[s] = alpha_L4_dict["nominal"].Clone("SCALEBIAS_L4"+s)
            # add Eloss at Z peak
            eloss_eta = tf_simfit_L4.Get("MATLOSS"+suf)
            if eloss_eta:
                eloss_eta = eloss_eta.Clone("MATLOSS"+s)
            else:
                eloss_eta = tf_simfit_L4.Get("MATLOSS").Clone("MATLOSS"+s)
            eloss_eta.Scale(1/45)
            alpha_L4_dict[s].Add(eloss_eta)

        alpha_L3 = prepare_total_uncert_hist(alpha_L3_dict["nominal"], [h for s, h in alpha_L3_dict.items() if s != "nominal"])
        alpha_L4 = prepare_total_uncert_hist(alpha_L4_dict["nominal"], [h for s, h in alpha_L4_dict.items() if s != "nominal"])
        scale_simfit = multiply_2D(alpha_L4, alpha_L3)

        # SimFit is applied on data... invert the scale
        scale_simfit.Scale(-1)

    # Step 2: draw
    ## vs eta
    ROOT.gStyle.SetOptStat(0)
    canv_eta = ROOT.TCanvas()
    tleg = ROOT.TLegend(0.6,0.15,0.89,0.25)
    tleg.SetBorderSize(0)
    opt = ""
    scale_simfit_eta = None
    if scale_simfit:
        # scale_simfit_eta = scale_simfit.ProfileX()
        scale_simfit_eta = scale_simfit.ProjectionX()
        scale_simfit_eta.Scale(1/scale_simfit.GetNbinsY())
        scale_simfit_eta.SetLineColor(ROOT.kBlue)
        scale_simfit_eta.SetMarkerColor(ROOT.kBlue)
        scale_simfit_eta.SetMarkerStyle(ROOT.kFullDiamond)
        scale_simfit_eta.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_simfit_eta, "Error Scaling", "LP")
    scale_MCP_eta = None
    if scale_MCP:
        # scale_MCP_eta = scale_MCP.ProfileX()
        scale_MCP_eta = scale_MCP.ProjectionX() 
        scale_MCP_eta.Scale(1/scale_MCP.GetNbinsY())
        # scale_MCP_eta.GetYaxis().SetRangeUser(0.05, 0.2)
        scale_MCP_eta.SetLineColor(ROOT.kBlack)
        scale_MCP_eta.SetMarkerColor(ROOT.kBlack)
        scale_MCP_eta.SetMarkerStyle(ROOT.kFullSquare)
        scale_MCP_eta.SetXTitle("#eta")
        scale_MCP_eta.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_MCP_eta, "MCP", "LP")
    scale_matrix_eta = None
    if scale_matrix:
        # scale_matrix_eta = scale_matrix.ProfileX()
        scale_matrix_eta = scale_matrix.ProjectionX()
        scale_matrix_eta.Scale(1/scale_matrix.GetNbinsY())
        scale_matrix_eta.SetLineColor(ROOT.kRed)
        scale_matrix_eta.SetMarkerColor(ROOT.kRed)
        scale_matrix_eta.SetMarkerStyle(ROOT.kFullCircle)
        scale_matrix_eta.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_matrix_eta, "Matrix", "LP")
    tleg.Draw()
    canv_eta.SaveAs("plot_eta.root")
    canv_eta.SaveAs("plot_eta.pdf")

    ## vs phi
    canv_phi = ROOT.TCanvas()
    tleg = ROOT.TLegend(0.6,0.15,0.89,0.25)
    tleg.SetBorderSize(0)
    opt = ""
    scale_simfit_phi = None
    if scale_simfit:
        # scale_simfit_phi = scale_simfit.ProfileY()
        scale_simfit_phi = scale_simfit.ProjectionY()
        scale_simfit_phi.Scale(1/scale_simfit.GetNbinsX())
        scale_simfit_phi.SetLineColor(ROOT.kBlue)
        scale_simfit_phi.SetMarkerStyle(ROOT.kFullDiamond)
        scale_simfit_phi.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_simfit_phi, "Error Scaling", "LP")
    scale_MCP_phi = None
    if scale_MCP:
        # scale_MCP_phi = scale_MCP.ProfileY()
        scale_MCP_phi = scale_MCP.ProjectionY()
        scale_MCP_phi.Scale(1/scale_MCP.GetNbinsX())
        scale_MCP_phi.SetLineColor(ROOT.kBlack)
        scale_MCP_phi.SetMarkerStyle(ROOT.kFullSquare)
        scale_MCP_phi.SetXTitle("#phi")
        scale_MCP_phi.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_MCP_phi, "MCP", "LP")
    scale_matrix_phi = None
    if scale_matrix:
        # scale_matrix_phi = scale_matrix.ProfileY()
        scale_matrix_phi = scale_matrix.ProjectionY()
        scale_matrix_phi.Scale(1/scale_matrix.GetNbinsX())
        scale_matrix_phi.SetLineColor(ROOT.kRed)
        scale_matrix_phi.SetMarkerStyle(ROOT.kFullCircle)
        scale_matrix_phi.Draw(opt)
        if not "same" in opt: opt += "same"
        tleg.AddEntry(scale_matrix_phi, "Matrix", "LP")
    tleg.Draw()
    canv_phi.SaveAs("plot_phi.root")
    canv_phi.SaveAs("plot_phi.pdf")

    # Close files
    if tf_MCP and tf_MCP.IsOpen():
        tf_MCP.Close()
    # tf_weakmode.Close()
    if tf_matrix and tf_matrix.IsOpen():
        tf_matrix.Close()
    if tf_simfit_L3 and tf_simfit_L3.IsOpen():
        tf_simfit_L3.Close()
    if tf_simfit_L4 and tf_simfit_L4.IsOpen():
        tf_simfit_L4.Close()

if __name__ == "__main__":
    parser = ArgumentParser()
    parser.add_argument("MCP", type=str, help="Path to MCP file")
    parser.add_argument("weakmode", type=str, help="Path to Weak Modes file")
    parser.add_argument("matrix", type=str, help="Path to Matrix file")
    parser.add_argument("simfit_L3", type=str, help="Path to ErrorScaling L3 file")
    parser.add_argument("simfit_L4", type=str, help="Path to ErrorScaling L4 file")
    parser.add_argument("simfit_L3_stat", type=str, help="Path to ErrorScaling L3 file (stat)")
    parser.add_argument("simfit_L4_stat", type=str, help="Path to ErrorScaling L4 file (stat)")
    args = parser.parse_args()

    compare_calibrations(args.MCP, args.weakmode, args.matrix, args.simfit_L3, args.simfit_L4)

# # Step 3: Plot
# c = ROOT.TCanvas("c", "Uncertainties", 800, 600)
# h_nominal.SetLineColor(ROOT.kBlack)
# h_nominal.SetMarkerStyle(20)
# h_nominal.Draw("E1")  # Draw nominal with statistical errors

# # Draw total uncertainty as a band
# h_total.SetFillColorAlpha(ROOT.kGray, 0.3)
# h_total.Draw("E2 SAME")  # "E2" draws a filled band

# c.Draw()
