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

//int nb_iter;
bool fine_bin=0;
bool do_sys=1;
bool do_bootstrap=1;
bool do_Bias = 1;
bool bias_usePred = 1; //Jan's files by default at the momemnt (can be valid for Sherpa, DYTurbo (5TeV only) 
bool bootstrap_sys = 0; 
/*unsigned int sqrts = 5; //13; 
int channel_emu=0; //1 for muons 
int charge_pm = 0; // 1 for negative */
//string Hname = "ZpT_Reco_v_Truth";
//string H1Dname   = "ZpT_Reco";   // Change to include binning for Z
bool doReco_plots=1;
bool do_FULLNP=1;
string version="v20191219";

TH1F* SumHistsQuad(vector <TH1F*> histos){
        TH1F* plot = (TH1F*)histos[0]->Clone();
        for(int i= 1; i<histos[0]->GetNbinsX()+1; i++){
                float SqureSumBin = 0.0;
                for(int j=0; j< histos.size(); j++){
                        SqureSumBin += pow(histos[j]->GetBinContent(i),2);

                }
                plot->SetBinContent(i,sqrt(SqureSumBin));
                plot->SetBinError(i,0);
        }
 return plot;
}

vector<TH1D*> UnfoldVector(vector<TH1D*> hist_vec, RooUnfoldResponse* responseMatrix, int nb_iter){
  
  int np = hist_vec.size();
  vector<TH1D*> unfolded_hist;
  for (int i =0; i<np; i++){
    RooUnfoldBayes unfoldF(responseMatrix,hist_vec[i],nb_iter);
    unfolded_hist.push_back((TH1D*)unfoldF.Hreco());
  }
  return unfolded_hist;
  
}

vector<TH1D*> UnfoldVectResp(vector<TH1D*> hist_vec, vector<RooUnfoldResponse*> responseMatrix, int nb_iter){

  int np = responseMatrix.size();
  vector<TH1D*> unfolded_hist;
  for (int i =0; i<np; i++){
    RooUnfoldBayes unfoldF (responseMatrix[i],hist_vec[i],nb_iter);
    unfolded_hist.push_back((TH1D*)unfoldF.Hreco());
    unfolded_hist[i]->SetName(hist_vec[i]->GetName()); 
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

TH1D* getEfficiencyCorr(TH1D* hdata, TH1D* hreco, TH2D* migMatrix,bool rename) {

  TH1D* hreco_noFakes = migMatrix->ProjectionX();
  TH1D* efficiency_hist = (TH1D*) hreco->Clone("Efficiency");
  efficiency_hist->Reset();
  TH1D* data_corr = (TH1D*) hdata->Clone("data_corr");
  data_corr->Reset(); 
  for (int i = 1; i <=  hreco->GetNbinsX(); i++ ) {
    if (hreco->GetBinContent(i)!=0) efficiency_hist->SetBinContent(i, (hreco_noFakes->GetBinContent(i))/hreco->GetBinContent(i));
    else efficiency_hist->SetBinContent(i,1);
    data_corr->SetBinContent(i,hdata->GetBinContent(i)*efficiency_hist->GetBinContent(i));
    data_corr->SetBinError(i,hdata->GetBinError(i));
    if (rename) data_corr->SetName(hreco->GetName());
}

  return data_corr;
}

TH1D* getAcceptanceCorr(TH1D* truth_corr,TH1D* truth, TH2D* mig_hist) {
  TH1D* htruth_noMiss = (TH1D*) mig_hist->ProjectionY();
  TH1D* acc_corr = (TH1D*) truth_corr->Clone("acc_corr");
  acc_corr->Reset();
  TH1D* acceptance_hist = (TH1D*) truth->Clone("Acceptance");
  acceptance_hist->Reset();

  for (int i = 1; i <=  truth->GetNbinsX(); i++ ) {
    if (truth->GetBinContent(i)!=0)  acceptance_hist->SetBinContent(i, (htruth_noMiss->GetBinContent(i))/truth->GetBinContent(i));
    else acceptance_hist->SetBinContent(i, 1);
    acc_corr->SetBinContent(i,truth_corr->GetBinContent(i)*acceptance_hist->GetBinContent(i));
//    acc_corr->SetBinError(i,truth_corr->GetBinError(i));
  }

  return acc_corr;
}

TH1D* getInvAcceptanceCorr(TH1D* truth_corr,TH1D* truth, TH2D* mig_hist) {
  TH1D* htruth_noMiss = (TH1D*) mig_hist->ProjectionY();
  TH1D* acc_corr = (TH1D*) truth_corr->Clone("acc_corr");
  acc_corr->Reset();
  acc_corr->SetName(truth_corr->GetName());    
  TH1D* acceptance_hist = (TH1D*) truth->Clone("Acceptance");
  acceptance_hist->Reset();

  for (int i = 1; i <=  truth->GetNbinsX(); i++ ) {
    if (truth->GetBinContent(i)!=0)  acceptance_hist->SetBinContent(i, (htruth_noMiss->GetBinContent(i))/truth->GetBinContent(i));
    else acceptance_hist->SetBinContent(i, 1);
    acc_corr->SetBinContent(i,truth_corr->GetBinContent(i)/acceptance_hist->GetBinContent(i));
  }

  return acc_corr;
}

TH1D* GetParameters( TH1D* Nom_hist, vector<TH1D*> Var_hist, int mean_rms_tot){
  
  int size_var = Var_hist.size(); 
  int size_bin = Nom_hist->GetNbinsX(); 
  
  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
  hist_diff->Reset();
  TH1D* hist_toy = new TH1D("hist_toy","hist toy", 10000, -10000, 10000);
   for (int i=1; i<=size_bin;i++){
     hist_toy->Reset(); 
     double sigma2 =0;
     
     for (unsigned int n=0; n <size_var; n++){
       //       cout << " var " <<  Var_hist[n]->GetBinContent(i) << " nom " << Nom_hist->GetBinContent(i) << endl;
       if(TMath::IsNaN(Var_hist[n]->GetBinContent(i)) || Nom_hist->GetBinContent(i)==0 || TMath::IsNaN(Nom_hist->GetBinContent(i))) continue;  
       double diff_rel =  (Var_hist[n]->GetBinContent(i)-Nom_hist->GetBinContent(i))/(Nom_hist->GetBinContent(i));
       // cout << " je suis variation n " << n << " je suis bin i " << i << " et la difference  diff_rel " << diff_rel << " histo " << Var_hist[n] << endl;
       //       if(TMath::IsNaN(Var_hist[n]->GetBinContent(i)) || Nom_hist->GetBinContent(i)==0 || TMath::IsNaN(Nom_hist->GetBinContent(i))) continue;
       sigma2 += diff_rel*diff_rel;       
       hist_toy-> Fill(diff_rel); 
     }
     
     //     if (i==1) hist_toy->Draw(); //cout << " mean " << hist_toy->GetMean() << endl;
     
     if(mean_rms_tot == 0) {
       hist_diff->SetBinContent(i, hist_toy->GetMean()*100.);}
     else if (mean_rms_tot == 1) {
       hist_diff->SetBinContent(i, hist_toy->GetRMS()*100.);}
     else if (mean_rms_tot == 2) {
       // cout << " sigma 2 " << sqrt(sigma2)*100. << endl;
       hist_diff->SetBinContent(i, sqrt(sigma2)*100.);}
     
       hist_diff->SetBinError(i,0); 
   }
   return hist_diff;
}


//vector<TH1*> getSysVariations(string filename, string dirname, string hname, string suffix){
vector<TH1*> getSysVariations(TFile* f, string dirname, string hname, string suffix){
//  TFile* f= TFile::Open(filename.c_str());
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
    
    
    string suffix2;
    string suffix3; 
    if (suffix == "down") suffix2 = "1DN", suffix3 = "Down"; 
    else if (suffix == "up") suffix2 = "1UP", suffix3 = "Up"; 
    
    
    if ( (keyname.find((hname).c_str())!= std::string::npos) && ( (keyname.find((suffix).c_str())!= std::string::npos) || (keyname.find((suffix2).c_str())!= std::string::npos) || (keyname.find((suffix3).c_str())!= std::string::npos))) {
      string end_cut;
      if (keyname.find((suffix).c_str())!= std::string::npos) end_cut = suffix;
      else if (keyname.find((suffix2).c_str())!= std::string::npos) end_cut = suffix2;
      else if (keyname.find((suffix3).c_str())!= std::string::npos) end_cut = suffix3;
      std::string start_delim = hname;
      unsigned first_delim_pos = keyname.find(start_delim);   
      unsigned end_pos_of_first_delim = first_delim_pos + start_delim.length()+1;                                                                                                                 
      unsigned last_delim_pos = keyname.find(end_cut);                                                                                                                                                  
      string idbias = keyname.substr(end_pos_of_first_delim-1,last_delim_pos - end_pos_of_first_delim);
      TH1* histo_fill = (TH1*)key->ReadObj(); 
      histo_fill->SetName(idbias.c_str());
      vTemp.push_back(histo_fill);
    }
  }
    return vTemp;
}

vector<TH1*> getSysVarFromFiles(string fileList, string dirname, string hname) {

  string line;
  ifstream myfile(fileList.c_str());
  vector<TH1*> vTemp;

  while ( getline (myfile,line) ) {

    TFile* f = TFile::Open(line.c_str());
    if(!f) continue;					
    string filename = line.c_str();		       
    std::string start_delim = "_var";
    std::string stop_delim = ".root";
    string partbias; 
    unsigned first_delim_pos = filename.find(start_delim);
    if (!((filename.find(start_delim))!=std::string::npos)) partbias = "nominal";	
    else {
    unsigned end_pos_of_first_delim = first_delim_pos + 1;
    unsigned last_delim_pos = filename.find(stop_delim);
    partbias = filename.substr(end_pos_of_first_delim,
			       last_delim_pos - end_pos_of_first_delim); }
    TH1* h = (TH1*)f->Get((dirname+"/"+hname).c_str());
    if(!h) continue;
    h->SetDirectory(0);			       
    h->SetName(partbias.c_str());
    vTemp.push_back(h);
    
  }
  return vTemp;

}


vector<TH1*> getBkgVarFiles(string fileList, string dirname){
  string line; 
  ifstream myfile(fileList.c_str());
  vector<TH1*> vTemp;
  TFile* f = TFile::Open(dirname.c_str());
  while ( getline (myfile,line) ) {
    TH1* h = (TH1*)f->Get(("DataSubtrBackrounds/"+line).c_str());
    //    cout << " h get name bkg " << h->GetName() << endl;
    if(!h) continue;
    h->SetDirectory(0);
    vTemp.push_back(h);
  }
  return vTemp;
  
}

TH1D* SumHists(string Dir, string txtfile, string hname) {
  
  string line;
  string inFile;
  vector<TH1*> vTemp;
  ifstream myfile(txtfile.c_str());

  while ( getline(myfile,line) ) {
    inFile = Dir+line;
    TFile* f = TFile::Open(inFile.c_str());
    if(!f) continue;
    TH1D* h = (TH1D*)f->Get(hname.c_str());
    
    if(!h) continue;
    h->SetDirectory(0);
    vTemp.push_back(h);
  }
  
  TH1D* hist = (TH1D*) vTemp[0]->Clone();
  for (int i = 1;i<vTemp.size(); i++){
    hist->Add(vTemp[i]);
  }
  return hist;
}

TH2D* SumHists_2D(string Dir, string txtfile, string hname) {
  
  string line;
  string inFile;
  vector<TH2*> vTemp;
  ifstream myfile(txtfile.c_str());

  while ( getline(myfile,line) ) {
    inFile = Dir+line;
    TFile* f = TFile::Open(inFile.c_str());
    if(!f) continue;
    TH2D* h = (TH2D*)f->Get(hname.c_str());
    
    if(!h) continue;
    h->SetDirectory(0);
    vTemp.push_back(h);
  }
  
  TH2D* hist = (TH2D*) vTemp[0]->Clone();
  for (int i = 1;i<vTemp.size(); i++){
    hist->Add(vTemp[i]);
  }
  return hist;
}

TH2D* GetCovMatrixwithToy( TH1D* Unfolded_Hist, vector<TH1D*> Unfolded_Hist_Toy ){

  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();
  
  TH2D*  CovMatrix = new TH2D("Toy_2DCovariance", "Toy_2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
  
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue = 0;
      for(int k=0; k<Unfolded_Hist_Toy.size(); k++){
	if(Unfolded_Hist->GetBinContent(i)!=0 && Unfolded_Hist->GetBinContent(j)!=0)
	  MatrixValue = MatrixValue + ( (Unfolded_Hist_Toy[k]->GetBinContent(i) - Unfolded_Hist->GetBinContent(i))* (Unfolded_Hist_Toy[k]->GetBinContent(j) - Unfolded_Hist->GetBinContent(j)));
      }
      CovMatrix->SetBinContent(i,j, MatrixValue / ( Unfolded_Hist_Toy.size() ));
      
    }
  }
  
  return CovMatrix; 
}

TH2D* GetCovMatrixwithToy( TH1D* Unfolded_Hist, vector<TH1*> Unfolded_Hist_Toy ){

  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();

  TH2D*  CovMatrix = new TH2D("Toy_2DCovariance", "Toy_2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
  
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue = 0;
      for(int k=0; k<Unfolded_Hist_Toy.size(); k++){
        if(Unfolded_Hist->GetBinContent(i)!=0 && Unfolded_Hist->GetBinContent(j)!=0)
	  MatrixValue = MatrixValue + ( (Unfolded_Hist_Toy[k]->GetBinContent(i) - Unfolded_Hist->GetBinContent(i))* (Unfolded_Hist_Toy[k]->GetBinContent(j) - Unfolded_Hist->GetBinContent(j)));
      }
      CovMatrix->SetBinContent(i,j, MatrixValue / ( Unfolded_Hist_Toy.size() ));
      
    }
  }
  
  return CovMatrix;
}

TH2D* getCorrelationMatrix(TH2D* cov) {
  
  TH2D* rho = (TH2D*) cov->Clone("correlation");
  rho->Reset();
  int nbins = rho->GetNbinsX();
  for(int i=1; i<=nbins; i++){
    for(int j=1; j<=nbins; j++) {
      if (cov->GetBinContent(i,i)!=0 && cov->GetBinContent(j,j)!=0)
	rho->SetBinContent( i, j, cov->GetBinContent(i,j)/sqrt(cov->GetBinContent(i,i)*cov->GetBinContent(j,j)) );
    }
  }
  return rho;
  
}

vector<TH2D*> GetCovMatrix(TH1D* Unfolded_Hist, vector<TH1D*> Unfolded_sys){
  
  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();
  
  vector<TH2D*> CovMatrix;

  for(int k=0; k<Unfolded_sys.size(); k++){				
    TH1D* unfsysk = (TH1D*)Unfolded_sys[k]->Clone("unfsysk");
    unfsysk->Add(Unfolded_Hist,-1);  
    //    Unfolded_sys[k]->Add(Unfolded_Hist,-1);
    TH2D*  PerCovMatrix = new TH2D("2DCovariance", "2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
    PerCovMatrix->Reset();
    for(int i = 1 ; i <= ntbins ; i++){
      for(int j = 1 ; j <= ntbins ; j++){
	double MatrixValue = unfsysk->GetBinContent(i) * unfsysk->GetBinContent(j);
	PerCovMatrix->SetBinContent(i,j, MatrixValue);
      }
    }
    CovMatrix.push_back(PerCovMatrix);
    unfsysk->Reset();
  }
  return CovMatrix;
  
}

vector<TH2D*> GetCovMatrix(TH1D* Unfolded_Hist, vector<TH1*> Unfolded_sys){

  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();

  vector<TH2D*> CovMatrix;

  for(int k=0; k<Unfolded_sys.size(); k++){     
    TH1D* unfsysk = (TH1D*)Unfolded_sys[k]->Clone("unfsysk");
    unfsysk->Add(Unfolded_Hist,-1);
    //    Unfolded_sys[k]->Add(Unfolded_Hist,-1);                                                                                                                                                         
    TH2D*  PerCovMatrix = new TH2D("2DCovariance", "2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
    PerCovMatrix->Reset();
    for(int i = 1 ; i <= ntbins ; i++){
      for(int j = 1 ; j <= ntbins ; j++){
        double MatrixValue = unfsysk->GetBinContent(i) * unfsysk->GetBinContent(j);
        PerCovMatrix->SetBinContent(i,j, MatrixValue);
      }
    }
    CovMatrix.push_back(PerCovMatrix);
    unfsysk->Reset();
  }
  return CovMatrix;

}

TH2D* GetCovMatrixBias(TH1D* Unfolded_Hist, TH1D* RewHist){
  
  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();
  
  TH2D* CovMatrix = new TH2D("2DCovariance", "2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray()); 			
  TH1D* biasErr = (TH1D*)Unfolded_Hist->Clone("biasErr");
  biasErr->Add(RewHist,-1);  
 
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue = biasErr->GetBinContent(i) * biasErr->GetBinContent(j);
      CovMatrix->SetBinContent(i,j, MatrixValue);
    }
  }
  
  return CovMatrix;  
}

TH2D* SumCovMatrix(vector<TH2D*> SysCovMatrix){
 
  int ntbins = (SysCovMatrix[0])->GetXaxis()->GetNbins();
  
  TH2D* CovMatrix = (TH2D*)(SysCovMatrix[0])->Clone("CovMatrix");
  CovMatrix->Reset();
  
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue=0;
      for(int k=0; k<SysCovMatrix.size(); k++){
	MatrixValue = MatrixValue+(SysCovMatrix[k])->GetBinContent(i,j);
      }
      CovMatrix->SetBinContent(i,j,MatrixValue);
    }
  }
  return CovMatrix;
}

