#if !(defined(__CINT__) || defined(__CLING__)) || defined(__ACLIC__)
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdio.h>
using std::cout;
using std::endl;

#include "TRandom.h"
#include "TH1F.h"
#include "TH2F.h"
#include "TPad.h"
#include "TFormula.h"
#include "RooUnfoldResponse.h"
#include "RooUnfoldBayes.h"

#endif

vector<TH1D*> UnfoldVector(vector<TH1D*> hist_vec, /*vector<TH1D*> hist_fakes,*/ RooUnfoldResponse* responseMatrix){
  
  int np = hist_vec.size();
  vector<TH1D*> unfolded_hist;
  for (int i =0; i<np; i++){
    //    RooUnfoldBayes unfoldF (responseMatrix, getEfficiencyCorr(hist_vec[i],fakes[i]), 10);
    RooUnfoldBayes unfoldF (responseMatrix,hist_vec[i],27); 
    unfolded_hist.push_back((TH1D*)unfoldF.Hreco());
  }
  return unfolded_hist;

}

vector<TH1D*> getPoissonError(TH1D* data_hist, int nToys) {
  
  int nBins = data_hist->GetNbinsX();
  vector<TH1D*> poisson_hist;
  
  double cont = 0;

  for (int n = 0; n < nToys; n++) {
    TH1D* varied_hist = (TH1D*) data_hist->Clone();
    for (int i = 1; i <= nBins; i++) {
      cont = gRandom->PoissonD(data_hist->GetBinContent(i));  //smearing original histo with Poisson
      varied_hist->SetBinContent(i,cont);
    }
    poisson_hist.push_back(varied_hist);
  }
  return poisson_hist; 
}

vector<TH2D*> getPoissonMatrixError(TH2D* data_hist, int nToys) {
  
  vector<TH2D*> poisson_hist;
  double cont = 0;
  
  for (int n = 0; n < nToys; n++) {
    TH2D* varied_hist = (TH2D*) data_hist->Clone();
    for (int i = 1; i<=data_hist->GetNbinsX(); i++) {
      for (int j = 1; j<=data_hist->GetNbinsY(); j++){
  cont = gRandom->PoissonD(data_hist->GetBinContent(i,j));  //smearing original histo with Poisson                                                     
  varied_hist->SetBinContent(i,j,cont);
      }
      poisson_hist.push_back(varied_hist);
    }
  }
  return poisson_hist;
}

TH1D* getEfficiencyCorr(TH1D* hdata, TH1D* hreco, TH2D* migMatrix) {

  TH1D* hreco_noFakes = migMatrix->ProjectionX();
  TH1D* efficiency_hist = (TH1D*) hreco->Clone("Efficiency");
  efficiency_hist->Reset();
  TH1D* data_corr = (TH1D*) hdata->Clone("data_corr");

  for (int i = 1; i <=  hreco->GetNbinsX(); i++ ) {
    if (hreco->GetBinContent(i)) efficiency_hist->SetBinContent(i, (hreco_noFakes->GetBinContent(i))/hreco->GetBinContent(i));
    else efficiency_hist->SetBinContent(i,1);
    cout << " efficiency " << efficiency_hist->GetBinContent(i) << endl;
    data_corr->SetBinContent(i,hdata->GetBinContent(i)*efficiency_hist->GetBinContent(i));
  }

  return data_corr;
}

TH1D* getAcceptaceCorr(TH1D* truth, TH2D* mig_hist) {
  TH1D* htruth_noMiss = (TH1D*) mig_hist->ProjectionY();
  TH1D* acc_corr = (TH1D*) truth->Clone("Reco_corr");
  TH1D* acceptance_hist = (TH1D*) truth->Clone("Acceptance");

  
  for (int i = 1; i <=  truth->GetNbinsX(); i++ ) {
    if (truth->GetBinContent(i) - htruth_noMiss->GetBinContent(i))  acceptance_hist->SetBinContent(i, (htruth_noMiss->GetBinContent(i))/truth->GetBinContent(i));
    else acceptance_hist->SetBinContent(i, 1);
    acc_corr->SetBinContent(i,truth->GetBinContent(i)*acceptance_hist->GetBinContent(i));
  }
  
  return acc_corr;
}


