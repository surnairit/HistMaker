#include "AnalysisMacros.h"
#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include "TString.h"
#include "TMath.h"
#include <map>
#include <string>
#include <stdio.h>      
#include <stdlib.h>     
using namespace std;


std::string getMJHistoName(std::string hName) {



    std::string mjName;
    if (hName == "elPt_cut7") mjName = "elPt";
    if (hName == "muPt_cut7") mjName = "muPt";
    if (hName == "elEta_cut7") mjName = "elEta";
    if (hName == "muEta_cut7") mjName = "muEta";
    if (hName == "met_cut7") mjName = "met";
    if (hName == "mT_cut7") mjName = "mT";
    if (hName == "recopT_cut7") mjName = "boson_pT";
    if (hName == "SET_cut7") mjName = "SET";
    if (hName == "SETUE_cut7") mjName = "SETUE";
    if (hName == "WpT_Reco_cut7") mjName = "WpT_Reco_cut7";


return mjName;

}

std::string getFileName(std::string channel, int sqrts) {

int processus = 361100;

if (channel == "minusenu") processus = 361103;
if (channel == "plusmunu") processus = 361101;
if (channel == "minusmunu") processus = 361104;

std::string mcFileName = Form("mc16_%iTeV.%i.PowhegPythia8EvtGen_AZNLOCTEQ6L1_W%s.e4916_s3238_r10243_r10210_p3665", sqrts, processus, channel.c_str());
if (sqrts == 13) mcFileName = Form("mc16_%iTeV.%i.PowhegPythia8EvtGen_AZNLOCTEQ6L1_W%s.e3601_s3126_r10244_p3665", sqrts, processus, channel.c_str());

std::cout << "mcFileName: " << mcFileName << std::endl;
  return mcFileName;
} 


std::string getMJFileName(std::string channel, int sqrts) {

std::string processus = "ep";

if (channel == "minusenu") processus = "em";
if (channel == "plusmunu") processus = "mup";
if (channel == "minusmunu") processus = "mum";

std::string mcMJFileName = Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/MultiJet/MJbkg_W%s_%iTeV.root", processus.c_str(), sqrts);

std::cout << "mcMJFileName: " << mcMJFileName << std::endl;
  return mcMJFileName;
}

TH2D* getCovarianceHisto( TH1D* histo1, TH1D* histo2 ){

  int ntbins = histo1->GetNbinsX();
  std::string histoname = histo2->GetName();
  TAxis *xaxis = histo1->GetXaxis();
  int liveBins = 0;

  if (histo1->GetNbinsX() != histo2->GetNbinsX() ) cout << " getCovarianceHisto:: different binning for the two histograms" << endl;

for (int bin = 0; bin < ntbins; bin++) {

  if ( (histo1->GetBinContent(bin+1) == 0) || (histo2->GetBinContent(bin+1)==0) ) {
      cout << " Bin " << bin << " contains zero entries. Cutting off here." << endl;
     liveBins--;
      break;
  }

  liveBins++;

  }

  TH2D*  CovHisto = new TH2D(Form("%s_Covariance",histoname.c_str()), Form("%s_Covariance",histoname.c_str()), liveBins, xaxis->GetXbins()->GetArray(), liveBins, xaxis->GetXbins()->GetArray());




  for(int i = 1 ; i <= liveBins ; i++){
    for(int j = 1 ; j <= liveBins ; j++){
      double CovValue = 0;
      CovValue = ( (histo1->GetBinContent(i) - histo2->GetBinContent(i))/histo1->GetBinContent(i) * (histo1->GetBinContent(j) - histo2->GetBinContent(j))/histo1->GetBinContent(j));
      //      CovValue = ( (histo1->GetBinContent(i) - histo2->GetBinContent(i)) * (histo1->GetBinContent(j) - histo2->GetBinContent(j)));


      CovHisto->SetBinContent(i,j, CovValue);

    }
  }
   //   cout << " bin 5 5 " << " histo 1: " << histo1->GetBinContent(5) << " histo 2 " << histo2->GetBinContent(5) << CovHisto->GetBinContent(5,5) << endl;

  return CovHisto;
}


TH2D* getCorrelationHisto(TH2D* cov ) {
  double sigma_1, sigma_2; 
  int nbins = cov->GetNbinsX(); 
  TH2D* corr = (TH2D*) cov->Clone(Form("%s_Correlation",cov->GetName()));

    if (cov->GetNbinsX() != cov->GetNbinsY()) cout << " something wrong" << endl;


  for (int i = 1; i <= nbins; i++ ) {
   for (int j = 1; j <= nbins; j++ ) {
    corr->SetBinContent(i, j, cov->GetBinContent(i,j) / (sqrt(cov->GetBinContent(i,i)*cov->GetBinContent(j,j))) );
    }
  }
  return corr; 
}

vector <string> getListofFiles(string input_file) {

      cout << "input file: " << input_file << endl;

    vector <string> fileNames;
    std::string inString;

    ifstream in;
    in.open(input_file.c_str());

     if (!in) {
        std::cerr << "Unable to get list of backgrounds file" << endl;
        return fileNames;
    }

    while(!in.eof()){
      std::getline(in, inString);
      if(inString.size()==0)
      continue;
      fileNames.push_back(inString);
      cout << "file name: " << inString << endl;
    }


    return fileNames;

 }


string getPathToSampleDir (string channel, int sqrts){

    string input_file = "outputPaths.txt";
    string path;
    string channel_TeV;
    ifstream in;
    std::string rawString;

    in.open(input_file);
    if (!in) {
        std::cerr << "Unable to open file " << input_file << endl;
        exit(0);
    }

    string lookfor = Form("%s_%iTeV", channel.c_str(), sqrts);

  while(!in.eof()){
  std::getline(in, rawString);
  if(rawString.size()==0)
  continue;  
  std::stringstream line(rawString);
  line >> channel_TeV;
  if (!channel_TeV.compare(lookfor) ) {
  cout << "channel_TeV: " << channel_TeV << endl;
  line >> path;
  break;
  }
  else continue;
  }
  cout << "Path to sample: " << path << endl;

  return path;
}


