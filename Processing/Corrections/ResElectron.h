#ifndef RESELECTRON_H
#define RESELECTRON_H

#include <TH2.h>
#include <TH3.h>
#include <TFile.h>
#include <iostream>
#include <fstream>
#include "TLorentzVector.h"
#include <string>
#include <vector>
#include <map>
using namespace std;

class ResElectron {
 public:
  ResElectron();
  virtual ~ResElectron();
  virtual void getElectronResolution(TLorentzVector truth_electron , double& expE_res);
  virtual void initialize(TString name);
  TH1F* m_hSampling; 
  TH1F* m_hNoise;
  TH1F* m_hConst; 
  const TArrayD* m_etaBins;
};

#endif //> !RESELECTRON_H
