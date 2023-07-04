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
bool do_Bias = 0;
bool doReco_plots=0;
bool do_FULLNP=0;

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
  }

  return acc_corr;
}

TH1D* getInvAcceptanceCorr(TH1D* truth_corr,TH1D* truth, TH2D* mig_hist) {
  TH1D* htruth_noMiss = (TH1D*) mig_hist->ProjectionY();
  TH1D* acc_corr = (TH1D*) truth_corr->Clone("acc_corr");
  acc_corr->Reset();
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
       if(TMath::IsNaN(Var_hist[n]->GetBinContent(i)) || Nom_hist->GetBinContent(i)==0 || TMath::IsNaN(Nom_hist->GetBinContent(i))) continue;  
       double diff_rel =  (Var_hist[n]->GetBinContent(i)-Nom_hist->GetBinContent(i))/(Nom_hist->GetBinContent(i));
       sigma2 += diff_rel*diff_rel;
       hist_toy-> Fill(diff_rel); 
     }
     if(mean_rms_tot == 0) {
       hist_diff->SetBinContent(i, hist_toy->GetMean()*100.);}
     else if (mean_rms_tot == 1) {
       hist_diff->SetBinContent(i, hist_toy->GetRMS()*100.);}
     else if (mean_rms_tot == 2) {
       hist_diff->SetBinContent(i, sqrt(sigma2)*100.);}
     
       hist_diff->SetBinError(i,0); 
   }
   return hist_diff;
}