TH1D* GetQuadSum( TH1D* Nom_hist, vector<TH1*> Var_hist, bool doabs=false, bool dopercent=true){
  
  int size_var = Var_hist.size(); 
  int size_bin = Nom_hist->GetNbinsX(); 
  
  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
  hist_diff->Reset();

  for (int i=1; i<=size_bin;i++) {
    double err = 0.;
    for (unsigned int n=0; n <size_var; n++) {
      if (Nom_hist->GetBinContent(i)==0 || TMath::IsNaN(Nom_hist->GetBinContent(i))) continue;
      //      cout << " diff rel " << ((Var_hist[n]->GetBinContent(i) - Nom_hist->GetBinContent(i))/Nom_hist->GetBinContent(i)) << endl;
      if(!doabs)
	err += ((Var_hist[n]->GetBinContent(i) - Nom_hist->GetBinContent(i))/Nom_hist->GetBinContent(i))*((Var_hist[n]->GetBinContent(i)- Nom_hist->GetBinContent(i))/Nom_hist->GetBinContent(i));
      else
	err += (Var_hist[n]->GetBinContent(i)- Nom_hist->GetBinContent(i))*(Var_hist[n]->GetBinContent(i)- Nom_hist->GetBinContent(i));
      //      if(i==1) cout << n << " " << Var_hist[n]->GetBinContent(i) << " / " << Nom_hist->GetBinContent(i) << " " << Var_hist[n]->GetName() << endl;
    }
    err = sqrt(err);
    if(dopercent)
      err *= 100;
    hist_diff->SetBinContent(i, err);
    hist_diff->SetBinError(i,0.); 
  }
  return hist_diff;
}

TH1D* GetSpread( TH1D* Nom_hist, vector<TH1*> Var_hist, int mean_rms){
  
  int size_var = Var_hist.size(); 
  int size_bin = Nom_hist->GetNbinsX(); 
  
  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
  hist_diff->Reset();

  TH1D* hist_toy = new TH1D("hist_toy","hist toy", 10000, -10000, 10000);
   
  for (int i=1; i<=size_bin;i++){
    hist_toy->Reset(); 
    for (unsigned int n=0; n <size_var; n++)
      hist_toy-> Fill((((Var_hist[n])->GetBinContent(i))-(Nom_hist->GetBinContent(i)))/(Nom_hist->GetBinContent(i)));
    //    if (i==1) hist_toy->Draw(); //cout << " mean " << hist_toy->GetMean() << endl;
    if(mean_rms == 0) {
      hist_diff->SetBinContent(i, hist_toy->GetMean()*100.);}
    else 
      hist_diff->SetBinContent(i, hist_toy->GetRMS()*100.);
    hist_diff->SetBinError(i,0); 
  }
  return hist_diff;
}

TH1D* movingAverage(TH1D* hIn, int npoints, TH2D* cov=0x0) {

  if(TMath::Even(npoints)) {
    std::cout << "npoints should be odd! returning 0x0" << std::endl;
    return 0x0;
  }

  int nbins = hIn->GetNbinsX();
  const TArrayD* array = hIn->GetXaxis()->GetXbins();
  int npts = npoints;

  if(!cov) {
    cout << "Diagonal covariance from bin errors" << endl;
    cov = new TH2D("cov","cov",nbins,array->GetArray(),nbins,array->GetArray());
    for(int i=1; i<=hIn->GetNbinsX(); i++)
      cov->SetBinContent(i,i,hIn->GetBinError(i)*hIn->GetBinError(i));
  } else
    cout << "Full covariance" << endl;

  TH1D* hOut = (TH1D*) hIn->Clone("hOut");
  hOut->Reset();

  for(int i=1; i<=hIn->GetNbinsX(); i++) {

    int idist = TMath::Min(i-1,nbins-i)+1;
    npts = TMath::Min(npoints, 2*idist-1);
    int nhalf = (npts-1)/2;

    TVectorT<double> vec(npts);
    TMatrixT<double> mat(npts,npts);

    for(int j=0; j<npts; j++) {
      int ibinx = i - nhalf + j;
      vec(j) = hIn->GetBinContent(ibinx);
      for(int k=0; k<npts; k++) {
        int ibiny = i - nhalf + k ;
        mat(j,k) = cov->GetBinContent(ibinx,ibiny);
      }
    }

    mat.Print();

    mat.Invert();
    TVectorT<double> ave = mat*vec;
    hOut->SetBinContent(i, ave.Sum()/mat.Sum());

  }

  return hOut;

}

TH2D* getReweightedMatrix (TH2D* matrix, TH1D* ratio, double x_max_fit, int method){  

  TH2D* rew_matrix = (TH2D*) matrix->Clone("rew_matrix");
  rew_matrix->Reset();

  TF1 *func = new TF1("func","pol4",0,x_max_fit);  
  ratio->Fit("func","R");
  
  TF1 *fit = ratio->GetFunction("func");
  fit->Write();
  Double_t binCenter;

  for (unsigned int ix=1; ix<=matrix->GetNbinsX(); ix++) {
    for (unsigned int iy=1; iy<=matrix->GetNbinsY(); iy++) {      
      if (method == 0) // using bin content of data/mc
	rew_matrix->SetBinContent(ix, iy,  matrix->GetBinContent(ix, iy) * ratio->GetBinContent(iy) ); 
      else{ // using fit 
	binCenter = matrix->GetYaxis()->GetBinCenter(iy);
	if (binCenter < x_max_fit)
	  rew_matrix->SetBinContent(ix, iy, matrix->GetBinContent(ix, iy) * func->Eval(binCenter) );
	else
	  rew_matrix->SetBinContent(ix, iy, matrix->GetBinContent(ix, iy) * func->Eval(x_max_fit) );
      }
    }
  }
  return rew_matrix;
}
TH2D* getReweightedMatrixComb (TH2D* matrix, TF1 *func){  

  TH2D* rew_matrix = (TH2D*) matrix->Clone("rew_matrix");
  rew_matrix->Reset();
  double x_min = func->GetXmin();
  double x_max = func->GetXmax();

  Double_t binCenter;

  for (unsigned int ix=1; ix<=matrix->GetNbinsX(); ix++) {
    for (unsigned int iy=1; iy<=matrix->GetNbinsY(); iy++) {      
    
      binCenter = matrix->GetYaxis()->GetBinCenter(iy);
      if ( binCenter < x_max)
	rew_matrix->SetBinContent(ix, iy, matrix->GetBinContent(ix, iy) * func->Eval(binCenter) );
      else
	rew_matrix->SetBinContent(ix, iy, matrix->GetBinContent(ix, iy) );     
    }
  }
  return rew_matrix;
}

TH1D* getBias(TH1D *h1, TH1D *h2){
  TH1D* hist_diff = (TH1D*) h1->Clone("hist_diff");
  for (int i=1; i<=h1->GetNbinsX();i++){
     Double_t diff_rel = (h1->GetBinContent(i)-h2->GetBinContent(i))/h2->GetBinContent(i);
     hist_diff->SetBinContent(i, diff_rel*100.);
  }
  return hist_diff;
}


