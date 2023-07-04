// GeneratorSysRC includes
#ifndef GENERATORSYSRC_CXX
#define GENERATORSYSRC_CXX

#include "GeneratorSysRC.h"
#include <cmath>
#include <iostream>
#include <vector>

#include "TMath.h"

GeneratorSysRC::GeneratorSysRC()
{
}


GeneratorSysRC::~GeneratorSysRC() {}

void GeneratorSysRC::initialize(TString calibFile, bool debug){

  m_DEBUG = debug;

  std::cout<<"Initialising  GeneratorSysRC tool" << std::endl;
  std::cout<<"Using calibration file "<< calibFile  << std::endl;
  calibfile = TFile::Open(calibFile);
  if(calibfile==NULL){
    std::cout<<"no calibration file "<< calibFile << " found ! " << std::endl;
    exit(10); 
    }
  std::cout<<"getting histograms and TF1s" << std::endl;
  
  //				//
  //				//
  //	pT_truth_reweighting	//
  //				//
  
  h_pt_1d = (TH1D*) calibfile -> Get("pT_truth_reweighting");
  
  
  //			//
  //			//
  //	RESPONSE	//
  //			//
  
  f_bias_diff = (TF1*) calibfile -> Get("biasCorr");
  f_upar = (TF1*) calibfile -> Get("UparCorr");
  
  
  //			//
  //			//
  //	RESPONSE	//
  //			//
  

  f_resol_corr = (TF1*) calibfile -> Get("resolCorr");
  f_resol_corr_bias = (TF1*) calibfile -> Get("resolBiasCorr");
  
  std::cout<<"Completed GeneratorSysRC initialisation!" << std::endl;
  return;
}
void GeneratorSysRC::getCalibratedRecoil(TLorentzVector trueboson, TLorentzVector& u){
  //applyUX(sumet, u, var);
  //applyUY(sumet, u, var);

  applyResponseAndResolCorr(trueboson, u);
  return;
}

void GeneratorSysRC::getWeight(double truebosonPt, float& weight){
  applyPtReweighting(truebosonPt, weight);
}


void GeneratorSysRC::applyPtReweighting(double ptv, float& weight){
  //std::cout << histname << std::endl;
  weight =1.;
  GeneratorSysRC::getbinc( ptv/GeV, h_pt_1d, weight);//nominal weight
  if(weight < 1e-5)
    weight = 1.;//set lower limit to get reasonable weight
  else if(weight > 30 )
    weight = 1.;//set higher limit to get reasonable weight
  return;
}


/*
void GeneratorSysRC::applyUX(double sumet, TLorentzVector& u, GeneratorSysRC::SysVar var){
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


void GeneratorSysRC::applyUY(double sumet, TLorentzVector& u, GeneratorSysRC::SysVar var){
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
*/
void GeneratorSysRC::applyResponseAndResolCorr(TLorentzVector trueboson, TLorentzVector& u){

  if(f_resol_corr==NULL){
    std::cout<<"no calibration histogram resol_corr found ! " << std::endl;
    exit(10); 
    } 
   if(f_resol_corr_bias==NULL){
    std::cout<<"no calibration histogram resol_corr_bias found ! " << std::endl;
    exit(10); 
    }
 
   //get bias
  float bias=0.;
  GeneratorSysRC::getfuncval(trueboson.Pt()/GeV,  f_bias_diff, bias);  
  //get upar_data
  float upar_data=0.;
  GeneratorSysRC::getfuncval(trueboson.Pt()/GeV, f_upar, upar_data);

  
  //get resol
  float resol=1.;
  GeneratorSysRC::getfuncval(trueboson.Pt()/GeV, f_resol_corr, resol);
  float resol_bias=1.;
  GeneratorSysRC::getfuncval(trueboson.Pt()/GeV, f_resol_corr_bias, resol_bias);
    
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



void GeneratorSysRC::getbinc(float valx, TH1* h, float& c, bool freeze){
//
//  valx  in GeV!
//
  if(h==NULL){
      std::cout<<"GeneratorSysRC : no histogram  found ! " << std::endl;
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



void GeneratorSysRC::getfuncval(float valx, TF1* f, float& c, bool freeze){
//
//  valx  in GeV!
//
  if(f==NULL){
      std::cout<<"GeneratorSysRC : no function  found ! " << std::endl;
      std::cout<< __FUNCTION__ << ", " << __LINE__ << std::endl;
      exit(10); 
      }
  double x1, x2;
  f->GetRange(x1, x2);
  if(valx > x2 && freeze){
    c = f->Eval(x2);
    return;
    }
  else if(valx > x2){ // carfeul to use this with weights only
    c = 1.;
    return;
  }
  //general case
  c = f->Eval(valx) ;
  return;
}



void GeneratorSysRC::finalize() {
  calibfile->Close();
  std::cout<<"**** Finalizing Generator Systematic Recoil Calibration ****"<<std::endl;
  
}



#endif
