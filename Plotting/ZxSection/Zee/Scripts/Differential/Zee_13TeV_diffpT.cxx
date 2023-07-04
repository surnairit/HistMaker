void Zee_13TeV_diffpT(){

//ofstream result;

TFile *f_data17 = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/data17WZ_13TeV_Zee.root");
TFile *f_data18 = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/data18WZ_13TeV_Zee.root");
TFile *f_mc = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/mcWZ_13TeV_Zee.root");

TH1D *data17 = (TH1D*)f_data17->Get("ZeeSelection/pTee_13TeV_cut5");
TH1D *data18 = (TH1D*)f_data18->Get("ZeeSelection/pTee_13TeV_cut5");

TH1D *C_num = (TH1D*)f_mc->Get("ZeeSelection/pTee_13TeV_cut5");
TH1D *C_denom = (TH1D*)f_mc->Get("TruthSelection/truthpT_13TeV_cut4");

TH1D *A_num = (TH1D*)f_mc->Get("TruthSelection/truthpT_13TeV_cut4");
//TH1D *A_denom = (TH1D*)f_mc->Get("TruthSelection/truthpT_13TeV_cut1");

//TH1D *truth_XS = (TH1D*)f_mc->Get("TruthSelection/truthpT_13TeV_cut1");

//truth_XS->Scale(1/258.4);
//A_num->Divide(A_denom);
//truth_XS->Multiply(A_num);

data17->Add(data18);
A_num->Scale(1/339.8);
C_num->Divide(C_denom);
//C_num->Scale(258.4);
data17->Divide(C_num);

TLatex *p = new TLatex();
p->SetNDC();
p->SetTextFont(32);
p->SetTextColor(1); //black
p->SetTextSize(0.05);
p->SetTextAlign(12);


TLegend *leg1 = new TLegend(0.66,0.55,0.88,0.71);
leg1->SetFillStyle(0);
leg1->SetBorderSize(0);
leg1->SetTextSize(0.04);
leg1->AddEntry(data17,"  Data","lep");
leg1->AddEntry(A_num,"  MC","lep");

A_num->SetLineColor(kPink-6);
A_num->SetMarkerColor(kPink-6);
A_num->GetYaxis()->SetTitle("d#sigma(Z#rightarrow e^{+}e^{-})/dP_{T} [pb/GeV]");
A_num->GetXaxis()->SetTitle("P_{T} [GeV]");

std::cout<<"TOTAL Data XS = "<<data17->Integral()<<std::endl;
std::cout<<"TOTAL MC XS = "<<A_num->Integral()<<std::endl;


TCanvas *c1 = new TCanvas("nc1","");

TPad *pad1 = new TPad("pad1","pad1",0,0.3,1,1.0);
pad1->SetBottomMargin(0);   //upper and lower plots are joined
pad1->Draw();
pad1->cd();
pad1->SetLogy();

A_num->Draw("E1");
data17->Draw("E1same");
p->DrawLatex(0.58,0.85,"#int L dt = 339.8 pb^{-1} at #sqrt{s} = 13 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
leg1->Draw();
//c1->SetLogy();

/*for (int i=1;i<16;i++){

std::cout<<"Data XS = "<<data->GetBinContent(i)<<std::endl;
std::cout<<"MC XS = "<<truth_XS->GetBinContent(i)<<std::endl;

}
*/

//std::cout<<"TOTAL Data XS = "<<data17->Integral()<<std::endl;
//std::cout<<"TOTAL MC XS = "<<A_num->Integral()<<std::endl;

c1->cd();

TPad *pad2 = new TPad("pad2","pad2",0,0.05,1,0.3);
pad2->SetTopMargin(0);
pad2->SetBottomMargin(0.5);
pad2->Draw();
pad2->cd();
gPad->SetTicks(1);


TH1F *ratioplot = (TH1F*)data17->Clone("ratioplot");
ratioplot->Sumw2();

ratioplot->SetTitle("");  // Remove the title
ratioplot->SetStats(0);  //No statistics plot
ratioplot->Divide(A_num);
ratioplot->SetMarkerStyle(20);
ratioplot->SetMarkerSize(1);
ratioplot->SetMarkerColor(kBlack);
ratioplot->SetLineColor(kBlack);

ratioplot->GetYaxis()->SetTitle("Data / MC");
ratioplot->GetYaxis()->SetTitleSize(0.14);
ratioplot->GetYaxis()->SetTitleOffset(0.45);
ratioplot->GetYaxis()->SetLabelSize(0.14);
ratioplot->GetYaxis()->SetNdivisions(5);
ratioplot->GetYaxis()->SetRangeUser(0.9,1.23);
ratioplot->GetYaxis()->SetDecimals(1);


TLine *line = new TLine(0,1,600,1);
   line->SetLineWidth(2);
   line->SetLineColor(kBlack);
   line->SetLineStyle(7);

ratioplot->GetXaxis()->SetTitle("P_{T} [GeV]");
ratioplot->GetXaxis()->SetTitleSize(0.14);
ratioplot->GetXaxis()->SetTitleOffset(1.7);
ratioplot->GetXaxis()->SetLabelSize(0.14);

ratioplot->Draw("ep");  //Draw the ratio plot
line->Draw("same");


c1->SaveAs("Plots/Zee_13TeV_diffpT.png");


}
