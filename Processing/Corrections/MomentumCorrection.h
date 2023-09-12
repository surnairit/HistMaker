#ifndef MOMENTUMCORRECTION_H
#define MOMENTUMCORRECTION_H

#include <string>
#include <vector>
#include <cmath>
#include <iostream>

#include "TString.h"
#include "TMath.h"
#include <TH1.h>
#include <TFile.h>
#include <TRandom3.h>
#include <TH2F.h>


class MomentumCorrection { 
 
 public: 
  
  // the calibration factors alpha are either defined as Edata = (1+alpha) * Emc, or Edata = alpha * Emc. Scale corrections are applied accordingly. 
  // Resolution corrections  and all systematic variations are always applied on MC
  enum ScaleCorrectionType { 
    DataRel,    // Edata -> Edata / (1+alpha)
    DataAbs,    // Edata -> Edata / alpha
    MCRel,      // Emc   -> Emc * (1+alpha)
    MCAbs       // Emc   -> Emc * alpha
  };
  
  // allow for various resolution corrections.
  enum ResolutionCorrectionType { 
    Calo,
    Tracker
  };

  // variations
  enum VariationType { 
    Nominal,
    scaleUp, scaleDown,
    shiftUp, shiftDown,
    aUp, aDown,
    bUp, bDown,
    cUp, cDown,
    s0Up, s0Down,
    s1Up, s1Down,
    s2Up, s2Down,
    None
  };
  
  static VariationType toEnum(std::string mode);
  static std::string toString(MomentumCorrection::VariationType var);

  MomentumCorrection();
  virtual ~MomentumCorrection();

  void  initialize(std::string file, ScaleCorrectionType stype, ResolutionCorrectionType rtype, bool isMC);
  void  finalize();
  
  double getScale(double eta, VariationType var=Nominal, int binsyst=-1);
  double getShift(double eta, VariationType var=Nominal, int binsyst=-1);
  double getScaleCorrection(double pt, double eta, VariationType var=Nominal, int binsyst=-1);

  double getResolution(double pt, double eta, VariationType var=Nominal, int binsyst=-1);
  double getResolutionCorrection(double pt, double eta, VariationType var=Nominal, int binsyst=-1, int seed=-1);

  double getSystVariationWeight(double pt, double eta, VariationType var=Nominal, int binsyst=-1);

  void setSeed(int seed) { m_random->SetSeed(seed); }

  int getAlphaNbins() { return m_alphaNbins; }
  int getShiftNbins() { return m_shiftNbins; }
  int getACaloNbins() { return m_aCaloNbins; }
  int getBCaloNbins() { return m_bCaloNbins; }
  int getCCaloNbins() { return m_cCaloNbins; }
  int getS0TrkNbins() { return m_s0TrkNbins; }
  int getS1TrkNbins() { return m_s1TrkNbins; }
  int getS2TrkNbins() { return m_s2TrkNbins; }

  int getAlphaBin(double eta);
  int getCCaloBin(double eta);

  double MuonCor(std::string file,double pt, double eta, double phi, VariationType var=Nominal,  int binsyst=-1); //*****************

  
 private:

  TFile* m_file; 
  TFile* m_file2;


  TH1D*  m_alpha; int m_alphaNbins=-1;
  TH1D*  m_shift; int m_shiftNbins=-1;

  TH1D*  m_aCalo; int m_aCaloNbins=-1;
  TH1D*  m_bCalo; int m_bCaloNbins=-1;
  TH1D*  m_cCalo; int m_cCaloNbins=-1;

  TH1D*  m_s0Trk; int m_s0TrkNbins=-1;
  TH1D*  m_s1Trk; int m_s1TrkNbins=-1;
  TH1D*  m_s2Trk; int m_s2TrkNbins=-1;

  TH2F*  m_alpha2; int m_alphaNbins2=-1;  //***************
  TH2F*  m_shift2; int m_shiftNbins2=-1;  //**************

  TH2F*  m_aCalo2; int m_aCaloNbins2=-1;  //*************
  TH2F*  m_bCalo2; int m_bCaloNbins2=-1;  //************
  TH2F*  m_cCalo2; int m_cCaloNbins2=-1;  //***************

  TH2F*  m_s0Trk2; int m_s0TrkNbins2=-1;  //****************
  TH2F*  m_s1Trk2; int m_s1TrkNbins2=-1;  //****************
  TH2F*  m_s2Trk2; int m_s2TrkNbins2=-1;  //***************



  ScaleCorrectionType m_scaleType;
  ResolutionCorrectionType m_resolType;

  TRandom3* m_random;
  double    m_rn;

  bool m_isMC;

}; 

#endif