vector<TH1*> getSysVariations(string filename, string dirname, string hname, string suffix){

  TFile* f= TFile::Open(filename.c_str());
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

TH1D* movingAverage(TH1D* hIn, int npoints, TH2D* cov=0x0) {

  if(TMath::Even(npoints)) {
    std::cout << "npoints should be odd! returning 0x0" << std::endl;
    return 0x0;
  }

  int nbins = hIn->GetNbinsX();
  //  int nbins = hIn->GetXaxis()->FindBin(100.) - hIn->GetXaxis()->FindBin(0.) + 1;                                                                                                                        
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


void Unfold4pTW(int channel_emu, int charge_pm, int sqrts, int nb_iter, bool sumETcat, int nCat) {

  cout << nb_iter << endl;
  string inputname, mcname, filename_Data,filename_MC, filenameMC_BS,filename_BS, filename_Data_subtr, energy, truth_1d, process, mig_2d, reco_1d, DirName, DirNameNom, dirBias, outputname2, datayear, outCat;
  string catName[5]; 
  string path = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/";
  string version = "v201905_official_pTWvariations/";
  
  //processes
  if (channel_emu==0){//electrons
    if (charge_pm==0) process = "plusenu";   
    else process = "minusenu";}
  else{//muons
    if (charge_pm==0) process ="plusmunu";
    else process ="minusmunu"; }

  if(sqrts==5){
    energy = "5TeV";
    datayear = "17";
    catName[0] = "_sumEtUE_0_40";    
    catName[1] = "_sumEtUE_40_60";  
    catName[2] = "_sumEtUE_60_85";  
    catName[3] = "_sumEtUE_85_115"; 
    catName[4] = "_sumEtUE_115_inf";  
    if (channel_emu==0){ // electrons 
      if (charge_pm==0)	 mcname = "mc16_5TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e4916_s3238_r10243_r10210_p3665.root";
      else	         mcname = "mc16_5TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e4916_s3238_r10243_r10210_p3665.root"; }
    else{ // muons
      if (charge_pm==0)	 mcname = "mc16_5TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e4916_s3238_r10243_r10210_p3665.root";       
      else       	 mcname = "mc16_5TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e4916_s3238_r10243_r10210_p3665.root";}
  }
  else if (sqrts==13){    
    energy = "13TeV";
    datayear = "1718";
    catName[0] = "_sumEtUE_0_70";
    catName[1] = "_sumEtUE_70_100";
    catName[2] = "_sumEtUE_100_150";
    catName[3] = "_sumEtUE_150_200";
    catName[4] = "_sumEtUE_200_inf";  
    if (channel_emu==0){ // electrons 
      if (charge_pm==0)	 mcname = "mc16_13TeV.361100.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusenu.e3601_s3126_r10244_p3665.root";       
      else 	         mcname = "mc16_13TeV.361103.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusenu.e3601_s3126_r10244_p3665.root"; }
    else{ // muons
      if (charge_pm==0)  mcname = "mc16_13TeV.361101.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wplusmunu.e3601_s3126_r10244_p3665.root"; 
      else 	         mcname = "mc16_13TeV.361104.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Wminusmunu.e3601_s3126_r10244_p3665.root";  } 
  }

  //truth and migration
  if (fine_bin==0){
    truth_1d = "TruthSelection/WpT_Truth_"+energy+"_cut4";
    if(sumETcat) mig_2d = "WpT_Reco_v_Truth_"+energy+catName[nCat]+"_cut7";   
    else         mig_2d = "WpT_Reco_v_Truth_"+energy+"_cut7";      
  }
  else{   
    truth_1d = "TruthSelection/WpT_Truth_"+energy+"_finerT_cut4";
    if(sumETcat)  mig_2d = "WpT_Reco_v_Truth_"+energy+"_finerT"+catName[nCat]+"_cut7";
    else          mig_2d = "WpT_Reco_v_Truth_"+energy+"_finerT_cut7";      
  }
  //reco 
  if(sumETcat){
    reco_1d = "WpT_Reco"+catName[nCat]+"_cut7";
    outCat = catName[nCat];}
  else {
    reco_1d = "WpT_Reco_cut7";
    outCat = "Inclusive";
  }

  inputname = path+version+"pTWanalysis_ptw"+process+"_MC_"+energy+"/";
  filename_MC = mcname;
  filename_Data_subtr = path+version+"pTWanalysis_ptw"+process+"_DATA_"+energy+"/Nominal/subtr_data"+datayear+"_WZ_lowMu_"+energy+".root";
  filename_Data = path+version+"pTWanalysis_ptw"+process+"_DATA_"+energy+"/Nominal/data"+datayear+"_WZ_lowMu_"+energy+".root";
  filename_BS = path+version+"pTWanalysis_ptw"+process+"_DATA_"+energy+"/Bootstrap/data"+datayear+"_WZ_lowMu_"+energy+".root";
  dirBias = "/eos/atlas/user/a/andari/sherpa_rew/pTWanalysis_ptw"+process+"_MC_"+energy+"/"; 
  DirName = "W"+process+"Selection_WeightVariations";
  DirNameNom = "W"+process+"Selection";

  string filename = inputname+"Nominal/"+filename_MC;
  if (do_bootstrap) filenameMC_BS = inputname+"Bootstrap/"+filename_MC;
 
  TFile* fInput= TFile::Open(filename.c_str());
  TFile* fInput_data= TFile::Open(filename_Data.c_str());
  TFile* fInput_data_subtr = TFile::Open(filename_Data_subtr.c_str()); 

  TH2D* mig_hist = (TH2D*) fInput->Get((DirNameNom+"/"+mig_2d).c_str());    
  TH1D* reco_hist = (TH1D*) fInput->Get((DirNameNom+"/"+reco_1d).c_str());
  TH1D* truth_hist = (TH1D*) fInput->Get(truth_1d.c_str());
  TH1D* subtr_data_hist = (TH1D*) fInput_data_subtr->Get("DataSubtrBackrounds/SumBG_Nominal"); 
  TH1D* data_hist = (TH1D*) fInput_data->Get((DirNameNom+"/"+reco_1d).c_str()); 
  
  system("mkdir -p /afs/cern.ch/work/a/andari/Outputs_ptw/");
  TFile *fNom; 
  if (fine_bin==0)

    fNom = new TFile("/afs/cern.ch/work/a/andari/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_"+outCat+"_testv00_H.root","RECREATE");
  else 
    fNom = new TFile("/afs/cern.ch/work/a/andari/Outputs_ptw/output_sqrts"+TString::Itoa(sqrts,10)+"_iter"+TString::Itoa(nb_iter,10)+"_"+DirNameNom+"_"+outCat+"_finebin_testv00_H.root","RECREATE");

  fNom->cd(); 
  
  mig_hist->Write("migration_matrix");
  
  RooUnfoldResponse *responseM;
  responseM = new RooUnfoldResponse(0,0,mig_hist,"WpT_UNFOLD","WpT_UNFOLD");
  
  data_hist->Write("data_hist"); 
  reco_hist->Write("reco_hist");
  truth_hist->Write("truth_hist"); 

  // to get efficiency histogram 
  TH1D* eff_data = (TH1D*)data_hist->Clone("eff_data"); 
  eff_data = getEfficiencyCorr(eff_data,reco_hist,mig_hist,0);
  eff_data->Write("eff_data_hist"); 

  RooUnfoldBayes unfoldDATA (responseM,getEfficiencyCorr(data_hist,reco_hist,mig_hist,0) , nb_iter);
  TH1D* unfolded_data= (TH1D*) unfoldDATA.Hreco();
  //  unfolded_data->Write("unfolded_data");
  TH1D* unfolded_data_acc = (TH1D*)unfolded_data->Clone("unfolded_data_acc"); 
  unfolded_data_acc = getInvAcceptanceCorr (unfolded_data_acc,truth_hist, mig_hist);
  unfolded_data_acc->Write("unfolded_data_acc");
  
  TH1D* unfolded_data_subtr;
  if (!sumETcat){
    RooUnfoldBayes unfoldDATASUBTR (responseM,getEfficiencyCorr(subtr_data_hist,reco_hist,mig_hist,0) , nb_iter);
    unfolded_data_subtr= (TH1D*) unfoldDATASUBTR.Hreco();
    TH1D* unfolded_data_subtr_acc = (TH1D*)unfolded_data_subtr->Clone("unfolded_data_subtr_acc"); 
    unfolded_data_subtr_acc= getInvAcceptanceCorr (unfolded_data_subtr_acc,truth_hist, mig_hist);
    unfolded_data_subtr_acc->Write("unfolded_data_subtr_acc");
  }

  RooUnfoldBayes unfoldMC (responseM, getEfficiencyCorr(reco_hist,reco_hist,mig_hist,0), nb_iter);                                                         
  TH1D* unfolded_MC= (TH1D*) unfoldMC.Hreco();
  TH1D* unfolded_MC_acc = (TH1D*)unfolded_MC->Clone("unfolded_MC_acc");
  unfolded_MC_acc = getInvAcceptanceCorr (unfolded_MC_acc, truth_hist, mig_hist); 
  unfolded_MC_acc->Write("unfolded_MC_acc"); 

  TH1D* truth2_hist = (TH1D*)truth_hist->Clone("truth2_hist"); 
  truth2_hist = getAcceptanceCorr (truth2_hist,truth_hist, mig_hist);
  truth2_hist->Write("truth_hist_acc");
 
  TCanvas c;

  if (do_Bias){
  TFile* fInput_Bias = TFile::Open((dirBias+"Nominal/"+mcname).c_str()); 
  cout << " finput bias " << endl; 
  TH1D* reco_bias_hist = (TH1D*) fInput_Bias->Get((DirNameNom+"/"+reco_1d).c_str());
  cout << " reco bias " << reco_bias_hist->GetEntries() << endl;
  RooUnfoldBayes unfoldBias (responseM, getEfficiencyCorr(reco_bias_hist,reco_hist,mig_hist,0), nb_iter);
  cout << " eff bias " << endl; 
  TH1D* unfolded_Bias= (TH1D*) unfoldBias.Hreco();
  TH1D* truth_bias_hist = (TH1D*) fInput_Bias->Get(truth_1d.c_str());
  fNom->cd();
  unfolded_Bias->Write("unfolded_Bias");
  truth_bias_hist = getAcceptanceCorr (truth_bias_hist,truth_hist,mig_hist); // correct? 
  truth_bias_hist->Write("truth_bias_hist");
  }
  
  vector <TH1*> data_hist_Toy ;
  data_hist_Toy = getSysVariations( filename_BS, DirName, reco_1d,"toy");
  
  cout<< " bootstrap data " << endl; 

  c.cd();
  vector<TH1D*> data_eff_Toy ;
  for (unsigned int n=0; n <data_hist_Toy.size(); n++){
    data_hist_Toy[n]->Add(data_hist);                                                                                                                   
    data_hist_Toy[n]->SetLineColor(n+2);
    //    data_hist_Toy[n]->Draw("same");
    data_eff_Toy.push_back(getEfficiencyCorr((TH1D*)data_hist_Toy[n],reco_hist,mig_hist,0));
    
  }
  
  //  c.SaveAs("bootstrap_check.pdf"); 
  
  vector<TH1D*> unfolded_toys = UnfoldVector(data_eff_Toy, responseM, nb_iter); 
  vector<TH1D*> unfolded_toys_acc;
  for (int i=0; i<unfolded_toys.size(); i++){
    unfolded_toys_acc.push_back(getInvAcceptanceCorr(unfolded_toys[i], truth_hist,mig_hist));
  }
  
  vector <TH1*> MC_resp_Toy ;
  vector <TH1*> MC_reco_Toy;

  MC_resp_Toy = getSysVariations( filenameMC_BS, DirName, mig_2d,"toy");
  MC_reco_Toy = getSysVariations( filenameMC_BS, DirName, reco_1d,"toy");
  
  cout << " bootstrap MC " << endl;
  vector<TH1D*> MC_eff_Toy;
  vector<RooUnfoldResponse*> vec_responseM;
  for (int i=0; i<MC_resp_Toy.size(); i++){
    MC_resp_Toy[i]->Add(mig_hist);
    MC_reco_Toy[i]->Add(reco_hist);
    MC_eff_Toy.push_back(getEfficiencyCorr(reco_hist,(TH1D*)MC_reco_Toy[i],(TH2D*)MC_resp_Toy[i],0));
    vec_responseM.push_back(new RooUnfoldResponse(0,0,(TH2D*)MC_resp_Toy[i],"WpT_UNFOLD","WpT_UNFOLD")) ;
  }
  
  vector<TH1D*> unfoldedMC_bs = UnfoldVectResp(MC_eff_Toy, vec_responseM,nb_iter); 
  vector<TH1D*> unfoldedMC_bs_acc;

  for (int j=0; j<unfoldedMC_bs.size();j++){

    unfoldedMC_bs_acc.push_back(getInvAcceptanceCorr(unfoldedMC_bs[j],truth_hist,(TH2D*)MC_resp_Toy[j]));
  }
  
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

  }
  fNom->cd(); 

  TH2D* CovMatrixData;
  CovMatrixData = GetCovMatrixwithToy( unfolded_data, unfolded_toys);
  //  CovMatrixData->Write("covMatrix_data");
  TH2D* CorrMatrixData;
  CorrMatrixData = getCorrelationMatrix(CovMatrixData);
  // CorrMatrixData->Write("corrMatrix_data");

  TH2D* CovMatrixData_acc;
  CovMatrixData_acc = GetCovMatrixwithToy( unfolded_data_acc, unfolded_toys_acc);
  CovMatrixData_acc->Write("covMatrix_data_acc");
  TH2D* CorrMatrixData_acc;
  CorrMatrixData_acc = getCorrelationMatrix(CovMatrixData_acc);
  CorrMatrixData_acc->Write("corrMatrix_data_acc");

  TH2D* CovMatrixMC;                                                                                                                                                                                                               
  CovMatrixMC = GetCovMatrixwithToy( unfolded_MC, unfoldedMC_bs);                                                                                                                                                                    
  //  CovMatrixMC->Write("covMatrix_MC");
  TH2D* CorrMatrixMC;
  CorrMatrixMC = getCorrelationMatrix(CovMatrixMC);
  // CorrMatrixMC->Write("corrMatrix_MC");

  TH2D* CovMatrixMC_acc;
  CovMatrixMC_acc = GetCovMatrixwithToy( unfolded_MC_acc, unfoldedMC_bs_acc);
  CovMatrixMC_acc->Write("covMatrix_MC_acc");
  TH2D* CorrMatrixMC_acc;
  CorrMatrixMC_acc = getCorrelationMatrix(CovMatrixMC_acc);
  CorrMatrixMC_acc->Write("corrMatrix_MC_acc");

  TH1D* rms_toys=  GetParameters( unfolded_data, unfolded_toys, 1);
  //  rms_toys->Write("rmsData_toys");
  
  TH1D* rms_toys_acc=  GetParameters( unfolded_data_acc, unfolded_toys_acc, 1);
  rms_toys_acc->Write("rmsData_toys_acc");
  
  c.cd();
  TH1D* rmsMC_toys=  GetParameters( unfolded_MC, unfoldedMC_bs, 1);
  rmsMC_toys->SetLineColor(kRed);
  //  rmsMC_toys->Write("rmsMC_toys");

  TH1D* rmsMC_toys_acc = GetParameters(unfolded_MC_acc, unfoldedMC_bs_acc,1);
  rmsMC_toys_acc->Write("rmsMC_toys_acc");

  // get poisson rms 
  vector<TH1D*> hist_poisson = getPoissonError(data_hist,100); 
  vector<TH1D*> unfolded_poisson = UnfoldVector(hist_poisson, responseM, nb_iter);
  TH1D* rms_poisson=  GetParameters( unfolded_data, unfolded_poisson, 1 );
  c.cd(); 
  rms_poisson->Write("rmsData_poisson"); 

  if (do_sys){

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
    string filenameMC_ElecID= inputname+name_sys[i]+"/"+mcname; 
    //    TFile* fInputMC_ElecID= TFile::Open(filenameMC_ElecID.c_str());
    vector <TH1*> elecID_SF_down, elecID_SF_up;
    vector <TH1*> elecID_SF2D_down, elecID_SF2D_up;
    vector <TH1D*> elecID_eff_SF_down, elecID_eff_SF_up; 
    elecID_SF_down = getSysVariations(filenameMC_ElecID, DirName, reco_1d+"_"+name_var[i],"down");
    elecID_SF2D_down = getSysVariations(filenameMC_ElecID, DirName, mig_2d+"_"+name_var[i],"down");
    elecID_SF_up = getSysVariations(filenameMC_ElecID, DirName, reco_1d+"_"+name_var[i],"up");
    elecID_SF2D_up = getSysVariations(filenameMC_ElecID, DirName, mig_2d+"_"+name_var[i],"up");
    c.cd(); 

    cout << " elec sf sys variations  ================= " <<  elecID_SF_down[1]->GetName() <<  endl;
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
      
      elecID_SF_up[n]->Add(reco_hist);
      elecID_SF2D_up[n]->Add(mig_hist);
      
      elecID_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)elecID_SF_up[n],(TH2D*)elecID_SF2D_up[n],1));
      vecID_responseM_up.push_back(new RooUnfoldResponse(0,0,(TH2D*)elecID_SF2D_up[n],"WpT_UNFOLD","WpT_UNFOLD")) ;
      
    }
    
    vector<TH1D*> unfoldedSys_ID_up = UnfoldVectResp(elecID_eff_SF_up, vecID_responseM_up,nb_iter);
    vector<TH1D*> unfoldedSys_ID_up_acc;
    
    for (int j=0; j<unfoldedSys_ID_up.size();j++){
      unfoldedSys_ID_up_acc.push_back(getInvAcceptanceCorr(unfoldedSys_ID_up[j],truth_hist,(TH2D*)elecID_SF2D_up[j]));
    }
    
    fNom->cd();

    
    TH1D* totIDSys_up=  GetParameters( unfolded_MC, unfoldedSys_ID_up, 2);
    fNom->cd();
    TH1D* totIDSys_up_acc=  GetParameters( unfolded_MC_acc, unfoldedSys_ID_up_acc, 2);
    totIDSys_up_acc->Write(("tot_"+name_var[i]+"_avg_acc").c_str());
    
    if (do_FULLNP){
      for (unsigned int n=0; n <unfoldedSys_ID_up_acc.size(); n++){
	TH1D* histo_testID = (TH1D*)unfolded_MC_acc->Clone("histo_testID"); 
	histo_testID->Reset(); 
	for (int i =1; i<=histo_testID->GetNbinsX(); i++){
	  histo_testID->SetBinContent(i, ((unfoldedSys_ID_up_acc[n]->GetBinContent(i)-unfolded_MC_acc->GetBinContent(i))/(unfolded_MC_acc->GetBinContent(i)))*100.);
	}
	histo_testID->Write(("unfoldedSys_"+name_sys[i]+"_avg"+unfoldedSys_ID_up[n]->GetName()).c_str());
      }

      for (unsigned int n=0; n <elecID_SF_up.size(); n++){
        TH1D* histo_testIDRECO = (TH1D*)reco_hist->Clone("histo_testIDRECO");
        histo_testIDRECO->Reset();
	for (int i =1; i<=histo_testIDRECO->GetNbinsX(); i++){
          histo_testIDRECO->SetBinContent(i, ((elecID_SF_up[n]->GetBinContent(i)-reco_hist->GetBinContent(i))/(reco_hist->GetBinContent(i)))*100.);
	}
        histo_testIDRECO->Write(("Reco_"+name_sys[i]+"_avg"+elecID_SF_up[n]->GetName()).c_str());
      }

    }

    vector<TH2D*> vecCovMatrixSF = GetCovMatrix( unfolded_MC, unfoldedSys_ID_up);
    vector<TH2D*> vecCovMatrixSF_acc = GetCovMatrix( unfolded_MC_acc, unfoldedSys_ID_up_acc);
    TH2D* CovMatrixSF;
    CovMatrixSF =  SumCovMatrix(vecCovMatrixSF);
    TH2D* CorrMatrixSF;
    CorrMatrixSF = getCorrelationMatrix(CovMatrixSF);
    fNom->cd();
    
    TH2D* CovMatrixSF_acc;
    CovMatrixSF_acc =  SumCovMatrix(vecCovMatrixSF_acc);
    TH2D* CorrMatrixSF_acc;
    CorrMatrixSF_acc = getCorrelationMatrix(CovMatrixSF_acc);
    CorrMatrixSF_acc->Write(("corrMatrixSF_"+name_var[i]+"_unfolded_acc").c_str());
    CovMatrixSF_acc->Write(("covMatrixSF_"+name_var[i]+"_unfolded_acc").c_str());


    if(doReco_plots==1){
      vector<TH2D*> VecRecoCovMatrixSF = GetCovMatrix(reco_hist,elecID_SF_up); 
      TH2D* RecoCovMatrixSF = SumCovMatrix(VecRecoCovMatrixSF);
      TH1D* RecoErrSF = GetQuadSum(reco_hist,elecID_SF_up);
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
    vector<TH1*> Recoilnom = getSysVarFromFiles("ListDir/fnom_"+calib_sys[i]+"_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,reco_1d);
    vector<TH1*> RecoilvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,reco_1d);
    vector<TH1*> RecoilvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,reco_1d);
    vector<TH1*> Recoil2Dnom = getSysVarFromFiles("ListDir/fnom_"+calib_sys[i]+"_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,mig_2d);
    vector<TH1*> Recoil2DvarDown = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_down_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,mig_2d);
    vector<TH1*> Recoil2DvarUp = getSysVarFromFiles("ListDir/fvar_"+calib_sys[i]+"_up_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+".list",DirNameNom,mig_2d);    

    // averaging up and down 
    
    vector<RooUnfoldResponse*> vecCalib_responseM_up, vecCalib_responseM_down;
    vector <TH1D*> Calib_eff_SF_down, Calib_eff_SF_up;

    fNom->cd();    
    for (unsigned int n=0; n <RecoilvarDown.size(); n++){
      bool isInfini=false;
      int size_bin = RecoilvarDown[n]->GetNbinsX();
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
     
      Calib_eff_SF_up.push_back(getEfficiencyCorr(reco_hist,(TH1D*)RecoilvarUp[n],(TH2D*)Recoil2DvarUp[n],1));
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
      fNom->cd();
      recoil->Write(("Reco_"+calib_sys[i]+"_Sys_avg").c_str());

    }

    vector<TH1D*> unfoldedSys_Calib_up = UnfoldVectResp(Calib_eff_SF_up, vecCalib_responseM_up,nb_iter);
    TH1D* totCalibSys_up=  GetParameters( unfolded_MC, unfoldedSys_Calib_up, 2);
    
    vector<TH1D*> unfoldedSys_Calib_up_acc;

    for (int j=0; j<unfoldedSys_Calib_up.size();j++){
      unfoldedSys_Calib_up_acc.push_back(getInvAcceptanceCorr(unfoldedSys_Calib_up[j],truth_hist,(TH2D*)Recoil2DvarUp[j]));
    }
    TH1D* totCalibSys_up_acc=  GetParameters( unfolded_MC_acc, unfoldedSys_Calib_up_acc, 2);
    fNom->cd(); 
    vector<TH2D*> vecCovMatrixCalib = GetCovMatrix( unfolded_MC, unfoldedSys_Calib_up);
    /*vector<TH2D*> vecCorrMatrixCalib;
    for(int j=0; j<vecCovMatrixCalib.size(); j++){
      vecCorrMatrixCalib.push_back(getCorrelationMatrix(vecCovMatrixCalib[j]));
      vecCorrMatrixCalib[j]->Write(("vecCorrMatrixCalib_"+calib_sys[i]+"_unfolded_"+TString::Itoa(j,10)));
    }
    */
    vector<TH2D*> vecCovMatrixCalib_acc = GetCovMatrix( unfolded_MC_acc, unfoldedSys_Calib_up_acc);

    TH2D* CovMatrixCalib;
    CovMatrixCalib =  SumCovMatrix(vecCovMatrixCalib);
    TH2D* CorrMatrixCalib;
    CorrMatrixCalib = getCorrelationMatrix(CovMatrixCalib);
    TH2D* CovMatrixCalib_acc;
    CovMatrixCalib_acc =  SumCovMatrix(vecCovMatrixCalib_acc);
    TH2D* CorrMatrixCalib_acc;
    CorrMatrixCalib_acc = getCorrelationMatrix(CovMatrixCalib_acc);

    fNom->cd();
    
    CorrMatrixCalib_acc->Write(("corrMatrixCalib_"+calib_sys[i]+"_unfolded_acc").c_str());
    CovMatrixCalib_acc->Write(("covMatrixCalib_"+calib_sys[i]+"_unfolded_acc").c_str());
    totCalibSys_up_acc->Write(("tot_"+calib_sys[i]+"_Sys_avg_acc").c_str());
    
    if (do_FULLNP){
      for (unsigned int n=0; n <unfoldedSys_Calib_up_acc.size(); n++){
	TH1D* histo_testCalib = (TH1D*)unfolded_MC_acc->Clone("histo_testCalib");
        histo_testCalib->Reset();
        for (int i =1; i<=histo_testCalib->GetNbinsX(); i++){
          histo_testCalib->SetBinContent(i, ((unfoldedSys_Calib_up_acc[n]->GetBinContent(i)-unfolded_MC_acc->GetBinContent(i))/(unfolded_MC_acc->GetBinContent(i)))*100.);
        }
        histo_testCalib->Write(("unfoldedSys_"+calib_sys[i]+"_avg_"+unfoldedSys_Calib_up[n]->GetName()).c_str());
      }

      for (unsigned int n=0; n <RecoilvarUp.size(); n++){
        TH1D* histo_testCalibRECO = (TH1D*)reco_hist->Clone("histo_testCalibRECO");
        histo_testCalibRECO->Reset();
	for (int i =1; i<=histo_testCalibRECO->GetNbinsX(); i++){
          histo_testCalibRECO->SetBinContent(i, ((RecoilvarUp[n]->GetBinContent(i)-reco_hist->GetBinContent(i))/(reco_hist->GetBinContent(i)))*100.);
        }
        histo_testCalibRECO->Write(("Reco_"+calib_sys[i]+"_avg_"+RecoilvarUp[n]->GetName()).c_str());
      }
    }

  } 
  if(!sumETcat){
    // background uncertainties 
    vector<TH1*> BkgvarDown = getBkgVarFiles("BkgDir/fbkg_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+"_down.list",filename_Data_subtr); 
    vector<TH1*> BkgvarUp = getBkgVarFiles("BkgDir/fbkg_sqrts"+std::to_string(sqrts)+"_"+DirNameNom+"_up.list",filename_Data_subtr);
    vector<TH1D*> BkgEff; 
    for (int i=0; i<BkgvarDown.size(); i++){
      BkgvarDown[i]->Scale(-1); 
    BkgvarUp[i]->Add(BkgvarDown[i]); 
    BkgvarUp[i]->Scale(0.5);
    BkgvarUp[i]->Add(subtr_data_hist); 
    
    BkgEff.push_back(getEfficiencyCorr((TH1D*)BkgvarUp[i],reco_hist,mig_hist,0));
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
  }
}
