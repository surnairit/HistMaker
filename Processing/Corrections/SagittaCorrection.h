#ifndef SAGITTACORRECTION_H
#define SAGITTACORRECTION_H

#include <string>
#include <vector>
#include <cmath>
#include <iostream>

#include "TString.h"
#include "TMath.h"
#include <TH1.h>
#include <TFile.h>


class SagittaCorrection { 
 
 public: 
  
  SagittaCorrection();
  virtual ~SagittaCorrection();

  void  initialize(TString File);
  void  finalize();

  double getSagittaBias(float eta);
  float  getSagittaCorrection(float pt, float eta, float charge);
  void   applySagittaCorrection(std::vector<float> * mu_pt, std::vector<float> * mu_eta, std::vector<float> * mu_charge,  std::vector<float> * mu_pt_corr);

 private:

  TFile* m_file; 
  TH1D*  m_sagittaBias;
  
}; 

#endif
