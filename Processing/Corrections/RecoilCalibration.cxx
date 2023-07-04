// RecoilCalibration includes
#ifndef RECOILCALIBRATION_CXX
#define RECOILCALIBRATION_CXX

#include "RecoilCalibration.h"
#include <cmath>
#include <iostream>
#include <vector>

#include "TMath.h"

RecoilCalibration::RecoilCalibration()
{
}


RecoilCalibration::~RecoilCalibration() {}

void RecoilCalibration::initialize(TString calibFile, TString chan, bool altSET, bool debug){
  bool m_isMu = false;
  m_chan = chan;
  if(chan.Contains("mu"))
    m_isMu = true;
  m_DEBUG = debug;

  std::cout<<"Initialising  RecoilCalibration tool" << std::endl;
  std::cout<<"Using calibration file "<< calibFile  <<"  channel = " << chan << std::endl;
  calibfile = TFile::Open(calibFile);
  if(calibfile==NULL){
    std::cout<<"no calibration file "<< calibFile << " found ! " << std::endl;
    exit(10); 
    }
  std::cout<<"getting histograms and TF1s" << std::endl;
  
  //			//
  //			//
  //	RESOLUTION	//
  //			//
  
  //Central Resolution smearing Histo
  h2_resol = (TH2D*) calibfile -> Get("resol_corr");
  h2_resol_bias = (TH2D*) calibfile -> Get("resol_corr_bias");
  //Resolution uncertianties
  //STAT
  h2_resol_stat0_up = (TH2D*) calibfile -> Get("resol_corr_aup");
  h2_resol_stat0_down = (TH2D*) calibfile -> Get("resol_corr_adown");
  h2_resol_stat1_up = (TH2D*) calibfile -> Get("resol_corr_bup");
  h2_resol_stat1_down = (TH2D*) calibfile -> Get("resol_corr_bdown");
  h2_resol_bias_stat0_up = (TH2D*) calibfile -> Get("resol_corr_aup_bias");
  h2_resol_bias_stat0_down = (TH2D*) calibfile -> Get("resol_corr_adown_bias");
  h2_resol_bias_stat1_up = (TH2D*) calibfile -> Get("resol_corr_bup_bias");
  h2_resol_bias_stat1_down = (TH2D*) calibfile -> Get("resol_corr_bdown_bias");
  //SYS
  h2_resol_binned = (TH2D*) calibfile -> Get("resol_corr_binned");
  if(chan.Contains("Wminus")){
    f_extSysResol = (TF1*) calibfile -> Get("func_wm_resol");
    f_extSysResolBias = (TF1*) calibfile -> Get("func_wm_resolBias");
  }
  else if(chan.Contains("Wplus")){
    f_extSysResol = (TF1*) calibfile -> Get("func_wp_resol");
    f_extSysResolBias = (TF1*) calibfile -> Get("func_wp_resolBias");
  }
  if(!chan.Contains("Z") && ((f_extSysResol==NULL) ||  (f_extSysResolBias==NULL)) )    
    std::cout<<"WARNING : missing Resolution extrapolation uncertainty histograms in calibration file - DO NOT CALL this uncertainty variation" << std::endl;
 
  //This is when using an array of 1D histograms (allowing more variations on the binning of the correction)
  //This should never be the case now : In principle we now use 2D histograms
  if(h2_resol==NULL){
    std::cout<<"Using 1D histograms for resolution correction" << std::endl;
    altresol = true;
    binSize=20;
    TH1F *h0test = (TH1F*)calibfile->Get("corrResol_SET_0_20_GeV");
    if(h0test==NULL)
      binSize = 10;
    for(unsigned int i=0; i < 100; i++){	//loop up to 2TeV but in general it goes much lower
      TString hn(Form("corrResol_SET_%d_%d_GeV",i*binSize,(i+1)*binSize ));
      TH1F *htest = (TH1F*)calibfile->Get(hn.Data());
      if(htest!=NULL)
      	resol_corr_1d.push_back((TH1F*)calibfile->Get(hn.Data()));
      }
    std::cout<< resol_corr_1d.size() <<" resolution correction histograms will be used" << std::endl;
    for(unsigned int i=0; i < 100; i++){	//loop up to 2TeV but in general it goes much lower
      TString hn(Form("varResol_SET_%d_%d_GeV",i*binSize,(i+1)*binSize ));
      TH1F *htest = (TH1F*)calibfile->Get(hn.Data());
      if(htest!=NULL)
      	resol_var_1d.push_back((TH1F*)calibfile->Get(hn.Data()));
      }
    std::cout<< resol_var_1d.size() <<" resolution variation histograms will be used" << std::endl;
    }
  
  else if(h2_resol_binned ==NULL )
    std::cout<<"WARNING : missing Resolution systematic uncertainty histograms in calibration file - DO NOT CALL resolution sys uncertainty variation" << std::endl;

  if( h2_resol_stat0_up ==NULL || h2_resol_stat0_down ==NULL ||h2_resol_stat1_up ==NULL || h2_resol_stat1_down ==NULL)
    std::cout<<"WARNING : missing Resolution stat uncertainty histograms in calibration file - DO NOT CALL resolution stat uncertainty variations" << std::endl;
  
  //			//
  //			//
  //	RESPONSE	//
  //			//
  
  //central correction
  h2_resp = (TH2D*) calibfile -> Get("resp_corr");
  p2_upar_data = (TProfile2D*) calibfile -> Get("upar_set_pt_data");
  p2_upar_data_sys = (TProfile2D*) calibfile -> Get("upar_set_pt_data_sys");
  //uncertainty variations : STAT
  p2_upar_data_stat0_up = (TProfile2D*) calibfile -> Get("upar_set_pt_data_aup");
  p2_upar_data_stat0_down = (TProfile2D*) calibfile -> Get("upar_set_pt_data_adown");
  p2_upar_data_stat1_up = (TProfile2D*) calibfile -> Get("upar_set_pt_data_bup");
  p2_upar_data_stat1_down = (TProfile2D*) calibfile -> Get("upar_set_pt_data_bdown");
  if(p2_upar_data_sys == NULL || p2_upar_data_stat0_up ==NULL || p2_upar_data_stat0_down ==NULL ||p2_upar_data_stat1_up ==NULL || p2_upar_data_stat1_down ==NULL )
     std::cout<<"WARNING : missing Response uncertainty histograms in calibration file - DO NOT CALL uncertainty variations" << std::endl;
  //SYST
  if(chan.Contains("Wminus"))
    f_extSysResp = (TF1*) calibfile -> Get("func_wm_resp");
  else if(chan.Contains("Wplus"))
    f_extSysResp = (TF1*) calibfile -> Get("func_wp_resp");
  if(!chan.Contains("Z") && f_extSysResp==NULL)    
    std::cout<<"WARNING : missing Response extrapolation uncertainty histograms in calibration file - DO NOT CALL this uncertainty variation" << std::endl;

  //			//
  //			//
  //	ux, uy		//
  //			//
  
  fux = (TF1*) calibfile->Get("uxcorr");
  fuy = (TF1*) calibfile->Get("uycorr");
   
  //			//
  //			//
  //	SET reweighting	//
  //			//

  if(chan.Contains("Z")){
    h = (TH2F*)calibfile->Get("hweightZ");
    hsys = (TH2F*)calibfile->Get("hweightClosureSysZ");
  }
  else if(chan.Contains("Wplus")){
    h = (TH2F*)calibfile->Get("hweightWp");
    hSetUt = (TH2F*) calibfile->Get("h_SETWEIGHTUT_wp");
    hSmooth = (TH1D*) calibfile->Get("smoothUt_wp");
    hsys = (TH2F*)calibfile->Get("hweightClosureSysWp");
  }
  else if(chan.Contains("Wminus")){
    h = (TH2F*)calibfile->Get("hweightWm");
    hSetUt = (TH2F*) calibfile->Get("h_SETWEIGHTUT_wm");
    hSmooth = (TH1D*) calibfile->Get("smoothUt_wm");
    hsys = (TH2F*)calibfile->Get("hweightClosureSysWm");
  }
  else{
    std::cout << "WARNING :: wrong channel provided to function : RecoilCalibration::initialize(TString calibFile, TString chan)"  << std::endl;
    std::cout << "chan = z, wp, wm"  << std::endl;
    std::cout << "taking Z for SET reweighting"  << std::endl;
    h = (TH2F*)calibfile->Get("hweightZ");
  }
  
  hNo1D = (TH2F*)calibfile->Get("hweightZNo1D"); //No 1D pT-reweighting
  
  if(altSET){
    m_altSET = true;
    
    if(chan.Contains("Z"))
      h_pt_1d = (TH1F*) calibfile->Get("hweightZmumu1D");
    else if(chan.Contains("Wminus"))
      h_pt_1d = (TH1F*) calibfile->Get("hweightWmmunu1D");
    else if(chan.Contains("Wplus"))
      h_pt_1d = (TH1F*) calibfile->Get("hweightWpmunu1D");
    
    /*
    else if(chan == "Zee")h_pt_1d = (TH1F*) calibfile->Get("hweightZee1D");
    else if(chan == "Wplusenu")h_pt_1d = (TH1F*) calibfile->Get("hweightWpenu1D");
    else if(chan == "Wminusenu")h_pt_1d = (TH1F*) calibfile->Get("hweightWmenu1D");*/
    else
      h_pt_1d = (TH1F*) calibfile->Get("hweightZmumu1D");
  }
  
  
  if(hNo1D==0)std::cout << "WARNING :: no hNo1D, do not call SET reweighting with !do1D"<< std::endl;
  
  if(hsys==0)std::cout << "WARNING :: no SET sys histo found, do not call SET_SYS variation"<< std::endl;
  
  //Initialase histograms for reweighting method for uncertianties
  h2_resol_data = (TH2D*)calibfile->Get("hsigmaD");
  h2_resol_data_var0up = (TH2D*)calibfile->Get("hsigmaD_aup");
  h2_resol_data_var0down = (TH2D*)calibfile->Get("hsigmaD_adown");
  h2_resol_data_var1up = (TH2D*)calibfile->Get("hsigmaD_bup");
  h2_resol_data_var1down = (TH2D*)calibfile->Get("hsigmaD_bdown");
  h2_bias_data = (TH2D*)calibfile->Get("b_data");
  
  if(h2_resol_data == NULL ||h2_resol_data_var0up == NULL ||h2_resol_data_var0down == NULL ||h2_resol_data_var1up == NULL ||h2_resol_data_var1down == NULL ||h2_bias_data == NULL  )
     std::cout<<"WARNING : missing uncertainty histograms in calibration file - DO NOT CALL weighting method for uncertainty variations" << std::endl;
  
  
  //			//
  //			//
  //	Hadronisation	//
  //	Calib to Sherpa	//
  //			//
  
  
  if(chan.Contains("Z")){
     std::cout << "no calibration to Sherpa is available for the Z" << std::endl;
     std::cout << "do not call 'HADRONISATION' variation !" << std::endl;
  }
  if (chan.Contains("Wplus")){
    hSherpa = (TH2F*)calibfile->Get("hweightHadSysWp");
    fuxSherpa = (TF1*) calibfile->Get("uxcorrHadSysWp");
    fuySherpa = (TF1*) calibfile->Get("uycorrHadSysWp");
    h2_respSherpa = (TH2D*) calibfile -> Get("resp_corrHadSysWp");
    p2_upar_dataSherpa = (TProfile2D*) calibfile -> Get("upar_set_pt_dataHadSysWp");
    h2_resolSherpa = (TH2D*) calibfile -> Get("resol_corrHadSysWp");
    h2_resol_biasSherpa = (TH2D*) calibfile -> Get("resol_corr_biasHadSysWp");
  }
  else if (chan.Contains("Wminus")){
    hSherpa = (TH2F*)calibfile->Get("hweightHadSysWm");
    fuxSherpa = (TF1*) calibfile->Get("uxcorrHadSysWm");
    fuySherpa = (TF1*) calibfile->Get("uycorrHadSysWm");
    h2_respSherpa = (TH2D*) calibfile -> Get("resp_corrHadSysWm");
    p2_upar_dataSherpa = (TProfile2D*) calibfile -> Get("upar_set_pt_dataHadSysWm");
    h2_resolSherpa = (TH2D*) calibfile -> Get("resol_corrHadSysWm");
    h2_resol_biasSherpa = (TH2D*) calibfile -> Get("resol_corr_biasHadSysWm");
  }
  if(hSherpa ==0 || fuxSherpa==0 || fuySherpa==0 ||
    h2_respSherpa ==0 || p2_upar_dataSherpa==0 ||
    h2_resolSherpa ==0 ){
    std::cout << "No calibration to Sherpa is available in your calib file" << std::endl;
    std::cout << "DO NOT CALL Sherpa calibration" << std::endl;
  }
    
  //Additional correction (weight) on uT : pT_truth vs pT_ll
  hCorrUt = (TH1D*)calibfile->Get("Corr_pTll_pTTruth");
  
  
  std::cout<<"Completed RecoilCalibration initialisation!" << std::endl;
  return;
}
void RecoilCalibration::getCalibratedRecoil(TLorentzVector trueboson, double sumet, TLorentzVector& u, RecoilCalibration::SysVar var){
  applyUX(sumet, u, var);
  applyUY(sumet, u, var);
  if( altresol ) //should never be the case
    applyResponseAndResolCorr1D(trueboson, sumet, u, var);
  else
    applyResponseAndResolCorr(trueboson, sumet, u, var);
  return;
}

