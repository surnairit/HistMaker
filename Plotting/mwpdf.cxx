#include <cmath>
#include <iostream>
#include <fstream>
#include <vector>
#include "TString.h"
#include "TMath.h"
#include <map>
#include <stdio.h>      
#include <stdlib.h>     
#include "AnalysisMacros_7tev.cxx"
#include "mWPDFcorr.h"
using namespace std;

void pdf7tev(string obs_input = "muPtsmeared", string pdf_type = "PDFset108"){
  
  double xmin, xmax;
  if(obs_input.find("muPt")!= std::string::npos || obs_input.find("lpt")!= std::string::npos){
    xmin = 30000; xmax = 50000; 
  }
  else if (obs_input.find("mT")!= std::string::npos){
    xmin = 60000; xmax = 100000; 
  }
  cout << " fitting range " << xmin << " to " << xmax << endl;

  vector<double> shift7_Wp = shiftPDF("/afs/cern.ch/work/a/andari/Outputs_Nancy/testPDF_smearing_7TeV_Wplenu_new_pdfnew_pTcut.root",obs_input, xmin, xmax, pdf_type);
  vector<double> shift7_Wm = shiftPDF("/afs/cern.ch/work/a/andari/Outputs_Nancy/testPDF_smearing_7TeV_Wminenu_new_pdfnew_pTcut.root", obs_input, xmin, xmax,pdf_type);
  
}

vector<double> shiftPDF(string filename, string obs="muPtsmeared", double xmin = 30000, double xmax = 50000, string PDFset = "PDFset108"){
  
  TFile* fTemp= TFile::Open(filename.c_str());
  TFile* fpsd = TFile::Open(filename.c_str()); 
  vector<TH1*> vh  = getHistVariations(fpsd, obs,PDFset);
  vector<double> bias;
  vector<TH1*> vtmp  = getTemplates(fTemp, obs, bias);
  for(unsigned int k=0; k<vtmp.size(); k++) {
    vtmp[k]->SetDirectory(0);
    vtmp[k]->Scale(1./vtmp[k]->Integral());
    vtmp[k]->GetXaxis()->SetRangeUser(xmin,xmax);
    cout << (vtmp[k])->GetName() << endl;
  }

  for(unsigned int j=0; j<vh.size(); j++) {
    vh[j]->SetDirectory(0);
    vh[j]->Scale(1./vh[j]->Integral());
    vh[j]->GetXaxis()->SetRangeUser(xmin,xmax);
  }
  
  TH1* hnominal;
  if (PDFset.find("PDFset108")!= std::string::npos){ hnominal = (TH1*)(fTemp->Get(("TruthSelection_WeightVariations/"+obs+"_cut7_dM000_dG000").c_str()));  
    hnominal->Scale(1./hnominal->Integral());
    hnominal->GetXaxis()->SetRangeUser(xmin,xmax);
  }
  else hnominal = (TH1*)((vh[0])->Clone());
  
  cout << " hnominal = " << hnominal->GetName() << endl;
  
  pair<double,double> mw_val_err = fitmW(vtmp, bias, hnominal); 
  cout << "valeur de la masse " << mw_val_err.first << " +/- " << mw_val_err.second << endl;  
  double mnom = mw_val_err.first; 
  double errnom = mw_val_err.second;
  
  vector<double> errPDF = deltaMw(vh, vtmp, bias, mnom, kValue);
  
  string chargename;
  if (filename.find("Wpl")!=std::string::npos) chargename = "plus";
  else if (filename.find("Wmin")!=std::string::npos) chargename = "minus";
  if (filename.find("2TeV")!=std::string::npos) chargename = chargename+"_2TeV";
  else if (filename.find("7TeV")!=std::string::npos) chargename = chargename+"_7TeV"; 
  else if (filename.find("5TeV")!=std::string::npos) chargename = chargename+"_5TeV";
  else if (filename.find("13TeV")!=std::string::npos) chargename = chargename+"_13TeV";
  else if (filename.find("27TeV")!=std::string::npos) chargename = chargename+"_27TeV";
  chargename = chargename+"_"+obs;
  string inputname = PDFset;
  InputCombi(mnom,errnom,vh,errPDF,inputname,chargename);
  
  for(unsigned int kid=0; kid<errPDF.size(); kid++) {
    cout << errPDF[kid] << endl;
  }
  
  cout << " error pdf size " << errPDF.size() << endl;
  double scale68=1.; 
  if (PDFset.find("PDFset108")!= std::string::npos || PDFset.find("PDFset110")!= std::string::npos || PDFset.find("PDFset130")!= std::string::npos) scale68 =1.645;   
  cout << " scale 68 " << scale68 << endl;
  double tot  = getError(errPDF, kOffset, scale68);
  cout << " l'erreur totale " << tot << endl;
  
  fTemp->Close(); 
  return errPDF; 
} 
