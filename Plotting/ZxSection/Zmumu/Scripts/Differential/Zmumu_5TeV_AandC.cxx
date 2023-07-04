void Zmumu_5TeV_AandC(){

//ofstream result;

//TFile *f_data = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/Zmumu/dataWZ_5TeV_Zmumu.root");
TFile *f_mc = TFile::Open("/afs/cern.ch/user/s/ssolomon/v20190219_ssolomon/ZCrossSection/Zmumu/OutputFiles/RootFiles/mcWZ_5TeV_Zmumu.root");

//TH1D *data = (TH1D*)f_data->Get("ZmumuSelection/pTee_5TeV_cut5");
TH1D *C_num = (TH1D*)f_mc->Get("ZmumuSelection/pTmumu_5TeV_cut5");
TH1D *C_denom = (TH1D*)f_mc->Get("TruthSelection/truthpT_5TeV_cut4");

TH1D *A_num = (TH1D*)f_mc->Get("TruthSelection/truthpT_5TeV_cut4");
TH1D *A_denom = (TH1D*)f_mc->Get("TruthSelection/truthpT_5TeV_cut1");
//TH1D *truth_XS = (TH1D*)f_mc->Get("TruthSelection/truthpT_5TeV_cut1");

//truth_XS->Scale(1/258.4);

C_num->Divide(C_denom);
A_num->Divide(A_denom);
//C_num->Multiply(A_num);

//data->Divide(C_num);

TLatex *p = new TLatex();
p->SetNDC();
p->SetTextFont(32);
p->SetTextColor(1); //black
p->SetTextSize(0.04);
p->SetTextAlign(12);


TLegend *leg1 = new TLegend(0.66,0.55,0.88,0.71);
leg1->SetFillStyle(0);
leg1->SetBorderSize(0);
leg1->SetTextSize(0.03);
//leg1->AddEntry(data,"  Data","lep");
//leg1->AddEntry(truth_XS,"  Acceptance factor","lep");


TLegend *leg2 = new TLegend(0.66,0.55,0.88,0.71);
leg2->SetFillStyle(0);
leg2->SetBorderSize(0);
leg2->SetTextSize(0.03);


TCanvas *c1 = new TCanvas("nc1","");
A_num->SetLineColor(kAzure+2);
A_num->SetMarkerColor(kAzure+2);
A_num->GetYaxis()->SetTitle("Acceptance factor");
A_num->GetYaxis()->SetRangeUser(0,1);
A_num->GetXaxis()->SetTitle("P_{T} [GeV]");
A_num->Draw("E1");
//data->Draw("E1same");
p->DrawLatex(0.20,0.87,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.21,0.75,"   Z #rightarrow  #mu^{+}#mu^{-}");
leg1->AddEntry(A_num,"  Acceptance factor","lep");
leg1->Draw();
c1->cd();

TCanvas *c2 = new TCanvas("nc2","");
C_num->SetLineColor(kAzure-2);
C_num->SetMarkerColor(kAzure-2);
C_num->GetYaxis()->SetTitle("Correction factor");
C_num->GetYaxis()->SetRangeUser(0,1.2);
C_num->GetXaxis()->SetTitle("P_{T} [GeV]");
C_num->Draw("E1");
//data->Draw("E1same");
p->DrawLatex(0.20,0.87,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.21,0.75,"   Z #rightarrow  #mu^{+}#mu^{-}");
leg2->AddEntry(C_num,"  Correction factor","lep");
leg2->Draw();
c2->cd();
//c1->SetLogy();

/*for (int i=1;i<16;i++){

std::cout<<"Data XS = "<<data->GetBinContent(i)<<std::endl;
std::cout<<"MC XS = "<<truth_XS->GetBinContent(i)<<std::endl;

}
*/

//std::cout<<"TOTAL Data XS = "<<data->Integral()<<std::endl;
//std::cout<<"TOTAL MC XS = "<<truth_XS->Integral()<<std::endl;

c1->SaveAs("Plots/Zmumu_5TeV_Acceptance.png");
c2->SaveAs("Plots/Zmumu_5TeV_Correction.png");
}