TH1D* GetQuadSum( TH1D* Nom_hist, vector<TH1*> Var_hist, bool doabs=false, bool dopercent=true){

  int size_var = Var_hist.size();
  int size_bin = Nom_hist->GetNbinsX();

  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
  hist_diff->Reset();
  for (int i=1; i<=size_bin;i++) {
    double err = 0.;
    for (unsigned int n=0; n <size_var; n++) {
      if(!doabs){
        if(Nom_hist->GetBinContent(i)!=0)
          {err += Var_hist[n]->GetBinContent(i)/Nom_hist->GetBinContent(i)*Var_hist[n]->GetBinContent(i)/Nom_hist->GetBinContent(i);           }}
      else
        err += Var_hist[n]->GetBinContent(i)*Var_hist[n]->GetBinContent(i);
    }
    err = sqrt(err);
    if(dopercent)
      err *= 100;
    hist_diff->SetBinContent(i, err);
    hist_diff->SetBinError(i,0.);
  }
  return hist_diff;
}


TCanvas* getUpDownVarsCanvas (TH1D * nominal_orig, TH1D * up_var_orig, TH1D * down_var_orig, long double  xaxis, long double ratio_min, long double ratio_max) {
   
    string firstHistName = "Nominal";
    string secondHistName = "Up variation";
    string thirdHistName = "Down variation";

    TH1D* nominal = (TH1D*) nominal_orig->Clone();
    TH1D* up_var = (TH1D*) up_var_orig->Clone();
    TH1D* down_var = (TH1D*) down_var_orig->Clone();


    std::string histoname = (nominal->GetName());
    std::cout << "histame = " << histoname << std::endl;
    
    nominal->SetName(up_var->GetName());
    nominal->SetTitle(up_var->GetName());

  
    TCanvas *canv = new TCanvas(up_var_orig->GetName(), up_var_orig->GetName(), 1350,900);

      

    TH1F * ratioHist1;
    TH1F * ratioHist2;
    float xmax = nominal->GetBinLowEdge(nominal->GetNbinsX()) + nominal->GetBinWidth(nominal->GetNbinsX());
    float xmin = nominal->GetBinLowEdge(1);
    float ymax = nominal->GetMaximum();

    TLine one (xmin, 1, xaxis,1);
    one.SetLineStyle(kDashed);
    
    canv->cd();
    TPad *up = new TPad ("pad1","pad1",0,0.4,1,1.0);
    up->SetBottomMargin(0);

    up->Draw();
    up->cd();
    TLegend *legend;
   // TLegend *legend=new TLegend(0.12,0.6,0.32,0.9);
   //
   // TLegend *legend=new TLegend(0.66,0.15,0.88,0.40);  // bottom right
   legend=new TLegend(0.58,0.6,0.93,0.93); // right top
   
 
    
    legend->SetTextFont(72);
    legend->SetTextSize(0.04);
    legend->AddEntry(nominal,firstHistName.c_str());
    legend->AddEntry(down_var,thirdHistName.c_str());
    legend->AddEntry(up_var,secondHistName.c_str());

   // up_var->SetStats(0);
   // nominal->SetStats(0);
    nominal->SetStats(0);
    nominal->GetXaxis()->SetRangeUser(0, 100);

    nominal->GetYaxis()->SetRangeUser(0.001,1.15*nominal->GetMaximum());
    nominal->GetYaxis()->SetTitleSize(0.07);
    nominal->GetYaxis()->SetTitleOffset(0.35);
  
    up_var->SetLineColor(4);
   nominal->SetLineColor(1);
    nominal->SetMarkerStyle(20);
    down_var->SetLineColor(2);

     cout << Form("BG: %s", histoname.c_str()) << endl;



   nominal->Draw("E");

     up_var->Draw("same");
    down_var->Draw("same");
  TText *t1 = new TText(50,ymax/2,histoname.c_str());
t1->SetTextAlign(22);
  t1->SetTextSize(0.02);
  t1->Draw("same");
    legend->Draw("same");


    /*
    TLatex wip(65000,0.975,"ATLAS: Work in progress") ;
    wip.SetTextColor(1) ;
    wip.SetTextSize(0.06) ;

    wip.Draw("same") ;
    */
  
    
    
    ratioHist1 = (TH1F*) up_var->Clone();
    ratioHist2 = (TH1F*) down_var->Clone();
    
    
    
    
    TPad *down = new TPad ("pad2","pad2",0,0.03,1,0.4);
    down->SetTopMargin(0);
    down->SetBottomMargin(0.2);

    
    canv->cd();
    
    down->Draw();
    down->cd();
   // TLine* one = new TLine (0,1,0,1);
    //    gStyle->SetOptTitle(0);

    ratioHist2->GetXaxis()->SetTitleOffset(0.7);
    ratioHist2->GetXaxis()->SetTitle("p_{T}");

    ratioHist2->GetXaxis()->SetTitleSize(0.13);
    
    ratioHist1->Divide(nominal);
    ratioHist1->GetYaxis()->SetLabelSize(0.08);
    ratioHist1->SetStats(0);
    ratioHist1->SetLineColor(4);

    ratioHist2->Divide(nominal);
    ratioHist2->GetYaxis()->SetLabelSize(0.08);
    ratioHist2->GetXaxis()->SetLabelSize(0.08);

    ratioHist2->SetStats(0);
    ratioHist2->SetLineColor(2);
    ratioHist2->GetYaxis()->SetRangeUser(ratio_min,ratio_max);
    ratioHist2->GetXaxis()->SetRangeUser(0, xaxis);
    ratioHist2->SetTitle("");

        ratioHist2->SetMarkerStyle(22);
    ratioHist2->SetMarkerColor(2);
    ratioHist1->SetMarkerColor(4);

    ratioHist2->Draw("hist p");
    one.Draw("same");
        ratioHist1->SetMarkerStyle(23);

    ratioHist1->Draw("same, hist p");

//    gSystem->Exec(Form("mkdir -p ~/Plots/%s", outDirName.c_str()));


    return canv;
    
}