void Unfold2pTZ(int channel_emu, int bin, int sqrts, int nb_iter) {

  // channel_emu = 0 for Zee, 1 for Zmumu
  // bin = 2 for 2 GeV bins, 5 for 5 GeV bins, 1 for "finer" bins, 0 for "special" bins
  // sqrts = 5 for 5 TeV, 13 for 13 TeV
  cout << "N of Iteration " << nb_iter << endl; 
  
  string MainDir, BG_list, sqrts_dir, ll_dir, ll_hist, bin_dir, BinDir, subDirData, subDirMC, Nom_dir, BiasDir;
  string filename_BS, filenameMC_BS, DirName, DirNameNom, bias_subdir, BkgVar_file;
  string dataname, mcname, mcname_bias, filename_data, filename_MC;
  string data_1d, uT_data1d, mig_2d, truth_fid_1d, truth_all_1d, reco_1d, uTreco_1d, uTreco_truth_1d, uTmig_2d, Hname, H1Dname, uTHname, uTH1Dname;
  MainDir = "/eos/user/m/meli/LowMuWZAnalysis/histograms_WZ/"+version+"_pTZvariations/";
  BiasDir = "/afs/cern.ch/user/l/ludovica/public/BIASinput/";

  //name of variation for bias studies from Jan's reweighting
  string variation = "bias_DATA";
  // ex.: Pythia8_AZ, Sherpa, highy, highyhighpt  

  if (sqrts ==5){ // 5 TeV
    sqrts_dir = "5TeV";
    dataname = "data17_WZ_lowMu_repro_5TeV.root";
    bias_subdir = "JANtest/";

    if (channel_emu == 0){ // Z to ee
      cout<<"5TeV Zee channel"<<endl;
      ll_dir = "zee";
      ll_hist = "Zee";
      mcname = "mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374.root";
      // Bias files using Sherpa and DYTurbo
      // mcname_bias = "mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374_sherpaRWE.root";
      // mcname_bias = "mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374_DYTurboNNL.root";
      // Bias files using Jan's variations 
      mcname_bias = bias_subdir + "mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374_zee_MC_5TeV_"+variation+".root";
      DirName = "ZeeSelection_WeightVariations";
      DirNameNom = "ZeeSelection";
    }
    else { // Z to mumu
      cout<<"5TeV Zmumu channel"<<endl;
      ll_dir = "zmumu";
      ll_hist = "Zmumu";
      mcname = "mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665.root";
      // Bias files using Sherpa and DYTurbo
      //  mcname_bias = "mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665_sherpaRWE.root";
      //  mcname_bias = "mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665_DYTurboNNL.root";
      // Bias files using Jan's variations 
      mcname_bias = bias_subdir + "mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665_zmumu_MC_5TeV_"+variation+".root";
      DirName = "ZmumuSelection_WeightVariations";
      DirNameNom = "ZmumuSelection";
    }
  }

  else if (sqrts == 13){ // 13 TeV
    sqrts_dir = "13TeV";
    dataname = "data1718_WZ_lowMu_13TeV.root";
    bias_subdir = "13TeV/JANtest/";  

    if (channel_emu == 0){ // Z to ee
      ll_dir = "zee";
      ll_hist = "Zee";
      mcname = "mc16_13TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e3601_e5984_s3126_r10244+r11165_r10210_p3665.root";
      // Bias files using Jan's variations    
      mcname_bias = bias_subdir + "mc16_13TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e3601_e5984_s3126_r10244+r11165_r10210_p3665_zee_MC_13TeV_"+variation+".root";
      DirName = "ZeeSelection_WeightVariations";
      DirNameNom = "ZeeSelection";

    }
    else { // Z to mumu
      ll_dir = "zmumu";
      ll_hist = "Zmumu";
      mcname = "mc16_13TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e3601_e5984_s3126_r10244+r11165_r10210_p3665.root";
      // Bias files using Jan's variations    
      mcname_bias = bias_subdir + "mc16_13TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e3601_e5984_s3126_r10244+r11165_r10210_p3665_zmumu_MC_13TeV_"+variation+".root";
      DirName = "ZmumuSelection_WeightVariations";
      DirNameNom = "ZmumuSelection";
    }
  } else {
    return 0 ; 
  }
  
  cout<<" CREATE output directory if doesnt exist already "<<endl;
  std::cout << "Creating output dir: Outputs_ZpT_unfold (be careful: is hardcoded)" << std::endl;
  system("mkdir -p Outputs_ZpT_unfold");
  

  // For bias 3a): bias studies using unfolded ZpT distributions 
  string testBias_ee_2GeV = "/afs/cern.ch/work/b/bdavispu/public/ZpT/forBias/ZpT_Unfolding_"+sqrts_dir+"_Zee_2GeVBin_2iters_tests.root";
  string testBias_mumu_2GeV = "/afs/cern.ch/work/b/bdavispu/public/ZpT/forBias/ZpT_Unfolding_"+sqrts_dir+"_Zmumu_2GeVBin_2iters_tests.root";
  string testBias_ee_5GeV = "/afs/cern.ch/work/b/bdavispu/public/ZpT/forBias/ZpT_Unfolding_"+sqrts_dir+"_Zee_5GeVBin_2iters_tests.root";
  string testBias_mumu_5GeV = "/afs/cern.ch/work/b/bdavispu/public/ZpT/forBias/ZpT_Unfolding_"+sqrts_dir+"_Zmumu_5GeVBin_2iters_tests.root";

  subDirData = "pTZanalysis_"+ll_dir+"_DATA_"+sqrts_dir+"/";
  subDirMC = "pTZanalysis_"+ll_dir+"_MC_"+sqrts_dir+"/";

  Nom_dir = "Nominal/";
  
  if (do_bootstrap) {
    filename_BS = MainDir + subDirData + "Bootstrap/" + dataname;
    filenameMC_BS = MainDir + subDirMC + "Bootstrap/" + mcname;
  }
    
  string DataDir = MainDir+subDirData+Nom_dir;
  string MCDir = MainDir+subDirMC+Nom_dir;
  BkgVar_file = "/afs/cern.ch/work/b/bdavispu/public/ZpT/forBkgUnc/SumBG_"+ll_dir+"_"+sqrts_dir+"_"+to_string(bin)+"GeVbins.root";

  filename_data = DataDir+dataname;
  filename_MC = MCDir+mcname;
  cout<<"make file lists"<<endl;

  BG_list = "Lists_BG/listBG_"+ll_dir+"_"+sqrts_dir+".txt";

  if (bin !=0) {
    if (bin == 2){ // 2 GeV pT bins
      BinDir = "2GeVBin";
    }
    else if (bin == 5){ // 5 GeV pT bins
      BinDir = "5GeVBin";
    }
    else if (bin == 1){ // finer pT bins (1 GeV)
      BinDir = "finerT";
    }else {
      return 0;
    }
 
    Hname = "ZpT_Reco_v_Truth_"+BinDir+"_cut6";
    H1Dname = "ZpT_Reco_"+BinDir+"_cut6";
    uTHname = "uT_v_ZpT_Truth_"+BinDir+"_cut6";
    uTH1Dname = "uT_"+BinDir+"_cut6";
    mig_2d = ll_hist+"Selection/"+ Hname;
    reco_1d = ll_hist+"Selection/" + H1Dname;
    truth_fid_1d = "TruthSelection/ZpT_Truth_"+BinDir+"_cut4";
    truth_all_1d = "TruthSelection/ZpT_Truth_"+BinDir+"_cut0";  
    uTreco_1d = ll_hist+"Selection/uT_"+BinDir+"_cut6";
    uTmig_2d = ll_hist+"Selection/uT_v_ZpT_Truth_"+BinDir+"_cut6";
  }

  if (bin == 0){ // "special" bins: Reco = finerT bins (~1 GeV), Truth = 5 GeV bins
    BinDir = "special_bins";
    
    Hname = "ZpT_Reco_v_Truth_special_cut6";
    H1Dname = "ZpT_Reco_finerT_cut6";
    uTHname = "uT_v_ZpT_Truth_special_cut6";
    uTH1Dname = "uT_finerT_cut6";
    mig_2d = ll_hist+"Selection/"+ Hname;
    reco_1d = ll_hist+"Selection/" + H1Dname;
    truth_fid_1d = "TruthSelection/ZpT_Truth_5GeVBin_cut4";
    truth_all_1d = "TruthSelection/ZpT_Truth_5GeVBin_cut0";  
    uTreco_1d = ll_hist+"Selection/uT_finerT_cut6";
    uTmig_2d = ll_hist+"Selection/uT_v_ZpT_Truth_special_cut6";
  }

  //For Bias 1b): fit functions from averaged channels (e+mu)
  string FitFile_pT = "/afs/cern.ch/user/n/nazakhar/public/Bias/ZBias/FitCombined/Bias_pT_Unfolding_"+sqrts_dir+"_ZmumuZee_"+BinDir+".root";
  string FitFile_uT = "/afs/cern.ch/user/n/nazakhar/public/Bias/ZBias/FitCombined/Bias_uT_Unfolding_"+sqrts_dir+"_ZmumuZee_"+BinDir+".root";

  cout<<"reading signal migration matrix"<<endl;
  //Histograms
  TFile* f_data = TFile::Open(filename_data.c_str());
  TFile* f_MC = TFile::Open(filename_MC.c_str());

  TH2D* mig_hist = (TH2D*) f_MC->Get(mig_2d.c_str());
  TH1D* reco_hist = (TH1D*) f_MC->Get(reco_1d.c_str());
  TH1D* truth_hist = (TH1D*) f_MC->Get(truth_fid_1d.c_str());
  TH1D* truth_hist_full = (TH1D*) f_MC->Get(truth_all_1d.c_str());
  TH1D* uTreco_hist = (TH1D*) f_MC->Get(uTreco_1d.c_str());
  TH2D* uTmig_hist = (TH2D*) f_MC->Get(uTmig_2d.c_str());
  TH1D* data_hist = (TH1D*) f_data->Get(reco_1d.c_str());
  TH1D* uTdata_hist = (TH1D*) f_data->Get(uTreco_1d.c_str());

  // Background histograms
  TH1D* BGsum_hist = (TH1D*) SumHists(MCDir,BG_list,reco_1d);
  TH1D* uTBGsum_hist = (TH1D*) SumHists(MCDir,BG_list,uTreco_1d);

  TH1D* subtr_data_hist = (TH1D*) data_hist->Clone("subtr_data_hist");
  subtr_data_hist->Add(BGsum_hist,-1);

  TH1D* uTsubtr_data_hist = (TH1D*) uTdata_hist->Clone("uTsubtr_data_hist");
  uTsubtr_data_hist->Add(uTBGsum_hist,-1);

  TFile *fNom; 
  //fNom = new TFile(rootname.c_str(),"RECREATE");
  if (do_Bias) fNom = new TFile("Outputs_ZpT_unfold/ZpT_Unfolding_"+sqrts_dir+"_"+ll_hist+"_"+BinDir+"_"+TString::Itoa(nb_iter,10)+"iters_Jan_"+variation+".root","RECREATE");
  else fNom = new TFile("Outputs_ZpT_unfold/ZpT_Unfolding_"+sqrts_dir+"_"+ll_hist+"_"+BinDir+"_"+TString::Itoa(nb_iter,10)+"iters.root","RECREATE");
  fNom->cd(); 

  //Save original hists
  mig_hist->Write("mig_hist");
  reco_hist->Write("reco_hist");
  truth_hist->Write("truth_hist");
  truth_hist_full->Write("truth_hist_full");
  uTreco_hist->Write("uTreco_hist");
  uTmig_hist->Write("uTmig_hist");
  data_hist->Write("data_hist");
  uTdata_hist->Write("uTdata_hist");
  BGsum_hist->Write("sum_bkg_reco_hist");
  uTBGsum_hist->Write("uTsum_bkg_reco_hist");
  subtr_data_hist->Write("subtr_data_hist");
  uTsubtr_data_hist->Write("uTsubtr_data_hist");

  ///////////     bin x bin unfolding  //////////////

  reco_hist->Sumw2();
  truth_hist->Sumw2();
  uTreco_hist->Sumw2();

  TH1D* C = (TH1D*) reco_hist->Clone("C");
  C->Divide(truth_hist);

  TH1D* C_uT = (TH1D*) uTreco_hist->Clone("C_uT");
  C_uT->Divide(truth_hist);  


  ///////////    pT  Unfolding    /////////////
  RooUnfoldResponse *responseM;
  int Nerror = 2;
  responseM = new RooUnfoldResponse(0,0,mig_hist,"ZpT_UNFOLD","ZpT_UNFOLD");
  //  reco_hist->GetXaxis()->SetRangeUser(0,100);
  //truth_hist->GetXaxis()->SetRangeUser(0,100);
  TH1D* eff_data = (TH1D*)data_hist->Clone("eff_data"); 
  eff_data = getEfficiencyCorr(eff_data,reco_hist,mig_hist,0);
  eff_data->Write("eff_data_hist"); 


  RooUnfoldBayes unfoldDATA (responseM,getEfficiencyCorr(data_hist,reco_hist,mig_hist,0) , nb_iter);
  TH1D* unfolded_data= (TH1D*) unfoldDATA.Hreco();
//  TH1D* unfolded_data= (TH1D*) unfoldDATA.Hreco((RooUnfold::ErrorTreatment)  Nerror);
  unfolded_data->Write("unfolded_data");
  TH1D* unfolded_data_acc = (TH1D*)unfolded_data->Clone("unfolded_data_acc"); 
  unfolded_data_acc = getInvAcceptanceCorr(unfolded_data_acc,truth_hist, mig_hist);
  unfolded_data_acc->Write("unfolded_data_acc");


  RooUnfoldBayes unfoldDATASUBTR (responseM,getEfficiencyCorr(subtr_data_hist,reco_hist,mig_hist,0) , nb_iter);
  RooUnfoldBayes unfoldDATASUBTR_2iter (responseM,getEfficiencyCorr(subtr_data_hist,reco_hist,mig_hist,0) , 2);
  TH1D* unfolded_data_subtr= (TH1D*) unfoldDATASUBTR.Hreco();
  TH1D* unfolded_data_subtr_2iter= (TH1D*) unfoldDATASUBTR_2iter.Hreco();
//  TH1D* unfolded_data_subtr= (TH1D*) unfoldDATASUBTR.Hreco((RooUnfold::ErrorTreatment)  Nerror);
  unfolded_data_subtr->Write("unfolded_data_subtr");
  TH1D* unfolded_data_subtr_acc = (TH1D*)unfolded_data_subtr->Clone("unfolded_data_subtr_acc"); 
  unfolded_data_subtr_acc= getInvAcceptanceCorr (unfolded_data_subtr_acc,truth_hist, mig_hist);
  unfolded_data_subtr_acc->Write("unfolded_data_subtr_acc");

/*
  TH1D* MC_pois = (TH1D*)reco_hist->Clone("MC_pois"); 
  
  if (true)	{
    for (unsigned int i=0; i<=reco_hist->GetNbinsX(); i++) {
      MC_pois->SetBinContent(i, gRandom->PoissonD(reco_hist->GetBinContent(i)));
      MC_pois->SetBinError(i, reco_hist->GetBinError(i));
    }
  }

  RooUnfoldBayes unfoldMC_pois (responseM,getEfficiencyCorr(MC_pois,reco_hist,mig_hist), nb_iter, 0);                                                         
  TH1D* unfolded_MC_pois= (TH1D*) unfoldMC_pois.Hreco((RooUnfold::ErrorTreatment)  Nerror);
  unfolded_MC_pois->Write("unfolded_MC_pois");
*/
  RooUnfoldBayes unfoldMC (responseM,getEfficiencyCorr(reco_hist,reco_hist,mig_hist,0), nb_iter);  
  TH1D* unfolded_MC = (TH1D*) unfoldMC.Hreco();
  unfolded_MC->Write("unfolded_MC");

  TH1D* reco_eff = getEfficiencyCorr(reco_hist,reco_hist,mig_hist,0);
  reco_eff->Write("reco_eff_hist");

  TH1D* unfolded_MC_acc = (TH1D*)unfolded_MC->Clone("unfolded_MC_acc");
  unfolded_MC_acc = getInvAcceptanceCorr (unfolded_MC_acc, truth_hist, mig_hist); 
  unfolded_MC_acc->Write("unfolded_MC_acc"); 

  
  TH1D* truth2_hist = (TH1D*)truth_hist->Clone("truth2_hist"); 
  truth2_hist = getAcceptanceCorr (truth2_hist,truth_hist, mig_hist);
  truth2_hist->Write("truth_hist_acc");

/*
  RooUnfoldErrors* errors_MCpois = new RooUnfoldErrors(100,&unfoldMC_pois,truth2_hist);
  TH1D* hUnfErr_MCpois = (TH1D*)errors_MCpois->UnfoldingError();
  hUnfErr_MCpois->Divide(unfolded_MC_pois);
  hUnfErr_MCpois->Write("MCpois_error_check");
*/

  if (do_Bias){
    // Few checks considered for the bias studies 

    // 1) Bin by Bin reweighting (using migration matrix)
    // a) using fit or data/mc ratio (data*eff/reco_T&R) (default at the moment)

    double x_max_fit;
    if (sqrts == 5){ 
      if (bin == 5){
	if (channel_emu == 0) x_max_fit = 80;
	else x_max_fit = 85.;
      }
      else  x_max_fit = 80.;     
    }
    else 
      x_max_fit = 60.; 
	 
    TH1D* subtr_data_eff_hist = getEfficiencyCorr(subtr_data_hist,reco_hist,mig_hist,0);
    subtr_data_eff_hist->Write("subtr_data_eff_hist");
    subtr_data_eff_hist->Divide(mig_hist->ProjectionX()); 
    subtr_data_eff_hist->Write("dataMC_ratio");   
  
    TH2D* Reweigh_migration = getReweightedMatrix (mig_hist, subtr_data_eff_hist, x_max_fit, 1);
    Reweigh_migration->Write("Reweighted_mig_bin");
    TH1D* Reweigh_reco = Reweigh_migration->ProjectionX("Reweigh_reco",0,600);
    TH1D* Reweigh_truth = Reweigh_migration->ProjectionY("Reweigh_truth",0,600);
    Reweigh_reco->Write("Reweighted_reco_bin");
    Reweigh_truth->Write("Reweighted_truth_bin");

    RooUnfoldBayes unfoldBias (responseM, Reweigh_reco, nb_iter);
    TH1D* unfolded_bias_bin= (TH1D*) unfoldBias.Hreco((RooUnfold::ErrorTreatment)  Nerror);
    unfolded_bias_bin->Write("unfolded_bias_bin");

    TH1D* bias_hist = (TH1D*)unfolded_bias_bin->Clone("bias_hist"); 
    bias_hist = getBias(unfolded_bias_bin, Reweigh_truth);
    bias_hist->Write("bias_bin_hist");

    TH2D* BiasCovMatrix_bin=GetCovMatrixBias(unfolded_bias_bin,Reweigh_truth);       
    BiasCovMatrix_bin->Write("BiascovMatrix_bin");
    TH2D* BiasCorrMatrix_bin = getCorrelationMatrix(BiasCovMatrix_bin);
    BiasCorrMatrix_bin->Write("BiascorrMatrix_bin");

    // b) Using fit from the averaged channels
    TFile* fInput_function = TFile::Open((FitFile_pT).c_str()); 
    TF1* fit = (TF1*)fInput_function->Get("func");
    TH2D* Reweigh_migration_comb = getReweightedMatrixComb(mig_hist,fit);
    fNom->cd(); 
    Reweigh_migration_comb->Write("Reweighted_mig_comb");
    TH1D* Reweigh_reco_comb = Reweigh_migration_comb->ProjectionX("Reweigh_reco_comb",0,600);
    TH1D* Reweigh_truth_comb = Reweigh_migration_comb->ProjectionY("Reweigh_truth_comb",0,600);
    Reweigh_reco_comb->Write("Reweighted_reco_comb");
    Reweigh_truth_comb->Write("Reweighted_truth_comb");
    RooUnfoldBayes unfoldBias_comb (responseM, Reweigh_reco_comb, nb_iter);
    TH1D* unfolded_bias_comb= (TH1D*) unfoldBias_comb.Hreco((RooUnfold::ErrorTreatment)  Nerror);
    unfolded_bias_comb->Write("unfolded_bias_comb");

    TH1D* bias_hist_comb = (TH1D*)unfolded_bias_comb->Clone("bias_hist_comb"); 
    bias_hist_comb = getBias(unfolded_bias_comb, Reweigh_truth_comb);
    bias_hist_comb->Write("bias_comb_hist");

    TH2D* BiasCovMatrix_comb=GetCovMatrixBias(unfolded_bias_comb,Reweigh_truth_comb);       
    BiasCovMatrix_comb->Write("BiascovMatrix_comb");
    TH2D* BiasCorrMatrix_comb = getCorrelationMatrix(BiasCovMatrix_comb);
    BiasCorrMatrix_comb->Write("BiascorrMatrix_comb");

    // 2) Event by Event reweightings 
    // Using Jan's variations (OR Sherpa, DYturbo) OR data-driven test
    // Note: Sherpa and DYturbo available for 5 TeV only
   
    TFile* fInput_Bias;
    if (bias_usePred) 
	fInput_Bias = TFile::Open((BiasDir+mcname_bias).c_str()); 
      else{ 
	if (channel_emu == 0) fInput_Bias = TFile::Open( (BiasDir+"DD_effCorr/mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374_DD_pt.root").c_str()); 
	else                  fInput_Bias = TFile::Open( (BiasDir+"DD_effCorr/mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665_DD_pt.root").c_str()); 
      }

      TH1D* reco_rew_hist_event = (TH1D*) fInput_Bias->Get(reco_1d.c_str());
      TH1D* truth_rew_hist_event = (TH1D*) fInput_Bias->Get(truth_fid_1d.c_str());
      RooUnfoldBayes unfoldBias_event (responseM, getEfficiencyCorr(reco_rew_hist_event,reco_hist,mig_hist,0), nb_iter);
      TH1D* unfolded_bias_event = (TH1D*) unfoldBias_event.Hreco((RooUnfold::ErrorTreatment)  Nerror);
      unfolded_bias_event = getInvAcceptanceCorr(unfolded_bias_event, truth_hist, mig_hist);

      fNom->cd(); 
      unfolded_bias_event->Write("unfolded_bias_event");
      truth_rew_hist_event->Write("Reweighted_truth_event");
      reco_rew_hist_event->Write("Reweighted_reco_event");     

      TH1D* bias_event_hist = (TH1D*)unfolded_bias_event->Clone("bias_event_hist"); 
      bias_event_hist = getBias(unfolded_bias_event, truth_rew_hist_event );
      bias_event_hist->Write("bias_event_hist");

      TH2D* BiasCovMatrix_event=GetCovMatrixBias(unfolded_bias_event,truth_rew_hist_event);       
      BiasCovMatrix_event->Write("BiascovMatrix_event");
      TH2D* BiasCorrMatrix_event = getCorrelationMatrix(BiasCovMatrix_event);
      BiasCorrMatrix_event->Write("BiascorrMatrix_event");
  }

  ///////////       uT Unfolding   //////////////////////
  RooUnfoldResponse *uTresponseM;
  uTresponseM = new RooUnfoldResponse(0,0,uTmig_hist,"ZuT_UNFOLD","ZuT_UNFOLD");
  //  reco_hist->GetXaxis()->SetRangeUser(0,100);
  //truth_hist->GetXaxis()->SetRangeUser(0,100);

  RooUnfoldBayes uTunfoldDATA (uTresponseM,getEfficiencyCorr(uTdata_hist,uTreco_hist,uTmig_hist, 0) , nb_iter);
  TH1D* uTunfolded_data= (TH1D*) uTunfoldDATA.Hreco((RooUnfold::ErrorTreatment)  Nerror);
  uTunfolded_data->Write("uTunfolded_data");
  TH1D* uTunfolded_data_acc = (TH1D*)uTunfolded_data->Clone("uTunfolded_data_acc"); 
  uTunfolded_data_acc = getInvAcceptanceCorr (uTunfolded_data_acc,truth_hist, uTmig_hist);
  uTunfolded_data_acc->Write("uTunfolded_data_acc");


  RooUnfoldBayes uTunfoldDATASUBTR (uTresponseM,getEfficiencyCorr(uTsubtr_data_hist,uTreco_hist,uTmig_hist, 0) , nb_iter);
  TH1D* uTunfolded_data_subtr= (TH1D*) uTunfoldDATASUBTR.Hreco();
  uTunfolded_data_subtr->Write("uTunfolded_data_subtr");
  TH1D* uTunfolded_data_subtr_acc = (TH1D*)uTunfolded_data_subtr->Clone("uTunfolded_data_subtr_acc"); 
  uTunfolded_data_subtr_acc= getInvAcceptanceCorr(uTunfolded_data_subtr_acc,truth_hist, uTmig_hist);
  uTunfolded_data_subtr_acc->Write("uTunfolded_data_subtr_acc");

/*
  TH1D* uTMC_pois = (TH1D*)uTreco_hist->Clone("uTMC_pois"); 
  
  if (true)	{
    for (unsigned int i=0; i<=uTreco_hist->GetNbinsX(); i++) {
      uTMC_pois->SetBinContent(i, gRandom->PoissonD(uTreco_hist->GetBinContent(i)));
      uTMC_pois->SetBinError(i, uTreco_hist->GetBinError(i));
    }
  }

  RooUnfoldBayes uTunfoldMC_pois (uTresponseM, getEfficiencyCorr(uTMC_pois,uTreco_hist,uTmig_hist, 0), nb_iter);
  TH1D* uTunfolded_MC_pois= (TH1D*) uTunfoldMC_pois.Hreco((RooUnfold::ErrorTreatment)  Nerror);
  uTunfolded_MC_pois->Write("uTunfolded_MC_pois");
*/
  RooUnfoldBayes uTunfoldMC (uTresponseM, getEfficiencyCorr(uTreco_hist,uTreco_hist,uTmig_hist, 0), nb_iter);
  TH1D* uTunfolded_MC= (TH1D*) uTunfoldMC.Hreco();
  uTunfolded_MC->Write("uTunfolded_MC");

  TH1D* uTreco_eff = getEfficiencyCorr(uTreco_hist,uTreco_hist,uTmig_hist,0);
  uTreco_eff->Write("uTreco_eff_hist");

  TH1D* uTunfolded_MC_acc = (TH1D*)uTunfolded_MC->Clone("uTunfolded_MC_acc");
  uTunfolded_MC_acc = getInvAcceptanceCorr (uTunfolded_MC_acc, truth_hist, uTmig_hist); 
  uTunfolded_MC_acc->Write("uTunfolded_MC_acc"); 


  TH1D* uTtruth2_hist = (TH1D*)truth_hist->Clone("uTtruth2_hist"); 
  uTtruth2_hist = getAcceptanceCorr (uTtruth2_hist,truth_hist, uTmig_hist);
  uTtruth2_hist->Write("uTtruth_hist_acc");

/*
  RooUnfoldErrors* uTerrors_MCpois = new RooUnfoldErrors(100,&uTunfoldMC_pois,truth2_hist);
  TH1D* uThUnfErr_MCpois = (TH1D*)uTerrors_MCpois->UnfoldingError();
  uThUnfErr_MCpois->Divide(uTunfolded_MC_pois);
  uThUnfErr_MCpois->Write("uTMCpois_error_check");
*/

  if (do_Bias){
    
    // 1) Bin by Bin reweighting (using migration matrix)
    // a) using fit or data/mc ratio (data*eff/reco_T&R) (default at the moment)
    double x_max_fit_ut;
    if (sqrts == 5){ 
      if (bin == 5){
	if (channel_emu == 0) x_max_fit_ut=80.;
	else x_max_fit_ut=60.;
      }
      else x_max_fit_ut=60.;
    }
    else {//13 TeV
      if (bin == 5){
	if (channel_emu == 0) x_max_fit_ut=100.;
	else x_max_fit_ut=60.;
      }
      else{
	if (channel_emu == 0) x_max_fit_ut=35.;
	else x_max_fit_ut=50.;
      }
    }

    TH1D* uTsubtr_data_eff_hist = getEfficiencyCorr(uTsubtr_data_hist,uTreco_hist,uTmig_hist,0);
    uTsubtr_data_eff_hist->Write("uTsubtr_data_eff_hist");
    uTsubtr_data_eff_hist->Divide(uTmig_hist->ProjectionX()); 
    uTsubtr_data_eff_hist->Write("uTdataMC_ratio");   
  
    TH2D* uTReweigh_migration = getReweightedMatrix (uTmig_hist, uTsubtr_data_eff_hist, x_max_fit_ut, 1);
    uTReweigh_migration->Write("uTReweighted_mig_bin");
    TH1D* uTReweigh_reco = uTReweigh_migration->ProjectionX("uTReweigh_reco",0,600);
    TH1D* uTReweigh_truth = uTReweigh_migration->ProjectionY("uTReweigh_truth",0,600);
    uTReweigh_reco->Write("uTReweighted_reco_bin");
    uTReweigh_truth->Write("uTReweighted_truth_bin");

    RooUnfoldBayes uTunfoldBias (uTresponseM, uTReweigh_reco, nb_iter);
    TH1D* uTunfolded_bias_bin= (TH1D*) uTunfoldBias.Hreco((RooUnfold::ErrorTreatment)  Nerror);
    uTunfolded_bias_bin->Write("uTunfolded_bias_bin");

    TH1D* uTbias_hist = (TH1D*)uTunfolded_bias_bin->Clone("uTbias_hist"); 
    uTbias_hist = getBias(uTunfolded_bias_bin, uTReweigh_truth);
    uTbias_hist->Write("uTbias_bin_hist");

    TH2D* uTBiasCovMatrix_bin=GetCovMatrixBias(uTunfolded_bias_bin,uTReweigh_truth);       
    uTBiasCovMatrix_bin->Write("uTBiascovMatrix_bin");
    TH2D* uTBiasCorrMatrix_bin = getCorrelationMatrix(uTBiasCovMatrix_bin);
    uTBiasCorrMatrix_bin->Write("uTBiascorrMatrix_bin");

    // b) Using fit from the averaged channels

    TFile* uTfInput_function = TFile::Open((FitFile_uT).c_str()); 
    TF1 *uTfit = (TF1*)uTfInput_function->Get("func");
    TH2D* uTReweigh_migration_combfit = getReweightedMatrixComb (uTmig_hist,uTfit);
    fNom->cd(); 
    uTReweigh_migration_combfit->Write("uTReweighted_mig_comb");
    TH1D* uTReweigh_reco_combfit = uTReweigh_migration_combfit->ProjectionX("uTReweigh_reco_combfit",0,600);
    TH1D* uTReweigh_truth_combfit = uTReweigh_migration_combfit->ProjectionY("uTReweigh_truth_combfit",0,600);
    uTReweigh_reco_combfit->Write("uTReweighted_reco_comb");
    uTReweigh_truth_combfit->Write("uTReweighted_truth_comb");
    RooUnfoldBayes uTunfoldBias_combfit (uTresponseM, uTReweigh_reco_combfit, nb_iter);
    TH1D* uTunfolded_bias_combfit= (TH1D*) uTunfoldBias_combfit.Hreco((RooUnfold::ErrorTreatment)  Nerror);
    uTunfolded_bias_combfit->Write("uTunfolded_bias_comb");

    TH1D* uTbias_hist_combfit = (TH1D*)uTunfolded_bias_combfit->Clone("uTbias_hist_comb"); 
    uTbias_hist_combfit = getBias(uTunfolded_bias_combfit, uTReweigh_truth_combfit);
    uTbias_hist_combfit->Write("uTbias_comb_hist");

    TH2D* uTBiasCovMatrix_comb=GetCovMatrixBias(uTunfolded_bias_combfit,uTReweigh_truth_combfit);       
    uTBiasCovMatrix_comb->Write("uTBiascovMatrix_comb");
    TH2D* uTBiasCorrMatrix_comb = getCorrelationMatrix(uTBiasCovMatrix_comb);
    uTBiasCorrMatrix_comb->Write("uTBiascorrMatrix_comb");

    // 2) Event by Event reweightings 
    // Using Jan's variations (OR Sherpa, DYturbo) OR data-driven test
    // Note: Sherpa and DYturbo and DD available for 5 TeV only
   
      TFile* fInput_BiasuT;
      if (bias_usePred) fInput_BiasuT = TFile::Open((BiasDir+mcname_bias).c_str()); 
      else{ 
	if (channel_emu == 0) fInput_BiasuT = TFile::Open( (BiasDir+"DD_effCorr/mc16_5TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.e4916_s3238_r10243_r10210_p3374_DD_ut.root").c_str()); 
	else                  fInput_BiasuT = TFile::Open( (BiasDir+"DD_effCorr/mc16_5TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.e4916_s3238_r10243_r10210_p3665_DD_ut.root").c_str()); 
      }

      TH1D* uTreco_rew_hist_event = (TH1D*) fInput_BiasuT->Get(uTreco_1d.c_str()); //rew reco
      TH1D* uTtruth_rew_hist_event = (TH1D*) fInput_BiasuT->Get(truth_fid_1d.c_str());//rew truth
      RooUnfoldBayes uTunfoldBias_event (uTresponseM, getEfficiencyCorr(uTreco_rew_hist_event, uTreco_hist, uTmig_hist,0), nb_iter);
      TH1D* uTunfolded_bias_event= (TH1D*) uTunfoldBias_event.Hreco((RooUnfold::ErrorTreatment)  Nerror);
      uTunfolded_bias_event = getInvAcceptanceCorr(uTunfolded_bias_event, truth_hist, uTmig_hist);
      fNom->cd(); 
      uTunfolded_bias_event->Write("uTunfolded_bias_event");
      uTtruth_rew_hist_event->Write("uTReweighted_truth_event");
      uTreco_rew_hist_event->Write("uTReweighted_reco_event");

      TH1D* uTbias_event_hist = (TH1D*)uTunfolded_bias_event->Clone("uTbias_event_hist"); 
      uTbias_event_hist = getBias(uTunfolded_bias_event, uTtruth_rew_hist_event );
      uTbias_event_hist->Write("uTbias_event_hist");

      TH2D* uTBiasCovMatrix_event=GetCovMatrixBias(uTunfolded_bias_event, uTtruth_rew_hist_event);       
      uTBiasCovMatrix_event->Write("uTBiascovMatrix_event");
      TH2D* uTBiasCorrMatrix_event = getCorrelationMatrix(uTBiasCovMatrix_event);
      uTBiasCorrMatrix_event->Write("uTBiascorrMatrix_event");

      // 3) Using unfolded ZpT distributions (2iter)
      // a) Averaged e and mu channels 
      TFile* fInput_Bias_ee;     
      TFile* fInput_Bias_mumu;
      if (bin == 5){
	fInput_Bias_ee = TFile::Open((testBias_ee_5GeV).c_str()); 
	fInput_Bias_mumu = TFile::Open((testBias_mumu_5GeV).c_str()); 
      }
      else{
	fInput_Bias_ee = TFile::Open((testBias_ee_2GeV).c_str()); 
	fInput_Bias_mumu = TFile::Open((testBias_mumu_2GeV).c_str()); 
      }
  
      TH1D* data_Bias_ee = (TH1D*)fInput_Bias_ee->Get("unfolded_data_acc"); 
      TH1D* data_Bias_mumu = (TH1D*)fInput_Bias_mumu->Get("unfolded_data_acc"); 
      fNom->cd(); 
      TH1D* combined = (TH1D*)data_Bias_ee->Clone("combined"); 
      combined->Add(data_Bias_mumu);
      combined->Scale(0.5);
      combined->Write("uTdataUnf_fromZcomb");
      combined->Divide(truth_hist);
      combined->Write("uTdataMC_ratio_fromZcomb");
      TH2D* uTReweigh_migration_comb = getReweightedMatrix(uTmig_hist, combined, x_max_fit_ut, 0);
      uTReweigh_migration_comb->Write("uTReweighted_mig_bin_fromZcomb");
      TH1D* uTReweigh_reco_comb = uTReweigh_migration_comb->ProjectionX("uTReweigh_reco_comb",0,600);
      TH1D* uTReweigh_truth_comb = uTReweigh_migration_comb->ProjectionY("uTReweigh_truth_comb",0,600);
      uTReweigh_reco_comb->Write("uTReweighted_reco_bin_fromZcomb");
      uTReweigh_truth_comb->Write("uTReweighted_truth_bin_fromZcomb");

      RooUnfoldBayes uTunfoldBias_comb (uTresponseM, uTReweigh_reco_comb, nb_iter);
      TH1D* uTunfolded_bias_bin_comb= (TH1D*) uTunfoldBias_comb.Hreco((RooUnfold::ErrorTreatment)  Nerror);
      uTunfolded_bias_bin_comb->Write("uTunfolded_bias_bin_fromZcomb");

      TH1D* uTbias_hist_comb = (TH1D*)uTunfolded_bias_bin_comb->Clone("uTbias_hist_comb"); 
      uTbias_hist_comb = getBias(uTunfolded_bias_bin_comb, uTReweigh_truth_comb);
      uTbias_hist_comb->Write("uTbias_bin_hist_fromZcomb");

      TH2D* uTBiasCovMatrix_fromZcomb=GetCovMatrixBias(uTunfolded_bias_bin_comb,uTReweigh_truth_comb);       
      uTBiasCovMatrix_fromZcomb->Write("uTBiascovMatrix_fromZcomb");
      TH2D* uTBiasCorrMatrix_fromZcomb = getCorrelationMatrix(uTBiasCovMatrix_fromZcomb);
      uTBiasCorrMatrix_fromZcomb->Write("uTBiascorrMatrix_fromZcomb");

      //b) e OR mu undolded spectra  
      TH1D* weight = (TH1D*)unfolded_data_subtr_2iter->Clone("weight"); 
      weight->Divide(uTtruth2_hist);
      weight->Write("uTdataMC_ratio_fromZ");
      TH2D* uTReweigh_migration2 = getReweightedMatrix (uTmig_hist, weight, x_max_fit_ut, 0);   
      uTReweigh_migration2->Write("uTReweighted_mig_bin_fromZ");
      TH1D* uTReweigh_reco2 = uTReweigh_migration2->ProjectionX("uTReweigh_reco2",0,600);
      TH1D* uTReweigh_truth2 = uTReweigh_migration2->ProjectionY("uTReweigh_truth2",0,600);
      uTReweigh_reco2->Write("uTReweighted_reco_bin_fromZ");
      uTReweigh_truth2->Write("uTReweighted_truth_bin_fromZ");

      RooUnfoldBayes uTunfoldBias2 (uTresponseM, uTReweigh_reco2, nb_iter);
      TH1D* uTunfolded_bias_bin2= (TH1D*) uTunfoldBias2.Hreco((RooUnfold::ErrorTreatment)  Nerror);
      uTunfolded_bias_bin2->Write("uTunfolded_bias_bin_fromZ");

      TH1D* uTbias_hist2 = (TH1D*)uTunfolded_bias_bin2->Clone("uTbias_hist"); 
      uTbias_hist2 = getBias(uTunfolded_bias_bin2, uTReweigh_truth2);
      uTbias_hist2->Write("uTbias_bin_hist_fromZ");

  }

  ///// Below requires bootstrap/systematics/Bias
 
//   TCanvas c;
   if (do_bootstrap){
     TFile* fInput_BS= TFile::Open(filename_BS.c_str());
     TFile* fInputMC_BS= TFile::Open(filenameMC_BS.c_str());

     vector <TH1*> data_hist_Toy ;
     data_hist_Toy = getSysVariations( fInput_BS, DirName, H1Dname,"toy");
 
     vector <TH1*> uTdata_hist_Toy ;
     uTdata_hist_Toy = getSysVariations( fInput_BS, DirName, uTH1Dname,"toy");
 
     cout<< " bootstrap data " << endl; 

   //  c.cd();
     vector<TH1D*> data_eff_Toy;
     vector<TH1D*> uTdata_eff_Toy;
     for (unsigned int n=0; n <data_hist_Toy.size(); n++){
       data_hist_Toy[n]->Add(data_hist);     
       uTdata_hist_Toy[n]->Add(uTdata_hist);  
                                                                                                              
       data_hist_Toy[n]->SetLineColor(n+2);
       uTdata_hist_Toy[n]->SetLineColor(n+2);
       //    data_hist_Toy[n]->Draw("same");
       data_eff_Toy.push_back(getEfficiencyCorr((TH1D*)data_hist_Toy[n],reco_hist,mig_hist, 0));
       uTdata_eff_Toy.push_back(getEfficiencyCorr((TH1D*)uTdata_hist_Toy[n],uTreco_hist,uTmig_hist,0));
     }
    
//     //  c.SaveAs("bootstrap_check.pdf"); 
  
     vector<TH1D*> unfolded_toys = UnfoldVector(data_eff_Toy, responseM, nb_iter); 
     vector<TH1D*> uTunfolded_toys = UnfoldVector(uTdata_eff_Toy, uTresponseM, nb_iter);
     vector<TH1D*> unfolded_toys_acc,uTunfolded_toys_acc;
     for (int i=0; i<unfolded_toys.size(); i++){
       unfolded_toys_acc.push_back(getInvAcceptanceCorr(unfolded_toys[i], truth_hist,mig_hist));
     }
     for (int i=0; i<uTunfolded_toys.size(); i++){
       uTunfolded_toys_acc.push_back(getInvAcceptanceCorr(uTunfolded_toys[i], truth_hist,uTmig_hist));
     }

     vector <TH1*> MC_resp_Toy;
     vector <TH1*> MC_reco_Toy;
     vector <TH1*> uTMC_resp_Toy;
     vector <TH1*> uTMC_reco_Toy;
  
     MC_resp_Toy = getSysVariations( fInputMC_BS, DirName, Hname,"toy");
     MC_reco_Toy = getSysVariations( fInputMC_BS, DirName, H1Dname,"toy");

     uTMC_resp_Toy = getSysVariations( fInputMC_BS, DirName, uTHname,"toy");
     uTMC_reco_Toy = getSysVariations( fInputMC_BS, DirName, uTH1Dname,"toy");
  
     cout << " bootstrap MC " << endl;
     vector<TH1D*> MC_eff_Toy,uTMC_eff_Toy;
     vector<RooUnfoldResponse*> vec_responseM, uTvec_responseM;
     for (int i=0; i<MC_resp_Toy.size(); i++){
       MC_resp_Toy[i]->Add(mig_hist);
       MC_reco_Toy[i]->Add(reco_hist);
       MC_eff_Toy.push_back(getEfficiencyCorr(reco_hist,(TH1D*)MC_reco_Toy[i],(TH2D*)MC_resp_Toy[i],0));
       vec_responseM.push_back(new RooUnfoldResponse(0,0,(TH2D*)MC_resp_Toy[i],"ZpT_UNFOLD","ZpT_UNFOLD")) ;

       uTMC_resp_Toy[i]->Add(uTmig_hist);
       uTMC_reco_Toy[i]->Add(uTreco_hist);
       uTMC_eff_Toy.push_back(getEfficiencyCorr(uTreco_hist,(TH1D*)uTMC_reco_Toy[i],(TH2D*)uTMC_resp_Toy[i],0));
       uTvec_responseM.push_back(new RooUnfoldResponse(0,0,(TH2D*)uTMC_resp_Toy[i],"uT_UNFOLD","uT_UNFOLD")) ;

     }

     vector<TH1D*> unfoldedMC_bs = UnfoldVectResp(MC_eff_Toy, vec_responseM,nb_iter); 
     vector<TH1D*> uTunfoldedMC_bs = UnfoldVectResp(uTMC_eff_Toy, uTvec_responseM,nb_iter);
     vector<TH1D*> unfoldedMC_bs_acc;
     vector<TH1D*> uTunfoldedMC_bs_acc;

     for (int j=0; j<unfoldedMC_bs.size();j++)   unfoldedMC_bs_acc.push_back(getInvAcceptanceCorr(unfoldedMC_bs[j],truth_hist,(TH2D*)MC_resp_Toy[j]));
     for (int j=0; j<uTunfoldedMC_bs.size();j++)   uTunfoldedMC_bs_acc.push_back(getInvAcceptanceCorr(uTunfoldedMC_bs[j],truth_hist,(TH2D*)uTMC_resp_Toy[j]));
 
     int size_var = unfolded_toys.size();
  
     if(doReco_plots==1){
       TH1D* spreadData = GetSpread(data_hist,data_hist_Toy, 1);
       TH1D* spreadMC = GetSpread(reco_hist,MC_reco_Toy, 1);

       TH1D* uTspreadData = GetSpread(uTdata_hist,uTdata_hist_Toy, 1);
       TH1D* uTspreadMC = GetSpread(uTreco_hist,uTMC_reco_Toy, 1);

       fNom->cd();
       TH2D* RecoCovMatrixData;
       RecoCovMatrixData = GetCovMatrixwithToy( data_hist, data_hist_Toy);
       RecoCovMatrixData->Write("RecocovMatrix_data");
       TH2D* RecoCorrMatrixData;
       RecoCorrMatrixData = getCorrelationMatrix(RecoCovMatrixData);
       RecoCorrMatrixData->Write("RecocorrMatrix_data");
    
       TH2D* RecoCovMatrixMC;
       RecoCovMatrixMC = GetCovMatrixwithToy( reco_hist, MC_reco_Toy);
       RecoCovMatrixMC->Write("RecocovMatrix_MC");
       TH2D* RecoCorrMatrixMC;
       RecoCorrMatrixMC = getCorrelationMatrix(RecoCovMatrixMC);
       RecoCorrMatrixMC->Write("RecocorrMatrix_MC");

       fNom->cd();
       TH2D* uTRecoCovMatrixData;
       uTRecoCovMatrixData = GetCovMatrixwithToy( uTdata_hist, uTdata_hist_Toy);
       uTRecoCovMatrixData->Write("RecocovMatrix_data_uT");
       TH2D* uTRecoCorrMatrixData;
       RecoCorrMatrixData = getCorrelationMatrix(RecoCovMatrixData);
       RecoCorrMatrixData->Write("RecocorrMatrix_data_uT");

       TH2D* uTRecoCovMatrixMC;
       uTRecoCovMatrixMC = GetCovMatrixwithToy( uTreco_hist, uTMC_reco_Toy);
       uTRecoCovMatrixMC->Write("RecocovMatrix_MC_uT");
       TH2D* uTRecoCorrMatrixMC;
       uTRecoCorrMatrixMC = getCorrelationMatrix(uTRecoCovMatrixMC);
       uTRecoCorrMatrixMC->Write("RecocorrMatrix_MC_uT");
    
   //    c.cd(); 
       spreadData->SetMinimum(0);
       spreadData->SetLineColor(9);
       spreadData->SetLineStyle(2);
       spreadData->GetXaxis()->SetRangeUser(0.,100.);
       spreadData->GetXaxis()->SetTitle("p_{T}^{Z} [GeV]");
       spreadData->GetYaxis()->SetTitle("Uncertainty [%]");
       spreadMC->SetLineColor(9);

       uTspreadData->SetMinimum(0);
       uTspreadData->SetLineColor(9);
       uTspreadData->SetLineStyle(2);
       uTspreadData->GetXaxis()->SetRangeUser(0.,100.);
       uTspreadData->GetXaxis()->SetTitle("u_{T} [GeV]");
       uTspreadData->GetYaxis()->SetTitle("Uncertainty [%]");
       uTspreadMC->SetLineColor(9);

       TLegend ll5(.2,.75,.5,.9);
       ll5.SetBorderSize(0);
       ll5.AddEntry(spreadData,"Stat (Data)","l");
       ll5.AddEntry(spreadMC,"Stat (MC)","l");
     }
     //unfoldF.PrintTable (cout, truth_hist);
  
  //   c.cd(); 
  
     fNom->cd(); 

     TH1D* rms_toys_Reco=  GetParameters( data_hist, data_eff_Toy, 1);
     rms_toys_Reco->Write("Reco_rmsData_toys");

     TH1D* rmsMC_toys_Reco=  GetParameters( reco_hist, MC_eff_Toy, 1);
     rmsMC_toys_Reco->SetLineColor(kRed);
     rmsMC_toys_Reco->Write("Reco_rmsMC_toys");


     TH1D* rms_toys=  GetParameters( unfolded_data, unfolded_toys, 1);
     rms_toys->Write("rmsData_toys");
     //  c.SaveAs("RMSRelToys.pdf"); 
     TH1D* rms_toys_acc=  GetParameters( unfolded_data_acc, unfolded_toys_acc, 1);
     rms_toys_acc->Write("rmsData_toys_acc");

   //  c.cd();
     TH1D* rmsMC_toys=  GetParameters( unfolded_MC, unfoldedMC_bs, 1);
     rmsMC_toys->SetLineColor(kRed);
     rmsMC_toys->Write("rmsMC_toys");
     //  c.SaveAs("RMSRelToysMC.pdf");


     TH1D* rmsMC_toys_acc=  GetParameters( unfolded_MC_acc, unfoldedMC_bs_acc, 1);
     rmsMC_toys_acc->SetLineColor(kRed);
     rmsMC_toys_acc->Write("rmsMC_toys_acc"); 

     TH1D* uTrms_toys_Reco=  GetParameters( uTdata_hist, uTdata_eff_Toy, 1);
     uTrms_toys_Reco->Write("Reco_rmsData_toys_uT");

     TH1D* uTrmsMC_toys_Reco=  GetParameters( uTreco_hist, uTMC_eff_Toy, 1);
     uTrmsMC_toys_Reco->SetLineColor(kRed);
     uTrmsMC_toys_Reco->Write("Reco_rmsMC_toys_uT");
 
     TH1D* uTrms_toys=  GetParameters( uTunfolded_data, uTunfolded_toys, 1);
     uTrms_toys->Write("rmsData_toys_uT");

     TH1D* uTrms_toys_acc=  GetParameters( uTunfolded_data_acc, uTunfolded_toys_acc, 1);
     uTrms_toys_acc->Write("rmsData_toys_acc_uT");

     TH1D* uTrmsMC_toys=  GetParameters( uTunfolded_MC, uTunfoldedMC_bs, 1);
     uTrmsMC_toys->SetLineColor(kRed);
     uTrmsMC_toys->Write("rmsMC_toys_uT");

     TH1D* uTrmsMC_toys_acc=  GetParameters( uTunfolded_MC_acc, uTunfoldedMC_bs_acc, 1);
     uTrmsMC_toys_acc->SetLineColor(kRed);
     uTrmsMC_toys_acc->Write("rmsMC_toys_acc_uT");

     // Get Covariance Matrix with Toy :
     //vector<TH1D*> unfolded_toys = UnfoldVector(data_hist_Toy, responseM);
  
     TH2D* CovMatrixData;
     CovMatrixData = GetCovMatrixwithToy( unfolded_data, unfolded_toys);
     CovMatrixData->Write("covMatrix_data"); 
     TH2D* CorrMatrixData;
     CorrMatrixData = getCorrelationMatrix(CovMatrixData);
     CorrMatrixData->Write("corrMatrix_data");

     TH2D* CovMatrixData_acc;
     CovMatrixData_acc = GetCovMatrixwithToy( unfolded_data_acc, unfolded_toys_acc);
     CovMatrixData_acc->Write("covMatrix_data_acc");
     TH2D* CorrMatrixData_acc;
     CorrMatrixData_acc = getCorrelationMatrix(CovMatrixData_acc);
     CorrMatrixData_acc->Write("corrMatrix_data_acc");

     TH2D* CovMatrixMC;
     CovMatrixMC = GetCovMatrixwithToy( unfolded_MC, unfoldedMC_bs);
     CovMatrixMC->Write("covMatrix_MC");
     TH2D* CorrMatrixMC;
     CorrMatrixMC = getCorrelationMatrix(CovMatrixMC);
     CorrMatrixMC->Write("corrMatrix_MC");

     TH2D* CovMatrixMC_acc;
     CovMatrixMC_acc = GetCovMatrixwithToy( unfolded_MC_acc, unfoldedMC_bs_acc);
     CovMatrixMC_acc->Write("covMatrix_MC_acc");
     TH2D* CorrMatrixMC_acc;
     CorrMatrixMC_acc = getCorrelationMatrix(CovMatrixMC_acc);
     CorrMatrixMC_acc->Write("corrMatrix_MC_acc");

     TH2D* uTCovMatrixData;
     uTCovMatrixData = GetCovMatrixwithToy( uTunfolded_data, uTunfolded_toys);
     uTCovMatrixData->Write("covMatrix_data_uT");
     TH2D* uTCorrMatrixData;
     uTCorrMatrixData = getCorrelationMatrix(uTCovMatrixData);
     uTCorrMatrixData->Write("corrMatrix_data_uT");

     TH2D* uTCovMatrixData_acc;
     uTCovMatrixData_acc = GetCovMatrixwithToy( uTunfolded_data_acc, uTunfolded_toys_acc);
     uTCovMatrixData_acc->Write("covMatrix_data_acc_uT");
     TH2D* uTCorrMatrixData_acc;
     uTCorrMatrixData_acc = getCorrelationMatrix(uTCovMatrixData_acc);
     uTCorrMatrixData_acc->Write("corrMatrix_data_acc_uT");

     TH2D* uTCovMatrixMC;
     uTCovMatrixMC = GetCovMatrixwithToy( uTunfolded_MC, uTunfoldedMC_bs);
     uTCovMatrixMC->Write("covMatrix_MC_uT");
     TH2D* uTCorrMatrixMC;
     uTCorrMatrixMC = getCorrelationMatrix(uTCovMatrixMC);
     uTCorrMatrixMC->Write("corrMatrix_MC_uT");

     TH2D* uTCovMatrixMC_acc;
     uTCovMatrixMC_acc = GetCovMatrixwithToy( uTunfolded_MC_acc, uTunfoldedMC_bs_acc);
     uTCovMatrixMC_acc->Write("covMatrix_MC_acc_uT");
     TH2D* uTCorrMatrixMC_acc;
     uTCorrMatrixMC_acc = getCorrelationMatrix(uTCovMatrixMC_acc);
     uTCorrMatrixMC_acc->Write("corrMatrix_MC_acc_uT");

     // get poisson rms 
     vector<TH1D*> hist_poisson = getPoissonError(data_hist,100); 
     vector<TH1D*> unfolded_poisson = UnfoldVector(hist_poisson, responseM, nb_iter);
     TH1D* rms_poisson=  GetParameters( unfolded_data, unfolded_poisson, 1 );
 //    c.cd(); 
     rms_poisson->Write("rmsData_poisson"); 

     vector<TH1D*> uThist_poisson = getPoissonError(uTdata_hist,100);
     vector<TH1D*> uTunfolded_poisson = UnfoldVector(uThist_poisson, uTresponseM, nb_iter);
     TH1D* uTrms_poisson=  GetParameters( uTunfolded_data, uTunfolded_poisson, 1 );
 //    c.cd(); 
     uTrms_poisson->Write("rmsData_poisson_uT");

     //  c.SaveAs("RMSRelToysPoisson.pdf"); 
     // get poisson matrix 
     //  vector<TH2D*> getPoissonMatrixError(TH2D* data_hist, int nToys); 
 
   }  // end of if (do_bootstrap)
    
   if (do_sys){
     // get systematic variations
     //ElecSF_iso, reco, trig, id
     //  string name_sys[4] = {"ElecSF_reco", "ElecSF_iso", "ElecSF_trig", "ElecSF_id"}; 
     //string name_var[4] = {"ElRecoSys", "ElIsoSys", "ElTrigSys", "ElIdSys"}; 
     vector<string> name_sys;
     vector<string> name_var;
	cout <<"is muon channel?" <<(DirNameNom.find("mumuSelection")!= std::string::npos)<<endl;
     if (DirNameNom.find("mumuSelection")!= std::string::npos){
       name_sys.push_back("MuonSF_reco");
       name_sys.push_back("MuonSF_iso"); 
       name_sys.push_back("MuonSF_trig");
       name_sys.push_back("MuonSF_ttva");
       name_var.push_back("MuRecoSys"); 
       name_var.push_back("MuIsoSys");
       name_var.push_back("MuTrigSys");
       name_var.push_back("MuTTVASys");
     }
     else{
       name_sys.push_back("ElecSF_id");
       name_sys.push_back("ElecSF_reco");
       name_sys.push_back("ElecSF_iso");
       name_sys.push_back("ElecSF_trig");
       name_var.push_back("ElIDSys");
       name_var.push_back("ElRecoSys"); 
       name_var.push_back("ElIsoSys"); 
       name_var.push_back("ElTrigSys");
     }
  
//float scale_SF = 52047.458/12384.068;  
     for (int i=0; i<name_sys.size(); i++){
       //    string filenameMC_ElecID = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190204_boonekam_pTWvariations/pTWanalysis_ptwminusenu_MC_5TeV/"+name_sys[i]+"/mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665.root";
       string filenameMC_ElecID= MainDir + subDirMC+name_sys[i]+"/"+mcname; 
       TFile* fInputMC_ElecID= TFile::Open(filenameMC_ElecID.c_str());
       vector <TH1*> elecID_SF_down, elecID_SF_up;
       vector <TH1*> elecID_SF2D_down, elecID_SF2D_up;
       vector <TH1D*> elecID_eff_SF_down, elecID_eff_SF_up; 

       vector <TH1*> uTelecID_SF_down, uTelecID_SF_up;
       vector <TH1*> uTelecID_SF2D_down, uTelecID_SF2D_up;
       vector <TH1D*> uTelecID_eff_SF_down, uTelecID_eff_SF_up;

	cout<<"Looping file : "<<filenameMC_ElecID<<endl;
	cout<<"DirName : "<<DirName<<endl;
	cout<<"histogram name : "<<H1Dname+"_"+name_var[i]<<endl;
        cout<<"histogram name : "<<uTH1Dname+"_"+name_var[i]<<endl;
       elecID_SF_down = getSysVariations(fInputMC_ElecID, DirName, H1Dname+"_"+name_var[i],"down");
       elecID_SF2D_down = getSysVariations(fInputMC_ElecID, DirName, Hname+"_"+name_var[i],"down");
       elecID_SF_up = getSysVariations(fInputMC_ElecID, DirName, H1Dname+"_"+name_var[i],"up");
       elecID_SF2D_up = getSysVariations(fInputMC_ElecID, DirName, Hname+"_"+name_var[i],"up");

       uTelecID_SF_down = getSysVariations(fInputMC_ElecID, DirName, uTH1Dname+"_"+name_var[i],"down");
       uTelecID_SF2D_down = getSysVariations(fInputMC_ElecID, DirName, uTHname+"_"+name_var[i],"down");
       uTelecID_SF_up = getSysVariations(fInputMC_ElecID, DirName, uTH1Dname+"_"+name_var[i],"up");
       uTelecID_SF2D_up = getSysVariations(fInputMC_ElecID, DirName, uTHname+"_"+name_var[i],"up");
  //     c.cd(); 
/*
	if(channel_emu==0 && sqrts==5){	
		for(int i=0; i<elecID_SF_down.size() ; i++) elecID_SF_down[i]->Scale(scale_SF);
		for(int i=0; i<elecID_SF2D_down.size(); i++) elecID_SF2D_down[i]->Scale(scale_SF);
		for(int i=0; i<elecID_SF_up.size(); i++) elecID_SF_up[i]->Scale(scale_SF);
		for(int i=0; i<elecID_SF2D_up.size(); i++) elecID_SF2D_up[i]->Scale(scale_SF);

                for(int i=0; i<uTelecID_SF_down.size(); i++) uTelecID_SF_down[i]->Scale(scale_SF);
                for(int i=0; i<uTelecID_SF2D_down.size(); i++) uTelecID_SF2D_down[i]->Scale(scale_SF);
                for(int i=0; i<uTelecID_SF_up.size(); i++) uTelecID_SF_up[i]->Scale(scale_SF);
                for(int i=0; i<uTelecID_SF2D_up.size(); i++) uTelecID_SF2D_up[i]->Scale(scale_SF);
		
	}
  */ 
       vector<RooUnfoldResponse*> vecID_responseM_up, vecID_responseM_down;
       vector<RooUnfoldResponse*> uTvecID_responseM_up, uTvecID_responseM_down;

	cout<<"down size = "<<elecID_SF_down.size();
	cout<<"up size = "<<elecID_SF_up.size(); 
       for (unsigned int n=0; n <elecID_SF_down.size(); n++){
 	bool isInfini=false;

 	int size_bin = elecID_SF_down[n]->GetNbinsX();

 	for (int i=1; i<=size_bin;i++){
 	  if(TMath::IsNaN(elecID_SF_down[n]->GetBinContent(i)) || TMath::IsNaN(elecID_SF_up[n]->GetBinContent(i))) { isInfini=true; } 
 	}
        for (int i=1; i<=size_bin;i++){
          if(TMath::IsNaN(uTelecID_SF_down[n]->GetBinContent(i)) || TMath::IsNaN(uTelecID_SF_up[n]->GetBinContent(i))) { isInfini=true; }
        }

 	if (isInfini) continue;
//	cout << "fetched all SF variations"<<endl;
 	//averaging up and down 
 	elecID_SF_down[n]->Scale(-1); 
 	elecID_SF_up[n]->Add(elecID_SF_down[n]);
 	elecID_SF_up[n]->Scale(0.5);

 	elecID_SF2D_down[n]->Scale(-1);
 	elecID_SF2D_up[n]->Add(elecID_SF2D_down[n]);
 	elecID_SF2D_up[n]->Scale(0.5);

        uTelecID_SF_down[n]->Scale(-1);
        uTelecID_SF_up[n]->Add(uTelecID_SF_down[n]);
        uTelecID_SF_up[n]->Scale(0.5);

        uTelecID_SF2D_down[n]->Scale(-1);
        uTelecID_SF2D_up[n]->Add(uTelecID_SF2D_down[n]);
        uTelecID_SF2D_up[n]->Scale(0.5);
      
        elecID_SF_up[n]->Add(reco_hist);

        elecID_SF2D_up[n]->Add(mig_hist);

 	uTelecID_SF_up[n]->Add(uTreco_hist);
      
 	uTelecID_SF2D_up[n]->Add(uTmig_hist);
 	// elecID_eff_SF_down.push_back(getEfficiencyCorr(reco_hist,(TH1D*)elecID_SF_down[n],(TH2D*)elecID_SF2D_down[n]));
 	elecID_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)elecID_SF_up[n],(TH2D*)elecID_SF2D_up[n],1));
        uTelecID_eff_SF_up.push_back(getEfficiencyCorr(uTreco_hist,(TH1D*)uTelecID_SF_up[n],(TH2D*)uTelecID_SF2D_up[n],1));

 	vecID_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)elecID_SF2D_up[n],"ZpT_UNFOLD","ZpT_UNFOLD")) ;
        uTvecID_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)uTelecID_SF2D_up[n],"uT_UNFOLD","uT_UNFOLD")) ;
 	//  vecID_responseM_down.push_back(new RooUnfoldResponse(0,0,(TH2D*)elecID_SF2D_down[n],"ZpT_UNFOLD","ZpT_UNFOLD")) ;
       }
       //    vector<TH1D*> unfoldedSys_ID_down = UnfoldVectResp(elecID_eff_SF_down, vecID_responseM_down,nb_iter);
       vector<TH1D*> unfoldedSys_ID_up = UnfoldVectResp(elecID_eff_SF_up, vecID_responseM_up,nb_iter);
       vector<TH1D*> uTunfoldedSys_ID_up = UnfoldVectResp(uTelecID_eff_SF_up, uTvecID_responseM_up,nb_iter); 

       vector<TH1D*> unfoldedSys_ID_up_acc;
       vector<TH1D*> uTunfoldedSys_ID_up_acc;
