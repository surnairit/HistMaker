#include "TFile.h"
#include "TH1D.h"
#include "TString.h"
#include "THStack.h"
#include "TCanvas.h"
#include "TLine.h"
#include "TLegend.h"
#include "TLatex.h"
#include <iostream>
#include <iostream>
#include <string>

#include "../../Processing/Utils/ParamMC.cxx"

#include <vector>
#include <map>
#include <sstream>

using namespace std;

void makePlotOld(TCanvas * c, THStack * stack, TH1D * hstack, TH1D * data, TString name){

  c->cd();

  double fraction = 0.18;
  TPad* p1 = new TPad("pad1","pad1", 0.0, 2*fraction, 1.0, 1.0);
  TPad* p2 = new TPad("pad2","pad2", 0.0, 0.0, 1.0, 2*fraction);
  p1->Draw("9");
  p2->Draw("9");

  p1->SetTopMargin(0.05); p1->SetBottomMargin(0.02); p1->SetLeftMargin(0.15);
  p2->SetTopMargin(0.00); p2->SetBottomMargin(0.28); p2->SetLeftMargin(0.15);

  p1->cd();

  TString xTitle;
  if (name.Contains("elPt")) xTitle = "Electron p_{T} [GeV]";
  if (name.Contains("elEta")) xTitle = "Electron #eta";
  if (name.Contains("muPt")) xTitle = "Muon p_{T} [GeV]";
  if (name.Contains("muEta")) xTitle = "Muon #eta";
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [GeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [GeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [GeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [GeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [GeV]";
  if (name == "WpT_Reco_cut7") xTitle = "u_{T} [GeV]";

  if (name.Contains("Pt")) data->GetXaxis()->SetRangeUser(20000, 100000);
  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20000,100000);
  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20000,100000);
  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20000,100000);

  if (name.Contains("mT")) data->GetXaxis()->SetRangeUser(40000,200000);
  if (name.Contains("WpT_Reco_cut7")) data->GetXaxis()->SetRangeUser(0,70);

  if (name.Contains("Pt")) data->GetYaxis()->SetRangeUser(70, 4E5);




  double yMax = data->GetMaximum();

  data->GetYaxis()->SetTitle("Events");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  data->Draw("pe");
  stack->Draw("histsame");

  if (name.Contains("Pt")) p1->SetLogy();
  if (name.Contains("met")) p1->SetLogy();
  if (name.Contains("mT")) p1->SetLogy();
  if (name.Contains("recopT")) p1->SetLogy();
  if (name == "SET_cut7") p1->SetLogy();
  if (name == "SETUE_cut7") p1->SetLogy();
  if (name == "uT_cut7") p1->SetLogy();

  data->Draw("sameaxis");

  TH1D * auxWen = new TH1D("auxWen","auxWen",100,0,100);
  TH1D * auxWtn = new TH1D("auxWtn","auxWtn",100,0,100);
  TH1D * auxZll = new TH1D("auxZll","auxZll",100,0,100);
  TH1D * auxDib = new TH1D("auxDib","auxDib",100,0,100);
  TH1D * auxTop = new TH1D("auxTop","auxTop",100,0,100);
  TH1D * auxMJB = new TH1D("auxMJB","auxMJB",100,0,100);

  auxWen->SetFillColor(0);
  auxWtn->SetFillColor(kRed);
  auxZll->SetFillColor(kGreen+3);
  auxDib->SetFillColor(kBlue);
  auxTop->SetFillColor(kOrange);
  auxMJB->SetFillColor(kViolet+4);

  TLegend * leg = new TLegend(0.60, 0.55, 0.85, 0.90);
  if (name.Contains("Eta")) leg = new TLegend(0.44, 0.20, 0.69, 0.56);

  leg->SetTextFont(42);
  leg->SetTextSize(0.05);
  leg->AddEntry(data, "Data","LP");
  leg->AddEntry(auxWen, "W^{+} #rightarrow e^{+} #nu","F");
  leg->AddEntry(auxTop, "Top","F");
  leg->AddEntry(auxMJB, "Multijet","F");
  leg->AddEntry(auxWtn, "W^{+} #rightarrow #tau^{+} #nu","F");
  leg->AddEntry(auxZll, "Z #rightarrow e^{+} e^{-}","F");
  leg->AddEntry(auxDib, "Diboson","F");
  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);
  leg->Draw("same");

  p2->cd();
  TH1D * h_ratio = (TH1D*) data->Clone();
  for (int i = 0; i < h_ratio->GetNbinsX(); ++i){

    double rat = 0.0; double r1 = 0.0; double r2 = 0.0;
    if (data->GetBinContent(i+1) != 0){
      rat = hstack->GetBinContent(i+1)/data->GetBinContent(i+1);
      r1 = data->GetBinError(i+1)/data->GetBinContent(i+1);
    }

    if (hstack->GetBinContent(i+1) != 0){
      r2 = hstack->GetBinError(i+1)/hstack->GetBinContent(i+1);
    }

    double err = rat*sqrt(pow(r1,2)+pow(r2,2));

    cout << rat << endl;

    h_ratio->SetBinContent(i+1, rat);
    h_ratio->SetBinError(i+1, err);
  }

  h_ratio->GetXaxis()->SetTitle(xTitle);
  h_ratio->GetYaxis()->SetTitle("MC / Data");

  h_ratio->GetXaxis()->SetTitleSize(0.11); h_ratio->GetXaxis()->SetTitleOffset(1.2);
  h_ratio->GetXaxis()->SetLabelSize(0.09); h_ratio->GetXaxis()->SetLabelOffset(0.02);

  h_ratio->GetYaxis()->CenterTitle(); h_ratio->GetYaxis()->SetNdivisions(505);
  h_ratio->GetYaxis()->SetTitleSize(0.11); h_ratio->GetYaxis()->SetTitleOffset(0.6);

  h_ratio->GetYaxis()->SetLabelSize(0.09);
  h_ratio->GetYaxis()->SetRangeUser(0.85, 1.15);

  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);
  
  if (name.Contains("Pt") || name.Contains("met")) xMin = 20000;
  if (name.Contains("mT")) xMin = 40000;
  if (!name.Contains("Eta") ) xMax = 100000;

  TLine * l1 = new TLine(xMin, 1.0, xMax, 1.0);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  h_ratio->Draw("pesame");
}