TCanvas* getUpDownCovCorrCanvas (TH1D * nominal_orig, TH1D * up_var_orig, TH1D * down_var_orig) {
   
    string firstHistName = "Nominal";
    string secondHistName = "Up variation";
    string thirdHistName = "Down variation";

    TH1D* nominal = (TH1D*) nominal_orig->Clone();
    TH1D* up_var = (TH1D*) up_var_orig->Clone();
    TH1D* down_var = (TH1D*) down_var_orig->Clone();


    TH2D* upCov = getCovarianceHisto(nominal_orig, up_var_orig);
    TH2D* downCov = getCovarianceHisto(nominal_orig, down_var_orig);
    TH2D* upCorr = getCorrelationHisto(upCov);
    TH2D* downCorr = getCorrelationHisto(downCov);

    std::string histoname = (nominal->GetName());
    std::cout << "histoname = " << histoname << std::endl;

   
    upCov->SetName(Form("Covariance_%s_Up",histoname.c_str() ));
    downCov->SetName(Form("Covariance_%s_Down",histoname.c_str() ));
    upCorr->SetName(Form("Correlation_%s_Up",histoname.c_str() ));
    downCorr->SetName(Form("Correlation_%s_Down",histoname.c_str() ));

    for (int i = 1; i < upCov->GetNbinsX(); i ++ ) {
        for (int j = 1; j < upCov->GetNbinsY(); j ++ ) {

      //  cout << " covariace " << " row: " << i << " column" << j << " bin contents: " << upCov->GetBinContent(i,j) << endl;
      //  cout << " correlation " << "row: " << i << " column" << j << " bin contents: " << upCorr->GetBinContent(i,j) << endl;


        }
    }

//           cout << " covariace " << " row: " << 5 << " column" << 5 << " bin contents: " << upCov->GetBinContent(5,5) << endl;


    nominal->SetName(up_var->GetName());
    TCanvas *canv = new TCanvas(upCov->GetName(), upCov->GetName(),1200,1200);
   
    canv->Divide(2,2,0,0);

    canv->cd(1);
    upCorr->Draw("colz");

     TLatex bg_name;
     bg_name.SetTextColor(1) ;
     bg_name.SetTextSize(0.04) ;
     bg_name.Draw("same") ;
     bg_name.DrawLatex(50,100/2,"HUY");

    canv->cd(2);
    downCorr->Draw("colz");
    
    canv->cd(3);
    upCov->Draw("colz");

    canv->cd(4);
    downCov->Draw("colz");

    return canv;
    
}


void writeUpDownVars (TH1D * nominal_orig, TH1D * up_var_orig, TH1D * down_var_orig, std::string outDirName, std::string outFileName,  long double  xaxis, long double ratio_min, long double ratio_max) {
   
    string firstHistName = "Nominal";
    string secondHistName = "Up variation";
    string thirdHistName = "Down variation";

    TH1D* nominal = (TH1D*) nominal_orig->Clone();
    TH1D* up_var = (TH1D*) up_var_orig->Clone();
    TH1D* down_var = (TH1D*) down_var_orig->Clone();


    std::string histoname = (nominal->GetName());
    std::cout << "histoname = " << histoname << std::endl;
    
    nominal->SetName(up_var->GetName());
    TCanvas *canv = new TCanvas(histoname.c_str(), histoname.c_str(),1350,900);
    TH1F * ratioHist1;
    TH1F * ratioHist2;
    float xmax = nominal->GetBinLowEdge(nominal->GetNbinsX()) + nominal->GetBinWidth(nominal->GetNbinsX());
    float xmin = nominal->GetBinLowEdge(1);
    float ymax = nominal->GetMaximum();

    TLine one (xmin, 1, xaxis,1);
    one.SetLineStyle(kDashed);
    
    canv->cd();
    TPad *up = new TPad ("pad1","pad1",0,0.4,1,1.0);
    up->SetBottomMargin(0);

    up->Draw();
    up->cd();
    TLegend *legend;
   // TLegend *legend=new TLegend(0.12,0.6,0.32,0.9);
   //
   // TLegend *legend=new TLegend(0.66,0.15,0.88,0.40);  // bottom right
   legend=new TLegend(0.58,0.6,0.93,0.93); // right top
   
 
    
    legend->SetTextFont(72);
    legend->SetTextSize(0.04);
    legend->AddEntry(nominal,firstHistName.c_str());
    legend->AddEntry(down_var,thirdHistName.c_str());
    legend->AddEntry(up_var,secondHistName.c_str());

   // up_var->SetStats(0);
   // nominal->SetStats(0);
    nominal->SetStats(0);
    nominal->GetXaxis()->SetRangeUser(0, xaxis);

    nominal->GetYaxis()->SetRangeUser(0.001,1.15*nominal->GetMaximum());
    nominal->GetYaxis()->SetTitleSize(0.07);
    nominal->GetYaxis()->SetTitleOffset(0.35);
    if (histoname.find(("Rphi"))!= std::string::npos) nominal->GetYaxis()->SetTitle("R_{#phi}");
  
     if (histoname.find(("_vs_pT"))!= std::string::npos)
    up_var->SetLineColor(4);
  //  nominal->SetLineColor(1);
    nominal->SetMarkerStyle(20);
    down_var->SetLineColor(2);

    nominal->Draw("E");
    up_var->Draw("same");
    down_var->Draw("same");
    
    /*
    TLatex wip(65000,0.975,"ATLAS: Work in progress") ;
    wip.SetTextColor(1) ;
    wip.SetTextSize(0.06) ;

    wip.Draw("same") ;
    */
  
    
    
    ratioHist1 = (TH1F*) up_var->Clone();
    ratioHist2 = (TH1F*) down_var->Clone();
    
    
    
    
    TPad *down = new TPad ("pad2","pad2",0,0.03,1,0.4);
    down->SetTopMargin(0);
    down->SetBottomMargin(0.2);

    legend->Draw();
    
    canv->cd();
    
    down->Draw();
    down->cd();
   // TLine* one = new TLine (0,1,0,1);
    //    gStyle->SetOptTitle(0);

    ratioHist2->GetXaxis()->SetTitleOffset(0.7);
    ratioHist2->GetXaxis()->SetTitle("p_{T}");

    ratioHist2->GetXaxis()->SetTitleSize(0.13);
    
    ratioHist1->Divide(nominal);
    ratioHist1->GetYaxis()->SetLabelSize(0.08);
    ratioHist1->SetStats(0);
    ratioHist1->SetLineColor(4);

    ratioHist2->Divide(nominal);
    ratioHist2->GetYaxis()->SetLabelSize(0.08);
    ratioHist2->GetXaxis()->SetLabelSize(0.08);

    ratioHist2->SetStats(0);
    ratioHist2->SetLineColor(2);
    ratioHist2->GetYaxis()->SetRangeUser(ratio_min,ratio_max);
    ratioHist2->GetXaxis()->SetRangeUser(0, xaxis);
    ratioHist2->SetTitle("");

        ratioHist2->SetMarkerStyle(22);
    ratioHist2->SetMarkerColor(2);
    ratioHist1->SetMarkerColor(4);

    ratioHist2->Draw("hist p");
    one.Draw("same");
        ratioHist1->SetMarkerStyle(23);

    ratioHist1->Draw("same, hist p");

//    string channel = "wminusmunu"; 

    gSystem->Exec(Form("mkdir -p ~/Plots/%s", outDirName.c_str()));

    canv->Print(Form("~/Plots/%s/%s.pdf",outDirName.c_str(), outFileName.c_str()));

    canv->~TCanvas();
    
}




