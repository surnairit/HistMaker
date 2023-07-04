void Zee13TeVCombined(){

TFile *f_data17 = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/data17WZ_13TeV_Zee.root");
TFile *f_data18 = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/data18WZ_13TeV_Zee.root");

TFile *f_mc = TFile::Open("/afs/cern.ch/user/s/ssolomon/lowMuWZ/HistMaker/Processing/run/ZxSection/v20190219_ssolomon_Zee/OutputFiles/mcWZ_13TeV_Zee.root");

TH1D *data17 = (TH1D*)f_data17->Get("ZeeSelectionCutFlow");
TH1D *data18 = (TH1D*)f_data18->Get("ZeeSelectionCutFlow");

TH1D *mc_truth = (TH1D*)f_mc->Get("TruthSelectionCutFlow");
TH1D *mc_reco = (TH1D*)f_mc->Get("ZeeSelectionCutFlow");

ofstream result;

TLatex *p = new TLatex();
p->SetNDC();
p->SetTextFont(32);
p->SetTextColor(1); //black
p->SetTextSize(0.04);
p->SetTextAlign(12);


TCanvas *c1 = new TCanvas("nc1","");
mc_truth->SetFillColor(kAzure-8);
mc_truth->GetYaxis()->SetTitle("Entries");
mc_truth->Draw("HISTtext0");
p->DrawLatex(0.58,0.85,"#int L dt = 339.8 pb^{-1} at #sqrt{s} = 13 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  Generator level");


TCanvas *c2 = new TCanvas("nc2","");
mc_reco->SetFillColor(kAzure-8);
mc_reco->GetYaxis()->SetTitle("Entries");
mc_reco->Draw("HISTtext0");
p->DrawLatex(0.58,0.85,"#int L dt = 339.8 pb^{-1} at #sqrt{s} = 13 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  MC Reco level");

TCanvas *c3 = new TCanvas("nc3","");
data17->SetFillColor(kAzure-8);
data17->GetYaxis()->SetTitle("Entries");
data17->Draw("HISTtext0");
c3->SetLogy();
p->DrawLatex(0.58,0.85,"#int L dt = 146.6 pb^{-1} at #sqrt{s} = 13 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  Data");

TCanvas *c4 = new TCanvas("nc4","");
data18->SetFillColor(kAzure-8);
data18->GetYaxis()->SetTitle("Entries");
data18->Draw("HISTtext0");
c4->SetLogy();
p->DrawLatex(0.58,0.85,"#int L dt = 193.2 pb^{-1} at #sqrt{s} = 13 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  Data");


result.open ("Results/Zee13TeVCombined.txt");

double N, A, C, L = 0.0;
N = data17->GetBinContent(6) + data18->GetBinContent(6);

//With crack
A = mc_truth->GetBinContent(5)/mc_truth->GetBinContent(2);
C = mc_reco->GetBinContent(6)/mc_truth->GetBinContent(5);


//Outside Crack
//A = mc_truth->GetBinContent(5)/mc_truth->GetBinContent(2);
//C = mc_reco->GetBinContent(6)/mc_truth->GetBinContent(5);



L = 339.8; // in pb-1

double total_XS, fid_XS = 0.0;
total_XS = N/(A*C*L); //in pb
fid_XS = N/(C*L);

result << "Zee 13TeV Cross-Section for L = 339.8 pb-1"<<std::endl;

result << "Number of data events = "<<N<<std::endl;
result << "Acceptance factor = "<<A<<std::endl;
result << "Correction factor = "<<C<<std::endl;
result << "Total Cross-Section = "<<total_XS<<" in pb"<<std::endl;
result <<"Fiducial Cross-Section = "<<fid_XS<<" in pb"<<std::endl;

result.close();

c1->SaveAs("CutFlow/Zee13TeVTruth.png");
c2->SaveAs("CutFlow/Zee13TeVMC.png");
c3->SaveAs("CutFlow/Zee13TeVData17.png");
c4->SaveAs("CutFlow/Zee13TeVData18.png");



std::cout<<"N = "<<N<<std::endl;
std::cout<<"A = "<<A<<std::endl;
std::cout<<"C = "<<C<<std::endl;
std::cout<<"total XS = "<<total_XS<<std::endl;
std::cout<<"fid XS = "<<fid_XS<<std::endl;
/*
c1->SaveAs("mcTruth_CutFlow.png");
c2->SaveAs("mcReco_CutFlow.png");
c3->SaveAs("data_CutFlow.png");
*/
}