void RecoilCalibration::getSETWeight (double UtCalib, double truebosonPt, double sumet, float& weight, RecoilCalibration::SysVar var, bool do1D ){
  applySumetReweighting(UtCalib, truebosonPt, sumet, weight, var, do1D);
}

void RecoilCalibration::getUtCorrWeight (double UtCalib, float& weight){
  apply_ptTruth_corr(UtCalib, weight);
}

void RecoilCalibration::apply_ptTruth_corr(double ut_calib, float& weight){
  //std::cout << histname << std::endl;
  weight =1.;
  RecoilCalibration::getbinc( ut_calib/GeV, hCorrUt, weight); // got 2D weight
  if(weight < 1e-5)
    weight = 1.;//set lower limit to get reasonable weight
  else if(weight > 30 )
    weight = 1.;//set higher limit to get reasonable weight
  return;
}


void RecoilCalibration::applySumetReweighting(double ut_calib, double ptv, double sumet, float& weight, RecoilCalibration::SysVar var, bool do1D){
  //std::cout << histname << std::endl;
  weight =1.;
  float wsys = 1.;
  float w_1d = 1.;
  float w_smooth = 1.;
  float w_SetVsUt = 1.;
  RecoilCalibration::getbinc( ptv/GeV, sumet/GeV, h, weight);//nominal weight
  if(m_altSET){
    RecoilCalibration::getbinc( ptv/GeV, sumet/GeV, hNo1D, weight); // got 2D weight
    if(!m_chan.Contains("Z")){
      RecoilCalibration::getbinc( ut_calib/GeV, sumet/GeV, hSetUt, w_SetVsUt); // got Set weight in bins of uT
      RecoilCalibration::getbinc( ut_calib/GeV, hSmooth, w_smooth, false);
      }
    RecoilCalibration::getbinc( ptv/GeV, h_pt_1d, w_1d); // got 1D weight
    }  
  else if(!do1D){
    RecoilCalibration::getbinc( ptv/GeV, sumet/GeV, hNo1D, weight);//nominal weight
    if(!m_chan.Contains("Z"))
      RecoilCalibration::getbinc( ut_calib/GeV, sumet/GeV, hSetUt, w_SetVsUt); // got Set weight in bins of uT
  }
  
  if(var == SET_SYS)
    RecoilCalibration::getbinc( ptv/GeV, sumet/GeV, hsys, wsys);
  else if(var == HADRONISATION)
    RecoilCalibration::getbinc( ptv/GeV, sumet/GeV, hSherpa, weight);
  weight *= wsys;
  weight *= w_smooth;
  weight *= w_1d;
  weight *= w_SetVsUt;
  if(weight < 1e-5)
    weight = 1.;//set lower limit to get reasonable weight
  else if(weight > 30 )
    weight = 1.;//set higher limit to get reasonable weight
  return;
}

