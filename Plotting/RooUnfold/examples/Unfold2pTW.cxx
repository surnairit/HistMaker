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
bool fine_bin=1;
bool do_sys=1;
bool do_bootstrap=1;
bool do_Bias = 1;
bool bootstrap_sys = 0; 
/*unsigned int sqrts = 5; //13; 
int channel_emu=0; //1 for muons 
int charge_pm = 0; // 1 for negative */
string H1Dname   = "WpT_Reco_cut7" ;
bool doReco_plots=1;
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
  data_corr->Reset(); 
  for (int i = 1; i <=  hreco->GetNbinsX(); i++ ) {
    if (hreco->GetBinContent(i)!=0) efficiency_hist->SetBinContent(i, (hreco_noFakes->GetBinContent(i))/hreco->GetBinContent(i));
    else efficiency_hist->SetBinContent(i,1);
    data_corr->SetBinContent(i,hdata->GetBinContent(i)*efficiency_hist->GetBinContent(i));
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
       // cout << " je suis la :::: sigma2 " << sigma2 << endl; 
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
    
    if ( (keyname.find((hname).c_str())!= std::string::npos) && (keyname.find((suffix).c_str())!= std::string::npos)) {
      vTemp.push_back( (TH1*)key->ReadObj());
      //      cout << " je check la sys variation " << keyname << endl;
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
    TH1* h = (TH1*)f->Get((dirname+"/"+hname).c_str());
    //    cout << " checking sys var files " << dirname+"/"+hname << endl;
    if(!h) continue;
    h->SetDirectory(0);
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
TH2D* GetCovMatrixwithToy( TH1D* Unfolded_Hist, vector<TH1D*> Unfolded_Hist_Toy ){

  int ntbins = Unfolded_Hist->GetNbinsX();
  TAxis *xaxis = Unfolded_Hist->GetXaxis();
  
  TH2D*  CovMatrix = new TH2D("Toy_2DCovariance", "Toy_2DCovariance" ,ntbins, xaxis->GetXbins()->GetArray(), ntbins, xaxis->GetXbins()->GetArray());
  
  for(int i = 1 ; i <= ntbins ; i++){
    for(int j = 1 ; j <= ntbins ; j++){
      double MatrixValue = 0;
      for(int k=0; k<Unfolded_Hist_Toy.size(); k++){
	if(Unfolded_Hist->GetBinContent(i)!=0 && Unfolded_Hist->GetBinContent(j)!=0)
	  //	  MatrixValue = MatrixValue + ( (Unfolded_Hist_Toy[k]->GetBinContent(i) - Unfolded_Hist->GetBinContent(i))/Unfolded_Hist->GetBinContent(i) * (Unfolded_Hist_Toy[k]->GetBinContent(j) - Unfolded_Hist->GetBinContent(j))/Unfolded_Hist->GetBinContent(j));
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
      //      cout << " covariance i j " << cov->GetBinContent(i,j) << " cov ii " << cov->GetBinContent(i,i) << " cov jj " << cov->GetBinContent(j,j) << endl;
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

void Unfold2pTW(int channel_emu, int charge_pm, int sqrts, int nb_iter) {

  cout << nb_iter << endl;
  string outputname, mcname, filename_Data, filename_BS, filename_Data_subtr, mig_2d, reco_1d, DirName, DirNameNom,Hname,truth_1d,dirBias, outputname2; 
  
if(sqrts==5)
  {
    
    if (fine_bin==0) {Hname   = "WpT_Reco_v_Truth_5TeV_cut7"; truth_1d= "TruthSelection/WpT_Truth_5TeV_cut4";} 
    else {Hname = "WpT_Reco_v_Truth_5TeV_finerT_cut7"; truth_1d= "TruthSelection/WpT_Truth_5TeV_finerT_cut4";} 
    if (channel_emu==0){ // electrons 
      if (charge_pm==0){ // W+ 
	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_MC_5TeV/";
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwplusenu_MC_5TeV/";
	mcname = "mc16_5TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e4916_s3238_r10243_r10210_p3665.root";
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_5TeV/Nominal/data17_WZ_lowMu_5TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_5TeV/Bootstrap/data17_WZ_lowMu_5TeV.root";
	if (do_Bias)
	  dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwplusenu_MC_5TeV/";
	filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_5TeV/Nominal/subtr_data17_WZ_lowMu_5TeV.root";
	if (fine_bin==0)
	  mig_2d = "WplusenuSelection/WpT_Reco_v_Truth_5TeV_cut7"; 
	else 
	  mig_2d = "WplusenuSelection/WpT_Reco_v_Truth_5TeV_finerT_cut7";
	reco_1d = "WplusenuSelection/WpT_Reco_cut7";
	DirName = "WplusenuSelection_WeightVariations" ;
	DirNameNom = "WplusenuSelection";
      }
      else { // W-
	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_MC_5TeV/";
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwminusenu_MC_5TeV/"; 
	mcname = "mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665.root";
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_5TeV/Nominal/data17_WZ_lowMu_5TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_5TeV/Bootstrap/data17_WZ_lowMu_5TeV.root";
	if (do_Bias)
	  dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwminusenu_MC_5TeV/";
	filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_5TeV/Nominal/subtr_data17_WZ_lowMu_5TeV.root"; 
	if (fine_bin==0)
	  mig_2d ="WminusenuSelection/WpT_Reco_v_Truth_5TeV_cut7";
	else mig_2d ="WminusenuSelection/WpT_Reco_v_Truth_5TeV_finerT_cut7";
	reco_1d = "WminusenuSelection/WpT_Reco_cut7";
       DirName = "WminusenuSelection_WeightVariations" ;
	DirNameNom = "WminusenuSelection";
      }
    }
    else{ // muons
      if (charge_pm==0){ // W+
	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_MC_5TeV/";
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwplusmunu_MC_5TeV/";
	mcname = "mc16_5TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e4916_s3238_r10243_r10210_p3665.root";
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_5TeV/Nominal/data17_WZ_lowMu_5TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_5TeV/Bootstrap/data17_WZ_lowMu_5TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwplusmunu_MC_5TeV/";
	filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_5TeV/Nominal/subtr_data17_WZ_lowMu_5TeV.root"; 
	if (fine_bin==0)
	  mig_2d ="WplusmunuSelection/WpT_Reco_v_Truth_5TeV_cut7";
	else 
	  mig_2d ="WplusmunuSelection/WpT_Reco_v_Truth_5TeV_finerT_cut7";
	reco_1d = "WplusmunuSelection/WpT_Reco_cut7";
	DirName = "WplusmunuSelection_WeightVariations" ;
        DirNameNom = "WplusmunuSelection";
      } 
      else { // W- 
	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_MC_5TeV/";
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwminusmunu_MC_5TeV/"; 
	mcname = "mc16_5TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e4916_s3238_r10243_r10210_p3665.root"; 
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_5TeV/Nominal/data17_WZ_lowMu_5TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_5TeV/Bootstrap/data17_WZ_lowMu_5TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwminusmunu_MC_5TeV/";
	filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_5TeV/Nominal/subtr_data17_WZ_lowMu_5TeV.root"; 
        if (fine_bin==0)
          mig_2d ="WminusmunuSelection/WpT_Reco_v_Truth_5TeV_cut7";
        else
          mig_2d ="WminusmunuSelection/WpT_Reco_v_Truth_5TeV_finerT_cut7";
        reco_1d = "WminusmunuSelection/WpT_Reco_cut7";
        DirName = "WminusmunuSelection_WeightVariations" ;
        DirNameNom = "WminusmunuSelection";
      }
    }
  }
 
 else if (sqrts==13)
   {
     if (fine_bin==0){
       Hname   = "WpT_Reco_v_Truth_13TeV_cut7";
       truth_1d= "TruthSelection/WpT_Truth_13TeV_cut4";
     }
     else{
       Hname   = "WpT_Reco_v_Truth_13TeV_finerT_cut7";
       truth_1d= "TruthSelection/WpT_Truth_13TeV_finerT_cut4";
     }
     if (channel_emu==0){ // electrons                                                                                                                                                                    
       if (charge_pm==0){ // W+                                                                                                                                                                            
	 outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_MC_13TeV/";
	 outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwplusenu_MC_13TeV/"; 
	 mcname = "mc16_13TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e3601_s3126_r10244_p3665.root";
	 filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_13TeV/Nominal/data1718_WZ_lowMu_13TeV.root";
	
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_13TeV/Bootstrap/data1718_WZ_lowMu_13TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwplusenu_MC_13TeV/";
       filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusenu_DATA_13TeV/Nominal/subtr_data1718_WZ_lowMu_13TeV.root"; 
       if (fine_bin==0)
	 mig_2d ="WplusenuSelection/WpT_Reco_v_Truth_13TeV_cut7";
       else 
	 mig_2d ="WplusenuSelection/WpT_Reco_v_Truth_13TeV_finerT_cut7";
        reco_1d = "WplusenuSelection/WpT_Reco_cut7";
	 DirName = "WplusenuSelection_WeightVariations" ;
	DirNameNom = "WplusenuSelection";
      }
      else { // W-
       	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_MC_13TeV/"; 
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwminusenu_MC_13TeV/";
	mcname="mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e3601_s3126_r10244_p3665.root";                       
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_13TeV/Nominal/data1718_WZ_lowMu_13TeV.root";
	if (do_bootstrap)
	filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_13TeV/Bootstrap/data1718_WZ_lowMu_13TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwminusenu_MC_13TeV/";
	filename_Data_subtr="/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusenu_DATA_13TeV/Nominal/subtr_data1718_WZ_lowMu_13TeV.root"; 
	if (fine_bin==0)
	  mig_2d ="WminusenuSelection/WpT_Reco_v_Truth_13TeV_cut7";
	else 
	  mig_2d ="WminusenuSelection/WpT_Reco_v_Truth_13TeV_finerT_cut7";
	reco_1d = "WminusenuSelection/WpT_Reco_cut7";
	DirName = "WminusenuSelection_WeightVariations" ;
	DirNameNom = "WminusenuSelection";
      }
     }
     else{ // muons
       if (charge_pm==0){ // W+
	 outputname =  "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_MC_13TeV/"; 
	 outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwplusmunu_MC_13TeV/";
	 mcname = "mc16_13TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e3601_s3126_r10244_p3665.root"; 
	filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_13TeV/Nominal/data1718_WZ_lowMu_13TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_13TeV/Bootstrap/data1718_WZ_lowMu_13TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwplusmunu_MC_13TeV/";
	filename_Data_subtr= "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwplusmunu_DATA_13TeV/Nominal/subtr_data1718_WZ_lowMu_13TeV.root";
	if (fine_bin==0)
	  mig_2d ="WplusmunuSelection/WpT_Reco_v_Truth_13TeV_cut7";
	else 
	  mig_2d ="WplusmunuSelection/WpT_Reco_v_Truth_13TeV_finerT_cut7";
	reco_1d = "WplusmunuSelection/WpT_Reco_cut7";
	DirName = "WplusmunuSelection_WeightVariations" ;
	DirNameNom = "WplusmunuSelection";
      } 
      else { // W- 
	outputname = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_MC_13TeV/";
	outputname2 = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptwminusmunu_MC_13TeV/"; 
	mcname = "mc16_13TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e3601_s3126_r10244_p3665.root";
        filename_Data = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_13TeV/Nominal/data1718_WZ_lowMu_13TeV.root";
	if (do_bootstrap)
	  filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_13TeV/Bootstrap/data1718_WZ_lowMu_13TeV.root";
	if (do_Bias)
          dirBias = "/eos/atlas/user/a/andari/powheg_scaled_pt2/pTWanalysis_ptwminusmunu_MC_13TeV/";
	filename_Data_subtr = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v201905_official_pTWvariations/pTWanalysis_ptwminusmunu_DATA_13TeV/Nominal/subtr_data1718_WZ_lowMu_13TeV.root";
	if (fine_bin==0)
	  mig_2d ="WminusmunuSelection/WpT_Reco_v_Truth_13TeV_cut7";
	else 
	  mig_2d ="WminusmunuSelection/WpT_Reco_v_Truth_13TeV_finerT_cut7";
        reco_1d = "WminusmunuSelection/WpT_Reco_cut7";
	DirName = "WminusmunuSelection_WeightVariations" ;
	DirNameNom = "WminusmunuSelection";
      }
    }
  }
 string filename = outputname+"Nominal/"+mcname;
 string filenameMC_BS;
 if (do_bootstrap) filenameMC_BS = outputname+"Bootstrap/"+mcname;
 
  TFile* fInput= TFile::Open(filename.c_str());
  TFile* fInput_data= TFile::Open(filename_Data.c_str());
  TFile* fInput_data_subtr = TFile::Open(filename_Data_subtr.c_str()); 
  TH2D* mig_hist = (TH2D*) fInput->Get(mig_2d.c_str());
    
  TH1D* reco_hist = (TH1D*) fInput->Get(reco_1d.c_str());
  TH1D* truth_hist = (TH1D*) fInput->Get(truth_1d.c_str());
  TH1D* subtr_data_hist = (TH1D*) fInput_data_subtr->Get("DataSubtrBackrounds/SumBG_Nominal"); 
  
  TH1D* data_hist = (TH1D*) fInput_data->Get(reco_1d.c_str()); 
  
  TFile *fNom; 
  if (fine_bin==0)
    fNom = new TFile("/afs/cern.ch/work/a/andari/private/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_test2.root","RECREATE");
  else 
    fNom = new TFile("/afs/cern.ch/work/a/andari/private/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_finebin_test2.root","RECREATE");
  fNom->cd(); 
  RooUnfoldResponse *responseM;
  responseM = new RooUnfoldResponse(0,0,mig_hist,"WpT_UNFOLD","WpT_UNFOLD");
  //  reco_hist->GetXaxis()->SetRangeUser(0,100);
  //truth_hist->GetXaxis()->SetRangeUser(0,100);

  RooUnfoldBayes unfoldDATA (responseM,getEfficiencyCorr(data_hist,reco_hist,mig_hist) , nb_iter);
  TH1D* unfolded_data= (TH1D*) unfoldDATA.Hreco();
  unfolded_data->Write("unfolded_data");

  RooUnfoldBayes unfoldDATASUBTR (responseM,getEfficiencyCorr(subtr_data_hist,reco_hist,mig_hist) , nb_iter);
  TH1D* unfolded_data_subtr= (TH1D*) unfoldDATASUBTR.Hreco();
  unfolded_data_subtr->Write("unfolded_data_subtr");

  RooUnfoldBayes unfoldMC (responseM, getEfficiencyCorr(reco_hist,reco_hist,mig_hist), nb_iter);                                                         
  TH1D* unfolded_MC= (TH1D*) unfoldMC.Hreco();
  unfolded_MC->Write("unfolded_MC");
  TH1D* truth2_hist = (TH1D*)truth_hist->Clone("truth2_hist"); 
  truth_hist = getAcceptanceCorr (truth_hist,truth_hist, mig_hist);
  truth_hist->Write("truth_hist");
  TCanvas c;
  //  if (do_bootstrap){
  TFile* fInput_BS= TFile::Open(filename_BS.c_str());
  if (do_Bias){
  TFile* fInput_Bias = TFile::Open((dirBias+"Nominal/"+mcname).c_str()); 
  TH1D* reco_bias_hist = (TH1D*) fInput_Bias->Get(reco_1d.c_str());
  RooUnfoldBayes unfoldBias (responseM, getEfficiencyCorr(reco_bias_hist,reco_hist,mig_hist), nb_iter);
  TH1D* unfolded_Bias= (TH1D*) unfoldBias.Hreco();
  TH1D* truth_bias_hist = (TH1D*) fInput_Bias->Get(truth_1d.c_str());
  fNom->cd();
  unfolded_Bias->Write("unfolded_Bias");
  truth_bias_hist = getAcceptanceCorr (truth_bias_hist,truth2_hist,mig_hist);
  truth_bias_hist->Write("truth_bias_hist");
  }
  

  vector <TH1*> data_hist_Toy ;
  data_hist_Toy = getSysVariations( fInput_BS, DirName, H1Dname,"toy");
  
  cout<< " bootstrap data " << endl; 

  c.cd();
  vector<TH1D*> data_eff_Toy ;
  for (unsigned int n=0; n <data_hist_Toy.size(); n++){
    data_hist_Toy[n]->Add(data_hist);                                                                                                                   
    data_hist_Toy[n]->SetLineColor(n+2);
    //    data_hist_Toy[n]->Draw("same");
    data_eff_Toy.push_back(getEfficiencyCorr((TH1D*)data_hist_Toy[n],reco_hist,mig_hist));
    
  }
  
  //  c.SaveAs("bootstrap_check.pdf"); 
  
  vector<TH1D*> unfolded_toys = UnfoldVector(data_eff_Toy, responseM, nb_iter); 
 
  TFile* fInputMC_BS= TFile::Open(filenameMC_BS.c_str());
  vector <TH1*> MC_resp_Toy ;
  vector <TH1*> MC_reco_Toy;

  MC_resp_Toy = getSysVariations( fInputMC_BS, DirName, Hname,"toy");
  MC_reco_Toy = getSysVariations( fInputMC_BS, DirName, H1Dname,"toy");
  
  cout << " bootstrap MC " << endl;
  vector<TH1D*> MC_eff_Toy;
  vector<RooUnfoldResponse*> vec_responseM;
  for (int i=0; i<MC_resp_Toy.size(); i++){
    MC_resp_Toy[i]->Add(mig_hist);
    MC_reco_Toy[i]->Add(reco_hist);
    MC_eff_Toy.push_back(getEfficiencyCorr(reco_hist,(TH1D*)MC_reco_Toy[i],(TH2D*)MC_resp_Toy[i]));
    vec_responseM.push_back(new RooUnfoldResponse(0,0,(TH2D*)MC_resp_Toy[i],"WpT_UNFOLD","WpT_UNFOLD")) ;
  }
  
  vector<TH1D*> unfoldedMC_bs = UnfoldVectResp(MC_eff_Toy, vec_responseM,nb_iter); 
   
  int size_var = unfolded_toys.size();
  
  if(doReco_plots==1){
    TH1D* spreadData = GetSpread(data_hist,data_hist_Toy, 1);
    TH1D* spreadMC = GetSpread(reco_hist,MC_reco_Toy, 1);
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

    c.cd(); 
    spreadData->SetMinimum(0);
    spreadData->SetMaximum(5);
    spreadData->SetLineColor(9);
    spreadData->SetLineStyle(2);
    spreadData->GetXaxis()->SetRangeUser(0.,60.);
    spreadData->GetXaxis()->SetTitle("u_{T} [GeV]");
    spreadData->GetYaxis()->SetTitle("Uncertainty [%]");
    //    spreadData->Draw();
    spreadMC->SetLineColor(9);
    //spreadMC->Draw("same");
    TLegend ll5(.2,.75,.5,.9);
    ll5.SetBorderSize(0);
    ll5.AddEntry(spreadData,"Stat (Data)","l");
    ll5.AddEntry(spreadMC,"Stat (MC)","l");
    //ll5.Draw();
    //c.SaveAs("RecoPlots/testBootstrap.pdf");
  }
  //unfoldF.PrintTable (cout, truth_hist);
  
  
  c.cd(); 
  
  fNom->cd(); 
  TH1D* rms_toys=  GetParameters( unfolded_data, unfolded_toys, 1);
  rms_toys->Write("rmsData_toys");
  //  c.SaveAs("RMSRelToys.pdf");
  
  c.cd();
  TH1D* rmsMC_toys=  GetParameters( unfolded_MC, unfoldedMC_bs, 1);
  rmsMC_toys->SetLineColor(kRed);
  rmsMC_toys->Write("rmsMC_toys");
  //  c.SaveAs("RMSRelToysMC.pdf");

  // Get Covariance Matrix with Toy :
  //vector<TH1D*> unfolded_toys = UnfoldVector(data_hist_Toy, responseM);
  
  TH2D* CovMatrixData;
  CovMatrixData = GetCovMatrixwithToy( unfolded_data, unfolded_toys);
  CovMatrixData->Write("covMatrix_data"); 
  TH2D* CorrMatrixData;
  CorrMatrixData = getCorrelationMatrix(CovMatrixData);
  CorrMatrixData->Write("corrMatrix_data");

  TH2D* CovMatrixMC;
  CovMatrixMC = GetCovMatrixwithToy( unfolded_MC, unfoldedMC_bs);
  CovMatrixMC->Write("covMatrix_MC");
  TH2D* CorrMatrixMC;
  CorrMatrixMC = getCorrelationMatrix(CovMatrixMC);
  CorrMatrixMC->Write("corrMatrix_MC");
  // get poisson rms 
  vector<TH1D*> hist_poisson = getPoissonError(data_hist,100); 
  vector<TH1D*> unfolded_poisson = UnfoldVector(hist_poisson, responseM, nb_iter);
  TH1D* rms_poisson=  GetParameters( unfolded_data, unfolded_poisson, 1 );
  c.cd(); 
  rms_poisson->Write("rmsData_poisson"); 
  //  c.SaveAs("RMSRelToysPoisson.pdf"); 
  // get poisson matrix 
  //  vector<TH2D*> getPoissonMatrixError(TH2D* data_hist, int nToys); 
 

  if (do_sys){

  // get systematic variations
  //ElecSF_iso, reco, trig, id
  //  string name_sys[4] = {"ElecSF_reco", "ElecSF_iso", "ElecSF_trig", "ElecSF_id"}; 
  //string name_var[4] = {"ElRecoSys", "ElIsoSys", "ElTrigSys", "ElIdSys"}; 
  vector<string> name_sys;
  vector<string> name_var;
  if (DirNameNom.find("munuSelection")!= std::string::npos){
    name_sys.push_back("MuonSF_reco");
    name_sys.push_back("MuonSF_iso"); 
    name_sys.push_back("MuonSF_trig");
    name_var.push_back("MuRecoSys"); 
    name_var.push_back("MuIsoSys");
    name_var.push_back("MuTrigSys");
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


  for (int i=0; i<name_sys.size(); i++){
    //    string filenameMC_ElecID = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190204_boonekam_pTWvariations/pTWanalysis_ptwminusenu_MC_5TeV/"+name_sys[i]+"/mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665.root";
    string filenameMC_ElecID= outputname+name_sys[i]+"/"+mcname; 
    TFile* fInputMC_ElecID= TFile::Open(filenameMC_ElecID.c_str());
    vector <TH1*> elecID_SF_down, elecID_SF_up;
    vector <TH1*> elecID_SF2D_down, elecID_SF2D_up;
    vector <TH1D*> elecID_eff_SF_down, elecID_eff_SF_up; 
    elecID_SF_down = getSysVariations(fInputMC_ElecID, DirName, H1Dname+"_"+name_var[i],"down");
    elecID_SF2D_down = getSysVariations(fInputMC_ElecID, DirName, Hname+"_"+name_var[i],"down");
    elecID_SF_up = getSysVariations(fInputMC_ElecID, DirName, H1Dname+"_"+name_var[i],"up");
    elecID_SF2D_up = getSysVariations(fInputMC_ElecID, DirName, Hname+"_"+name_var[i],"up");
    c.cd(); 
    
    cout << " elec sf sys variations " << endl;
    vector<RooUnfoldResponse*> vecID_responseM_up, vecID_responseM_down;
  
    for (unsigned int n=0; n <elecID_SF_down.size(); n++){
      bool isInfini=false;
      int size_bin = elecID_SF_down[n]->GetNbinsX();
      for (int i=1; i<=size_bin;i++){
	if(TMath::IsNaN(elecID_SF_down[n]->GetBinContent(i)) || TMath::IsNaN(elecID_SF_up[n]->GetBinContent(i))) { isInfini=true; } 
      }
      if (isInfini) continue;
      //averaging up and down 
      elecID_SF_down[n]->Scale(-1); 
      elecID_SF_up[n]->Add(elecID_SF_down[n]);
      elecID_SF_up[n]->Scale(0.5);
      
      elecID_SF2D_down[n]->Scale(-1);
      elecID_SF2D_up[n]->Add(elecID_SF2D_down[n]);
      elecID_SF2D_up[n]->Scale(0.5);
      
      //      elecID_SF_up[n]->Print(); 
      //elecID_SF_down[n]->Add(reco_hist);
      //elecID_SF2D_down[n]->Add(mig_hist);
      elecID_SF_up[n]->Add(reco_hist);
      
      elecID_SF2D_up[n]->Add(mig_hist);
      // elecID_eff_SF_down.push_back(getEfficiencyCorr(reco_hist,(TH1D*)elecID_SF_down[n],(TH2D*)elecID_SF2D_down[n]));
      elecID_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)elecID_SF_up[n],(TH2D*)elecID_SF2D_up[n]));
      
      vecID_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)elecID_SF2D_up[n],"WpT_UNFOLD","WpT_UNFOLD")) ;
      //  vecID_responseM_down.push_back(new RooUnfoldResponse(0,0,(TH2D*)elecID_SF2D_down[n],"WpT_UNFOLD","WpT_UNFOLD")) ;
    }
    //    vector<TH1D*> unfoldedSys_ID_down = UnfoldVectResp(elecID_eff_SF_down, vecID_responseM_down,nb_iter);
    vector<TH1D*> unfoldedSys_ID_up = UnfoldVectResp(elecID_eff_SF_up, vecID_responseM_up,nb_iter);
    
    //TH1D* totIDSys_down=  GetParameters( unfolded_MC, unfoldedSys_ID_down, 2);
    TH1D* totIDSys_up=  GetParameters( unfolded_MC, unfoldedSys_ID_up, 2);
        vector<TH2D*> vecCovMatrixSF = GetCovMatrix( unfolded_MC, unfoldedSys_ID_up);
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
    fNom->cd();
    CorrMatrixSF->Write(("corrMatrixSF_"+name_var[i]+"_unfolded").c_str());
    CovMatrixSF->Write(("covMatrixSF_"+name_var[i]+"_unfolded").c_str());
    totIDSys_up->Write(("tot_"+name_var[i]+"_avg").c_str());
    
    if(doReco_plots==1){
      vector<TH2D*> VecRecoCovMatrixSF = GetCovMatrix(reco_hist,elecID_SF_up); 
      TH2D* RecoCovMatrixSF = SumCovMatrix(VecRecoCovMatrixSF);
      TH1D* RecoErrSF = GetQuadSum(reco_hist,elecID_SF_up);
      //      RecoErrSF->Print("all"); 
      RecoErrSF->GetXaxis()->SetRangeUser(0.,60.);
      RecoErrSF->GetXaxis()->SetTitle("u_{T} [GeV]");
      RecoErrSF->GetYaxis()->SetTitle("Uncertainty [%]");
      RecoErrSF->SetMinimum(0.);
      RecoErrSF->SetMaximum(.6);
      RecoErrSF->SetLineColor(2);
      RecoErrSF->SetLineStyle(i+2);
      //      RecoErrSF->Draw();
      //      c.SaveAs(("RecoPlots/testSF_"+name_var[i]+".pdf").c_str());
      fNom->cd();
      RecoErrSF->Write(("Reco_"+name_var[i]+"_avg").c_str());
      RecoCovMatrixSF->Write(("Reco_CovMatrixSF_"+name_var[i]+"_avg").c_str());
      TH2D* RecoCorrMatrixSF;
      RecoCorrMatrixSF = getCorrelationMatrix(RecoCovMatrixSF);
      RecoCorrMatrixSF->Write(("Reco_corrMatrixSF_"+name_var[i]+"_avg").c_str());
    }
  }
  
  
  // calib sys
  //elcalib recoil 
  
  vector <string> calib_sys; 
  if (DirNameNom.find("munuSelection")!= std::string::npos)
    calib_sys.push_back("recoil");
  else{ 
    calib_sys.push_back("recoil"); 
    calib_sys.push_back("elcalib"); 
  }

  for (int i=0; i<calib_sys.size(); i++){ // add eleccalib 2 
    vector<TH1*> Recoilnom = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fnom_"+calib_sys[i]+"_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname);
    vector<TH1*> RecoilvarDown = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname);
    vector<TH1*> RecoilvarUp = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname);
    vector<TH1*> Recoil2Dnom = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fnom_"+calib_sys[i]+"_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,Hname);
    vector<TH1*> Recoil2DvarDown = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,Hname);
    vector<TH1*> Recoil2DvarUp = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,Hname);

    // averaging up and down 
    
    vector<RooUnfoldResponse*> vecCalib_responseM_up, vecCalib_responseM_down;
    vector <TH1D*> Calib_eff_SF_down, Calib_eff_SF_up;
    
    for (unsigned int n=0; n <RecoilvarDown.size(); n++){
      bool isInfini=false;
      int size_bin = RecoilvarDown[n]->GetNbinsX();
      for (int j=1; j<=size_bin;j++){
	if(TMath::IsNaN(RecoilvarDown[n]->GetBinContent(j)) || TMath::IsNaN(RecoilvarUp[n]->GetBinContent(j))) { isInfini=true; }
	//	cout << " recoil var down " << RecoilvarDown[n]->GetBinContent(i) << " recoil var up " << RecoilvarUp[n]->GetBinContent(i) << endl;
	//	RecoilvarUp[n]->SetBinContent(i+1,0.5*(RecoilvarUp[n]->GetBinContent(i)-RecoilvarDown[n]->GetBinContent(i)));
	//cout << " recoil var avg " << RecoilvarUp[n]->GetBinContent(i) << endl; 
      }
      if (isInfini) continue;
      
      if((i==0 && n!=(RecoilvarDown.size()-1)) || i==1){
	RecoilvarDown[n]->Scale(-1);
	RecoilvarUp[n]->Add(RecoilvarDown[n]);
	RecoilvarUp[n]->Scale(0.5);
	RecoilvarUp[n]->Add(reco_hist); 
	Recoil2DvarDown[n]->Scale(-1);
	Recoil2DvarUp[n]->Add(Recoil2DvarDown[n]);
	Recoil2DvarUp[n]->Scale(0.5);
	Recoil2DvarUp[n]->Add(mig_hist);
      }
      
      Calib_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)RecoilvarUp[n],(TH2D*)Recoil2DvarUp[n]));
      //      Calib_eff_SF_down.push_back(getEfficiencyCorr(reco_hist,(TH1D*)RecoilvarDown[n],(TH2D*)Recoil2DvarDown[n]));
      //vecCalib_responseM_down.push_back(new RooUnfoldResponse(0,0,(TH2D*)Recoil2DvarDown[n],"WpT_UNFOLD","WpT_UNFOLD")) ;
      vecCalib_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)Recoil2DvarUp[n],"WpT_UNFOLD","WpT_UNFOLD")) ;
    }
    if(doReco_plots==1){
      c.cd();

      vector<TH2D*> VecRecoCovMatrixCalib = GetCovMatrix(reco_hist,RecoilvarUp);
      TH2D* RecoCovMatrixCalib = SumCovMatrix(VecRecoCovMatrixCalib);
      fNom->cd();
      RecoCovMatrixCalib->Write(("Reco_CovMatrixCalib_"+calib_sys[i]+"_avg").c_str());
      TH2D* RecoCorrMatrixCalib;
      RecoCorrMatrixCalib = getCorrelationMatrix(RecoCovMatrixCalib);
      RecoCorrMatrixCalib->Write(("Reco_corrMatrixCalib_"+calib_sys[i]+"_avg").c_str());
      
      TH1D* recoil = GetQuadSum(reco_hist, RecoilvarUp);
      recoil->SetMinimum(0);
      recoil->SetMaximum(10);
      recoil->SetLineColor(kViolet);
      recoil->GetXaxis()->SetRangeUser(0.,60.);
      recoil->GetXaxis()->SetTitle("u_{T} [GeV]");
      recoil->GetYaxis()->SetTitle("Uncertainty [%]");
      recoil->SetMinimum(0.);
      //recoil->Draw();
      // c.SaveAs(("RecoPlots/test"+calib_sys[i]+".pdf").c_str());
      fNom->cd();
      recoil->Write(("Reco_"+calib_sys[i]+"_Sys_avg").c_str());

    }

    vector<TH1D*> unfoldedSys_Calib_up = UnfoldVectResp(Calib_eff_SF_up, vecCalib_responseM_up,nb_iter);
    TH1D* totCalibSys_up=  GetParameters( unfolded_MC, unfoldedSys_Calib_up, 2);
    
    fNom->cd(); 
    vector<TH2D*> vecCovMatrixCalib = GetCovMatrix( unfolded_MC, unfoldedSys_Calib_up);
    /*vector<TH2D*> vecCorrMatrixCalib;
    for(int j=0; j<vecCovMatrixCalib.size(); j++){
      vecCorrMatrixCalib.push_back(getCorrelationMatrix(vecCovMatrixCalib[j]));
      vecCorrMatrixCalib[j]->Write(("vecCorrMatrixCalib_"+calib_sys[i]+"_unfolded_"+TString::Itoa(j,10)));
    }
    */


    TH2D* CovMatrixCalib;
    CovMatrixCalib =  SumCovMatrix(vecCovMatrixCalib);
    TH2D* CorrMatrixCalib;
    CorrMatrixCalib = getCorrelationMatrix(CovMatrixCalib);
    fNom->cd();
    CorrMatrixCalib->Write(("corrMatrixCalib_"+calib_sys[i]+"_unfolded").c_str());
    CovMatrixCalib->Write(("covMatrixCalib_"+calib_sys[i]+"_unfolded").c_str());
    totCalibSys_up->Write(("tot_"+calib_sys[i]+"_Sys_avg").c_str());
    
    vector<TH1D*> diff_rel_vec; 
    
    for (unsigned int n=0; n <unfoldedSys_Calib_up.size(); n++){
    TH1D* histo_test = (TH1D*)unfolded_MC->Clone("histo_test"); 
      histo_test->Reset();
      for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
	histo_test->SetBinContent(i, ((unfoldedSys_Calib_up[n]->GetBinContent(i)-unfolded_MC->GetBinContent(i))/(unfolded_MC->GetBinContent(i))));
      }
      diff_rel_vec.push_back(histo_test);
      diff_rel_vec[n]->Write("unfoldedSys_"+calib_sys[i]+"_avg_"+TString::Itoa(n,10));
    }
   
  }

  // background uncertainties 
  vector<TH1*> BkgvarDown = getBkgVarFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/BkgDir/fbkg_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+"_down.list",filename_Data_subtr); 
  vector<TH1*> BkgvarUp = getBkgVarFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/BkgDir/fbkg_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+"_up.list",filename_Data_subtr);
  vector<TH1D*> BkgEff; 
  for (int i=0; i<BkgvarDown.size(); i++){
    BkgvarDown[i]->Scale(-1); 
    BkgvarUp[i]->Add(BkgvarDown[i]); 
    BkgvarUp[i]->Scale(0.5);
    BkgvarUp[i]->Add(subtr_data_hist); 
    
    BkgEff.push_back(getEfficiencyCorr((TH1D*)BkgvarUp[i],reco_hist,mig_hist));
  }
  vector<TH1D*> unfoldBkg = UnfoldVector(BkgEff,responseM, nb_iter);
  TH1D* totBkgSys = GetParameters(unfolded_data_subtr,unfoldBkg,2);

  vector<TH2D*> vecCovMatrixBkg = GetCovMatrix( unfolded_data_subtr, unfoldBkg);
  TH2D* CovMatrixBkg;
  CovMatrixBkg =  SumCovMatrix(vecCovMatrixBkg);
  TH2D* CorrMatrixBkg;
  CorrMatrixBkg = getCorrelationMatrix(CovMatrixBkg);
  fNom->cd();
  CorrMatrixBkg->Write("corrMatrix_bkg_unfolded");
  CovMatrixBkg->Write("covMatrix_bkg_unfolded");
  totBkgSys->Write("tot_Bkg_Sys_avg");
  
  if(doReco_plots==1){
    c.cd();
    
    vector<TH2D*> VecRecoCovMatrixBkg = GetCovMatrix(subtr_data_hist,BkgvarUp);
    TH2D* RecoCovMatrixBkg = SumCovMatrix(VecRecoCovMatrixBkg);
    fNom->cd();
    RecoCovMatrixBkg->Write("Reco_CovMatrix_bkg_avg");
    TH2D* RecoCorrMatrixBkg;
    RecoCorrMatrixBkg = getCorrelationMatrix(RecoCovMatrixBkg);
    RecoCorrMatrixBkg->Write("Reco_corrMatrix_bkg_avg");

    TH1D* bkg = GetQuadSum(subtr_data_hist, BkgvarUp);
    bkg->SetMinimum(0);
    bkg->SetMaximum(10);
    bkg->SetLineColor(kGreen+2);
    bkg->GetXaxis()->SetRangeUser(0.,60.);
    bkg->GetXaxis()->SetTitle("u_{T} [GeV]");
    bkg->GetYaxis()->SetTitle("Uncertainty [%]");
    bkg->SetMinimum(0.);
    //    bkg->Draw();
    //c.SaveAs("RecoPlots/testBkg.pdf");
    fNom->cd();
    bkg->Write("Reco_Bkg_Sys_avg");

  }
  }  
  fNom->Close(); 
  
  if (bootstrap_sys == 1){
    
    string filename_BS = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190305_boonekam_pTWvariations/pTWanalysis_ptwminusenu_MC_5TeV/RecoilVar_Bootstrap/mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665_varRESOLUTION_STAT0_DOWNbin11_0.root";
    TFile* fInputMC_BS_sys= TFile::Open(filename_BS.c_str());
    //vector<TH1*> Recoilvar_bs = getSysVarFromFiles("/afs/cern.ch/user/a/andari/private/LowMu/HistMaker/Plotting/RooUnfold/fvar_bs_recoil_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,H1Dname+"_toy");
    vector <TH1*> MC_resp_Toy_sys ;
    vector <TH1*> MC_reco_Toy_sys;
    
    MC_resp_Toy_sys = getSysVariations( fInputMC_BS_sys, DirName, Hname,"toy");
    MC_reco_Toy_sys = getSysVariations( fInputMC_BS_sys, DirName, H1Dname,"toy");

    TH2D* mig_hist_sys = (TH2D*) fInputMC_BS_sys->Get(mig_2d.c_str());
    TH1D* reco_hist_sys = (TH1D*) fInputMC_BS_sys->Get(reco_1d.c_str());

    RooUnfoldResponse *responseM_sys;
    responseM_sys = new RooUnfoldResponse(0,0,mig_hist_sys,"WpT_UNFOLD_SYS","WpT_UNFOLD_SYS");
    RooUnfoldBayes unfoldMC_sys (responseM_sys, getEfficiencyCorr(reco_hist,reco_hist_sys,mig_hist_sys), nb_iter);
    TH1D* unfolded_MC_sys= (TH1D*) unfoldMC_sys.Hreco();

    vector<TH1D*> MC_eff_Toy_sys;
    TH1D* histo_test = (TH1D*)unfolded_MC->Clone("histo_test");
    histo_test->Reset();
    TH1D* histo_mean_sys = (TH1D*)unfolded_MC->Clone("histo_mean_sys");
    histo_mean_sys->Reset();
    TH1D* histo_rms_sys = (TH1D*)unfolded_MC->Clone("histo_rms_sys");
    histo_rms_sys->Reset();

    vector<RooUnfoldResponse*> vec_responseM_sys;
    for (int i=0; i<MC_resp_Toy_sys.size(); i++){
      MC_resp_Toy_sys[i]->Add(mig_hist_sys);
      MC_reco_Toy_sys[i]->Add(reco_hist_sys);
      MC_eff_Toy_sys.push_back(getEfficiencyCorr((TH1D*)MC_reco_Toy[i],(TH1D*)MC_reco_Toy_sys[i],(TH2D*)MC_resp_Toy_sys[i]));
      vec_responseM_sys.push_back(new RooUnfoldResponse(0,0,(TH2D*)MC_resp_Toy_sys[i],"WpT_UNFOLD","WpT_UNFOLD")) ;
    }

    vector<TH1D*> unfoldedMC_bs_sys = UnfoldVectResp(MC_eff_Toy_sys, vec_responseM_sys,nb_iter);
    TH1D* histo_toy_diff = new TH1D("histo_toy_diff","histo toy_diff", 1000, -100, 100);

    vector<TH1D*> unfoldedMC_bs_diff;

    for (int j=0; j<unfoldedMC_bs_sys.size(); j++){
      TH1D* histo_relatif_bs = (TH1D*)unfolded_MC->Clone("histo_relatif_bs_"+TString::Itoa(j,10));
      histo_relatif_bs->Reset();
      for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
	if (unfoldedMC_bs[j]->GetBinContent(i)!=0)
	  histo_relatif_bs->SetBinContent(i,(unfoldedMC_bs_sys[j]->GetBinContent(i)-unfoldedMC_bs[j]->GetBinContent(i))/(unfoldedMC_bs[j]->GetBinContent(i)));
      }
      unfoldedMC_bs_diff.push_back((TH1D*)histo_relatif_bs);
    }

    for (int i =1; i<unfolded_MC->GetNbinsX(); i++){
      histo_toy_diff->Reset();

      for (int j=0; j<unfoldedMC_bs_sys.size(); j++){
	if(unfoldedMC_bs[j]->GetBinContent(i) !=0){
	  histo_toy_diff->Fill((unfoldedMC_bs_sys[j]->GetBinContent(i)-unfoldedMC_bs[j]->GetBinContent(i))/(unfoldedMC_bs[j]->GetBinContent(i)));
	}
      }

      if (unfolded_MC->GetBinContent(i)!=0){
	histo_mean_sys->SetBinContent(i, histo_toy_diff->GetMean());
	histo_mean_sys->SetBinError(i,histo_toy_diff->GetRMS());
	histo_rms_sys->SetBinContent(i, histo_toy_diff->GetRMS());
	histo_test->SetBinContent(i, (unfolded_MC_sys->GetBinContent(i) - unfolded_MC->GetBinContent(i))/(unfolded_MC->GetBinContent(i)));
	histo_test->SetBinError(i,histo_toy_diff->GetRMS());
      }
    }

    TFile *fSys = new TFile("/afs/cern.ch/work/a/andari/private/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_bootstrap.root","RECREATE");
    fSys->cd();

    TH2D* CovMatrix;
    CovMatrix = GetCovMatrixwithToy(histo_mean_sys, unfoldedMC_bs_diff);
    CovMatrix->Write("covMatrix_unfolded");
    TH2D* CorrMatrix;
    CorrMatrix = getCorrelationMatrix(CovMatrix);
    CorrMatrix->Write("corrMatrix_unfolded");

    histo_test->Write("histo_test");
    histo_mean_sys->Write("histo_mean_sys");
    histo_rms_sys->Write("histo_rms_sys");    
    
    fSys->Close();
  }
  

}
/*
#ifndef __CINT__
int main () { Unfold2pTW(int(channel_emu), int(charge_pm), int(sqrts), int(nb_iter)); return 0; }  // Main program when run stand-alone                                                                                                                                                         
#endif
*/
