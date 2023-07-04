#ifndef SMEARINGTOOL_H
#define SMEARINGTOOL_H

#include <TH2.h>
#include <TH3.h>
#include <TFile.h>
#include "TLorentzVector.h"
#include "TRandom3.h"
#include "TString.h"
#include "TMath.h"

#include "DBGUtils.h"
#include "RecoilSmear.h"
#include "ResMuon.h"  
#include "ResElectron.h"
#include "LocalSF.h"

#include <string>
#include <vector>
#include <cmath>
#include <iostream>

class SmearingTool {
 public:
  SmearingTool(unsigned seed=0, TString mapPath="", double sqrts=13);
  virtual ~SmearingTool();
  mutable TRandom3  rand;
  mutable TRandom3  r;
  void setRandomSeed( unsigned seed=0 ) { rand.SetSeed(seed); }
  virtual void getPtVSmearing (TLorentzVector trueboson, TLorentzVector& smearedboson, int mode=0); 
  virtual void getElectronSmearing(TLorentzVector trueelectron, TLorentzVector& smearedelectron, int mode=0); 
  virtual void getMuonSmearing(TLorentzVector truemuon, TLorentzVector& smearedmuon, float& offlineWeight, float& triggerWeight, int mode=0); 
  ResMuon* m_resMuon; 
  ResElectron* m_resElectron;
  RecoilSmear* m_RecoilSmear; 
  LocalSF* m_LocalSF;
};
#endif //> !SMEARINGTOOL_H