TH1D* GetParameters( TH1D* Nom_hist, vector<TH1D*> Var_hist, int mean_rms){
  
  int size_var = Var_hist.size(); 
  int size_bin = Nom_hist->GetNbinsX(); 
  
  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
   
   for (int i=1; i<=size_bin;i++){
     TH1D* hist_toy = new TH1D("hist_toy","hist toy", 10000, -10000, 10000);
     hist_toy->Reset(); 
     for (unsigned int n=0; n <size_var; n++){
       hist_toy-> Fill((((Var_hist[n])->GetBinContent(i))-(Nom_hist->GetBinContent(i)))/(Nom_hist->GetBinContent(i)));
       //       if (i ==1) cout << " je suis la " << (Var_hist[n])->GetBinContent(i) << " nominal " << Nom_hist->GetBinContent(i) << endl;
     }
     if (i==1) hist_toy->Draw(); //cout << " mean " << hist_toy->GetMean() << endl;
     if(mean_rms == 0) {
       hist_diff->SetBinContent(i, hist_toy->GetMean()*100.);}
     else 
       hist_diff->SetBinContent(i, hist_toy->GetRMS()*100.);
     hist_diff->SetBinError(i,0); 
   }
   return hist_diff;
}


vector<TH1D*> getBootstrapToys(TFile* f, string dirname, string hname){

  f->cd((dirname).c_str()); // add string to getHist and get Templates                                                                                        
  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getBootstrapToys> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  TObject* obj ;
  vector<TH1D*> vTemp;

  while ( (key = (TKey*)next()) ) {
    string histoname = ((TH1D*)key->ReadObj())->GetName();
    if (histoname.find((hname+"_toy").c_str())!= std::string::npos)
      {
        vTemp.push_back( (TH1D*)key->ReadObj());
      }
  }
  return vTemp;
}

vector<TH1D*> getSysVariations(TFile* f, string dirname, string hname, string suffix){

  f->cd((dirname).c_str());

  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getHistVar> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  TObject* obj ;
  vector<TH1D*> vTemp;

  while ( (key = (TKey*)next()) ) {
    string histoname = ((TH1D*)key->ReadObj())->GetName();
    if (histoname.find((hname+"_"+suffix).c_str())!= std::string::npos)
      {
      vTemp.push_back( (TH1D*)key->ReadObj());
      }
  }
  return vTemp;
}


TH2D* GetCovMatrixwithToy( TH1D* Unfolded_Hist, vector<TH1D*> Unfolded_Hist_Toy ){

  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();
  
  TH2D*  CovMatrix = new TH2D("Toy_2DCovariance", "Toy_2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
  
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue = 0;
      for(int k=0; k<Unfolded_Hist_Toy.size(); k++){
    MatrixValue = MatrixValue + ( (Unfolded_Hist_Toy[k]->GetBinContent(i) - Unfolded_Hist->GetBinContent(i))/Unfolded_Hist->GetBinContent(i) * (Unfolded_Hist_Toy[k]->GetBinContent(j) - Unfolded_Hist->GetBinContent(j))/Unfolded_Hist->GetBinContent(j));
      }
      CovMatrix->SetBinContent(i,j, MatrixValue / ( Unfolded_Hist_Toy.size() ));
      
    }
  }
  
  return CovMatrix; 
}