TH1D* getSumBkgNom (string bkGroundFilesPath, string varDirName, string bgHistName, string listBGSamples, string multiJetFileName, string multiJetHistoName) {


vector <string> vectorOfBackgroundFiles;
vectorOfBackgroundFiles = getListofFiles(listBGSamples.c_str());
int const nBackGrounds = vectorOfBackgroundFiles.size();


for (int bg = 0; bg < nBackGrounds; bg++ ) {
}


TFile* bkGroundFile[nBackGrounds];
TH1D* WpT_Reco_BG [nBackGrounds];

TFile* multiJetFile;
string mjDirname = "hist";
string bgNomHistName = Form("%s_Nom", bgHistName.c_str()); //histo name

string mjHistName = getMJHistoName(bgHistName);
cout << "bgHistName: " << bgHistName <<  " mjHistName: " << mjHistName << endl;

TH1D* multiJetHisto;
TH1D* multiJetHistoRebinned ;

//string histoNamePrefix = "_Nom";
string histoNamePrefix = "";


//loading all the vars
for (int bg = 0; bg < nBackGrounds; bg++ ) {
  bkGroundFile[bg] = new TFile ((bkGroundFilesPath + vectorOfBackgroundFiles[bg]).c_str());
  WpT_Reco_BG[bg] = (TH1D*) bkGroundFile[bg]->Get(Form("%s/%s%s",varDirName.c_str(), bgNomHistName.c_str(), histoNamePrefix.c_str()));    
}

TH1D* summedBGs = (TH1D*) WpT_Reco_BG[0]->Clone();
for (int bg = 1; bg < nBackGrounds; bg++ ) {
summedBGs->Add(WpT_Reco_BG[bg]); 

}


multiJetFile = new TFile(multiJetFileName.c_str());
multiJetHisto = (TH1D*) multiJetFile->Get(Form("%s/%s", mjDirname.c_str(), mjHistName.c_str()));

int nOldMJbins = multiJetHisto->GetNbinsX();
//cout << "nOldMJbins " << nOldMJbins << endl;

//making MJ ~great again~ binning same as the other backgrounds
//Do we really need this?

multiJetHistoRebinned = (TH1D*) WpT_Reco_BG[0]->Clone();
multiJetHistoRebinned->Reset();
double curBinCenter = 0;
int rebinnedBinNumber = 0;

  for (int bin = 0; bin <= nOldMJbins; bin ++ ) {
    curBinCenter = multiJetHisto->GetBinCenter(bin);
    rebinnedBinNumber = multiJetHistoRebinned->FindBin(curBinCenter);
    multiJetHistoRebinned->SetBinContent(rebinnedBinNumber, multiJetHistoRebinned->GetBinContent(rebinnedBinNumber) +  multiJetHisto->GetBinContent(bin));
  }

  

  summedBGs->Add(multiJetHisto);  // adding MJ nominal


  summedBGs->SetDirectory(0);

for (int bg = 0; bg < nBackGrounds; bg++) bkGroundFile[bg]->~TFile();




return summedBGs;


}

void getBkgPercentage (string outFileName, TH1D* data_hist, string bkGroundFilesPath, string varDirName, string bgHistName, string listBGSamples, string multiJetFileName, string multiJetHistoName) {

vector <string> vectorOfBackgroundFiles;
vectorOfBackgroundFiles = getListofFiles(Form("%s",listBGSamples.c_str()));
int const nBackGrounds = vectorOfBackgroundFiles.size();


TFile* bkGroundFile[nBackGrounds];
TH1D* WpT_Reco_BG [nBackGrounds];

TFile* multiJetFile;
string mjDirname = "hist";
string mjHistName = multiJetHistoName;
TH1D* multiJetHisto;

double totalBkg = 0;


//string histoNamePrefix = "_Nom";
string histoNamePrefix = "";


//loading all the vars
for (int bg = 0; bg < nBackGrounds; bg++ ) {
  bkGroundFile[bg] = new TFile ((bkGroundFilesPath + vectorOfBackgroundFiles[bg]).c_str());
  WpT_Reco_BG[bg] = (TH1D*) bkGroundFile[bg]->Get(Form("%s/%s%s",varDirName.c_str(), bgHistName.c_str(), histoNamePrefix.c_str()));    
}




multiJetFile = new TFile(multiJetFileName.c_str());
multiJetHisto = (TH1D*) multiJetFile->Get(Form("%s/%s", mjDirname.c_str(), mjHistName.c_str()));




  ofstream myfile;
  myfile.open (outFileName.c_str());
for (int bg = 0; bg < nBackGrounds; bg++ ) {
myfile << "Background: " << vectorOfBackgroundFiles[bg] << " fraction: " <<  (WpT_Reco_BG[bg]->Integral()/data_hist->Integral())*100 << "%" << endl;
totalBkg+= (WpT_Reco_BG[bg]->Integral()/data_hist->Integral())*100;
}
myfile << "Multijet BG" << " fraction: " <<  (multiJetHisto->Integral()/data_hist->Integral())*100 << "%" << endl;
totalBkg+=(multiJetHisto->Integral()/data_hist->Integral())*100 ;
myfile << "TOTAL: "  << totalBkg << "%" << endl;

  myfile.close();

for (int bg = 0; bg < nBackGrounds; bg++ )   delete bkGroundFile[bg];


}