//	TH1D* totIDSys_up_Reco =  GetParameters( reco_hist, elecID_eff_SF_up, 2);
//       TH1D* uTtotIDSys_up_Reco=  GetParameters( uTreco_hist, uTelecID_eff_SF_up, 2);

       for (int j=0; j<unfoldedSys_ID_up.size();j++){
	 unfoldedSys_ID_up_acc.push_back(getInvAcceptanceCorr(unfoldedSys_ID_up[j],truth_hist,(TH2D*)elecID_SF2D_up[j]));
	 uTunfoldedSys_ID_up_acc.push_back(getInvAcceptanceCorr(uTunfoldedSys_ID_up[j],truth_hist,(TH2D*)uTelecID_SF2D_up[j]));
       }

       //TH1D* totIDSys_down=  GetParameters( unfolded_MC, unfoldedSys_ID_down, 2);
       TH1D* totIDSys_up=  GetParameters( unfolded_MC, unfoldedSys_ID_up, 2);
       TH1D* uTtotIDSys_up=  GetParameters( uTunfolded_MC, uTunfoldedSys_ID_up, 2);
       fNom->cd();
       TH1D* totIDSys_up_acc=  GetParameters( unfolded_MC_acc, unfoldedSys_ID_up_acc, 2);
       totIDSys_up_acc->Write(("tot_"+name_var[i]+"_avg_acc").c_str());
       TH1D* uTtotIDSys_up_acc=  GetParameters( uTunfolded_MC_acc, uTunfoldedSys_ID_up_acc, 2);
       uTtotIDSys_up_acc->Write(("tot_"+name_var[i]+"_avg_acc_uT").c_str());
       
       if (do_FULLNP){
	 for (unsigned int n=0; n <unfoldedSys_ID_up_acc.size(); n++){
	   TH1D* histo_testID = (TH1D*)unfolded_MC_acc->Clone("histo_testID"); 
	   TH1D* uThisto_testID = (TH1D*)uTunfolded_MC_acc->Clone("histo_testID_uT"); 
	   histo_testID->Reset(); 
	   uThisto_testID->Reset();
	   for (int i =1; i<=histo_testID->GetNbinsX(); i++){
	     histo_testID->SetBinContent(i, ((unfoldedSys_ID_up_acc[n]->GetBinContent(i)-unfolded_MC_acc->GetBinContent(i))/(unfolded_MC_acc->GetBinContent(i)))*100.);
	     uThisto_testID->SetBinContent(i, ((uTunfoldedSys_ID_up_acc[n]->GetBinContent(i)-uTunfolded_MC_acc->GetBinContent(i))/(uTunfolded_MC_acc->GetBinContent(i)))*100.);
	   }
	   histo_testID->Write(("unfoldedSys_"+name_sys[i]+"_avg"+elecID_SF_up[n]->GetName()).c_str());
	   uThisto_testID->Write(("unfoldedSys_"+name_sys[i]+"_avg"+elecID_SF_up[n]->GetName()+"_uT").c_str());
	 }

	 for (unsigned int n=0; n <elecID_SF_up.size(); n++){
	   TH1D* histo_testIDRECO = (TH1D*)reco_hist->Clone("histo_testIDRECO");
	   TH1D* uThisto_testIDRECO = (TH1D*)reco_hist->Clone("uThisto_testIDRECO");
	   histo_testIDRECO->Reset();
	   uThisto_testIDRECO->Reset();
	   for (int i =1; i<=histo_testIDRECO->GetNbinsX(); i++){
	     histo_testIDRECO->SetBinContent(i, ((elecID_SF_up[n]->GetBinContent(i)-reco_hist->GetBinContent(i))/(reco_hist->GetBinContent(i)))*100.);
	     uThisto_testIDRECO->SetBinContent(i, ((uTelecID_SF_up[n]->GetBinContent(i)-uTreco_hist->GetBinContent(i))/(uTreco_hist->GetBinContent(i)))*100.);
	   }
	   histo_testIDRECO->Write(("Reco_"+name_sys[i]+"_avg"+elecID_SF_up[n]->GetName()).c_str());
	   uThisto_testIDRECO->Write(("Reco_"+name_sys[i]+"_avg"+elecID_SF_up[n]->GetName()+"_uT").c_str());
	 }
	 
       } // end of dofullNP
       
       vector<TH2D*> vecCovMatrixSF = GetCovMatrix( unfolded_MC, unfoldedSys_ID_up);
       vector<TH2D*> uTvecCovMatrixSF = GetCovMatrix( uTunfolded_MC, uTunfoldedSys_ID_up);
       vector<TH2D*> vecCovMatrixSF_acc = GetCovMatrix( unfolded_MC_acc, unfoldedSys_ID_up_acc);
       vector<TH2D*> uTvecCovMatrixSF_acc = GetCovMatrix( uTunfolded_MC_acc, uTunfoldedSys_ID_up_acc);
       /*vector<TH2D*> vecCorrMatrixSF; 
 	fNom->cd();
 	for (int j=0; j<vecCovMatrixSF.size(); j++){
 	vecCorrMatrixSF.push_back(getCorrelationMatrix(vecCovMatrixSF[j]));
 	vecCorrMatrixSF[j]->Write(("vecCorrMatrixSF_"+name_var[i]+"_unfolded_"+TString::Itoa(j,10)));
 	}
       */
       TH2D* CovMatrixSF;
       CovMatrixSF =  SumCovMatrix(vecCovMatrixSF);
       TH2D* CorrMatrixSF;
       CorrMatrixSF = getCorrelationMatrix(CovMatrixSF);

       TH2D* CovMatrixSF_acc;
       CovMatrixSF_acc =  SumCovMatrix(vecCovMatrixSF_acc);
       TH2D* CorrMatrixSF_acc;
       CorrMatrixSF_acc = getCorrelationMatrix(CovMatrixSF_acc);
       
       fNom->cd();
       CorrMatrixSF_acc->Write(("corrMatrixSF_"+name_var[i]+"_unfolded_acc").c_str());
       CovMatrixSF_acc->Write(("covMatrixSF_"+name_var[i]+"_unfolded_acc").c_str());