vector <string>  identifyBackgrounds(string list ){

cout << "input file: " << list << endl;

vector <string> listBG = getListofFiles(list.c_str());

std::string token;
vector <string> tokens;
vector <string> mcIDs;
vector <string> bgIDs;

ParamsMC* m_mcpar;

m_mcpar = new ParamsMC("../../Processing/Utils/list_data.txt");

  for (int bg = 0; bg < listBG.size(); bg++) {
     cout << listBG[bg] << endl;
     istringstream iss(listBG[bg]);
     tokens.clear();
    while (std::getline(iss, token, '.')) {
      if (!token.empty())  {
        tokens.push_back(token);
        }
      }
      mcIDs.push_back(tokens[1]);

  }

for (int i = 0; i < mcIDs.size(); i++ ) {
  bgIDs.push_back(m_mcpar->getProcessTypeByMCID(atoi(mcIDs[i].c_str())));
  cout << mcIDs[i] << " "  << bgIDs[i] <<endl;
}

return bgIDs;

}

TH1D * scaleXaxis(TH1D * hist0){

  int nBins = hist0->GetNbinsX();
  double xMin = hist0->GetXaxis()->GetBinLowEdge(1);
  double xMax = hist0->GetXaxis()->GetBinUpEdge(nBins)*1000;

  TH1D * hist = new TH1D(hist0->GetName(), hist0->GetTitle(), nBins, xMin, xMax);
  for (int k = 0; k < nBins; ++k){
    hist->SetBinContent(k+1, hist0->GetBinContent(k+1));
    hist->SetBinError(k+1, hist0->GetBinError(k+1));
  }

  return hist;
}

TH1D * addHistos(vector<TH1D*> histos, TString name){
  TH1D * h_sum = (TH1D*) histos[0]->Clone();
  for (int i = 1; i < histos.size(); ++i) h_sum->Add(histos[i]);
  h_sum->SetNameTitle(name, name);

  return h_sum;
}