vector<TH1D*> getBkgSysVars (string bkGroundFilesPath, string varDirName, string bgVarHistName, string listBGSamples, string multiJetFileName, bool upOrDown) {

bool debug = true;

if (debug) {
  if (upOrDown) cout << "getting up vars of backgrounds" << endl;
  else cout << "getting down vars of backgrounds " << endl;
}

int const nVars = 3;
int const nMJVars = 2;

string varNames[nVars]  = {"Nom", "Lumi_up", "Xsec_up"};

if (upOrDown == 0) {varNames[1] =  "Lumi_down"; varNames[2] = "Xsec_down"; } //down vars

vector <string> vectorOfBackgroundFiles;
vectorOfBackgroundFiles = getListofFiles(listBGSamples.c_str());
cout << "getting vectorOfBackgroundFiles " << endl;

int const nBackGrounds = vectorOfBackgroundFiles.size();
cout << " vectorOfBackgroundFiles size: " <<  nBackGrounds << endl;

int const nBgSumVarHistos = nBackGrounds + 3; // nominal + up lumi variation + N up XSec vars + multiJet; 

vector <TH1D*> bgSumVars; // output vector with sum(backgrounds)

for (int bg = 0; bg < nBackGrounds; bg++ ) {
}

for (int bg = 0; bg < nBgSumVarHistos; bg++ ) {
}


TFile* bkGroundFile[nBackGrounds];
TH1D* WpT_Reco_BG_Var [nBackGrounds][nVars];
TFile* multiJetFile;
string dirname[nMJVars] = {"hist/", "uphist/"};
if (!upOrDown) dirname[1] = "downhist/";
string mjHistName = getMJHistoName(bgVarHistName);
TH1D* multiJetHistos [nMJVars];
TH1D* multiJetHistosRebinned [nMJVars];
cout << " mjHistName : " <<  mjHistName << endl;


//loading all the vars
for (int bg = 0; bg < nBackGrounds; bg++ ) {
bkGroundFile[bg] = new TFile ((bkGroundFilesPath + vectorOfBackgroundFiles[bg]).c_str());
    for ( int var = 0; var < nVars; var++) {
   //getSysVariations returns a vector of 1 element hence [0]
    WpT_Reco_BG_Var[bg][var] = (TH1D*) getSysVariations(bkGroundFile[bg], varDirName.c_str(), bgVarHistName.c_str(), varNames[var].c_str())[0]; 
    if (!WpT_Reco_BG_Var[bg][var]) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;
    cout << "integral for bg: " << bg << " var " << var << " is: " << WpT_Reco_BG_Var[bg][var]->Integral()<<endl;

   //WpT_Reco_BG_Var[bg][var]->SetName(Form("%s_%s", vectorOfBackgroundFiles[bg].c_str(), varNames[var].c_str()));
   //\\ if (debug) cout << "bg:  " << bg << " var: " << var << " bgvalue in bin 5: " << WpT_Reco_BG_Var[bg][var]->GetBinContent(5) << endl;
    }
}

TH1D* curHist;
//initializing output vector
for (int bgvar = 0; bgvar < nBgSumVarHistos; bgvar++ ) {
curHist = (TH1D*) WpT_Reco_BG_Var[0][0]->Clone();
curHist->Reset();
bgSumVars.push_back(curHist);
}




for (int bg = 0; bg < nBackGrounds; bg++ ) {
bgSumVars[0]->Add(WpT_Reco_BG_Var[bg][0]);  //nominal vars added, bgSumVars variation number 0
bgSumVars[1]->Add(WpT_Reco_BG_Var[bg][0]);  //nominal vars added, will be used for MJ variation
bgSumVars[2]->Add(WpT_Reco_BG_Var[bg][2]); // Lumi vars added, bgSumVars variation number 1
}

bgSumVars[0]->SetName("SumBG_Nominal");
bgSumVars[1]->SetName(Form("SumBG_Multijet_%s", varNames[1].c_str()));
bgSumVars[2]->SetName(Form("SumBG_%s", varNames[1].c_str()));

multiJetFile = new TFile(multiJetFileName.c_str());
for (int var = 0; var < nMJVars; var++) multiJetHistos[var] = (TH1D*) multiJetFile->Get(Form("%s%s", dirname[var].c_str(), mjHistName.c_str()));

int nOldMJbins = multiJetHistos[1]->GetNbinsX();
//cout << "nOldMJbins " << nOldMJbins << endl;

//making MJ ~great again~ binning same as the other backgrounds
//Do we really need this?

for (int var = 0; var < nMJVars; var++) {
multiJetHistosRebinned[var] = (TH1D*) bgSumVars[0]->Clone();
multiJetHistosRebinned[var]->Reset();
double curBinCenter = 0;
int rebinnedBinNumber = 0;

  for (int bin = 0; bin <= nOldMJbins; bin ++ ) {
    curBinCenter = multiJetHistos[var]->GetBinCenter(bin);
    rebinnedBinNumber = multiJetHistosRebinned[var]->FindBin(curBinCenter);
    multiJetHistosRebinned[var]->SetBinContent(rebinnedBinNumber, multiJetHistosRebinned[var]->GetBinContent(rebinnedBinNumber) +  multiJetHistos[var]->GetBinContent(bin));
  }
}


for (int bg = 0; bg < nBgSumVarHistos; bg++ ) {
  if (bg == 1) {
  bgSumVars[1]->Add(multiJetHistos[1]);  // MJ variation is added here
  continue;
  }
bgSumVars[bg]->Add(multiJetHistos[0]);  // adding MJ nominal
}


//subtracting BG samples one by one from the list of bgSumVars vars;
for (int bg = 3; bg < nBgSumVarHistos; bg++ ) { //the first two variations are already filled
    //if (debug) cout << "subtracting BG sample: " <<  bg-2 << "; sample file: " << vectorOfBackgroundFiles[bg-2]<< endl;
    for (int mcIndex = 0; mcIndex < nBackGrounds; mcIndex++ ) {
        if (bg -3 == mcIndex) { 
        bgSumVars[bg]->Add(WpT_Reco_BG_Var[mcIndex][1]); // XSec variation added from bgSumVars variation of corresponding number


      //  if (debug)  cout << "using XSec variation of BG for bgSumVars variation number: " << bg << endl; 
        }
        else {
        bgSumVars[bg]->Add(WpT_Reco_BG_Var[mcIndex][0]); // Nominal variation added from bgSumVars variation 
      //  if (debug) cout << "using nominal variation of BG for bgSumVars variation number: " << bg << endl; 

        }
    }
}

for (int bg = 3; bg < nBgSumVarHistos; bg++ ) {
  bgSumVars[bg]->SetName(Form("SumBG_%s_%s", vectorOfBackgroundFiles[bg-3].c_str(), varNames[2].c_str()));
 // cout << "var: " << varNames[2].c_str() << "histoname: "<<  bgSumVars[bg]->GetName() << endl;
}

for (int n = 0; n < bgSumVars.size(); n ++) bgSumVars[n]->SetDirectory(0);
for (int k = 0; k < nBackGrounds; k ++) bkGroundFile[k]->~TFile();
multiJetFile->~TFile();

return bgSumVars;


}