//       totIDSys_up_Reco->Write(("tot_"+name_var[i]+"_avg_Reco").c_str());

       TH2D* uTCovMatrixSF;
       uTCovMatrixSF =  SumCovMatrix(uTvecCovMatrixSF);
       TH2D* uTCorrMatrixSF;
       uTCorrMatrixSF = getCorrelationMatrix(uTCovMatrixSF);
       
       TH2D* uTCovMatrixSF_acc;
       uTCovMatrixSF_acc =  SumCovMatrix(uTvecCovMatrixSF_acc);
       TH2D* uTCorrMatrixSF_acc;
       uTCorrMatrixSF_acc = getCorrelationMatrix(uTCovMatrixSF_acc);
       fNom->cd();
       uTCorrMatrixSF_acc->Write(("corrMatrixSF_"+name_var[i]+"_unfolded_acc_uT").c_str());
       uTCovMatrixSF_acc->Write(("covMatrixSF_"+name_var[i]+"_unfolded_acc_uT").c_str());
       //       uTtotIDSys_up->Write(("tot_"+name_var[i]+"_avg_uT").c_str());
//       uTtotIDSys_up_Reco->Write(("tot_"+name_var[i]+"_avg_uT_Reco").c_str());
    
       if(doReco_plots==1){
 	vector<TH2D*> VecRecoCovMatrixSF = GetCovMatrix(reco_hist,elecID_SF_up); 
 	TH2D* RecoCovMatrixSF = SumCovMatrix(VecRecoCovMatrixSF);
 	TH1D* RecoErrSF = GetQuadSum(reco_hist,elecID_SF_up);

        vector<TH2D*> uTVecRecoCovMatrixSF = GetCovMatrix(uTreco_hist,uTelecID_SF_up);
        TH2D* uTRecoCovMatrixSF = SumCovMatrix(uTVecRecoCovMatrixSF);
        TH1D* uTRecoErrSF = GetQuadSum(uTreco_hist,uTelecID_SF_up);
 	//      RecoErrSF->Print("all"); 
	RecoErrSF->GetXaxis()->SetRangeUser(0.,600.);
 	RecoErrSF->GetXaxis()->SetTitle("p_{T}^{Z} [GeV]");
 	RecoErrSF->GetYaxis()->SetTitle("Uncertainty [%]");
 	RecoErrSF->SetMinimum(0.);
 	RecoErrSF->SetLineColor(2);
 	RecoErrSF->SetLineStyle(i+2);

	uTRecoErrSF->GetXaxis()->SetRangeUser(0.,600.);
        uTRecoErrSF->GetXaxis()->SetTitle("u_{T} [GeV]");
        uTRecoErrSF->GetYaxis()->SetTitle("Uncertainty [%]");
        uTRecoErrSF->SetMinimum(0.);
        uTRecoErrSF->SetLineColor(2);
        uTRecoErrSF->SetLineStyle(i+2);

 	//      RecoErrSF->Draw();
 	//      c.SaveAs(("RecoPlots/testSF_"+name_var[i]+".pdf").c_str());
 	fNom->cd();
 	RecoErrSF->Write(("Reco_"+name_var[i]+"_avg").c_str());
 	RecoCovMatrixSF->Write(("Reco_CovMatrixSF_"+name_var[i]+"_avg").c_str());
 	TH2D* RecoCorrMatrixSF;
 	RecoCorrMatrixSF = getCorrelationMatrix(RecoCovMatrixSF);
 	RecoCorrMatrixSF->Write(("Reco_corrMatrixSF_"+name_var[i]+"_avg").c_str());

        uTRecoErrSF->Write(("Reco_"+name_var[i]+"_avg_uT").c_str());
        uTRecoCovMatrixSF->Write(("Reco_CovMatrixSF_"+name_var[i]+"_avg_uT").c_str());
        TH2D* uTRecoCorrMatrixSF;
        uTRecoCorrMatrixSF = getCorrelationMatrix(uTRecoCovMatrixSF);
        uTRecoCorrMatrixSF->Write(("Reco_corrMatrixSF_"+name_var[i]+"_avg_uT").c_str());

       }
     } // end of SF_sys loop

     // calib sys
     //elcalib recoil 
  
     vector <string> calib_sys; 
     if (DirNameNom.find("mumuSelection")!= std::string::npos)
       calib_sys.push_back("recoil");
     else{ 
       calib_sys.push_back("recoil"); 
       calib_sys.push_back("elcalib"); 
     }
     
     for (int i=0; i<calib_sys.size(); i++){ // add eleccalib 2 
       // change H1Dname and Hname for uT
       vector<TH1*> RecoilvarDown, RecoilvarUp, Recoil2DvarDown, Recoil2DvarUp;
       vector<TH1*> uTRecoilvarDown, uTRecoilvarUp, uTRecoil2DvarDown, uTRecoil2DvarUp;

       uTRecoilvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,uTH1Dname);
       uTRecoilvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,uTH1Dname);
       uTRecoil2DvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,uTHname);
       uTRecoil2DvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,uTHname);

       RecoilvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname);
       RecoilvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname);
       Recoil2DvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,Hname);
       Recoil2DvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,Hname);


       // averaging up and down 
    
       vector<RooUnfoldResponse*> vecCalib_responseM_up, vecCalib_responseM_down;
       vector <TH1D*> Calib_eff_SF_down, Calib_eff_SF_up;
   
       vector<RooUnfoldResponse*> uTvecCalib_responseM_up, uTvecCalib_responseM_down;
       vector <TH1D*> uTCalib_eff_SF_down, uTCalib_eff_SF_up;