void UnfoldpTW() {

  string filename = "https://hep.ph.liv.ac.uk/~jkretz/mergetest.root";
  TFile* fInput= TFile::Open(filename.c_str());
  
  TH2D* mig_hist = (TH2D*) fInput->Get("/signalmc/WpT_Reco_v_Truth_13TeV"); 
  TH1D* reco_hist = (TH1D*) fInput->Get("/signalmc/WpT_Reco");
  TH1D* truth_hist = (TH1D*) fInput->Get("/signalmc_Truth/WpT_Truth_13TeV");
  TH1D* data_hist = (TH1D*) fInput->Get("data/WpT_Reco"); 
  cout << " truth hist bins " << truth_hist->GetXaxis()->GetNbins() << endl;
  RooUnfoldResponse *responseM;
  responseM = new RooUnfoldResponse(0,0,mig_hist,"WpT_UNFOLD","WpT_UNFOLD");
  
  //TH1D* fakes_hist = (TH1D*) fInput->Get("/signalmc_passReco_failTruth/WpT_Reco");
  //  TH1D* miss_hist = (TH1D*) fInput->Get("/signalmc_failReco_passTruth/WpT_Truth_13TeV");
  //  RooUnfoldBayes unfoldF (responseM, getEfficiencyCorr(data_hist,reco_hist,mig_hist), 100);                                                                                                            
  RooUnfoldBayes unfoldF (responseM,getEfficiencyCorr(data_hist,reco_hist,mig_hist) , 27);
  TH1D* unfolded_data= (TH1D*) unfoldF.Hreco();

    RooUnfoldBayes unfoldMC (responseM, getEfficiencyCorr(reco_hist,reco_hist,mig_hist), 100);                                                                      
  //RooUnfoldBayes unfoldMC (responseM, reco_hist,27);
  TH1D* unfolded_MC= (TH1D*) unfoldMC.Hreco();
  vector <TH1D*> data_hist_Toy ;
  string DirName = "data_toy" ;
  string Hname   = "WpT_Reco" ;

  data_hist_Toy = getBootstrapToys( fInput, DirName, Hname);
  vector<TH1D*> unfolded_toys = UnfoldVector(data_hist_Toy, responseM);
  TCanvas c;
  c.cd();
  //  unfolded_data->GetXaxis()->SetRangeUser(0,30); 
  //  unfolded_data->SetMarkerStyle(2);
  unfolded_data->SetLineWidth(3);
  truth_hist = getAcceptaceCorr (truth_hist, mig_hist);
  truth_hist->SetLineColor(kRed);
  truth_hist->GetXaxis()->SetRangeUser(0,100);
  unfolded_data->GetXaxis()->SetRangeUser(0,100);
  truth_hist->Draw("hist");
  unfolded_data->Draw("hist,same");
  c.SaveAs("truth_unfolded.pdf"); 
  
  c.cd(); 
  truth_hist->SetLineColor(kRed);
  truth_hist->Draw("hist");
  unfolded_MC->Draw("hist,same");
  c.SaveAs("truth_unfoldedReco.pdf");
  
  c.cd();
  unfolded_data->Draw();

  int size_var = unfolded_toys.size();
  
  for (unsigned int n=0; n <size_var; n++){
    
    unfolded_toys[n]->SetLineColor(n+2); 
    unfolded_toys[n]->Draw("same"); 
    
  }
  c.SaveAs("bootstraptestUnf.pdf"); 
  //unfoldF.PrintTable (cout, truth_hist);
  
  /*unfoded_data->SetLineColor(kRed);
  unfolded_data->GetXaxis()->SetRangeUser(0,100);
  
  unfolded_data->Draw();
  
  reco_hist->SetLineColor(kBlue);
  reco_hist->Draw("SAME");
  truth_hist->SetLineStyle(2);
  truth_hist->SetLineColor(8);
  truth_hist->Draw("SAME");
  */
  
  c.cd(); 
  TH1D* bias_toys=  GetParameters( unfolded_data, unfolded_toys, 0 );
  bias_toys->Draw(); 
  c.SaveAs("BiasRelToys.pdf");
  c.cd(); 
  TH1D* rms_toys=  GetParameters( unfolded_data, unfolded_toys, 1);
  rms_toys->SetLineColor(kRed);
  rms_toys->Draw(); 
  c.SaveAs("RMSRelToys.pdf");
  /*
  
  // Get Covariance Matrix with Toy :
  vector<TH1D*> unfolded_toys = UnfoldVector(data_hist_Toy, responseM);
  */
  TH2D* CovMatrix;
  CovMatrix = GetCovMatrixwithToy( unfolded_data, unfolded_toys);
  c.cd(); 
  CovMatrix->Draw("colz");
  c.SaveAs("covMatrix.pdf");

  // get poisson rms 
  vector<TH1D*> hist_poisson = getPoissonError(data_hist,100); 
  vector<TH1D*> unfolded_poisson = UnfoldVector(hist_poisson, responseM);
  TH1D* rms_poisson=  GetParameters( unfolded_data, unfolded_poisson, 1 );
  c.cd(); 
  rms_poisson->Draw();
  rms_toys->Draw("same"); 
  c.SaveAs("RMSRelToysPoisson.pdf"); 
  // get poisson matrix 
  //  vector<TH2D*> getPoissonMatrixError(TH2D* data_hist, int nToys); 

  

}
#ifndef __CINT__
int main () { UnfoldpTW(); return 0; }  // Main program when run stand-alone                                                                                                                                                         
#endif