vector<TH1D*> getXSecVars_OneBkg (string bkGroundFilesPath, string bkGroundFileName, string varDirName, string bgVarHistName ) {

bool debug = true;

if (debug) {
  cout << "getting XSec vars for bkg: " << bkGroundFileName << endl;
}

int const nVars = 3;
int const nMJVars = 2;
string varNames[nVars]  = {"Nom", "Xsec_up", "Xsec_down"};

TFile* bkGroundFile;
TH1D* WpT_Reco_BG_Var [nVars];
vector <TH1D*> bgVars; // output vector with sum(backgrounds)


//loading all the vars
bkGroundFile = new TFile ((bkGroundFilesPath + bkGroundFileName).c_str());
    for ( int var = 0; var < nVars; var++) {
   //getSysVariations returns a vector of 1 element hence [0]
    WpT_Reco_BG_Var[var] = (TH1D*) getSysVariations (bkGroundFile, varDirName.c_str(), bgVarHistName.c_str(), varNames[var].c_str())[0]; 
    WpT_Reco_BG_Var[var]->SetName(Form("%s_%s", bkGroundFileName.c_str(), varNames[var].c_str()));
    WpT_Reco_BG_Var[var]->SetDirectory(0);
    bgVars.push_back( WpT_Reco_BG_Var[var] );
  }

delete bkGroundFile;

return bgVars;


}





void write2HistosRatio (TH1D * dataHist, TH1D * mcRef, std::string outFileName,  std::string firstHistName,  std::string secondHistName, double chi2, double fractionBG ) {
    bool ifRphi = 0;
    bool ifProfile = 0;
    
    std::string histoname = (dataHist->GetName());
 //   std::cout << "histoname = " << histoname << std::endl;
 //   if (histoname.find(("Rphi"))!= std::string::npos) ifRphi = true;
 //   if (histoname.find(("Profile"))!= std::string::npos) ifProfile = true;
    
    TCanvas *canv = new TCanvas("canvas", "canvas", 1350,900);
    TH1F * ratioHist2;
    float xmax = dataHist->GetBinLowEdge(dataHist->GetNbinsX()) + dataHist->GetBinWidth(dataHist->GetNbinsX());
    float xmin = dataHist->GetBinLowEdge(1);
    float ymax = dataHist->GetMaximum();


    
    // dataHist->Scale((dataHist->Integral())/(dataHist->Integral()));
   // mcRef->Scale((dataHist->Integral())/(mcRef->Integral()));
    
    canv->cd();
    TPad *up = new TPad ("pad1","pad1",0,0.4,1,1.0);
   // up->SetBottomMargin(0);
    
    up->Draw();
    up->cd();
    TLegend *legend;
    // TLegend *legend=new TLegend(0.12,0.6,0.32,0.9);
    //
    // TLegend *legend=new TLegend(0.66,0.15,0.88,0.40);  // bottom right
    if (ifRphi)  legend=new TLegend(0.1,0.7,0.4,0.9);   // left top
    else legend=new TLegend(0.63,0.57,0.9,0.77); // right top
    
    legend->SetTextFont(72);
    legend->SetTextSize(0.04);
    legend->AddEntry(dataHist,firstHistName.c_str());
    legend->AddEntry(mcRef,secondHistName.c_str());
    
    // mcRef->SetStats(0);
    // dataHist->SetStats(0);
    dataHist->SetStats(0);
   // dataHist->GetYaxis()->SetRangeUser(0.001,1.15*dataHist->GetMaximum());
    mcRef->SetLineColor(2);
    mcRef->SetMarkerStyle(25);
    mcRef->SetMarkerColor(2);

    dataHist->SetLineColor(1);
    //dataHist->SetMarkerStyle(20);
    dataHist->GetXaxis()->SetRangeUser(0,120);
   // dataHist->GetYaxis()->SetRangeUser(0,60);

        dataHist->Draw();
        mcRef->Draw("same");
    

    
     TLatex chi(65,ymax/2,Form("#chi^{2} = %f", chi2)) ;
     chi.SetTextColor(1) ;
     chi.SetTextSize(0.04) ;
     
     chi.Draw("same") ;
    
    
      TLatex bg(65,ymax/2.3,Form("BG = %.2f%%", fractionBG)) ;
     bg.SetTextColor(1) ;
     bg.SetTextSize(0.04) ;
     
     bg.Draw("same") ;
    
    
    ratioHist2 = (TH1F*)  dataHist->Clone();
    
    TPad *down = new TPad ("pad2","pad2",0,0.03,1,0.4);
    down->SetTopMargin(0);
    down->SetBottomMargin(0.2);
    
    legend->Draw();
    
    canv->cd();
    
    down->Draw();
    down->cd();
    TLine one (xmin, 1, xmax,1);
    one.SetLineStyle(kDashed);
    one.SetLineColor(4);

    gStyle->SetOptTitle(0);
    
    ratioHist2->GetXaxis()->SetTitleOffset(0.9);

    
    ratioHist2->Divide(mcRef);
 //   ratioHist2->GetYaxis()->SetLabelSize(0.08);
 //   ratioHist2->GetXaxis()->SetLabelSize(0.08);
    
    ratioHist2->SetStats(0);
    ratioHist2->SetLineColor(2);

    
    ratioHist2->SetTitle("");
    

    for (int bin = 1; bin <= ratioHist2->GetNbinsX(); bin++) {
//      cout << "before bin: " << bin << " error " << ratioHist2->GetBinError(bin) << endl;
   //  ratioHist2->SetBinError(bin, sqrt(ratioHist2->GetBinError(bin)*ratioHist2->GetBinError(bin) + err_tot->GetBinContent(bin)*err_tot->GetBinContent(bin)));
//      cout << " after bin: " << bin << " error " << ratioHist2->GetBinError(bin) << endl;

    }

    ratioHist2->GetYaxis()->SetRangeUser(0.9,1.099);
    ratioHist2->GetXaxis()->SetRangeUser(0,120);

    ratioHist2->Draw("E");
    one.Draw("same");
    
    
    canv->Print(Form("%s.pdf", outFileName.c_str()));
    canv->~TCanvas();
    
}