//	cout<<"RecoilvarDown size = "<<RecoilvarDown.size()<<endl;
//	cout<<"RecoilvarUp size = "<<RecoilvarUp.size()<<endl;
       for (unsigned int n=0; n <RecoilvarDown.size(); n++){
	 bool isInfini=false;
	 int size_bin = RecoilvarDown[n]->GetNbinsX();
	 for (int j=1; j<=size_bin;j++){
	   if(TMath::IsNaN(RecoilvarDown[n]->GetBinContent(j)) || TMath::IsNaN(RecoilvarUp[n]->GetBinContent(j))) { isInfini=true; }
	   if(TMath::IsNaN(uTRecoilvarDown[n]->GetBinContent(j)) || TMath::IsNaN(uTRecoilvarUp[n]->GetBinContent(j))) { isInfini=true; }
	   //	  cout << " *********** HERE **********  n:  " << n << " Bin  "<< j  << "  recoil var down " << uTRecoilvarDown[n]->GetBinContent(j) << " recoil var up " << uTRecoilvarUp[n]->GetBinContent(j) << endl;
 	  // //	uTRecoilvarUp[n]->SetBinContent(i+1,0.5*(uTRecoilvarUp[n]->GetBinContent(i)-RecoilvarDown[n]->GetBinContent(i)));
//	  cout << " recoil var avg " <<   0.5*(uTRecoilvarUp[n]->GetBinContent(j) -  uTRecoilvarDown[n]->GetBinContent(j)) << endl; 
//	  cout << "  Nominal ?   " << uTreco_hist->GetBinContent(j)  << endl;
//	  cout << "  Adding   nominal ??? " << 0.5*(uTRecoilvarUp[n]->GetBinContent(j) -  uTRecoilvarDown[n]->GetBinContent(j)) +  uTreco_hist->GetBinContent(j)  << endl;
//	    if ( uTreco_hist->GetBinContent(j) < uTRecoilvarUp[n]->GetBinContent(j)  && uTreco_hist->GetBinContent(j) < uTRecoilvarDown[n]->GetBinContent(j)   )    cout << " ****STRANGE******  n:  " << n << " Bin  "<< j  << endl;

	 }
	 if (isInfini) continue;


	 if((i==0 && n!=(RecoilvarDown.size()-1)) || i==1){ // NB we are skipping the last NP for the recoil since we do not want to symmetrize the uncertainty !!! (RESPONSE_SYS)
	   RecoilvarDown[n]->Scale(-1);
	   RecoilvarUp[n]->Add(RecoilvarDown[n]);
	   RecoilvarUp[n]->Scale(0.5);
	   RecoilvarUp[n]->Add(reco_hist); 
	   Recoil2DvarDown[n]->Scale(-1);
	   Recoil2DvarUp[n]->Add(Recoil2DvarDown[n]);
	   Recoil2DvarUp[n]->Scale(0.5);
	   Recoil2DvarUp[n]->Add(mig_hist);
	   
	   uTRecoilvarDown[n]->Scale(-1);
	   uTRecoilvarUp[n]->Add(uTRecoilvarDown[n]);
	   uTRecoilvarUp[n]->Scale(0.5);
	   uTRecoilvarUp[n]->Add(uTreco_hist);
	   uTRecoil2DvarDown[n]->Scale(-1);
	   uTRecoil2DvarUp[n]->Add(uTRecoil2DvarDown[n]);
	   uTRecoil2DvarUp[n]->Scale(0.5);
	   uTRecoil2DvarUp[n]->Add(uTmig_hist);
	 }
	 
	 Calib_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)RecoilvarUp[n],(TH2D*)Recoil2DvarUp[n],1));
	 //      Calib_eff_SF_down.push_back(getEfficiencyCorr(reco_hist,(TH1D*)RecoilvarDown[n],(TH2D*)Recoil2DvarDown[n]));
	 //vecCalib_responseM_down.push_back(new RooUnfoldResponse(0,0,(TH2D*)Recoil2DvarDown[n],"ZpT_UNFOLD","ZpT_UNFOLD")) ;
	 vecCalib_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)Recoil2DvarUp[n],"ZpT_UNFOLD","ZpT_UNFOLD")) ;
	 
	 //	cout << "  I'm here !!!  at sys "  << n << endl;
	 //	cout << " utRECo ::   " << uTreco_hist->GetBinContent(1) << endl;
	 //	cout << "  VAR :: " << uTRecoilvarUp[n]->GetBinContent(1) << endl; 
	 uTCalib_eff_SF_up.push_back(getEfficiencyCorr(uTreco_hist,(TH1D*)uTRecoilvarUp[n],(TH2D*)uTRecoil2DvarUp[n],1));
	 uTvecCalib_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)uTRecoil2DvarUp[n],"uT_UNFOLD","uT_UNFOLD")) ;
       } // end NP loop
       if(doReco_plots==1){
// 	c.cd();
      
	 vector<TH2D*> VecRecoCovMatrixCalib = GetCovMatrix(reco_hist,RecoilvarUp);
	 TH2D* RecoCovMatrixCalib = SumCovMatrix(VecRecoCovMatrixCalib);
	 fNom->cd();
	 RecoCovMatrixCalib->Write(("Reco_CovMatrixCalib_"+calib_sys[i]+"_avg").c_str());
	 TH2D* RecoCorrMatrixCalib;
	 RecoCorrMatrixCalib = getCorrelationMatrix(RecoCovMatrixCalib);
	 RecoCorrMatrixCalib->Write(("Reco_corrMatrixCalib_"+calib_sys[i]+"_avg").c_str());
	 
	 TH1D* recoil = GetQuadSum(reco_hist, RecoilvarUp);
	 recoil->SetMinimum(0);
	 recoil->SetLineColor(kViolet);
	 recoil->GetXaxis()->SetRangeUser(0.,100.);	
	 recoil->GetXaxis()->SetTitle("p_{T}^{Z} [GeV]");
	 recoil->GetYaxis()->SetTitle("Uncertainty [%]");
	 recoil->SetMinimum(0.);
	 fNom->cd();
	 recoil->Write(("Reco_"+calib_sys[i]+"_Sys_avg").c_str());

	 vector<TH2D*> uTVecRecoCovMatrixCalib = GetCovMatrix(uTreco_hist,uTRecoilvarUp);
	 TH2D* uTRecoCovMatrixCalib = SumCovMatrix(uTVecRecoCovMatrixCalib);
	 fNom->cd();
	 uTRecoCovMatrixCalib->Write(("Reco_CovMatrixCalib_"+calib_sys[i]+"_avg_uT").c_str());
	 TH2D* uTRecoCorrMatrixCalib;
	 uTRecoCorrMatrixCalib = getCorrelationMatrix(uTRecoCovMatrixCalib);
	 uTRecoCorrMatrixCalib->Write(("Reco_corrMatrixCalib_"+calib_sys[i]+"_avg_uT").c_str());

	 TH1D* uTrecoil = GetQuadSum(uTreco_hist, uTRecoilvarUp);
	 uTrecoil->SetMinimum(0);
	 uTrecoil->SetLineColor(kViolet);
	 uTrecoil->GetXaxis()->SetRangeUser(0.,100.);
	 uTrecoil->GetXaxis()->SetTitle("u_{T} [GeV]");
	 uTrecoil->GetYaxis()->SetTitle("Uncertainty [%]");
	 uTrecoil->SetMinimum(0.);
	 fNom->cd();
	 uTrecoil->Write(("Reco_"+calib_sys[i]+"_Sys_avg_uT").c_str());
      
       }  // end doReco plot
  
       vector<TH1D*> unfoldedSys_Calib_up = UnfoldVectResp(Calib_eff_SF_up, vecCalib_responseM_up,nb_iter);

       vector<TH1D*> uTunfoldedSys_Calib_up = UnfoldVectResp(uTCalib_eff_SF_up, uTvecCalib_responseM_up,nb_iter);

       TH1D* totCalibSys_up=  GetParameters( unfolded_MC, unfoldedSys_Calib_up, 2);
       TH1D* uTtotCalibSys_up=  GetParameters( uTunfolded_MC, uTunfoldedSys_Calib_up, 2);

       vector<TH1D*> unfoldedSys_Calib_up_acc;
       vector<TH1D*> uTunfoldedSys_Calib_up_acc;

       for (int j=0; j<unfoldedSys_Calib_up.size();j++){
	 unfoldedSys_Calib_up_acc.push_back(getInvAcceptanceCorr(unfoldedSys_Calib_up[j],truth_hist,(TH2D*)Recoil2DvarUp[j]));
       }

       for (int j=0; j<uTunfoldedSys_Calib_up.size();j++){
	 uTunfoldedSys_Calib_up_acc.push_back(getInvAcceptanceCorr(uTunfoldedSys_Calib_up[j],truth_hist,(TH2D*)uTRecoil2DvarUp[j]));
       }

       TH1D* totCalibSys_up_acc=  GetParameters( unfolded_MC_acc, unfoldedSys_Calib_up_acc, 2);
       TH1D* uTtotCalibSys_up_acc=  GetParameters( uTunfolded_MC_acc, uTunfoldedSys_Calib_up_acc, 2);
       fNom->cd(); 
       vector<TH2D*> vecCovMatrixCalib = GetCovMatrix( unfolded_MC, unfoldedSys_Calib_up);
       vector<TH2D*> uTvecCovMatrixCalib = GetCovMatrix( uTunfolded_MC, uTunfoldedSys_Calib_up);

       vector<TH2D*> vecCovMatrixCalib_acc = GetCovMatrix( unfolded_MC_acc, unfoldedSys_Calib_up_acc);    
       vector<TH2D*> uTvecCovMatrixCalib_acc = GetCovMatrix( uTunfolded_MC_acc, uTunfoldedSys_Calib_up_acc);

       /*vector<TH2D*> vecCorrMatrixCalib;
 	for(int j=0; j<vecCovMatrixCalib.size(); j++){
 	vecCorrMatrixCalib.push_back(getCorrelationMatrix(vecCovMatrixCalib[j]));
 	vecCorrMatrixCalib[j]->Write(("vecCorrMatrixCalib_"+calib_sys[i]+"_unfolded_"+TString::Itoa(j,10)));
 	}
       */
    
       TH2D* CovMatrixCalib;
       CovMatrixCalib =  SumCovMatrix(vecCovMatrixCalib);
       TH2D* uTCovMatrixCalib;
       uTCovMatrixCalib =  SumCovMatrix(uTvecCovMatrixCalib);

       TH2D* CorrMatrixCalib;
       CorrMatrixCalib = getCorrelationMatrix(CovMatrixCalib);
       TH2D* uTCorrMatrixCalib;
       uTCorrMatrixCalib = getCorrelationMatrix(uTCovMatrixCalib);

       TH2D* CovMatrixCalib_acc;
       CovMatrixCalib_acc =  SumCovMatrix(vecCovMatrixCalib_acc);
       TH2D* CorrMatrixCalib_acc;
       CorrMatrixCalib_acc = getCorrelationMatrix(CovMatrixCalib_acc);

       TH2D* uTCovMatrixCalib_acc;
       uTCovMatrixCalib_acc =  SumCovMatrix(uTvecCovMatrixCalib_acc);
       TH2D* uTCorrMatrixCalib_acc;
       uTCorrMatrixCalib_acc = getCorrelationMatrix(uTCovMatrixCalib_acc);


       fNom->cd();
       CorrMatrixCalib_acc->Write(("corrMatrixCalib_"+calib_sys[i]+"_unfolded_acc").c_str());
       CovMatrixCalib_acc->Write(("covMatrixCalib_"+calib_sys[i]+"_unfolded_acc").c_str());
       totCalibSys_up_acc->Write(("tot_"+calib_sys[i]+"_Sys_avg_acc").c_str());

       uTCorrMatrixCalib_acc->Write(("corrMatrixCalib_"+calib_sys[i]+"_unfolded_uT_acc").c_str());
       uTCovMatrixCalib_acc->Write(("covMatrixCalib_"+calib_sys[i]+"_unfolded_uT_acc").c_str());
       uTtotCalibSys_up_acc->Write(("tot_"+calib_sys[i]+"_Sys_avg_acc_uT").c_str());
    

       if (do_FULLNP){
	 for (unsigned int n=0; n <unfoldedSys_Calib_up_acc.size(); n++){
	   TH1D* histo_testCalib = (TH1D*)unfolded_MC_acc->Clone("histo_testCalib");
	   TH1D* uThisto_testCalib = (TH1D*)uTunfolded_MC_acc->Clone("histo_testCalib_uT");
	   histo_testCalib->Reset();
	   uThisto_testCalib->Reset();
	   for (int k =1; k<=histo_testCalib->GetNbinsX(); k++){
	     histo_testCalib->SetBinContent(k, ((unfoldedSys_Calib_up_acc[n]->GetBinContent(k)-unfolded_MC_acc->GetBinContent(k))/(unfolded_MC_acc->GetBinContent(k)))*100.);
	     uThisto_testCalib->SetBinContent(k, ((uTunfoldedSys_Calib_up_acc[n]->GetBinContent(k)-uTunfolded_MC_acc->GetBinContent(k))/(uTunfolded_MC_acc->GetBinContent(k)))*100.);
	   }
	   histo_testCalib->Write(("unfoldedSys_"+calib_sys[i]+"_avg_"+RecoilvarUp[n]->GetName()).c_str());
	   uThisto_testCalib->Write(("unfoldedSys_"+calib_sys[i]+"_avg_"+RecoilvarUp[n]->GetName()+"_uT").c_str());
	 }
	 
	 for (unsigned int n=0; n <RecoilvarUp.size(); n++){
	   TH1D* histo_testCalibRECO = (TH1D*)reco_hist->Clone("histo_testCalibRECO");
	   TH1D* uThisto_testCalibRECO = (TH1D*)uTreco_hist->Clone("uThisto_testCalibRECO");
	   histo_testCalibRECO->Reset();
	   uThisto_testCalibRECO->Reset();
	   for (int k =1; k<=histo_testCalibRECO->GetNbinsX(); k++){
	     histo_testCalibRECO->SetBinContent(k, ((RecoilvarUp[n]->GetBinContent(k)-reco_hist->GetBinContent(k))/(reco_hist->GetBinContent(k)))*100.);
	     uThisto_testCalibRECO->SetBinContent(k, ((uTRecoilvarUp[n]->GetBinContent(k)-uTreco_hist->GetBinContent(k))/(uTreco_hist->GetBinContent(k)))*100.);
	   }
	   histo_testCalibRECO->Write(("Reco_"+calib_sys[i]+"_avg_"+RecoilvarUp[n]->GetName()).c_str());
	   uThisto_testCalibRECO->Write(("Reco_"+calib_sys[i]+"_avg_"+RecoilvarUp[n]->GetName()+"_uT").c_str());
	 }
       } // end of FullNP