void RecoilCalibration::applyUX(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var){
  if(fux==NULL){
    std::cout<<"no function uxcorr found ! " << std::endl;
    exit(10); 
    }
  double corr=fux->Eval(sumet/GeV);
  if(var == HADRONISATION){
    if(fuxSherpa==NULL){
      std::cout<<"no function uxcorrSherpa found ! " << std::endl;
      exit(10); 
      }
    corr=fuxSherpa->Eval(sumet/GeV);
    }
  u.SetPx( u.Px() + corr*GeV );
  return;
  
}


void RecoilCalibration::applyUY(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var){
  if(fuy==NULL){
    std::cout<<"no function uycorr found ! " << std::endl;
    exit(10); 
    }
  double corr=fuy->Eval(sumet/GeV);
  if(var == HADRONISATION){
    if(fuySherpa==NULL){
      std::cout<<"no function uycorrSherpa found ! " << std::endl;
      exit(10); 
      }
    corr=fuySherpa->Eval(sumet/GeV);
    }
  u.SetPy( u.Py() + corr*GeV );
  return;
}

void RecoilCalibration::applyResponseAndResolCorr(TLorentzVector trueboson, double sumet, TLorentzVector& u, RecoilCalibration::SysVar var){

  if(h2_resol==NULL){
    std::cout<<"no calibration histogram resol_corr found ! " << std::endl;
    exit(10); 
    } 
   if(h2_resol_bias==NULL){
    std::cout<<"no calibration histogram resol_corr_bias found ! " << std::endl;
    exit(10); 
    }
 
   //get bias
  float bias=0.;
  RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resp, bias);  
  //get upar_data
  float upar_data=0.;
  RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data, upar_data);
  

  float unc = upar_data;
  if(var == RESPONSE_EXTSYS_UP )
    unc += f_extSysResp->Eval(trueboson.Pt()/GeV);
  else if(var == RESPONSE_EXTSYS_DOWN )
    unc -= f_extSysResp->Eval(trueboson.Pt()/GeV);
  else if(var == RESPONSE_SYS_UP || var == RESPONSE_SYS_DOWN)
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data_sys, unc);
  else if(var == RESPONSE_STAT0_UP)
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data_stat0_up, unc);
  else if(var == RESPONSE_STAT0_DOWN)
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data_stat0_down, unc);
  else if(var == RESPONSE_STAT1_UP)
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data_stat1_up, unc);
  else if(var == RESPONSE_STAT1_DOWN)
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_data_stat1_down, unc);
  unc = unc - upar_data ;
  if(var == RESPONSE_SYS_DOWN ){ 
    upar_data -= unc ;
  }
  else{
    upar_data += unc ;
    //assume delta(bias_data - bias_MC) = delta( upar_data ) 
    if(var != RESPONSE_SYS_UP) //do not vary the bias for this systematic !!
      bias += unc ;
  }
  if(var == HADRONISATION){ //directly get the values of bias and upar_data
    RecoilCalibration::getbinc( sumet/GeV,trueboson.Pt()/GeV, p2_upar_dataSherpa, upar_data);
    RecoilCalibration::getbinc( trueboson.Pt()/GeV, sumet/GeV, h2_respSherpa, bias);
    }
  //get resol
  float resol=1.;
  RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol, resol);
  float resol_bias=1.;
  RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_bias, resol_bias);
  
  //assume same binning for the stat variations -- should be safe !
  if(var == RESOLUTION_STAT0_UP ){
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_stat0_up, resol);
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_bias_stat0_up, resol_bias); 
  }
  else if(var == RESOLUTION_STAT0_DOWN ){
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_stat0_down, resol);
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_bias_stat0_down, resol_bias);
  }
  else if(var == RESOLUTION_STAT1_UP ){
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_stat1_up, resol);
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_bias_stat1_up, resol_bias);
  }
  else if(var == RESOLUTION_STAT1_DOWN ){
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_stat1_down, resol);
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_bias_stat1_down, resol_bias);
  }
  else if(var == HADRONISATION ){
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resolSherpa, resol);
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_biasSherpa, resol_bias);
  }
  else if(var == RESOLUTION_SYS_UP || var == RESOLUTION_SYS_DOWN ){
    float resol_binned = 1.;
    RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV, h2_resol_binned, resol_binned);
    float variation = resol_binned-resol;
    if(var== RESOLUTION_SYS_UP)
      resol += variation;
    else
      resol -= variation;
  }
  else if(var == RESOLUTION_EXTSYS_UP || var == RESOLUTION_EXTSYS_DOWN ){
    float resol_sys_var = f_extSysResol->Eval(sumet/GeV)-1.;
    float resolBias_sys_var = f_extSysResolBias->Eval(trueboson.Pt()/GeV)-1.;
    if(var== RESOLUTION_EXTSYS_UP){
      resol *= (1+resol_sys_var);
      resol_bias *= (1+resolBias_sys_var);
    }
    else{
      resol *= (1-resol_sys_var);
      resol_bias *= (1-resolBias_sys_var);
    }
  }
  
  if(resol_bias < 1.e-4)
    resol_bias =1.;
  if(resol < 1.e-4)
    resol =1.;
  
  TVector2 upfoT = TVector2( u.Px(), u.Py() );
  TVector2 bosonT = TVector2( trueboson.Px(), trueboson.Py() );
  TVector2 proj = upfoT.Proj(bosonT);
 
  //upfoT = upfoT.Rotate(-bosonT.Phi() );
  //eq. 12 of
  //https://cds.cern.ch/record/2013274/files/ATL-COM-PHYS-2015-344.pdf
  double factor = proj.Mod() - upar_data*GeV ;
  if( proj*bosonT < 0.)factor = -1.* (proj.Mod() + upar_data*GeV );
  
  
  //double factor = proj.Mod() ;
  //if( proj*bosonT < 0.)factor = -1.* proj.Mod() ;
  
  //factor = -1.* (proj.Mod() + upar_data);
  //if( proj*bosonT < 0. )factor = -factor;
  double newUpar = upar_data*GeV + bias*GeV*resol + factor * resol;
  //use resol_bias !!
  newUpar = upar_data*GeV + bias*GeV*resol_bias + factor * resol_bias;
  
  
  double newPhi = proj.Phi();
  if(newUpar * (proj*bosonT) < 0 ){
  	/*
  	std::cout<< "new upar negatove !!, bosonT*proj is = " << proj*bosonT <<std::endl;
	std::cout<< "new upar negatove resol =  = " << resol <<std::endl;
	std::cout<< "new upar negatove factor =  = " << factor <<std::endl;
	std::cout<< "new upar   = " << newUpar <<std::endl;
	*/
	newPhi = proj.Phi() - TMath::Pi();
	
	}
  proj.SetMagPhi( fabs(newUpar), newPhi );
  
  TVector2 bosonperp = TVector2( trueboson.Px(), trueboson.Py() );
  bosonperp = bosonperp.Rotate(TMath::Pi()/2.);
  bosonperp /= bosonperp.Mod();
  TVector2 projPerp = upfoT.Proj(bosonperp);
  //eq.6 of the W mass paper arXiV:1701.07240
  projPerp.SetMagPhi( projPerp.Mod()*resol, projPerp.Phi() );
  u.SetPx( (proj+projPerp).Px() );
  u.SetPy( (proj+projPerp).Py() );
  
  return;
}

