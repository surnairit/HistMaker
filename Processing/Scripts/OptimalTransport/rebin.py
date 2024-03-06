import  os
import ROOT
from ROOT import TH1F, TCanvas, TFile, TLatex, TLegend, TH2D, TH1D, TH1, TH2F, TH2
import numpy as np
from shutil import copyfile


def main():
    f = TFile("PtY_ReweightInput_WZ_test.root", "update")
    #f = TFile("PtY_ReweightInput_WZ.root")
    reps = ["Sherpa_13TeV", "Sherpa_5TeV", "Sherpa_Muon_13TeV", "Sherpa_Elec_13TeV", "Sherpa_Muon_5TeV", "Sherpa_Elec_5TeV"]
    newreps = [ "Sherpa_Rebin1GeV_13TeV", "Sherpa_Rebin1GeV_5TeV", "Sherpa_Muon_Rebin1GeV_13TeV", "Sherpa_Elec_Rebin1GeV_13TeV", "Sherpa_Muon_Rebin1GeV_5TeV", "Sherpa_Elec_Rebin1GeV_5TeV" ]

    for i,r in enumerate(reps):
	f.mkdir(newreps[i])
	f.cd(r)
	for keyAsObj in ROOT.gDirectory.GetListOfKeys():
 	    key =  keyAsObj
	    print(key.GetName() + " " +key.GetClassName())
	    h = f.Get(r+ "/" + str(key.GetName()))
	    if("pt" in str(key.GetName())):
		h.RebinX()
	    f.cd(newreps[i])
	    h.Write(str(key.GetName()) ,ROOT.TObject.kWriteDelete)
    f.Close()	
	    

if __name__ == '__main__':
    main()