//      vector<TH1D*> diff_rel_vec,  uTdiff_rel_vec; 
//   
//      for (unsigned int n=0; n <unfoldedSys_Calib_up.size(); n++){
//	TH1D* histo_test = (TH1D*)unfolded_MC->Clone("histo_test"); 
//       TH1D* uThisto_test = (TH1D*)uTunfolded_MC->Clone("uThisto_test");
//	histo_test->Reset();
//       uThisto_test->Reset();
//	for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
//	  histo_test->SetBinContent(i, ((unfoldedSys_Calib_up[n]->GetBinContent(i)-unfolded_MC->GetBinContent(i))/(unfolded_MC->GetBinContent(i))));
//         uThisto_test->SetBinContent(i, ((uTunfoldedSys_Calib_up[n]->GetBinContent(i)-uTunfolded_MC->GetBinContent(i))/(uTunfolded_MC->GetBinContent(i))));
//	}
//	diff_rel_vec.push_back(histo_test);
//	diff_rel_vec[n]->Write("unfoldedSys_"+calib_sys[i]+"_avg_"+TString::Itoa(n,10));
//       uTdiff_rel_vec.push_back(uThisto_test);
//       uTdiff_rel_vec[n]->Write("unfoldedSys_"+calib_sys[i]+"_avg_"+TString::Itoa(n,10)+"_uT");
//      }
    
     } // close loop on calib_sys.size()
  
     // background uncertainties //

     vector<TH1*> BkgvarDown = getBkgVarFiles("BkgDir_ZpT/fbkg_"+sqrts_dir+"_"+DirNameNom+"_down.list",BkgVar_file); 
     vector<TH1*> BkgvarUp = getBkgVarFiles("BkgDir_ZpT/fbkg_"+sqrts_dir+"_"+DirNameNom+"_up.list",BkgVar_file);
     vector<TH1D*> BkgEff; 
     vector<TH1*> BkgvarDown_uT = getBkgVarFiles("BkgDir_ZpT/fbkg_"+sqrts_dir+"_"+DirNameNom+"_uT_down.list",BkgVar_file); 
     vector<TH1*> BkgvarUp_uT = getBkgVarFiles("BkgDir_ZpT/fbkg_"+sqrts_dir+"_"+DirNameNom+"_uT_up.list",BkgVar_file);
     vector<TH1D*> BkgEff_uT; 
     for (int i=0; i<BkgvarDown.size(); i++){
       BkgvarDown[i]->Scale(-1); 
       BkgvarUp[i]->Add(BkgvarDown[i]); 
       BkgvarUp[i]->Scale(0.5);
       BkgvarUp[i]->Add(subtr_data_hist); 

       BkgvarDown_uT[i]->Scale(-1); 
       BkgvarUp_uT[i]->Add(BkgvarDown_uT[i]); 
       BkgvarUp_uT[i]->Scale(0.5);
       BkgvarUp_uT[i]->Add(uTsubtr_data_hist); 
       
       BkgEff.push_back(getEfficiencyCorr((TH1D*)BkgvarUp[i],reco_hist,mig_hist,0));
       BkgEff_uT.push_back(getEfficiencyCorr((TH1D*)BkgvarUp_uT[i],uTreco_hist,uTmig_hist,0));
     }
     vector<TH1D*> unfoldBkg = UnfoldVector(BkgEff,responseM, nb_iter);
     TH1D* totBkgSys = GetParameters(unfolded_data_subtr,unfoldBkg,2);
     vector<TH1D*> unfoldBkg_uT = UnfoldVector(BkgEff_uT,uTresponseM, nb_iter);
     TH1D* totBkgSys_uT = GetParameters(uTunfolded_data_subtr,unfoldBkg_uT,2);
     vector<TH1D*> unfoldBkg_acc, unfoldBkg_acc_uT;
     for (int i=0; i<unfoldBkg.size();i++){
       unfoldBkg_acc.push_back(getInvAcceptanceCorr(unfoldBkg[i],truth_hist,mig_hist));
       unfoldBkg_acc_uT.push_back(getInvAcceptanceCorr(unfoldBkg_uT[i],truth_hist,uTmig_hist));
     }
     TH1D* totBkgSys_acc =  GetParameters(unfolded_data_subtr_acc, unfoldBkg_acc, 2);
     TH1D* totBkgSys_acc_uT =  GetParameters(uTunfolded_data_subtr_acc, unfoldBkg_acc_uT, 2);

     vector<TH2D*> vecCovMatrixBkg = GetCovMatrix( unfolded_data_subtr, unfoldBkg);
     vector<TH2D*> vecCovMatrixBkg_acc = GetCovMatrix( unfolded_data_subtr_acc, unfoldBkg_acc);
     vector<TH2D*> vecCovMatrixBkg_uT = GetCovMatrix( uTunfolded_data_subtr, unfoldBkg_uT);
     vector<TH2D*> vecCovMatrixBkg_acc_uT = GetCovMatrix( uTunfolded_data_subtr_acc, unfoldBkg_acc_uT);

     TH2D* CovMatrixBkg =  SumCovMatrix(vecCovMatrixBkg);
     TH2D* CovMatrixBkg_acc =  SumCovMatrix(vecCovMatrixBkg_acc);
     TH2D* CovMatrixBkg_uT =  SumCovMatrix(vecCovMatrixBkg_uT);
     TH2D* CovMatrixBkg_acc_uT =  SumCovMatrix(vecCovMatrixBkg_acc_uT);
 
     TH2D* CorrMatrixBkg = getCorrelationMatrix(CovMatrixBkg);
     TH2D* CorrMatrixBkg_acc = getCorrelationMatrix(CovMatrixBkg_acc);
     TH2D* CorrMatrixBkg_uT = getCorrelationMatrix(CovMatrixBkg_uT);
     TH2D* CorrMatrixBkg_acc_uT = getCorrelationMatrix(CovMatrixBkg_acc_uT);
     fNom->cd();
     CorrMatrixBkg->Write("corrMatrix_bkg_unfolded");
     CovMatrixBkg->Write("covMatrix_bkg_unfolded");
     CorrMatrixBkg_acc->Write("corrMatrix_bkg_unfolded_acc");
     CovMatrixBkg_acc->Write("covMatrix_bkg_unfolded_acc");
     CorrMatrixBkg_uT->Write("corrMatrix_bkg_unfolded_uT");
     CovMatrixBkg_uT->Write("covMatrix_bkg_unfolded_uT");
     CorrMatrixBkg_acc_uT->Write("corrMatrix_bkg_unfolded_acc_uT");
     CovMatrixBkg_acc_uT->Write("covMatrix_bkg_unfolded_acc_uT");
     totBkgSys->Write("tot_Bkg_Sys_avg");
     totBkgSys_uT->Write("tot_Bkg_Sys_avg_uT");

     if(doReco_plots==1){
       //c.cd();
      
       vector<TH2D*> VecRecoCovMatrixBkg = GetCovMatrix(subtr_data_hist,BkgvarUp);
       TH2D* RecoCovMatrixBkg = SumCovMatrix(VecRecoCovMatrixBkg);
       vector<TH2D*> VecRecoCovMatrixBkg_uT = GetCovMatrix(uTsubtr_data_hist,BkgvarUp_uT);
       TH2D* RecoCovMatrixBkg_uT = SumCovMatrix(VecRecoCovMatrixBkg_uT);
       fNom->cd();
       RecoCovMatrixBkg->Write("Reco_CovMatrix_bkg_avg");
       RecoCovMatrixBkg_uT->Write("Reco_CovMatrix_bkg_uT_avg");
       TH2D* RecoCorrMatrixBkg;
       TH2D* RecoCorrMatrixBkg_uT;
       RecoCorrMatrixBkg = getCorrelationMatrix(RecoCovMatrixBkg);
       RecoCorrMatrixBkg->Write("Reco_corrMatrix_bkg_avg");
       RecoCorrMatrixBkg_uT = getCorrelationMatrix(RecoCovMatrixBkg_uT);
       RecoCorrMatrixBkg->Write("Reco_corrMatrix_bkg_uT_avg");
       
       TH1D* bkg = GetQuadSum(subtr_data_hist, BkgvarUp);
       TH1D* bkg_uT = GetQuadSum(uTsubtr_data_hist, BkgvarUp_uT);
       bkg->SetMinimum(0.);
       bkg->SetMaximum(0.5);
       bkg->SetLineColor(kGreen+2);
       bkg->GetXaxis()->SetRangeUser(0.,60.);
       bkg->GetXaxis()->SetTitle("p_{T} [GeV]");
       bkg->GetYaxis()->SetTitle("Uncertainty [%]");
       bkg->SetMinimum(0.);

       fNom->cd();
       bkg->Write("Reco_Bkg_Sys_avg");
       bkg_uT->Write("Reco_Bkg_Sys_uT_avg");
       
     } // close if (doReco_plots)
   } // close if do sys loop
   vector<TH1F*> Cfactor_vec; Cfactor_vec.clear();
   vector<TH1F*> Cfactor_vec_uT; Cfactor_vec_uT.clear();

   fNom->cd();
   
   TH1F* Cfactor_MCstat =(TH1F*)fNom->Get("Reco_rmsMC_toys"); 
   TH1F* Cfactor_MCstat_uT =(TH1F*)fNom->Get("Reco_rmsMC_toys_uT");
   Cfactor_vec.push_back(Cfactor_MCstat);
   Cfactor_vec_uT.push_back(Cfactor_MCstat_uT);
   
   if(channel_emu==0){
     TH1F* Cfactor_ElecID =(TH1F*)fNom->Get("Reco_ElIDSys_avg");
     TH1F* Cfactor_ElecID_uT =(TH1F*)fNom->Get("Reco_ElIDSys_avg_uT");

     Cfactor_vec.push_back(Cfactor_ElecID);
     Cfactor_vec_uT.push_back(Cfactor_ElecID_uT);
     
     TH1F* Cfactor_ElecReco =(TH1F*)fNom->Get("Reco_ElRecoSys_avg");
     TH1F* Cfactor_ElecReco_uT =(TH1F*)fNom->Get("Reco_ElRecoSys_avg_uT");
     
     Cfactor_vec.push_back(Cfactor_ElecReco);
     Cfactor_vec_uT.push_back(Cfactor_ElecReco_uT);
  
     TH1F* Cfactor_ElecIso =(TH1F*)fNom->Get("Reco_ElIsoSys_avg");
     TH1F* Cfactor_ElecIso_uT =(TH1F*)fNom->Get("Reco_ElIsoSys_avg_uT");

     Cfactor_vec.push_back(Cfactor_ElecIso);
     Cfactor_vec_uT.push_back(Cfactor_ElecIso_uT);

     TH1F* Cfactor_ElecTrig =(TH1F*)fNom->Get("Reco_ElTrigSys_avg");
     TH1F* Cfactor_ElecTrig_uT =(TH1F*)fNom->Get("Reco_ElTrigSys_avg_uT");

     Cfactor_vec.push_back(Cfactor_ElecTrig);
     Cfactor_vec_uT.push_back(Cfactor_ElecTrig_uT);

     TH1F* Cfactor_ElCalib = (TH1F*)fNom->Get("Reco_elcalib_Sys_avg");
     TH1F* Cfactor_ElCalib_uT = (TH1F*)fNom->Get("Reco_elcalib_Sys_avg_uT");

     Cfactor_vec.push_back(Cfactor_ElCalib);
     Cfactor_vec_uT.push_back(Cfactor_ElCalib_uT);
   }else{
     TH1F* Cfactor_MuonTTVA =(TH1F*)fNom->Get("Reco_MuTTVASys_avg");
     TH1F* Cfactor_MuonTTVA_uT =(TH1F*)fNom->Get("Reco_MuTTVASys_avg_uT");

     Cfactor_vec.push_back(Cfactor_MuonTTVA);
     Cfactor_vec_uT.push_back(Cfactor_MuonTTVA_uT);

     TH1F* Cfactor_MuonReco =(TH1F*)fNom->Get("Reco_MuRecoSys_avg");
     TH1F* Cfactor_MuonReco_uT =(TH1F*)fNom->Get("Reco_MuRecoSys_avg_uT");
     
     Cfactor_vec.push_back(Cfactor_MuonReco);
     Cfactor_vec_uT.push_back(Cfactor_MuonReco_uT);
     
     TH1F* Cfactor_MuonIso =(TH1F*)fNom->Get("Reco_MuIsoSys_avg");
     TH1F* Cfactor_MuonIso_uT =(TH1F*)fNom->Get("Reco_MuIsoSys_avg_uT");
     
     Cfactor_vec.push_back(Cfactor_MuonIso);
     Cfactor_vec_uT.push_back(Cfactor_MuonIso_uT);
     
     TH1F* Cfactor_MuonTrig =(TH1F*)fNom->Get("Reco_MuTrigSys_avg");
     TH1F* Cfactor_MuonTrig_uT =(TH1F*)fNom->Get("Reco_MuTrigSys_avg_uT");

     Cfactor_vec.push_back(Cfactor_MuonTrig);
     Cfactor_vec_uT.push_back(Cfactor_MuonTrig_uT);
   }

   TH1F* Cfactor_Recoil =(TH1F*)fNom->Get("Reco_recoil_Sys_avg");
   TH1F* Cfactor_Recoil_uT =(TH1F*)fNom->Get("Reco_recoil_Sys_avg_uT");

   Cfactor_vec.push_back(Cfactor_Recoil);
   Cfactor_vec_uT.push_back(Cfactor_Recoil_uT);

   TH1F* Cfactor_Unc = SumHistsQuad(Cfactor_vec);
   TH1F* Cfactor_Unc_uT = SumHistsQuad(Cfactor_vec_uT);  

   Cfactor_Unc->GetXaxis()->SetTitle("Z p_{T} [GeV]");
   Cfactor_Unc->GetYaxis()->SetTitle("C factor Unc. [%]");
   
   Cfactor_Unc_uT->GetXaxis()->SetTitle("u_{T} [GeV]");
   Cfactor_Unc_uT->GetYaxis()->SetTitle("C factor Unc. [%]");

   Cfactor_Unc->Write("Cfactor_Unc"); 
   Cfactor_Unc_uT->Write("Cfactor_Unc_uT");
   
   fNom->Close(); 
  


  // if (bootstrap_sys == 1){
    
  //   string filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190305_boonekam_pTWvariations/pTWanalysis_ptwminusenu_MC_5TeV/RecoilVar_Bootstrap/mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665_varRESOLUTION_STAT0_DOWNbin11_0.root";
  //   TFile* fInputMC_BS_sys= TFile::Open(filename_BS.c_str());
  //   //vector<TH1*> Recoilvar_bs = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/fvar_bs_recoil_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname+"_toy");
  //   vector <TH1*> MC_resp_Toy_sys ;
  //   vector <TH1*> MC_reco_Toy_sys;
    
  //   MC_resp_Toy_sys = getSysVariations( fInputMC_BS_sys, DirName, Hname,"toy");
  //   MC_reco_Toy_sys = getSysVariations( fInputMC_BS_sys, DirName, H1Dname,"toy");
    
  //   TH2D* mig_hist_sys = (TH2D*) fInputMC_BS_sys->Get(mig_2d.c_str());
  //   TH1D* reco_hist_sys = (TH1D*) fInputMC_BS_sys->Get(reco_1d.c_str());
    
  //   RooUnfoldResponse *responseM_sys;
  //   responseM_sys = new RooUnfoldResponse(0,0,mig_hist_sys,"ZpT_UNFOLD_SYS","ZpT_UNFOLD_SYS");
  //   RooUnfoldBayes unfoldMC_sys (responseM_sys, getEfficiencyCorr(reco_hist,reco_hist_sys,mig_hist_sys), nb_iter);
  //   TH1D* unfolded_MC_sys= (TH1D*) unfoldMC_sys.Hreco();
    
  //   vector<TH1D*> MC_eff_Toy_sys;
  //   TH1D* histo_test = (TH1D*)unfolded_MC->Clone("histo_test");
  //   histo_test->Reset();
  //   TH1D* histo_mean_sys = (TH1D*)unfolded_MC->Clone("histo_mean_sys");
  //   histo_mean_sys->Reset();
  //   TH1D* histo_rms_sys = (TH1D*)unfolded_MC->Clone("histo_rms_sys");
  //   histo_rms_sys->Reset();
    
  //   vector<RooUnfoldResponse*> vec_responseM_sys;
  //   for (int i=0; i<MC_resp_Toy_sys.size(); i++){
  //     MC_resp_Toy_sys[i]->Add(mig_hist_sys);
  //     MC_reco_Toy_sys[i]->Add(reco_hist_sys);
  //     MC_eff_Toy_sys.push_back(getEfficiencyCorr((TH1D*)MC_reco_Toy[i],(TH1D*)MC_reco_Toy_sys[i],(TH2D*)MC_resp_Toy_sys[i]));
  //     vec_responseM_sys.push_back(new RooUnfoldResponse(0,0,(TH2D*)MC_resp_Toy_sys[i],"ZpT_UNFOLD","ZpT_UNFOLD")) ;
  //   }
    
  //   vector<TH1D*> unfoldedMC_bs_sys = UnfoldVectResp(MC_eff_Toy_sys, vec_responseM_sys,nb_iter);
  //   TH1D* histo_toy_diff = new TH1D("histo_toy_diff","histo toy_diff", 1000, -100, 100);
    
  //   vector<TH1D*> unfoldedMC_bs_diff;
    
  //   for (int j=0; j<unfoldedMC_bs_sys.size(); j++){
  //     TH1D* histo_relatif_bs = (TH1D*)unfolded_MC->Clone("histo_relatif_bs_"+TString::Itoa(j,10));
  //     histo_relatif_bs->Reset();
  //     for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
  // 	if (unfoldedMC_bs[j]->GetBinContent(i)!=0)
  // 	  histo_relatif_bs->SetBinContent(i,(unfoldedMC_bs_sys[j]->GetBinContent(i)-unfoldedMC_bs[j]->GetBinContent(i))/(unfoldedMC_bs[j]->GetBinContent(i)));
  //     }
  //     unfoldedMC_bs_diff.push_back((TH1D*)histo_relatif_bs);
  //   }
    
  //   for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
  //     histo_toy_diff->Reset();
      
  //     for (int j=0; j<unfoldedMC_bs_sys.size(); j++){
  // 	if(unfoldedMC_bs[j]->GetBinContent(i) !=0){
  // 	  histo_toy_diff->Fill((unfoldedMC_bs_sys[j]->GetBinContent(i)-unfoldedMC_bs[j]->GetBinContent(i))/(unfoldedMC_bs[j]->GetBinContent(i)));
  // 	}
  //     }
      
  //     if (unfolded_MC->GetBinContent(i)!=0){
  // 	histo_mean_sys->SetBinContent(i, histo_toy_diff->GetMean());
  // 	histo_mean_sys->SetBinError(i,histo_toy_diff->GetRMS());
  // 	histo_rms_sys->SetBinContent(i, histo_toy_diff->GetRMS());
  // 	histo_test->SetBinContent(i, (unfolded_MC_sys->GetBinContent(i) - unfolded_MC->GetBinContent(i))/(unfolded_MC->GetBinContent(i)));
  // 	histo_test->SetBinError(i,histo_toy_diff->GetRMS());
  //     }
  //   }
    
  //   TFile *fSys = new TFile("/afs/cern.ch/work/a/andari/private/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_bootstrap.root","RECREATE");
  //   fSys->cd();
    
  //   TH2D* CovMatrix;
  //   CovMatrix = GetCovMatrixwithToy(histo_mean_sys, unfoldedMC_bs_diff);
  //   CovMatrix->Write("covMatrix_unfolded");
  //   TH2D* CorrMatrix;
  //   CorrMatrix = getCorrelationMatrix(CovMatrix);
  //   CorrMatrix->Write("corrMatrix_unfolded");
    
  //   histo_test->Write("histo_test");
  //   histo_mean_sys->Write("histo_mean_sys");
  //   histo_rms_sys->Write("histo_rms_sys");    
    
  //   fSys->Close();
  // }
  

}
/*
#ifndef __CINT__
int main () { Unfold2pTW(int(channel_emu), int(charge_pm), int(sqrts), int(nb_iter)); return 0; }  // Main program when run stand-alone                                                                                                                                                         
#endif
*/
