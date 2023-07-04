void Zmumu_5TeV_diffy(){



TFile *f_data = TFile::Open("/afs/cern.ch/user/s/ssolomon/v20190219_ssolomon/ZCrossSection/Zmumu/OutputFiles/RootFiles/dataWZ_5TeV_Zmumu.root");
TFile *f_mc = TFile::Open("/afs/cern.ch/user/s/ssolomon/v20190219_ssolomon/ZCrossSection/Zmumu/OutputFiles/RootFiles/mcWZ_5TeV_Zmumu.root");

TH1D *data = (TH1D*)f_data->Get("ZmumuSelection/ymumu_cut5");
TH1D *C_num = (TH1D*)f_mc->Get("ZmumuSelection/ymumu_cut5");
TH1D *C_denom = (TH1D*)f_mc->Get("TruthSelection/truthy_cut4");

TH1D *A_num = (TH1D*)f_mc->Get("TruthSelection/truthy_cut4");

A_num->Scale(1/258.4); //this gives the tri=uth XSec
C_num->Divide(C_denom);
data->Divide(C_num);


std::cout<<"TOTAL Data XS = "<<data->Integral()<<std::endl;
std::cout<<"TOTAL MC XS = "<<A_num->Integral()<<std::endl;


TLatex *p = new TLatex();
p->SetNDC();
p->SetTextFont(32);
p->SetTextColor(1); //black
p->SetTextSize(0.05);
p->SetTextAlign(12);


TLegend *leg1 = new TLegend(0.30,0.25,0.52,0.41);
leg1->SetFillStyle(0);
leg1->SetBorderSize(0);
leg1->SetTextSize(0.04);
leg1->AddEntry(data,"  Data","lep");
leg1->AddEntry(A_num,"  MC","lep");


A_num->SetLineColor(kSpring-5);
A_num->SetMarkerColor(kSpring-5);
A_num->GetYaxis()->SetTitle("d#sigma(Z#rightarrow #mu^{+}#mu^{-})/d|y| [pb]");
A_num->GetXaxis()->SetTitle("|y|");

TCanvas *c1 = new TCanvas("nc1","");
TPad *pad1 = new TPad("pad1","pad1",0,0.3,1,1.0);
pad1->SetBottomMargin(0);   //upper and lower plots are joined
pad1->Draw();
pad1->cd();
pad1->SetLogy();


A_num->Draw("E1");
data->Draw("E1same");
p->DrawLatex(0.22,0.55,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.30,0.45,"   Z #rightarrow  #mu^{+}#mu^{-}");
leg1->Draw();
c1->cd();

TPad *pad2 = new TPad("pad2","pad2",0,0.05,1,0.3);
pad2->SetTopMargin(0);
pad2->SetBottomMargin(0.5);
pad2->Draw();
pad2->cd();
gPad->SetTicks(1);


TH1F *ratioplot = (TH1F*)data->Clone("ratioplot");
ratioplot->Sumw2();

ratioplot->Divide(A_num);
ratioplot->SetMarkerStyle(20);
ratioplot->SetMarkerSize(1);
ratioplot->SetMarkerColor(kBlack);
ratioplot->SetLineColor(kBlack);

ratioplot->GetYaxis()->SetTitle("Data / MC");
ratioplot->GetYaxis()->SetTitleSize(0.14);
ratioplot->GetYaxis()->SetTitleOffset(0.45);
ratioplot->GetYaxis()->SetLabelSize(0.14);
ratioplot->GetYaxis()->SetNdivisions(4);
ratioplot->GetYaxis()->SetRangeUser(0.95,1.062);
ratioplot->GetYaxis()->SetDecimals(1);

TLine *line = new TLine(0,1,2.5,1);
   line->SetLineWidth(2);
   line->SetLineColor(kBlack);
   line->SetLineStyle(7);

ratioplot->GetXaxis()->SetTitle("|y|");
ratioplot->GetXaxis()->SetTitleSize(0.14);
ratioplot->GetXaxis()->SetTitleOffset(1.7);
ratioplot->GetXaxis()->SetLabelSize(0.14);

ratioplot->Draw("ep");  //Draw the ratio plot
line->Draw("same");

c1->SaveAs("Plots/Zmumu_5TeV_diffy.png");


}
