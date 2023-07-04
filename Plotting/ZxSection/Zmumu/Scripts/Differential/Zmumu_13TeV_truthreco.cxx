void Zmumu_13TeV_truthreco(){


TFile *f_mc = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/OutputFiles/mcWZ_13TeV_Zmumu.root");

TH2D *pT100 = (TH2D*)f_mc->Get("ZmumuSelection/truthRecopT_cut5");
TH2D *pT600 = (TH2D*)f_mc->Get("ZmumuSelection/truthRecopT_13TeVBins_cut5");

gStyle->SetPalette(55);
gStyle->SetPaintTextFormat("4.1f");

TCanvas *c1 = new TCanvas("nc1","");
pT100->SetMinimum(0.);
pT100->GetXaxis()->SetTitle("Generated p_{T}^{Z} [GeV]");
pT100->GetYaxis()->SetTitle("Simulated p_{T}^{Z} [GeV]");
pT100->Draw("COLZ");
c1->SetRightMargin(0.15);
c1->SaveAs("Plots/Zmumu_13TeV_2DMigration_maxpT100.png");


TCanvas *c2 = new TCanvas("nc2","");
pT600->SetMinimum(0.);
pT600->GetXaxis()->SetTitle("Generated p_{T}^{Z} [GeV]");
pT600->GetYaxis()->SetTitle("Simulated p_{T}^{Z} [GeV]");
pT600->Draw("COLZ");
c2->SetRightMargin(0.15);
c2->SaveAs("Plots/Zmumu_13TeV_2DMigration_maxpT600.png");


TCanvas *c3 = new TCanvas("nc3","");
pT600->SetMinimum(0.);
pT600->GetXaxis()->SetTitle("Generated p_{T}^{Z} [GeV]");
pT600->GetYaxis()->SetTitle("Simulated p_{T}^{Z} [GeV]");
pT600->GetZaxis()->SetTitle("Events/bin");
c3->SetLogx();
c3->SetLogy();
c3->SetLogz();
pT600->Draw("COLZ text0");
c3->SetRightMargin(0.15);
c3->SaveAs("Plots/Zmumu_13TeV_2DMigration_xyzLog.png");


}