vector<TH1*> getBootstrapToys(TFile* f, string dirname, string hname){

  f->cd((dirname).c_str()); // add string to getHist and get Templates                                                                                                                                                                   
  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getBootstrapToys> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  TObject* obj ;
  vector<TH1*> vTemp;

  while ( (key = (TKey*)next()) ) {
    string histoname = ((TH1*)key->ReadObj())->GetName();
    if (histoname.find((hname+"_toy").c_str())!= std::string::npos)
      {
        vTemp.push_back( (TH1*)key->ReadObj());
      }
  }
  return vTemp;
}
vector<TH1*> getSysVariations(TFile* f, string dirname, string hname, string suffix){

  f->cd((dirname).c_str());
  
  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getHistVar> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  vector<TH1*> vTemp;

  while ( (key = (TKey*)next()) ) {

    string keyname  = key->GetName();
    string keyclass = key->GetClassName();

    if (keyname.find((hname).c_str())!= std::string::npos) {
       if (keyname.find((suffix).c_str())!= std::string::npos) {  
         vTemp.push_back( (TH1*)key->ReadObj());
        
        }
    }
  }

  for (int i = 0; i < vTemp.size(); i++) vTemp[i]->SetDirectory(0);

  return vTemp;
}



vector<TH1*> getTemplates(TFile* f, string dirname, string hname, vector<double>& v){
  
  f->cd((dirname).c_str());
  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getTemplates> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  TObject* obj ;
  vector<TH1*> vTemp;
  
  while ( (key = (TKey*)next()) ) {
    string histoname = ((TH1*)key->ReadObj())->GetName();
    
    if ( (histoname.find((hname+"_cut7_").c_str())!= std::string::npos) && (histoname.find("dG000")!= std::string::npos))
      { 
  vTemp.push_back( (TH1*)key->ReadObj());
  std::string start_delim = "dM";
  std::string stop_delim = "_dG000";

  unsigned first_delim_pos = histoname.find(start_delim);
  unsigned end_pos_of_first_delim = first_delim_pos + start_delim.length();
  unsigned last_delim_pos = histoname.find(stop_delim);

  string partbias = histoname.substr(end_pos_of_first_delim,
             last_delim_pos - end_pos_of_first_delim); 
  std::string::size_type sz; 
  double bias = stod(partbias,&sz); 

  v.push_back(bias);
      }
  }
  return vTemp;

}


pair<double,double> fitmW(vector<TH1*> vtemp, vector<double> vbias, TH1* hdata) {

  TF1 fpol("fpol","(x-[0])*(x-[0])/[1]/[1] + [2]",80300,80500);
  pair<double,double> pdd;
  
  TGraph graph(vtemp.size());
  for(unsigned int i=0; i<vtemp.size(); i++){
    graph.SetPoint(i, 80400+vbias[i], hdata->Chi2Test(vtemp[i], "CHI2WW"));
  }
  
  fpol.SetParameter(0,80400);
  fpol.SetParameter(1,10);
  fpol.SetParameter(2,1.);

  graph.Fit("fpol","rQ");
  graph.Fit("fpol","rQ");
  graph.Fit("fpol","rQ");

  pdd.first = fpol.GetParameter(0);
  pdd.second = fpol.GetParameter(1);

  return pdd;
}


vector<double> deltaMw(vector<TH1*> vdata, vector<TH1*> vtemp, vector<double> vbias, double mass_nominal, ValueType type){
  
  vector<double> dmW_val; 
  vector<double> dmW_err;
  string dataname = (vdata[0]->GetName()); 
  cout << " data name " << dataname << endl;
  if ( dataname.find("PDFset108")!= std::string::npos) { 
  for (unsigned int k=0; k<vdata.size(); k++){
    
    TGraph graph(vtemp.size());
    TF1 fpol("fpol","(x-[0])*(x-[0])/[1]/[1] + [2]",80300,80500);
    
      
    for(unsigned int i=0; i<vtemp.size(); i++) { 
      graph.SetPoint(i, 80400+vbias[i], vdata[k]->Chi2Test(vtemp[i], "CHI2WW"));
    } 
  

    fpol.SetParameter(0,80400);
    fpol.SetParameter(1,10);
    fpol.SetParameter(2,1.);
    
    graph.Fit("fpol","rQ");
    graph.Fit("fpol","rQ");
    graph.Fit("fpol","rQ");
    cout << "  pol 0 - nom " << fpol.GetParameter(0) - mass_nominal << endl;
 
    dmW_val.push_back(fpol.GetParameter(0) - mass_nominal); // better m nominal 
    dmW_err.push_back(fpol.GetParameter(1)); // ? // mw error not dmw 
    
  }
  }
  else{ 
    for (unsigned int k=1; k<vdata.size(); k++){

      TGraph graph(vtemp.size());
      TF1 fpol("fpol","(x-[0])*(x-[0])/[1]/[1] + [2]",80300,80500);


      for(unsigned int i=0; i<vtemp.size(); i++) {
  graph.SetPoint(i, 80400+vbias[i], vdata[k]->Chi2Test(vtemp[i], "CHI2WW"));
      }


      fpol.SetParameter(0,80400);
      fpol.SetParameter(1,10);
      fpol.SetParameter(2,1.);

      graph.Fit("fpol","rQ");
      graph.Fit("fpol","rQ");
      graph.Fit("fpol","rQ");


      dmW_val.push_back(fpol.GetParameter(0) - mass_nominal); // better m nominal                                                                                                                          
      dmW_err.push_back(fpol.GetParameter(1)); // ? // mw error not dmw                                                                                                                                    
    }
  }


  switch(type)
     {
     case kValue  : return dmW_val;   break;
     case kErr: return dmW_err; break;
     }

} 

double getError(vector<double> v, VariationType vtype, double scale){ 
  
  double Verrp = 0;
  double Verrm = 0; 

  for (unsigned int i=0; i<v.size(); i++){
    switch(vtype)
      {
      case kOffset : if(v[i]>0) Verrp += v[i]*v[i]/scale/scale; else Verrm += v[i]*v[i]/scale/scale;
      case kToys: Verrp += 0; 
      }
  } 
  return (sqrt(Verrp)+sqrt(Verrm))/2.;
}