void RecoilCalibration::applyResponseAndResolCorr1D(TLorentzVector trueboson, double sumet, TLorentzVector& u, RecoilCalibration::SysVar var){
  
  if(p2_upar_data==NULL){
    std::cout<<"no upar_data found " << std::endl;
    exit(10); 
    }
  if(resol_corr_1d.size() ==0){
    std::cout<<"no function resol_corr found ! " << std::endl;
    exit(10); 
    }
  float bias=0.;
  RecoilCalibration::getbinc(trueboson.Pt()/GeV, sumet/GeV,h2_resp, bias);
  //get upar_data
  
  int binx=p2_upar_data->GetXaxis()->FindBin(sumet/GeV);
  if(binx > p2_upar_data->GetNbinsX() ){
    binx=p2_upar_data->GetNbinsX();
    }
  int biny=p2_upar_data->GetYaxis()->FindBin(trueboson.Pt()/GeV);
  if(biny > p2_upar_data->GetNbinsY() ){
    biny=p2_upar_data->GetNbinsY();
    }
  double upar_data=p2_upar_data->GetBinContent(binx, biny);
  
  //get resol
  int histnumber = ((int)(sumet/GeV)) / binSize;
  if((unsigned)histnumber >= resol_corr_1d.size())
    histnumber=resol_corr_1d.size()-1;
  if(histnumber <0 )
    histnumber=0;
  binx = resol_corr_1d[histnumber]->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  if(resol_corr_1d[histnumber]->GetXaxis()->GetXmax()< trueboson.Pt()/GeV)
    binx=resol_corr_1d[histnumber]->GetNbinsX();
  double resol=resol_corr_1d[histnumber]->GetBinContent(binx);
  //get systematic variation
  if(var == RESOLUTION_SYS_UP || var == RESOLUTION_SYS_DOWN ){
    histnumber = ((int)(sumet/GeV)) / binSize;
    if((unsigned)histnumber >= resol_var_1d.size())
      histnumber=resol_var_1d.size()-1;
    if(histnumber <0 )
      histnumber=0;
    binx = resol_var_1d[histnumber]->GetXaxis()->FindBin(trueboson.Pt()/GeV);
    if(resol_var_1d[histnumber]->GetXaxis()->GetXmax()< trueboson.Pt()/GeV)
      binx=resol_var_1d[histnumber]->GetNbinsX();
    double variation = resol_var_1d[histnumber]->GetBinContent(binx)-resol;
    if(var== RESOLUTION_SYS_UP)
      resol += variation;
    else
      resol -= variation;
  }
  /*
  if(var == RESOLUTION_STAT_UP )
    resol += resol_corr_1d[histnumber]->GetBinError(binx);
  if(var == RESOLUTION_STAT_DOWN )
    resol -= resol_corr_1d[histnumber]->GetBinError(binx);
  */
  
  if(resol < 1.e-4)resol =1.;
  
  TVector2 upfoT = TVector2( u.Px(), u.Py() );
  TVector2 bosonT = TVector2( trueboson.Px(), trueboson.Py() );
  TVector2 proj = upfoT.Proj(bosonT);
 
  //upfoT = upfoT.Rotate(-bosonT.Phi() );
  //eq. 12 of
  //https://cds.cern.ch/record/2013274/files/ATL-COM-PHYS-2015-344.pdf
  double factor = proj.Mod() - upar_data*GeV ;
  if( proj*bosonT < 0.)factor = -1.* (proj.Mod() + upar_data*GeV );
  
  
  //double factor = proj.Mod() ;
  //if( proj*bosonT < 0.)factor = -1.* proj.Mod() ;
  
  
  
  //factor = -1.* (proj.Mod() + upar_data);
  //if( proj*bosonT < 0. )factor = -factor;
  double newUpar = upar_data*GeV + bias*GeV + factor * resol;
  //double newUpar = (factor * resol) + bias ;
  double newPhi = proj.Phi();
  if(newUpar * (proj*bosonT) < 0 ){
  	/*
  	std::cout<< "new upar negatove !!, bosonT*proj is = " << proj*bosonT <<std::endl;
	std::cout<< "new upar negatove resol =  = " << resol <<std::endl;
	std::cout<< "new upar negatove factor =  = " << factor <<std::endl;
	std::cout<< "new upar   = " << newUpar <<std::endl;
	*/
	newPhi = proj.Phi() - TMath::Pi();
	
	}
  proj.SetMagPhi( fabs(newUpar), newPhi );
  
  TVector2 bosonperp = TVector2( trueboson.Px(), trueboson.Py() );
  bosonperp = bosonperp.Rotate(TMath::Pi()/2.);
  bosonperp /= bosonperp.Mod();
  TVector2 projPerp = upfoT.Proj(bosonperp);
  //eq.6 of the W mass paper arXiV:1701.07240
  projPerp.SetMagPhi( projPerp.Mod()*resol, projPerp.Phi() );
   
  u.SetPx( (proj+projPerp).Px() );
  u.SetPy( (proj+projPerp).Py() );
  
  return;
}

