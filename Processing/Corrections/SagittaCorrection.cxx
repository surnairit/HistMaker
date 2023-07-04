#ifndef SAGITTACORRECTION_CXX
#define SAGITTACORRECTION_CXX

#include "SagittaCorrection.h"


SagittaCorrection::SagittaCorrection() {

}


SagittaCorrection::~SagittaCorrection() {

}


void SagittaCorrection::initialize(TString File) {
  
  m_file = TFile::Open(File);
  if(m_file==NULL){
    std::cout << "Sagitta correction file " << File << " not found!" << std::endl;
    exit(10); 
  }
  
  m_sagittaBias = (TH1D *)m_file->Get("sagitta_bias");
  if(m_file==NULL){
    std::cout << "Sagitta correction histogram not found!" << std::endl;
    exit(10); 
  }

  return;
  
}


void SagittaCorrection::finalize() {

  m_file->Close();
  return;

}


double SagittaCorrection::getSagittaBias(float eta) {
  
  return m_sagittaBias->GetBinContent(m_sagittaBias->FindBin(eta));
  
}


float SagittaCorrection::getSagittaCorrection(float pt, float eta, float charge) {

  float deltaS = m_sagittaBias->GetBinContent(m_sagittaBias->FindBin(eta)) / 1000000.;  // unit TeV-1 to MeV -1 
  
  return pt*(1.- deltaS * charge * pt);		

}


void SagittaCorrection::applySagittaCorrection(std::vector<float> * mu_pt, std::vector<float> * mu_eta, std::vector<float> * mu_charge,  std::vector<float> * mu_pt_corr) {
  
  float temp_pt;
  mu_pt_corr->clear();
  for(unsigned int i = 0; i < mu_pt->size(); i++)  {
    temp_pt = getSagittaCorrection((*mu_pt)[i], (*mu_eta)[i], (int)(*mu_charge)[i]);
    mu_pt_corr->push_back(temp_pt);
  }
  
  return;

}


#endif