void makeUnfoldedPlot(TCanvas * c, TH1D * mc_Signal, TH1D* error, TH1D * data, TString name, string channel, int sqrts) {
  c->cd();


  TString dataLegend;
  TString signalLegend;
  TString luminosity;
  if (sqrts == 13) {
    dataLegend = "Data17+Data18, unfolded";
    luminosity = "#sqrt{s} = 13TeV, 339.8 pb^{-1}";
  }
  else {
    dataLegend = "Data17, unfolded";
    luminosity = "#sqrt{s} = 5.02TeV, 258.4 pb^{-1}";

  }


  if (channel.find("minus") != std::string::npos) {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{-} #rightarrow e^{-} #nu";
    else signalLegend = "W^{-} #rightarrow #mu^{-} #nu"; 
  }
  else {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{+} #rightarrow e^{+} #nu";
    else signalLegend = "W^{+} #rightarrow #mu^{+} #nu";
  }


  double xmax = 115;
  double ymax = 4E6;
  double fraction = 0.18;
  TPad* p1 = new TPad("pad1","pad1", 0.0, 2*fraction, 1.0, 1.0);
  TPad* p2 = new TPad("pad2","pad2", 0.0, 0.0, 1.0, 2*fraction);
  p1->Draw("9");
  p2->Draw("9");

  p1->SetTopMargin(0.05); p1->SetBottomMargin(0.02); p1->SetLeftMargin(0.15);
  p2->SetTopMargin(0.00); p2->SetBottomMargin(0.28); p2->SetLeftMargin(0.15);

  p1->cd();

  TString xTitle;
  if (name.Contains("elPt")) xTitle = "Electron p_{T} [GeV]";
  if (name.Contains("elEta")) xTitle = "Electron #eta";
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [GeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [GeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [GeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [GeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [GeV]";
  //if (name == "WpT_Reco_cut7") xTitle = "u_{T} [GeV]";
  if (name == "WpT_Reco_cut7") xTitle = "p^{truth}_{T} [GeV]";

  if (name.Contains("elPt")) data->GetXaxis()->SetRangeUser(20, 100);
  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20,100);
  if (name.Contains("mT")) data->GetXaxis()->SetRangeUser(40,200);
  if (name.Contains("WpT_Reco_cut7")) data->GetXaxis()->SetRangeUser(0,xmax);
  if (name.Contains("WpT_Reco_cut7")) data->GetYaxis()->SetRangeUser(1,ymax);
  data->GetXaxis()->SetRangeUser(0,xmax);
  if (name.Contains("elPt")) data->GetYaxis()->SetRangeUser(70, 4E5);




  double yMax = data->GetMaximum();

  data->GetYaxis()->SetTitle("Log(Events)");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  mc_Signal->SetLineColor(2);

  data->Draw("pe");
  mc_Signal->Draw("histsame");

  if (name.Contains("elPt")) p1->SetLogy();
  if (name.Contains("met")) p1->SetLogy();
  if (name.Contains("mT")) p1->SetLogy();
  if (name.Contains("recopT")) p1->SetLogy();
  if (name == "SET_cut7") p1->SetLogy();
  if (name == "SETUE_cut7") p1->SetLogy();
  if (name == "WpT_Reco_cut7") p1->SetLogy();

  data->Draw("sameaxis");

  TH1D * auxWen = new TH1D("auxWen","auxWen",100,0,100);


  auxWen->SetFillColor(2);


  TLegend * leg = new TLegend(0.60, 0.55, 0.85, 0.95);
  if (name.Contains("elEta")) leg = new TLegend(0.44, 0.20, 0.69, 0.56);
  if (sqrts == 13) {
    leg = new TLegend(0.60, 0.15, 0.85, 0.51);

  TLatex sq ;
  sq.SetTextColor(1) ;
  sq.SetTextSize(0.06) ;
  sq.DrawLatex(20, ymax/1000, luminosity);

}




  leg->SetTextFont(42);
  leg->SetTextSize(0.05);
  leg->AddEntry(data, dataLegend,"LP");
  leg->AddEntry(auxWen, signalLegend,"F");
  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);
  leg->Draw("same");

  TLatex ATLAS ;
  ATLAS.SetTextColor(1) ;
  ATLAS.SetTextSize(0.07) ;
  ATLAS.DrawLatex(20, ymax/4, "ATLAS Internal");

 TLatex chan;
  chan.SetTextColor(1) ;
  chan.SetTextSize(0.06) ;
  chan.DrawLatex(20, ymax/12, signalLegend);


  if (sqrts != 13) {

  TLatex sq ;
  sq.SetTextColor(1) ;
  sq.SetTextSize(0.06) ;
  sq.DrawLatex(20, ymax/45, luminosity);

}
 


  p2->cd();
TH1D * h_ratio = (TH1D*) data->Clone();
  for (int i = 0; i < h_ratio->GetNbinsX(); ++i){

    double rat = 0.0; double r1 = 0.0; double r2 = 0.0;
    if (data->GetBinContent(i+1) != 0){
      r1 = data->GetBinError(i+1)/data->GetBinContent(i+1);
    }

    if (mc_Signal->GetBinContent(i+1) != 0){
      r2 = mc_Signal->GetBinError(i+1)/mc_Signal->GetBinContent(i+1);
      rat = data->GetBinContent(i+1)/mc_Signal->GetBinContent(i+1);

    }

    double err = rat*sqrt(pow(r1,2)+pow(r2,2));

    cout << rat << endl;

    h_ratio->SetBinContent(i+1, rat);
    h_ratio->SetBinError(i+1, err);
  }

  h_ratio->GetXaxis()->SetTitle(xTitle);
  h_ratio->GetYaxis()->SetTitle("Data/MC");

  h_ratio->GetXaxis()->SetTitleSize(0.11); h_ratio->GetXaxis()->SetTitleOffset(1.2);
  h_ratio->GetXaxis()->SetLabelSize(0.09); h_ratio->GetXaxis()->SetLabelOffset(0.02);

  h_ratio->GetYaxis()->CenterTitle(); h_ratio->GetYaxis()->SetNdivisions(505);
  h_ratio->GetYaxis()->SetTitleSize(0.11); h_ratio->GetYaxis()->SetTitleOffset(0.6);

  h_ratio->GetYaxis()->SetLabelSize(0.09);
  h_ratio->GetYaxis()->SetRangeUser(0.90, 1.1);
  //h_ratio->SetMarkerSize(0.01);
  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);

  if (name.Contains("elPt") || name.Contains("met")) xMin = 20;
  if (name.Contains("mT")) xMin = 40;


  TLine * l1 = new TLine(0, 1.05, xmax, 1.05);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  TLine * l2 = new TLine(0, .95, xmax, .95);
  l2->SetLineStyle(2);
  l2->SetLineWidth(2);
  l2->Draw("same");
 
  error->SetFillColor(20);
  error->SetLineColor(0);
  error->SetLineStyle(10);
  error->SetMarkerSize(0);
  error->SetLineColor(0);
  error->SetLineWidth(1);

  error->Draw("same,L, e2, LF2");
  //error->Draw("hist L e2 same");





  h_ratio->Draw("pesame");
}





void makeData_BGPlot(TCanvas * c, TH1D * mc_Signal, TH1D * mc_Background, TH1D* error, TH1D * data, TString name, string channel, int sqrts) {
  c->cd();


  TString dataLegend;
  TString signalLegend;
  TString luminosity;
  if (sqrts == 13) {
    dataLegend = "Data17+Data18, low #mu";
    luminosity = "#sqrt{s} = 13TeV, 339.8 pb^{-1}";
  }
  else {
    dataLegend = "Data17, low #mu";
    luminosity = "#sqrt{s} = 5.02TeV, 258.4 pb^{-1}";

  }


  if (channel.find("minus") != std::string::npos) {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{-} #rightarrow e^{-} #nu";
    else signalLegend = "W^{-} #rightarrow #mu^{-} #nu"; 
  }
  else {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{+} #rightarrow e^{+} #nu";
    else signalLegend = "W^{+} #rightarrow #mu^{+} #nu";
  }

  data->Add(mc_Background,-1);

  double xmax = 100;
  double ymax = 4E6;
  double fraction = 0.18;
  TPad* p1 = new TPad("pad1","pad1", 0.0, 2*fraction, 1.0, 1.0);
  TPad* p2 = new TPad("pad2","pad2", 0.0, 0.0, 1.0, 2*fraction);
  p1->Draw("9");
  p2->Draw("9");

  p1->SetTopMargin(0.05); p1->SetBottomMargin(0.02); p1->SetLeftMargin(0.15);
  p2->SetTopMargin(0.00); p2->SetBottomMargin(0.28); p2->SetLeftMargin(0.15);

  p1->cd();

  TString xTitle;
  if (name.Contains("elPt")) xTitle = "Electron p_{T} [GeV]";
  if (name.Contains("muPt")) xTitle = "Muon p_{T} [GeV]";
  if (name.Contains("elEta")) xTitle = "Electron #eta";
  if (name.Contains("muEta")) xTitle = "Muon #eta";
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [GeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [GeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [GeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [GeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [GeV]";
  if (name == "WpT_Reco_cut7") xTitle = "u_{T} [GeV]";

  if (name.Contains("elPt")) data->GetXaxis()->SetRangeUser(20000, 100000);
  if (name.Contains("muPt")) data->GetXaxis()->SetRangeUser(20000, 100000);

//  if (name.Contains("Eta")) data->GetYaxis()->SetRangeUser(0, 100000);


  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20000,100000);
  if (name.Contains("mT")) data->GetXaxis()->SetRangeUser(40000,200000);
  if (name.Contains("WpT_Reco_cut7")) data->GetXaxis()->SetRangeUser(0,xmax);
  if (name.Contains("WpT_Reco_cut7")) data->GetYaxis()->SetRangeUser(1,ymax);

  if (name.Contains("elPt")) data->GetYaxis()->SetRangeUser(70, 4E5);




  double yMax = data->GetMaximum();

  data->GetYaxis()->SetTitle("Log(Events)");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  mc_Signal->SetLineColor(2);

  data->Draw("pe");
  mc_Signal->Draw("histsame");

//  if (name.Contains("elPt")) p1->SetLogy();
  if (name.Contains("met")) p1->SetLogy();
  if (name.Contains("mT")) p1->SetLogy();
  if (name.Contains("recopT")) p1->SetLogy();
  if (name == "SET_cut7") p1->SetLogy();
  if (name == "SETUE_cut7") p1->SetLogy();
  if (name == "WpT_Reco_cut7") p1->SetLogy();

  data->Draw("sameaxis");

  TH1D * auxWen = new TH1D("auxWen","auxWen",100,0,100);
  TH1D * auxWtn = new TH1D("auxWtn","auxWtn",100,0,100);
  TH1D * auxZll = new TH1D("auxZll","auxZll",100,0,100);
  TH1D * auxDib = new TH1D("auxDib","auxDib",100,0,100);
  TH1D * auxTop = new TH1D("auxTop","auxTop",100,0,100);
  TH1D * auxMJB = new TH1D("auxMJB","auxMJB",100,0,100);

  auxWen->SetFillColor(2);


  TLegend * leg = new TLegend(0.60, 0.55, 0.85, 0.90);
  if (name.Contains("elEta")) leg = new TLegend(0.44, 0.20, 0.69, 0.56);

  leg->SetTextFont(42);
  leg->SetTextSize(0.05);
  leg->AddEntry(data, dataLegend,"LP");
  leg->AddEntry(auxWen, signalLegend,"F");
  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);
  leg->Draw("same");

  TLatex ATLAS ;
  ATLAS.SetTextColor(1) ;
  ATLAS.SetTextSize(0.07) ;
  ATLAS.DrawLatex(20, ymax/4, "ATLAS Internal");

 TLatex chan;
  chan.SetTextColor(1) ;
  chan.SetTextSize(0.06) ;
  chan.DrawLatex(20, ymax/12, signalLegend);


  TLatex sq ;
  sq.SetTextColor(1) ;
  sq.SetTextSize(0.06) ;
  sq.DrawLatex(20, ymax/45, luminosity);


 


  p2->cd();
TH1D * h_ratio = (TH1D*) data->Clone();
  for (int i = 0; i < h_ratio->GetNbinsX(); ++i){

    double rat = 0.0; double r1 = 0.0; double r2 = 0.0;
    if (data->GetBinContent(i+1) != 0){
      r1 = data->GetBinError(i+1)/data->GetBinContent(i+1);
    }

    if (mc_Signal->GetBinContent(i+1) != 0){
      r2 = mc_Signal->GetBinError(i+1)/mc_Signal->GetBinContent(i+1);
      rat = data->GetBinContent(i+1)/mc_Signal->GetBinContent(i+1);

    }

    double err = rat*sqrt(pow(r1,2)+pow(r2,2));

    cout << rat << endl;

    h_ratio->SetBinContent(i+1, rat);
    h_ratio->SetBinError(i+1, err);
  }

  h_ratio->GetXaxis()->SetTitle(xTitle);
  h_ratio->GetYaxis()->SetTitle("Data/MC");

  h_ratio->GetXaxis()->SetTitleSize(0.11); h_ratio->GetXaxis()->SetTitleOffset(1.2);
  h_ratio->GetXaxis()->SetLabelSize(0.09); h_ratio->GetXaxis()->SetLabelOffset(0.02);

  h_ratio->GetYaxis()->CenterTitle(); h_ratio->GetYaxis()->SetNdivisions(505);
  h_ratio->GetYaxis()->SetTitleSize(0.11); h_ratio->GetYaxis()->SetTitleOffset(0.6);

  h_ratio->GetYaxis()->SetLabelSize(0.09);
  h_ratio->GetYaxis()->SetRangeUser(0.90, 1.1);
  //h_ratio->SetMarkerSize(0.01);
  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);

  if (name.Contains("elPt") || name.Contains("met")) xMin = 20000;
  if (name.Contains("mT")) xMin = 40;


  TLine * l1 = new TLine(0, 1.05, 100, 1.05);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  TLine * l2 = new TLine(0, .95, 100, .95);
  l2->SetLineStyle(2);
  l2->SetLineWidth(2);
  l2->Draw("same");
 
  error->SetFillColor(20);
  error->SetLineColor(0);
  error->SetLineStyle(10);
  error->SetMarkerSize(0);
  error->SetLineColor(0);
  error->SetLineWidth(1);

  error->Draw("same,L, e2, LF2");
  //error->Draw("hist L e2 same");





  h_ratio->Draw("pesame");
}




void makePlot(TCanvas * c, THStack * stack, TH1D * hstack, TH1D* error, TH1D * data, TString name, string channel, int sqrts) {




  c->cd();


  TString dataLegend;
  TString signalLegend;
  TString luminosity;
  if (sqrts == 13) {
    dataLegend = "Data17+Data18, low #mu";
    luminosity = "#sqrt{s} = 13TeV, 339.8 pb^{-1}";
  }
  else {
    dataLegend = "Data17, low #mu";
    luminosity = "#sqrt{s} = 5.02TeV, 258.4 pb^{-1}";

  }


  if (channel.find("minus") != std::string::npos) {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{-} #rightarrow e^{-} #nu";
    else signalLegend = "W^{-} #rightarrow #mu^{-} #nu"; 
  }
  else {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{+} #rightarrow e^{+} #nu";
    else signalLegend = "W^{+} #rightarrow #mu^{+} #nu";
  }


  double xmin = 0;
  double xmax = 100000;
  double ymin = 0;
  double ymax = 4E6;
  double textShift = 5000;

  double fraction = 0.18;
  TPad* p1 = new TPad("pad1","pad1", 0.0, 2*fraction, 1.0, 1.0);
  TPad* p2 = new TPad("pad2","pad2", 0.0, 0.0, 1.0, 2*fraction);
  p1->Draw("9");
  p2->Draw("9");

  p1->SetTopMargin(0.05); p1->SetBottomMargin(0.02); p1->SetLeftMargin(0.15);
  p2->SetTopMargin(0.00); p2->SetBottomMargin(0.28); p2->SetLeftMargin(0.15);
  p1->cd();

 TString xTitle;
  if (name.Contains("elPt")) xTitle = "Electron p_{T} [MeV]";
  if (name.Contains("elEta")) xTitle = "Electron #eta";
  if (name.Contains("muPt")) xTitle = "Muon p_{T} [MeV]";
  if (name.Contains("muEta")) xTitle = "Muon #eta";
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [MeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [MeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [MeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [MeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [MeV]";
  if (name == "WpT_Reco_cut7") xTitle = "u_{T} [GeV]";

  if (name.Contains("Pt")) xmin = 20000;
  if (name.Contains("Eta")) {xmin = -3; xmax = 3; ymax = 1.4*data->GetMaximum(); textShift = 0.5;}

  if (name.Contains("met")) xmin = 20000;
  if (name.Contains("mT")) {xmin = 40000; xmax = 200000;}
  if (name.Contains("SET")) {xmin = 0; xmax = 500000;}
  if (name.Contains("SETUE")) {xmin = 0; xmax = 500000;}

  if(name == "WpT_Reco_cut7") {xmax = 100; textShift = 5;}



//  if (name.Contains("Pt")) data->GetYaxis()->SetRangeUser(70, 4E6);



  data->GetXaxis()->SetRangeUser(xmin, xmax);
  data->GetYaxis()->SetRangeUser(10, ymax);

  data->GetYaxis()->SetTitle("Log(Events)");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  data->Draw("pe");
  stack->Draw("histsame");


  if (name.Contains("Pt")) p1->SetLogy();
  if (name.Contains("met")) p1->SetLogy();
  if (name.Contains("mT")) p1->SetLogy();
  if (name.Contains("recopT")) p1->SetLogy();
  if (name == "SET_cut7") p1->SetLogy();
  if (name == "SETUE_cut7") p1->SetLogy();
  if (name == "WpT_Reco_cut7") p1->SetLogy();

  data->Draw("sameaxis");

  TH1D * auxWen = new TH1D("auxWen","auxWen",100,0,100);
  TH1D * auxWtn = new TH1D("auxWtn","auxWtn",100,0,100);
  TH1D * auxZll = new TH1D("auxZll","auxZll",100,0,100);
  TH1D * auxDib = new TH1D("auxDib","auxDib",100,0,100);
  TH1D * auxTop = new TH1D("auxTop","auxTop",100,0,100);
  TH1D * auxMJB = new TH1D("auxMJB","auxMJB",100,0,100);

  auxWen->SetFillColor(0);
  auxWtn->SetFillColor(kRed);
  auxZll->SetFillColor(kGreen+3);
  auxDib->SetFillColor(kBlue);
  auxTop->SetFillColor(kOrange);
  auxMJB->SetFillColor(kViolet+4);

  TLegend * leg = new TLegend(0.60, 0.55, 0.85, 0.90);
  if (name.Contains("Eta")) leg = new TLegend(0.44, 0.17, 0.69, 0.56);

  leg->SetTextFont(42);
  leg->SetTextSize(0.05);
  leg->AddEntry(data, dataLegend,"LP");
  leg->AddEntry(auxWen, signalLegend,"F");
  leg->AddEntry(auxTop, "Top","F");
  leg->AddEntry(auxMJB, "Multijet","F");
  leg->AddEntry(auxWtn, "W^{#pm} #rightarrow l^{#pm} #nu, BG","F");
  leg->AddEntry(auxZll, "Z #rightarrow l^{+} l^{-}","F");
  leg->AddEntry(auxDib, "Diboson","F");
  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);
  leg->Draw("same");


  TLatex ATLAS ;
  ATLAS.SetTextColor(1) ;
  ATLAS.SetTextSize(0.07) ;
   TLatex chan;
  chan.SetTextColor(1) ;
  chan.SetTextSize(0.06) ;
   TLatex sq ;
  sq.SetTextColor(1) ;
  sq.SetTextSize(0.06) ;

   if (name.Contains("Eta")) {
  ATLAS.DrawLatex(xmin+textShift, ymax/1.15, "ATLAS Internal");
  chan.DrawLatex(xmin+textShift, ymax/1.35, signalLegend);
  sq.DrawLatex(0.6, ymax/1.15, luminosity);
  }
  else {
  ATLAS.DrawLatex(xmin+textShift, ymax/4, "ATLAS Internal");
  chan.DrawLatex(xmin+textShift, ymax/12, signalLegend);
  sq.DrawLatex(xmin+textShift, ymax/45, luminosity);
  }
 


  p2->cd();
  TH1D * h_ratio = (TH1D*) data->Clone();
  for (int i = 0; i < h_ratio->GetNbinsX(); ++i){

    double rat = 0.0; double r1 = 0.0; double r2 = 0.0;
    if (data->GetBinContent(i+1) != 0){
      r1 = data->GetBinError(i+1)/data->GetBinContent(i+1);
    }

    if (hstack->GetBinContent(i+1) != 0){
      r2 = hstack->GetBinError(i+1)/hstack->GetBinContent(i+1);
      rat = data->GetBinContent(i+1)/hstack->GetBinContent(i+1);

    }

    double err = rat*sqrt(pow(r1,2)+pow(r2,2));

    cout << rat << endl;

    h_ratio->SetBinContent(i+1, rat);
    h_ratio->SetBinError(i+1, err);
  }

  h_ratio->GetXaxis()->SetTitle(xTitle);
  h_ratio->GetYaxis()->SetTitle("Data/MC");

  h_ratio->GetXaxis()->SetTitleSize(0.11); h_ratio->GetXaxis()->SetTitleOffset(1.2);
  h_ratio->GetXaxis()->SetLabelSize(0.09); h_ratio->GetXaxis()->SetLabelOffset(0.02);

  h_ratio->GetYaxis()->CenterTitle(); h_ratio->GetYaxis()->SetNdivisions(505);
  h_ratio->GetYaxis()->SetTitleSize(0.11); h_ratio->GetYaxis()->SetTitleOffset(0.6);

  h_ratio->GetYaxis()->SetLabelSize(0.09);
  h_ratio->GetYaxis()->SetRangeUser(0.90, 1.1);
  //h_ratio->SetMarkerSize(0.01);
  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);

  if (name.Contains("elPt") || name.Contains("met")) xMin = 20000;
  if (name.Contains("mT")) xMin = 40000;


  TLine * l1 = new TLine(xmin, 1.05, xmax, 1.05);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  TLine * l2 = new TLine(xmin, .95, xmax, .95);
  l2->SetLineStyle(2);
  l2->SetLineWidth(2);
  l2->Draw("same");
 
  error->SetFillColor(20);
  error->SetLineColor(0);
  error->SetLineStyle(10);
  error->SetMarkerSize(0);
  error->SetLineColor(0);
  error->SetLineWidth(1);

  error->Draw("same,L, e2, LF2");
  //error->Draw("hist L e2 same");


  h_ratio->Draw("pesame");
}

void plot_WpT(string channel, int sqrts, string hName ){

string pathToSampleDir = getPathToSampleDir ( channel,  sqrts);



string mcFileName = getFileName (channel, sqrts);
string mjFileName = getMJFileName (channel, sqrts);


cout <<  Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(),channel.c_str(), sqrts,mcFileName.c_str())  << endl;

TFile* mcSignalFile = TFile::Open (Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(),channel.c_str(), sqrts, mcFileName.c_str()) );

//TString mcSignalDirPath = Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190321_fballi_pTWvariations/pTWanalysis_ptw%s_MC_%iTeV/Nominal/", channel.c_str(), sqrts, mcFileName.c_str());
TString mcBGDirPath =  Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Normalization/",pathToSampleDir.c_str(),channel.c_str(), sqrts);
TString dataDirPath =  Form("%s/pTWanalysis_ptw%s_DATA_%iTeV/Nominal/",pathToSampleDir.c_str(),channel.c_str(), sqrts);
//TString mJetDirPath = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/MultiJet/";

string listBG = Form ("Lists_BG/listBG_w%s_%iTeV.txt", channel.c_str(), sqrts);

vector <string> vector_BG = getListofFiles(listBG.c_str());

vector <string> id_BG = identifyBackgrounds(listBG.c_str());

TString inFileDir = Form ("W%sSelection/",channel.c_str());


  

  vector <TFile*> files_wlnu;
  vector <TFile*> files_diboson;
  vector <TFile*> files_top;
  vector <TFile*> files_zll;

  TFile * curFile;

  for (int bg = 0; bg < vector_BG.size(); bg++){   
   curFile = TFile::Open(mcBGDirPath+(vector_BG[bg]).c_str());
    if (id_BG[bg] == "WZ" || id_BG[bg] == "WW" || id_BG[bg] == "ZZ") files_diboson.push_back(curFile );
      else if  (id_BG[bg] == "Wplusmunu" || id_BG[bg] == "Wplustaunu" || id_BG[bg] == "Wminusenu" ||  id_BG[bg] == "Wminusmunu" ||  id_BG[bg] == "Wminustaunu" || id_BG[bg] == "Wplusenu") files_wlnu.push_back(curFile);
      else if  (id_BG[bg] == "Wtop" || id_BG[bg] == "ttbar" || id_BG[bg] == "singletop" ) files_top.push_back(curFile);
      else if  (id_BG[bg] == "Zee" || id_BG[bg] == "Ztautau" || id_BG[bg] == "Zmumu" ) files_zll.push_back(curFile);
  }



  
  cout << "mjFileName: " << mjFileName << endl;
  TFile * file_mjb = TFile::Open(mjFileName.c_str());




  vector<TString> plotNames; plotNames.clear();
  plotNames.push_back(hName);


  for (int iPlot = 0; iPlot < plotNames.size(); ++iPlot){

    vector<TH1D*> histosData; histosData.clear();
    TFile * file_d17 = TFile::Open(dataDirPath+Form ("data17_WZ_lowMu_%iTeV.root", sqrts));
    TH1D * h_d17 = (TH1D*) file_d17->Get(inFileDir+plotNames[iPlot]); histosData.push_back(h_d17);
  
    TFile * file_d18; 
    TH1D * h_d18;
    if (sqrts == 13 ) {
    file_d18 = TFile::Open(dataDirPath+Form ("data18_WZ_lowMu_%iTeV.root", sqrts));
    h_d18 = (TH1D*) file_d18->Get(inFileDir+plotNames[iPlot]); histosData.push_back(h_d18);
    }

    TH1D * h_Wen = (TH1D*) mcSignalFile->Get(inFileDir+plotNames[iPlot]);
    

    double totalBG = 0;

    double wBG = 0;
    double zllBG = 0;
    double topBG = 0;
    double dibBG = 0;



    vector<TH1D*> histosWlnu; histosWlnu.clear();
    cout << "files_wlnu.size(): " << files_wlnu.size()<<endl;


    for (int i = 0; i < files_wlnu.size(); i++) {
      histosWlnu.push_back((TH1D*) files_wlnu[i]->Get(inFileDir+plotNames[iPlot]) );
  //    cout << "histosWlnu integral " << i << " integral bg: " <<histosWlnu[i]->Integral() <<  " integral data: " << h_d17->Integral()<< " ratio: " <<histosWlnu[i]->Integral()/(h_d17->Integral()+h_d18->Integral())<<endl;
  //    wBG += histosWlnu[i]->Integral()/(h_d17->Integral()+h_d18->Integral());

      cout << "histosWlnu.size(): " << histosWlnu.size()<<endl;
    }
    cout << "wBG: " << wBG << endl;

    totalBG+=wBG;


    vector<TH1D*> histosZll; histosZll.clear();
    cout << "files_zll.size(): " << files_zll.size()<<endl;
    for (int i = 0; i < files_zll.size(); i++) {
      histosZll.push_back((TH1D*) files_zll[i]->Get(inFileDir+plotNames[iPlot]) );
 //     cout << "histosZll integral " << i << " integral bg: " <<histosZll[i]->Integral() <<  " integral data: " << h_d17->Integral()<< " ratio: " <<histosZll[i]->Integral()/(h_d17->Integral()+h_d18->Integral())<<endl;
  //    zllBG += histosZll[i]->Integral()/(h_d17->Integral()+h_d18->Integral());
//      cout << "histosZll integral " << i << histosZll[i]->Integral()/(h_d17->Integral()+h_d18->Integral())<<endl;
      cout << "histosZll.size(): " << histosZll.size()<<endl;
    }


    cout << "zllBG: " << zllBG << endl;

    totalBG+=zllBG;

    
    vector<TH1D*> histosDib; histosDib.clear();
    cout << "files_diboson.size(): " << files_diboson.size()<<endl;
    for (int i = 0; i < files_diboson.size(); i++) {
      histosDib.push_back((TH1D*) files_diboson[i]->Get(inFileDir+plotNames[iPlot]) );
   //   cout << "histosDib integral " << i << " integral bg: " <<histosDib[i]->Integral() <<  " integral data: " << h_d17->Integral()<< " ratio: " <<histosDib[i]->Integral()/(h_d17->Integral()+h_d18->Integral())<<endl;
     // dibBG += histosDib[i]->Integral()/(h_d17->Integral()+h_d18->Integral());

     // cout << "histosDib integral " << i << histosDib[i]->Integral()/(h_d17->Integral()+h_d18->Integral())<<endl;
      cout << "histosDib.size(): " << histosDib.size()<<endl;

    }


    cout << "dibBG: " << dibBG << endl;

    totalBG+=dibBG;


    vector<TH1D*> histosTop; histosTop.clear();
    cout << "files_top.size(): " << files_top.size()<<endl;
    for (int i = 0; i < files_top.size(); i++) {
      histosTop.push_back((TH1D*) files_top[i]->Get(inFileDir+plotNames[iPlot]) );
      cout << "histosTop integral " << i << " integral bg: " <<histosTop[i]->Integral() <<  " integral data: " << h_d17->Integral()<< " ratio: " << histosTop[i]->Integral()/(h_d17->Integral())<<endl;
 //     topBG += histosTop[i]->Integral()/(h_d17->Integral()+h_d18->Integral());
      cout << "histosTop integral " << i << histosTop[i]->Integral()/(h_d17->Integral())<<endl;
      cout << "histosTop name: " << i << histosTop[i]->GetName()<<endl;
      cout << "histosTop.size(): " << histosTop.size()<<endl;


    }

    cout << "topBG: " << topBG << endl;

    totalBG+=topBG;

    TString mjName;
    if (plotNames[iPlot] == "elPt_cut7") mjName = "elPt";
    if (plotNames[iPlot] == "muPt_cut7") mjName = "muPt";
    if (plotNames[iPlot] == "elEta_cut7") mjName = "elEta";
    if (plotNames[iPlot] == "muEta_cut7") mjName = "muEta";
    if (plotNames[iPlot] == "met_cut7") mjName = "met";
    if (plotNames[iPlot] == "mT_cut7") mjName = "mT";
    if (plotNames[iPlot] == "recopT_cut7") mjName = "boson_pT";
    if (plotNames[iPlot] == "SET_cut7") mjName = "SET";
    if (plotNames[iPlot] == "SETUE_cut7") mjName = "SETUE";
    if (plotNames[iPlot] == "WpT_Reco_cut7") mjName = "WpT_Reco_cut7";

    TH1D * h_mjb; TH1D * h_mjb0;
    if(file_mjb) cout << "the mj file is here" << endl;
    h_mjb0 = (TH1D*) file_mjb->Get("hist/"+mjName);
    h_mjb = (TH1D*) h_mjb0->Clone();
   // if (mjName == "elPt" || mjName == "met" || mjName == "mT") h_mjb = scaleXaxis(h_mjb0);
   if (mjName == "SET" || mjName == "SETUE" )  h_mjb = scaleXaxis(h_mjb0);


    cout << "h_mjb integral: " << h_mjb->Integral()<< endl;
    cout << "h_mjb bins: " << h_mjb->GetNbinsX()<< endl;
    cout << "h_mjb xmax: " << h_mjb->GetXaxis()->GetXmax()<< endl;

  //  totalBG+=h_mjb->Integral()/(h_d17->Integral()+h_d18->Integral());
    cout << "totalBG: " << totalBG << endl;

    TH1D * h_Zll = addHistos(histosZll, "Zll_"+plotNames[iPlot]);
    cout << "h_Zll integral: " << h_Zll->Integral()<< endl;
    cout << "h_Zll bins: " << h_Zll->GetNbinsX()<< endl;
    cout << "h_Zll xmax: " << h_Zll->GetXaxis()->GetXmax()<< endl;

    TH1D * h_data = addHistos(histosData, "data_"+plotNames[iPlot]);
    cout << "h_data integral: " << h_data->Integral()<< endl;


    TH1D * h_dib = addHistos(histosDib, "dib_"+plotNames[iPlot]);
    cout << "h_dib integral: " << h_dib->Integral()<< endl;

    TH1D * h_top = addHistos(histosTop, "top_"+plotNames[iPlot]);
        cout << "h_top integral: " << h_top->Integral()<< endl;

    TH1D * h_Wlnu = addHistos(histosWlnu, "Wlnu_"+plotNames[iPlot]);
            cout << "h_Wlnu integral: " << h_Wlnu->Integral()<< endl;



    h_Wen->SetFillColor(0);
    h_Wlnu->SetFillColor(kRed);
    h_Zll->SetFillColor(kGreen+3);
    h_dib->SetFillColor(kBlue);
    h_top->SetFillColor(kOrange);
    h_mjb->SetFillColor(kViolet+4);

/*
  int binning = 1;
    h_data->Rebin(binning);
    h_Wen->Rebin(binning);
    h_Wlnu->Rebin(binning);
    h_Zll->Rebin(binning);
    h_dib->Rebin(binning);
    h_top->Rebin(binning);
    h_mjb->Rebin(binning);
*/
/*

    double  binW =    h_data->GetBinWidth(1);
    for (int bin = 1; bin <= h_data->GetNbinsX(); bin++ ) {
    h_data->SetBinContent(bin, h_data->GetBinContent(bin) / h_data->GetBinWidth(bin)* binW);
    h_Wen->SetBinContent(bin, h_Wen->GetBinContent(bin) /h_Wen->GetBinWidth(bin)* binW);
    h_Wlnu->SetBinContent(bin, h_Wlnu->GetBinContent(bin) / h_Wlnu->GetBinWidth(bin)*binW);
    h_Zll->SetBinContent(bin, h_Zll->GetBinContent(bin) / h_Zll->GetBinWidth(bin)* binW);
    h_dib->SetBinContent(bin, h_dib->GetBinContent(bin) /  h_dib->GetBinWidth(bin)* binW);
    h_top->SetBinContent(bin, h_top->GetBinContent(bin) / h_top->GetBinWidth(bin)* binW);
    h_mjb->SetBinContent(bin, h_mjb->GetBinContent(bin) / h_mjb->GetBinWidth(bin)* binW);
    }
 */

    THStack * stack = new THStack(plotNames[iPlot],plotNames[iPlot]);
    stack->Add(h_dib);
    stack->Add(h_top);

    stack->Add(h_mjb);
    stack->Add(h_Zll); 

    stack->Add(h_Wlnu);
    

    stack->Add(h_Wen);

    TH1D * h_stack = (TH1D*) h_Wen->Clone();
    h_stack->Add(h_mjb);
    h_stack->Add(h_Zll);
    h_stack->Add(h_Wlnu);
    h_stack->Add(h_top);
    h_stack->Add(h_dib);

    TH1D* mc_Signal = (TH1D*) h_Wen->Clone();
   // TH1D* mc_Background = (TH1D*) h_mjb->Clone();
    //mc_Background->Add(h_Zll);
    
    TH1D* mc_Background = (TH1D*) h_Zll->Clone();
    //mc_Background->Add(h_mjb);
    mc_Background->Add(h_Wlnu);
    mc_Background->Add(h_top);
    mc_Background->Add(h_dib);


    if (1) {
      TH1D* h_stack_systerr = (TH1D*) h_stack->Clone();
      TFile* errFile= new TFile (Form("subtr_data1718_WZ_lowMu_W%s_%iTeV_", channel.c_str(), sqrts)+plotNames[iPlot]+".root");
      TH1D* errTot = (TH1D*) errFile->Get("err_Tot");
      TH1D* dataUnfolded = (TH1D*) errFile->Get("unfolded_Data");
      TH1D* mcTruth = (TH1D*) errFile->Get("WpT_Truth_MC");

    //  TH1D* errTot = (TH1D*) errFile->Get("err_recoilDown");
       errTot->Divide(h_stack);
      for (int bin = 0; bin <= h_stack_systerr->GetNbinsX(); bin++) {
        errTot->SetBinError(bin, errTot->GetBinContent(bin));
        errTot->SetBinContent(bin,1);
      //  cout << "bin: " << bin << " stat: " << h_stack->GetBinError(bin) << " syst: " << errTot->GetBinContent(bin) << " total: " << h_stack_systerr->GetBinError(bin) << endl;
        }
      
   

     TCanvas * c = new TCanvas(plotNames[iPlot], plotNames[iPlot], 850, 650); makePlot(c, stack, h_stack, errTot, h_data, plotNames[iPlot], channel, sqrts);
     c->SaveAs(plotNames[iPlot]+Form("_%s_%iTeV_SystErr.pdf",channel.c_str(), sqrts));
    /*
    TCanvas * c1 = new TCanvas(plotNames[iPlot], plotNames[iPlot], 850, 650); 
    makeData_BGPlot(c1, mc_Signal, mc_Background, errTot, h_data, plotNames[iPlot], channel, sqrts);
    c1->SaveAs(plotNames[iPlot]+Form("_%s_%iTeV_Data_BG.pdf",channel.c_str(), sqrts));

    TCanvas * c2 = new TCanvas(plotNames[iPlot], plotNames[iPlot], 850, 650); 
    makeUnfoldedPlot(c2, mcTruth, errTot, dataUnfolded, plotNames[iPlot], channel, sqrts);
    c2->SaveAs(plotNames[iPlot]+Form("_%s_%iTeV_Data_Unfolded.pdf",channel.c_str(), sqrts));
     */
     }




  for (int i = 0; i < files_wlnu.size(); i++) files_wlnu[i]->~TFile();
  for (int i = 0; i < files_diboson.size(); i++) files_diboson[i]->~TFile();
  for (int i = 0; i < files_top.size(); i++) files_top[i]->~TFile();
  for (int i = 0; i < files_zll.size(); i++) files_zll[i]->~TFile();
  mcSignalFile->~TFile();
  file_mjb->~TFile();
  file_d17->~TFile();
  }

}