//recoilCalibTool->applySETrew( pTV, SET )// extra function

void RecoilCalibration::getBinResolution(TLorentzVector trueboson, double sumet, int& bin) {
  if(!altresol){ // Find the pT bin
  if(h2_resol==NULL){
    std::cout<<"no function resol_corr found ! " << std::endl;
    exit(10); 
    }
  int binx=h2_resol->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  if(binx > h2_resol->GetNbinsX() ){
    binx=h2_resol->GetNbinsX();
    }
  bin = binx;
  }
  else{
    if(resol_corr_1d.size() ==0){
    std::cout<<"no function resol_corr found ! " << std::endl;
    exit(10); 
    }
    int histnumber = ((int)(sumet/GeV)) / binSize;
    if((unsigned)histnumber >= resol_corr_1d.size())
      histnumber=resol_corr_1d.size()-1;
    if(histnumber <0 )
      histnumber=0;
    bin=0;
    for(unsigned int i=0; i< (unsigned)histnumber;i++)
      bin += resol_corr_1d[i]->GetNbinsX();
    if(resol_corr_1d[histnumber]->GetXaxis()->GetXmax()< trueboson.Pt()/GeV)
      bin += resol_corr_1d[histnumber]->GetNbinsX();
    else
      bin += resol_corr_1d[histnumber]->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  }
  return;
}
void RecoilCalibration::getBinResponse(TLorentzVector trueboson, double sumet, int& bin) {
    if(p2_upar_data==NULL){
      std::cout<<"no histo p2_upar_data found ! " << std::endl;
      exit(10); 
      }
  int binx=p2_upar_data->GetXaxis()->FindBin(sumet/GeV);
  if(binx > p2_upar_data->GetNbinsX() )
    binx=p2_upar_data->GetNbinsX();
  bin = binx;
  return;
}


