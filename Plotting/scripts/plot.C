#include "TFile.h"
#include "TH1D.h"
#include "TString.h"
#include "THStack.h"
#include "TCanvas.h"
#include "TLine.h"
#include "TLegend.h"
#include "TLatex.h"
#include <iostream>
using namespace std;

TH1D * scaleXaxis(TH1D * hist0){

  int nBins = hist0->GetNbinsX();
  double xMin = hist0->GetXaxis()->GetBinLowEdge(1);
  double xMax = hist0->GetXaxis()->GetBinUpEdge(nBins)/1000.;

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

void makePlot(TCanvas * c, THStack * stack, TH1D * hstack, TH1D * data, TString name){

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
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [GeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [GeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [GeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [GeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [GeV]";
  if (name == "uT_cut7") xTitle = "u_{T} [GeV]";

  if (name.Contains("elPt")) data->GetXaxis()->SetRangeUser(20, 100);
  if (name.Contains("met")) data->GetXaxis()->SetRangeUser(20,100);
  if (name.Contains("mT")) data->GetXaxis()->SetRangeUser(40,200);

  if (name.Contains("elPt")) data->GetYaxis()->SetRangeUser(70, 4E5);




  double yMax = data->GetMaximum();

  data->GetYaxis()->SetTitle("Events");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  data->Draw("pe");
  stack->Draw("histsame");

  if (name.Contains("elPt")) p1->SetLogy();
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
  if (name.Contains("elEta")) leg = new TLegend(0.44, 0.20, 0.69, 0.56);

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
  h_ratio->GetYaxis()->SetRangeUser(0.30, 1.70);

  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);

  if (name.Contains("elPt") || name.Contains("met")) xMin = 20;
  if (name.Contains("mT")) xMin = 40;

  TLine * l1 = new TLine(xMin, 1.0, xMax, 1.0);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  h_ratio->Draw("pesame");
}

void plot(){

  TFile * file_d17 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/data17_WZ_lowMu_13TeV_plus.root");
  TFile * file_d18 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/data18_WZ_lowMu_13TeV_plus.root");
  TFile * file_Wen = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu_plus.root");
  TFile * file_Wtn = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.361102.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplustaunu_plus.root");
  TFile * file_Zee = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee_plus.root");
  TFile * file_Ztt = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.361108.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Ztautau_plus.root");
  TFile * file_di4 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.364250.Sherpa_222_NNPDF30NNLO_llll_plus.root");
  TFile * file_di3 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.364253.Sherpa_222_NNPDF30NNLO_lllv_plus.root");
  TFile * file_di2 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.364254.Sherpa_222_NNPDF30NNLO_llvv_plus.root");
  TFile * file_di1 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.364255.Sherpa_222_NNPDF30NNLO_lvvv_plus.root");
  TFile * file_Wt1 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.410013.PowhegPythiaEvtGen_P2012_Wt_inclusive_top_plus.root");
  TFile * file_Wt2 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.410014.PowhegPythiaEvtGen_P2012_Wt_inclusive_antitop_plus.root");
  TFile * file_ttb = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.410470.PhPy8EG_A14_ttbar_hdamp258p75_nonallhad_plus.root");
  TFile * file_tc1 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.410642.PhPy8EG_A14_tchan_lept_top_plus.root");
  TFile * file_tc2 = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/batchFull/rootfiles/electron/mc16_13TeV.410643.PhPy8EG_A14_tchan_lept_antitop_plus.root");
  TFile * file_mjb = TFile::Open("/afs/cern.ch/work/l/llorente/Wmass/HistMaker/Processing/multijet/MJbkg_Wep_13TeV.root");

  vector<TString> plotNames; plotNames.clear();
  plotNames.push_back("elPt_cut7");
  plotNames.push_back("elEta_cut7");
  plotNames.push_back("met_cut7");
  plotNames.push_back("mT_cut7");
  plotNames.push_back("recopT_cut7");
  plotNames.push_back("SET_cut7");
  plotNames.push_back("SETUE_cut7");
  plotNames.push_back("uT_cut7");

  for (int iPlot = 0; iPlot < plotNames.size(); ++iPlot){

    vector<TH1D*> histosData; histosData.clear();
    TH1D * h_d17 = (TH1D*) file_d17->Get("WplusenuEvent/"+plotNames[iPlot]); histosData.push_back(h_d17);
    TH1D * h_d18 = (TH1D*) file_d18->Get("WplusenuEvent/"+plotNames[iPlot]); histosData.push_back(h_d18);

    TH1D * h_Wen = (TH1D*) file_Wen->Get("WplusenuEvent/"+plotNames[iPlot]);
    TH1D * h_Wtn = (TH1D*) file_Wtn->Get("WplusenuEvent/"+plotNames[iPlot]);

    vector<TH1D*> histosZll; histosZll.clear();
    TH1D * h_Zee = (TH1D*) file_Zee->Get("WplusenuEvent/"+plotNames[iPlot]); histosZll.push_back(h_Zee);
    TH1D * h_Ztt = (TH1D*) file_Ztt->Get("WplusenuEvent/"+plotNames[iPlot]); histosZll.push_back(h_Ztt);

    vector<TH1D*> histosDib; histosDib.clear();
    TH1D * h_di4 = (TH1D*) file_di4->Get("WplusenuEvent/"+plotNames[iPlot]); histosDib.push_back(h_di4);
    TH1D * h_di3 = (TH1D*) file_di3->Get("WplusenuEvent/"+plotNames[iPlot]); histosDib.push_back(h_di3);
    TH1D * h_di2 = (TH1D*) file_di2->Get("WplusenuEvent/"+plotNames[iPlot]); histosDib.push_back(h_di2);
    TH1D * h_di1 = (TH1D*) file_di1->Get("WplusenuEvent/"+plotNames[iPlot]); histosDib.push_back(h_di1);

    vector<TH1D*> histosTop; histosTop.clear();
    TH1D * h_Wt1 = (TH1D*) file_Wt1->Get("WplusenuEvent/"+plotNames[iPlot]); histosTop.push_back(h_Wt1);
    TH1D * h_Wt2 = (TH1D*) file_Wt2->Get("WplusenuEvent/"+plotNames[iPlot]); histosTop.push_back(h_Wt2);
    TH1D * h_ttb = (TH1D*) file_ttb->Get("WplusenuEvent/"+plotNames[iPlot]); histosTop.push_back(h_ttb);
    TH1D * h_tc1 = (TH1D*) file_tc1->Get("WplusenuEvent/"+plotNames[iPlot]); histosTop.push_back(h_tc1);
    TH1D * h_tc2 = (TH1D*) file_tc2->Get("WplusenuEvent/"+plotNames[iPlot]); histosTop.push_back(h_tc2);

    TString mjName;
    if (plotNames[iPlot] == "elPt_cut7") mjName = "elPt";
    if (plotNames[iPlot] == "elEta_cut7") mjName = "elEta";
    if (plotNames[iPlot] == "met_cut7") mjName = "met";
    if (plotNames[iPlot] == "mT_cut7") mjName = "mT";
    if (plotNames[iPlot] == "recopT_cut7") mjName = "boson_pT";
    if (plotNames[iPlot] == "SET_cut7") mjName = "SET";
    if (plotNames[iPlot] == "SETUE_cut7") mjName = "SETUE";
    if (plotNames[iPlot] == "uT_cut7") mjName = "uT";

    TH1D * h_mjb0; TH1D * h_mjb;
    h_mjb0 = (TH1D*) file_mjb->Get("hist/"+mjName);
    h_mjb = (TH1D*) h_mjb0->Clone();
    if (mjName == "elPt" || mjName == "met" || mjName == "mT") h_mjb = scaleXaxis(h_mjb0);

    TH1D * h_data = addHistos(histosData, "data_"+plotNames[iPlot]);
    TH1D * h_Zll = addHistos(histosZll, "Zll_"+plotNames[iPlot]);
    TH1D * h_dib = addHistos(histosDib, "dib_"+plotNames[iPlot]);
    TH1D * h_top = addHistos(histosTop, "top_"+plotNames[iPlot]);

    h_Wen->SetFillColor(0);
    h_Wtn->SetFillColor(kRed);
    h_Zll->SetFillColor(kGreen+3);
    h_dib->SetFillColor(kBlue);
    h_top->SetFillColor(kOrange);
    h_mjb->SetFillColor(kViolet+4);

    h_data->Rebin(2);
    h_Wen->Rebin(2);
    h_Wtn->Rebin(2);
    h_Zll->Rebin(2);
    h_dib->Rebin(2);
    h_top->Rebin(2);
    h_mjb->Rebin(2);

    THStack * stack = new THStack(plotNames[iPlot],plotNames[iPlot]);
    stack->Add(h_dib);
    stack->Add(h_Zll); 
    stack->Add(h_Wtn);
    stack->Add(h_mjb);
    stack->Add(h_top);
    stack->Add(h_Wen);

    TH1D * h_stack = (TH1D*) h_dib->Clone();
    h_stack->Add(h_mjb);
    h_stack->Add(h_Zll);
    h_stack->Add(h_Wtn);
    h_stack->Add(h_top);
    h_stack->Add(h_Wen);

    TCanvas * c = new TCanvas(plotNames[iPlot], plotNames[iPlot], 700, 650); makePlot(c, stack, h_stack, h_data, plotNames[iPlot]);
    c->SaveAs(plotNames[iPlot]+"_powheg.pdf");
  }
}


