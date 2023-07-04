#ifndef GENERATORSYSRC_H
#define GENERATORSYSRC_H

#include <TH2.h>
#include <TVector2.h>
#include <TF1.h>
#include <TProfile2D.h>
#include <TFile.h>

#include "TLorentzVector.h"

#include <string>
#include <vector>

/*
//
//
//	This function is meant to apply the calibration to the recoil for W and Z events 
//	- getSETWeight gets the weight for SumET reweighting
//	- getCalibratedRecoil modifies the input recoil 4-vector by applying the in-situ : ux, uy, resolution, response corrections
//	- no weight for W+/W- should be applied at the moment, just the in-situ . For the Z the weight can/should be applied
//	- !!!!ONLY SET-uT (= SumETUE) should be used here !!! NOT SET
//	- !!!! use MeV input values, no GeV here !!!
//
//
*/

class GeneratorSysRC {

 public:

  GeneratorSysRC();
  virtual ~GeneratorSysRC();

  virtual void  initialize(TString calibFile, bool debug = false);
  virtual void  getCalibratedRecoil(TLorentzVector trueboson, TLorentzVector& u);
  virtual void  getWeight (double truebosonPt, float& weight); 
  virtual void  finalize();
  
 private: 

  TString m_chan;
  bool m_DEBUG;
  void applyPtReweighting(double ptv, float& weight); // last bool is to switch on/off the additional 1D pT-reweighting
  
  //void applyUX(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var);
  //void applyUY(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var);
  
  void applyResponseAndResolCorr(TLorentzVector trueboson, TLorentzVector& u);
  
  void getbinc(float valx, TH1* h, float& c, bool freeze=true);
  void getfuncval(float valx, TF1* h, float& c, bool freeze=true);
  
  double GeV = 1000.;
  TFile *calibfile;
  
  //TProfile *hux, *huy;
  
  TF1 *f_resol_corr, *f_resol_corr_bias; //histo for resolution correction
  
  //TF1 *fux, *fuy; //uX, uY corrections
  
  TF1* f_bias_diff, *f_upar;

  //pT_truth reweighting (is this really needed ?)
  TH1D *h_pt_1d;
}; 

#endif //> !GENERATORSYSRC_H