void RecoilCalibration::getNbinsResolution(int& nbins) {
  if(!altresol){
    if(h2_resol==NULL){
      std::cout<<"no function resol_corr found ! " << std::endl;
      exit(10); 
    }
    //Careful : For 2D histograms we now use a smooth function in each pT bin. Therefore nbins retruned here is
    // the number of pT bins ONLY
    nbins =h2_resol->GetNbinsX();
  }
  else{    
    if(resol_corr_1d.size() ==0){
      std::cout<<"no function resol_corr found ! " << std::endl;
      exit(10); 
    }
    nbins=0;
    for(unsigned int i=0; i< resol_corr_1d.size();i++)
      nbins+=resol_corr_1d[i]->GetNbinsX();
  }
  return;
}

void RecoilCalibration::getNbinsResponse(int& nbins) {
  if(p2_upar_data==NULL){
    std::cout<<"no histo p2_upar_data found ! " << std::endl;
    exit(10); 
  }
  //Careful : For 2D histograms we now use a smooth function in each pT bin. Therefore nbins retruned here is
  // the number of pT bins ONLY
  nbins =p2_upar_data->GetNbinsX();
  return;
}


//
//Weights for systematic uncertianties
//
//	
//

void RecoilCalibration::getUparWeight(TLorentzVector u, TLorentzVector trueboson, double sumet, float& weight, RecoilCalibration::SysVar var) {

  if(var != RESPONSE_STAT0_UP   && var != RESPONSE_STAT0_DOWN && 
     var != RESPONSE_STAT1_UP   && var != RESPONSE_STAT1_DOWN && 
     var != RESOLUTION_STAT0_UP && var != RESOLUTION_STAT0_DOWN && 
     var != RESOLUTION_STAT1_UP && var != RESOLUTION_STAT1_DOWN && 
     var !=RESOLUTION_SYS_UP    && var != RESOLUTION_SYS_DOWN) {
    if(m_DEBUG) {
      std::cout << "WARNING : wrong uncertainty variation : " << toString(var) << " input to function " << __FUNCTION__ <<  std::endl;
      std::cout << "WARNING : returning weight = 1 " <<  std::endl;
    }
    weight = 1.; 
    return;
  }
  
  if( var == RESOLUTION_SYS_UP || var ==RESOLUTION_SYS_DOWN ) {
    if(m_DEBUG) {
      std::cout << "WARNING : variations sys_up and sys_down not yet implemented " << __FUNCTION__ <<  std::endl;
      std::cout << "WARNING : returning weight = 1 " <<  std::endl;
    }
    weight = 1.; 
    return;
  }
  
  
  if(p2_upar_data==NULL) {
    std::cout<<"no upar_data found " << std::endl;
    exit(10); 
  }
  if(h2_resol_binned==NULL) {
    std::cout<<"no resol_binned found " << std::endl;
    exit(10); 
  }
  if(h2_resol_data==NULL) {
    std::cout<<"no resol_data found " << std::endl;
    exit(10); 
  }
  if(h2_bias_data==NULL) {
    std::cout<<"no bias_data found " << std::endl;
    exit(10); 
  }
  
  //get upar_data and uncertainty
  int binx=p2_upar_data->GetXaxis()->FindBin(sumet/GeV);
  if(binx > p2_upar_data->GetNbinsX() )
    binx=p2_upar_data->GetNbinsX();
  int biny=p2_upar_data->GetYaxis()->FindBin(trueboson.Pt()/GeV);
  if(biny > p2_upar_data->GetNbinsY() )
    biny=p2_upar_data->GetNbinsY();
  double upar_data=p2_upar_data->GetBinContent(binx, biny);
  double unc = 0.;
  if(var == RESPONSE_STAT0_UP)
    unc = p2_upar_data_stat0_up->GetBinContent(binx, biny) - upar_data ;
  if(var == RESPONSE_STAT0_DOWN)
    unc = p2_upar_data_stat0_down->GetBinContent(binx, biny) - upar_data ;
  if(var == RESPONSE_STAT1_UP)
    unc = p2_upar_data_stat1_up->GetBinContent(binx, biny) - upar_data ;
  if(var == RESPONSE_STAT1_DOWN)
    unc = p2_upar_data_stat1_down->GetBinContent(binx, biny) - upar_data ;

  //sigma_data and systematic
  binx=h2_resol_data->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  if( binx > h2_resol_data->GetNbinsX() )
    binx=h2_resol_data->GetNbinsX();
  biny=h2_resol_data->GetYaxis()->FindBin(sumet/GeV);
  if(biny > h2_resol_data->GetNbinsY() )
    biny=h2_resol_data->GetNbinsY();
  double sigma_data = h2_resol_data->GetBinContent(binx, biny);
  double sigma_sys = sigma_data;
  if( var == RESOLUTION_STAT0_UP )
    sigma_sys = h2_resol_data_var0up->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT0_DOWN )
    sigma_sys = h2_resol_data_var0down->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT1_UP )
    sigma_sys = h2_resol_data_var1up->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT1_DOWN )
    sigma_sys = h2_resol_data_var1down->GetBinContent(binx, biny);
  if(var == RESOLUTION_SYS_UP || var == RESOLUTION_SYS_DOWN ){
    //get resol correction , just for systematic variation
    binx=h2_resol->GetXaxis()->FindBin(trueboson.Pt()/GeV);
    if(binx > h2_resol->GetNbinsX() )
      binx=h2_resol->GetNbinsX();
    biny=h2_resol->GetYaxis()->FindBin(sumet/GeV);
    if(biny > h2_resol->GetNbinsY() )
      biny=h2_resol->GetNbinsY();
    double resol=h2_resol->GetBinContent(binx, biny);
    binx=h2_resol_binned->GetXaxis()->FindBin(trueboson.Pt()/GeV);
    if(binx > h2_resol_binned->GetNbinsX() )
      binx=h2_resol_binned->GetNbinsX();
    biny=h2_resol_binned->GetYaxis()->FindBin(sumet/GeV);
    if(biny > h2_resol_binned->GetNbinsY() )
      biny=h2_resol_binned->GetNbinsY();
    double resol_binned = h2_resol_binned->GetBinContent(binx, biny);
    double variation = resol_binned-resol;
    if(var== RESOLUTION_SYS_UP)
      resol += variation;
    else
      resol -= variation;
    }
  


  //bias_data
  binx=h2_bias_data->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  if( binx > h2_bias_data->GetNbinsX() )
    binx=h2_bias_data->GetNbinsX();
  biny=h2_bias_data->GetYaxis()->FindBin(sumet/GeV);
  if(biny > h2_bias_data->GetNbinsY() )
    biny=h2_bias_data->GetNbinsY();
  double bias_data =  h2_bias_data->GetBinContent(binx, biny);
  double bias_sys =  bias_data + unc ;

  //calculate upar
  TVector2 tboson = TVector2( trueboson.Px(), trueboson.Py() );   
  TVector2 uT = TVector2( u.Px(), u.Py() );   
  double upar = (uT * tboson)/tboson.Mod();

  //  std::cout << upar << " " << bias_data << " " << bias_sys << " " << sigma_data << " " << sigma_sys << std::endl;

  //gaussian weights
  double den = TMath::Gaus(upar/1000., bias_data, sigma_data);
  double num = TMath::Gaus(upar/1000., bias_sys, sigma_sys);
  weight = num / den ;
  return ;
}

