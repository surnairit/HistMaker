import  os
import ROOT
from ROOT import TH1F, TCanvas, TFile, TLatex, TLegend, TH2D, TH1D, TH1, TH2F, TH2
import numpy as np
from shutil import copyfile


def main():
    fwpmunu_0 = "/sps/atlas/groups/WMass/histograms/v20230824_fballi_OTNoOT_pTWanalysis/pTWanalysis_wplusmunu_MC_5TeV/Nominal/mc16_5TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e4916_s3238_r10243_r10210_p3665.root"
    fwmmunu_0 = "/sps/atlas/groups/WMass/histograms/v20230824_fballi_OTNoOT_pTWanalysis/pTWanalysis_wminusmunu_MC_5TeV/Nominal/mc16_5TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e4916_s3238_r10243_r10210_p3665.root"

    fwpmunu_1 = "/sps/atlas/groups/WMass/histograms/v20230725_fballi_OT_pTWanalysis/pTWanalysis_wplusmunu_MC_5TeV/Nominal/mc16_5TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e4916_s3238_r10243_r10210_p3665.root"
    fwmmunu_1 = "/sps/atlas/groups/WMass/histograms/v20230725_fballi_OT_pTWanalysis/pTWanalysis_wminusmunu_MC_5TeV/Nominal/mc16_5TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e4916_s3238_r10243_r10210_p3665.root"

    fmin = [TFile(fwmmunu_0), TFile(fwmmunu_1)]
    fpl = [TFile(fwpmunu_0), TFile(fwpmunu_1)]

    #hmin = [ f.Get("WminusmunuSelection/uT_cut7") for f in fmin ]
    #hpl = [ f.Get("WplusmunuSelection/uT_cut7") for f in fpl ]

    hmin2d = [ f.Get("WminusmunuSelection/WpT_Reco_v_Truth_5TeV_bin5_cut7") for f in fmin ]
    hpl2d = [ f.Get("WplusmunuSelection/WpT_Reco_v_Truth_5TeV_bin5_cut7") for f in fpl ]
    c = TCanvas("c", "", 1) 
    for iy in range(1, hmin2d[0].GetNbinsY()+1):
	pm = [ h.ProjectionX(str(h.GetName()) + "_min_" + str(iy)+"_"+str(hhh) , iy, iy) for hhh,h in enumerate(hmin2d) ]
	pp = [ h.ProjectionX(str(h.GetName()) + "_pl_" + str(iy) +"_"+str(hhh), iy, iy) for hhh,h in enumerate(hpl2d) ]
        pm[1].Divide(pm[0])
        pm[1].GetXaxis().SetRangeUser(0, 100)
        pm[1].GetYaxis().SetRangeUser(0.55, 1.45)
        pp[1].Divide(pp[0])
        pp[1].GetXaxis().SetRangeUser(0, 100)
        pp[1].GetYaxis().SetRangeUser(0.55, 1.45)
        c.cd()
        pm[1].Draw("histe")
        c.SaveAs("comPlot/" + str(pm[0].GetName()) +".pdf" )
        pp[1].Draw("histe")
        c.SaveAs("comPlot/" + str(pp[0].GetName()) +".pdf" )
    	    
    
    pm = [ h.ProjectionX(str(h.GetName()) + "_min_tot_"+str(hhh)) for hhh,h in enumerate(hmin2d) ]
    pp = [ h.ProjectionX(str(h.GetName()) + "_pl_tot_"+str(hhh)) for hhh,h in enumerate(hpl2d) ]

    pm[1].Divide(pm[0])
    pp[1].Divide(pp[0])
    pm[1].GetXaxis().SetRangeUser(0, 100)
    pm[1].GetYaxis().SetRangeUser(0.55, 1.45)
    pp[1].GetXaxis().SetRangeUser(0, 100)
    pp[1].GetYaxis().SetRangeUser(0.55, 1.45)
    c.cd()
    pm[1].Draw("histe")
    c.SaveAs("comPlot/" + str(pm[0].GetName()) +".pdf" )
    pp[1].Draw("histe")
    c.SaveAs("comPlot/" + str(pp[0].GetName()) +".pdf" )


if __name__ == '__main__':
    main()