double getCorrelation(vector<double> v1, vector<double> v2){
  double cov = 0; 
  double corr = 0; 
  double sigma_1, sigma_2; 
  if (v1.size() != v2.size()) cout << " something wrong" << endl; //  

  for (unsigned int i=0; i<v1.size(); i++)
    { cov += v1[i]*v2[i]; // inclusive case
      sigma_1 += v1[i]*v1[i]; 
      sigma_2 += v2[i]*v2[i];
    }
  corr = cov / (sqrt(sigma_1)*sqrt(sigma_2));
  return corr; 
}



TMatrixDSym getCovariance(vector<double> v1, vector<double> v2){ 
  TMatrixDSym cov(2);   
  if (v1.size() != v2.size()) cout << " something wrong" << endl;
  for (unsigned int i=0; i<v1.size(); i++)                                                                                                                                                                
    { cov(0,1) += v1[i]*v2[i]; // inclusive case   
      cov(1,0) += v1[i]*v2[i];
      cov(0,0)+= v1[i]*v1[i];
      cov(1,1)+= v2[i]*v2[i];
    }
  return cov;
}






TH2D* getStatCovariance(TH1D* histo, bool errorHist = 0) { // errorHist = 1 if the supplied hist contains bin errors

int nbins = histo->GetNbinsX();
TAxis *xaxis = histo->GetXaxis();

TH2D*  covMatrixStat = new TH2D("Histo_StatCov", "Histo_StatCov" ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

if (errorHist) { 
  for (int bin= 0; bin <= nbins; bin++) {
      covMatrixStat->SetBinContent(bin,bin, histo->GetBinContent(bin)*histo->GetBinContent(bin));

  }
}

else { 
  for (int bin = 0; bin <= nbins; bin++) {
      covMatrixStat->SetBinContent(bin,bin, histo->GetBinError(bin)*histo->GetBinError(bin)) ; 
  }
}

return covMatrixStat;
} 


TH2D* getSystCovariance(TH1D* histo) { // this function works if the hist contains variation deltas

int nbins = histo->GetNbinsX();
TAxis *xaxis = histo->GetXaxis();

TH2D*  covMatrixSyst = new TH2D("Histo_SystCov", "Histo_SystCov" ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

  for (int bincol = 0; bincol <= nbins; bincol++) {
      for (int binrow= 0; binrow <= nbins; binrow++) {

        covMatrixSyst->SetBinContent(bincol,binrow, histo->GetBinContent(bincol)*histo->GetBinContent(binrow));
      }
  }

return covMatrixSyst;

} 



TH2D* getSystCovariance(TH1D* histo1, TH1D* histo2 ) { // this function works if you provide nominal and varied hist

int nbins = histo1->GetNbinsX();
TAxis *xaxis = histo1->GetXaxis();

TH2D*  covMatrixSyst = new TH2D("Histo_SystCov", "Histo_SystCov" ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

  for (int bincol = 0; bincol <= nbins; bincol++) {
      for (int binrow= 0; binrow <= nbins; binrow++) {

        covMatrixSyst->SetBinContent(bincol,binrow, (histo1->GetBinContent(bincol)-histo2->GetBinContent(bincol))*(histo1->GetBinContent(binrow) - histo2->GetBinContent(binrow)));
      }
  }


return covMatrixSyst;
} 

TH2D* getTotCovariance(std::vector<TH2D*>  covMatrixSet) { 


if (!covMatrixSet.size()) {
  std::cout << "Input covariance matrices vector is empty!" << std::endl;
  return 0;
}

int nMat = covMatrixSet.size();

TH2D*  covMatrixTot = (TH2D*) covMatrixSet[0]->Clone(); 

for (int mat = 1; mat < nMat; mat++) {
covMatrixTot->Add(covMatrixSet[mat]);
}


return covMatrixTot;
}




double getChi2(TH1D* histoData, TH1D* histoMC, TH2D* covMatrix ) {

float chi2 = 0;

int ntbins = histoMC->GetNbinsX();
int liveBins = 0;

TAxis *xaxis = histoData->GetXaxis();

if  (histoData->GetNbinsX() != histoMC->GetNbinsX() ) {
    cout << " getCovarianceHisto:: different binning for the two histograms" << endl;
  return 0 ;
}


for (int bin = 0; bin < ntbins; bin++) {

if ( (histoData->GetBinContent(bin+1) == 0) || (histoMC->GetBinContent(bin+1)==0) ) {
    cout << " Bin " << bin << " contains zero entries. Cutting off here. Hate you." << endl;
   liveBins--;
    break;
}

liveBins++;

}

//liveBins = 3;

cout << " liveBins: " << liveBins  << endl;


TVectorT<double> delta(liveBins);

for (int bin = 0; bin < liveBins; bin++) {
delta[bin] = (histoData->GetBinContent(bin+1) - histoMC->GetBinContent(bin+1));
}

                                                        
  TMatrixT<double> covMatrixTot (liveBins,liveBins);                                                            
                                                     


  for (int row = 0; row < liveBins; row++) {
    for (int col = 0; col < liveBins; col++) {
          covMatrixTot(row,col) = covMatrix->GetBinContent(row+1,col+1);

    }
  }

 TMatrixT<double>  unity(liveBins,liveBins);
double det;
  cout << "inverting matrix" << endl;
 TMatrixT<double>  invCovMatrix(liveBins,liveBins);
invCovMatrix = covMatrixTot;
invCovMatrix = invCovMatrix.Invert(&det);
unity = invCovMatrix * covMatrixTot;

TVectorT<double> deltaXinvCovMatrix(liveBins);
deltaXinvCovMatrix = invCovMatrix*delta;

//covMatrixTot.Print();
//invCovMatrix.Print();
//unity.Print();



for (int bin = 0; bin < liveBins; bin++) {
/*
cout << "bin: " << bin  << endl;
cout << "data: " << histoData->GetBinContent(bin+1) << endl;
cout << "mc: " << histoMC->GetBinContent(bin+1) << endl;
cout << "delta: " << delta[bin] << endl;

cout << "covMatrix: " << covMatrixTot[bin][bin] << endl;
cout << "InvcovMatrix: " << invCovMatrix[bin][bin] << endl;
*/
chi2 +=  delta[bin] * deltaXinvCovMatrix[bin]  ;

}

  cout << "chi2: " << chi2/liveBins  << endl;
  
  return chi2/liveBins;
}

