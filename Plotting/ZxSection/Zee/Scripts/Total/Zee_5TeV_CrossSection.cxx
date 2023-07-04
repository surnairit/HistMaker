void Zee_5TeV_CrossSection(){

ofstream result;

TFile *f_data = TFile::Open("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/ZxSection/v20190219_ssolomon_Zee/OutputFiles/RootFiles/dataWZ_5TeV_Zee.root");
TFile *f_mc = TFile::Open("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/ZxSection/v20190219_ssolomon_Zee/OutputFiles/RootFiles/mcWZ_5TeV_Zee.root");

TH1D *data = (TH1D*)f_data->Get("ZeeSelectionCutFlow");
TH1D *mc_truth = (TH1D*)f_mc->Get("TruthSelectionCutFlow");
TH1D *mc_reco = (TH1D*)f_mc->Get("ZeeSelectionCutFlow");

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
p->DrawLatex(0.58,0.85,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  Generator level");


TCanvas *c2 = new TCanvas("nc2","");
mc_reco->SetFillColor(kAzure-8);
mc_reco->GetYaxis()->SetTitle("Entries");
mc_reco->Draw("HISTtext0");
p->DrawLatex(0.58,0.85,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  MC Reco level");

TCanvas *c3 = new TCanvas("nc3","");
data->SetFillColor(kAzure-8);
data->GetYaxis()->SetTitle("Entries");
data->Draw("HISTtext0");
c3->SetLogy();
p->DrawLatex(0.58,0.85,"#int L dt = 258.4 pb^{-1} at #sqrt{s} = 5 TeV");
p->DrawLatex(0.66,0.75,"   Z #rightarrow  e^{+}e^{-}");
p->DrawLatex(0.67,0.70,"  Data");


result.open ("Results/Zee5TeV.txt");
double N, A, C, L = 0.0;
N = data->GetBinContent(6);

//With crack
A = mc_truth->GetBinContent(5)/mc_truth->GetBinContent(2);
C = mc_reco->GetBinContent(6)/mc_truth->GetBinContent(5);


//Outside Crack
//A = mc_truth->GetBinContent(5)/mc_truth->GetBinContent(2);
//C = mc_reco->GetBinContent(6)/mc_truth->GetBinContent(5);



L = 258.4; // in pb-1

double total_XS, fid_XS = 0.0;
total_XS = N/(A*C*L); //in pb
fid_XS = N/(C*L);

result << "Zee 5TeV Cross-Section for L = 258.4 pb-1"<<std::endl;

result << "Number of data events = "<<N<<std::endl;
result << "Acceptance factor = "<<A<<std::endl;
result << "Correction factor = "<<C<<std::endl;
result << "Total Cross-Section = "<<total_XS<<" in pb"<<std::endl;
result <<"Fiducial Cross-Section = "<<fid_XS<<" in pb"<<std::endl;

result.close();

c1->SaveAs("CutFlow/Zee5TeVTruth.png");
c2->SaveAs("CutFlow/Zee5TeVMC.png");
c3->SaveAs("CutFlow/Zee5TeVData.png");

}