void RecoilCalibration::getUperpWeight(TLorentzVector u, TLorentzVector trueboson, double sumet, float& weight, RecoilCalibration::SysVar var) {

  if( var != RESOLUTION_STAT0_UP && var != RESOLUTION_STAT0_DOWN && 
      var != RESOLUTION_STAT1_UP && var != RESOLUTION_STAT1_DOWN && 
      var != RESOLUTION_SYS_UP   && var != RESOLUTION_SYS_DOWN) {
    if(m_DEBUG) {
      std::cout << "WARNING : wrong uncertainty variation : " << toString(var) << " input to function " << __FUNCTION__ <<  std::endl;
      std::cout << "WARNING : returning weight = 1 " <<  std::endl;
    }
    weight = 1.; 
    return;
  }

  if( var == RESOLUTION_SYS_UP || var == RESOLUTION_SYS_DOWN ) {
    if(m_DEBUG) {
      std::cout << "WARNING : variations sys_up and sys_down not yet implemented " << __FUNCTION__ <<  std::endl;
      std::cout << "WARNING : returning weight = 1 " <<  std::endl;
    }
    weight = 1.; 
    return;
  }

  if(h2_resol_data==NULL) {
    std::cout<<"no resol_data found " << std::endl;
    exit(10); 
  }

  //sigma_data and systematic
  int binx=h2_resol_data->GetXaxis()->FindBin(trueboson.Pt()/GeV);
  if( binx > h2_resol_data->GetNbinsX() )
    binx=h2_resol_data->GetNbinsX();
  int biny=h2_resol_data->GetYaxis()->FindBin(sumet/GeV);
  if(biny > h2_resol_data->GetNbinsY() )
    biny=h2_resol_data->GetNbinsY();
  double sigma_data = h2_resol_data->GetBinContent(binx, biny);
  double sigma_sys = sigma_data;
  if( var == RESOLUTION_STAT0_UP )
    sigma_sys = h2_resol_data_var0up->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT0_DOWN )
    sigma_sys = h2_resol_data_var0down->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT1_UP )
    sigma_sys = h2_resol_data_var1up->GetBinContent(binx, biny);
  if( var == RESOLUTION_STAT1_DOWN )
    sigma_sys = h2_resol_data_var1down->GetBinContent(binx, biny);
  if(var == RESOLUTION_SYS_UP || var == RESOLUTION_SYS_DOWN ){
    //get resol correction , just for systematic variation
    binx=h2_resol->GetXaxis()->FindBin(trueboson.Pt()/GeV);
    if(binx > h2_resol->GetNbinsX() )
      binx=h2_resol->GetNbinsX();
    biny=h2_resol->GetYaxis()->FindBin(sumet/GeV);
    if(biny > h2_resol->GetNbinsY() )
      biny=h2_resol->GetNbinsY();
    double resol=h2_resol->GetBinContent(binx, biny);
    binx=h2_resol_binned->GetXaxis()->FindBin(trueboson.Pt()/GeV);
    if(binx > h2_resol_binned->GetNbinsX() )
      binx=h2_resol_binned->GetNbinsX();
    biny=h2_resol_binned->GetYaxis()->FindBin(sumet/GeV);
    if(biny > h2_resol_binned->GetNbinsY() )
      biny=h2_resol_binned->GetNbinsY();
    double resol_binned = h2_resol_binned->GetBinContent(binx, biny);
    double variation = resol_binned-resol;
    if(var== RESOLUTION_SYS_UP)
      resol += variation;
    else
      resol -= variation;
    }
  

  //calculate uperp
  TVector2 tboson = TVector2( trueboson.Px(), trueboson.Py() );  
  TVector2 tbosonperp = tboson.Rotate(TMath::Pi()/2.); 
  TVector2 uT = TVector2( u.Px(), u.Py() );   
  double uperp = (uT * tbosonperp)/tbosonperp.Mod();

  //gaussian weights
  double den = TMath::Gaus(uperp/1000., 0, sigma_data);
  double num = TMath::Gaus(uperp/1000., 0, sigma_sys);
  weight = num / den ;
  
  if(weight > 100.){ //DEBUG very high weights
    std::cout << "---------------------" << std::endl;
    std::cout << "numerator = "<< num << std::endl;
    std::cout << "denominator = "<< den << std::endl;
    std::cout << "sigma_sys = "<< sigma_sys << std::endl;
    std::cout << "sigma_data = "<< sigma_data << std::endl;
    std::cout << "uperp = "<< uperp/1000. << std::endl;
    std::cout << "set = "<< sumet/GeV << std::endl;
    std::cout << "pT = "<< trueboson.Pt()/GeV << std::endl;
    std::cout << "---------------------" << std::endl;
  }
  
  return ;
}



void RecoilCalibration::getbinc(float valx, float valy, TH2* h, float& c){
//
//  valx and valy in GeV!
//
  if(h==NULL){
      std::cout<<"RECOILCALIBRATION : no histogram  found ! " << std::endl;
      std::cout<< __FUNCTION__ << ", " << __LINE__ << std::endl;
      exit(10); 
      }
  int binx=h->GetXaxis()->FindBin(valx);
  if(binx > h->GetNbinsX() ){
    //std::cout<< " Warning : value of valx off limits : " << valx << std::endl;
    //std::cout<< " Using last bin" << std::endl;
    binx=h->GetNbinsX();
    }
  int biny=h->GetYaxis()->FindBin(valy);
  if(biny > h->GetNbinsY() ){
    //std::cout<< " Warning : value of valy off limits : " << valy << std::endl;
    //std::cout<< " Using last bin" << std::endl;
    biny=h->GetNbinsY();
    }
  c = h->GetBinContent(binx, biny) ;
  return;
}




void RecoilCalibration::getbinc(float valx, TH1* h, float& c, bool freeze){
//
//  valx  in GeV!
//
  if(h==NULL){
      std::cout<<"RECOILCALIBRATION : no histogram  found ! " << std::endl;
      std::cout<< __FUNCTION__ << ", " << __LINE__ << std::endl;
      exit(10); 
      }
  int binx=h->GetXaxis()->FindBin(valx);
  if(binx > h->GetNbinsX()&& freeze)
    binx=h->GetNbinsX();
  else if(binx > h->GetNbinsX()){ // carfeul to use this with weights only
    c = 1.;
    return;
  }
  c = h->GetBinContent(binx) ;
  return;
}




void RecoilCalibration::finalize() {
  resol_corr_1d.clear();
  calibfile->Close();
  std::cout<<"**** Finalizing Hadronic Recoil Calibration ****"<<std::endl;
  
}


RecoilCalibration::SysVar RecoilCalibration::toEnum(std::string mode) {
  
  if(mode=="NOMINAL")                 return NOMINAL;
  if(mode=="RESOLUTION_STAT0_UP")     return RESOLUTION_STAT0_UP;
  if(mode=="RESOLUTION_STAT0_DOWN")   return RESOLUTION_STAT0_DOWN; 
  if(mode=="RESOLUTION_STAT1_UP")     return RESOLUTION_STAT1_UP;
  if(mode=="RESOLUTION_STAT1_DOWN")   return RESOLUTION_STAT1_DOWN;
  if(mode=="RESOLUTION_SYS_UP")       return RESOLUTION_SYS_UP;
  if(mode=="RESOLUTION_SYS_DOWN")     return RESOLUTION_SYS_DOWN;
  if(mode=="RESOLUTION_EXTSYS_UP")    return RESOLUTION_EXTSYS_UP;
  if(mode=="RESOLUTION_EXTSYS_DOWN")  return RESOLUTION_EXTSYS_DOWN;
  if(mode=="RESPONSE_STAT0_UP")       return RESPONSE_STAT0_UP;
  if(mode=="RESPONSE_STAT0_DOWN")     return RESPONSE_STAT0_DOWN;
  if(mode=="RESPONSE_STAT1_UP")       return RESPONSE_STAT1_UP;
  if(mode=="RESPONSE_STAT1_DOWN")     return RESPONSE_STAT1_DOWN;
  if(mode=="RESPONSE_SYS_UP")         return RESPONSE_SYS_UP;
  if(mode=="RESPONSE_SYS_DOWN")       return RESPONSE_SYS_DOWN;
  if(mode=="RESPONSE_EXTSYS_UP")      return RESPONSE_EXTSYS_UP;
  if(mode=="RESPONSE_EXTSYS_DOWN")    return RESPONSE_EXTSYS_DOWN;
  if(mode=="SET_SYS")                 return SET_SYS;
  if(mode=="HADRONISATION")           return HADRONISATION;
  return Unknown;

}


std::string RecoilCalibration::toString(RecoilCalibration::SysVar var) {
  
  if(var==NOMINAL)                    return "NOMINAL";
  if(var==RESOLUTION_STAT0_UP)        return "RESOLUTION_STAT0_UP";
  if(var==RESOLUTION_STAT0_DOWN)      return "RESOLUTION_STAT0_DOWN"; 
  if(var==RESOLUTION_STAT1_UP)        return "RESOLUTION_STAT1_UP";
  if(var==RESOLUTION_STAT1_DOWN)      return "RESOLUTION_STAT1_DOWN";
  if(var==RESOLUTION_SYS_UP)          return "RESOLUTION_SYS_UP";
  if(var==RESOLUTION_SYS_DOWN)        return "RESOLUTION_SYS_DOWN";
  if(var==RESOLUTION_EXTSYS_UP)       return "RESOLUTION_EXTSYS_UP";
  if(var==RESOLUTION_EXTSYS_DOWN)     return "RESOLUTION_EXTSYS_DOWN";
  if(var==RESPONSE_STAT0_UP)          return "RESPONSE_STAT0_UP";
  if(var==RESPONSE_STAT0_DOWN)        return "RESPONSE_STAT0_DOWN";
  if(var==RESPONSE_STAT1_UP)          return "RESPONSE_STAT1_UP";
  if(var==RESPONSE_STAT1_DOWN)        return "RESPONSE_STAT1_DOWN";
  if(var==RESPONSE_SYS_UP)            return "RESPONSE_SYS_UP";
  if(var==RESPONSE_SYS_DOWN)          return "RESPONSE_SYS_DOWN";
  if(var==RESPONSE_EXTSYS_UP)         return "RESPONSE_EXTSYS_UP";
  if(var==RESPONSE_EXTSYS_DOWN)       return "RESPONSE_EXTSYS_DOWN";
  if(var==SET_SYS)                    return "SET_SYS";
  if(var==HADRONISATION)              return "HADRONISATION";
  return "Unknown";

}


#endif
