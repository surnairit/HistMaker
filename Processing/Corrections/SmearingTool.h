#ifndef SMEARINGTOOL_H
#define SMEARINGTOOL_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "LocalSF.h"
#include "RecoilDistributionWMassCombine_1GeV.h"
#include "RecoilSmear.h"
#include "ResElectron.h"
#include "ResMuon.h"
#include "TF1.h"
#include "TLorentzVector.h"
#include "TMath.h"
#include "TRandom3.h"
#include "TString.h"
#include "Utils/DBGUtils.h"

class SmearingTool {
   public:
    SmearingTool(unsigned seed = 0, TString mapPath = "", double sqrts = 13);
    virtual ~SmearingTool();
    mutable TRandom3 rand;
    mutable TRandom3 r;

    void Print();

    void setRandomSeed(unsigned seed = 0) {
        rand.SetSeed(seed + 567);
        r.SetSeed(seed + 213);
        m_d0smearing->setRandomSeed(seed + 654);
    }

    void setElResolScaling(double factor) { m_elResolScaling = factor; }
    void setMuResolScaling(double factor) { m_muResolScaling = factor; }
    void setUtResolScaling(double factor) { m_utResolScaling = factor; }

    virtual void getPtVSmearing(TLorentzVector trueboson,
                                TLorentzVector truelepton,
                                TLorentzVector& smearedboson, int mode = 0);
    virtual void getElectronSmearing(TLorentzVector trueelectron,
                                     TLorentzVector& smearedelectron,
                                     float& offlineWeight, float& triggerWeight,
                                     int mode = 0);
    virtual void getMuonSmearing(TLorentzVector truemuon,
                                 TLorentzVector& smearedmuon,
                                 float& offlineWeight, float& triggerWeight,
                                 int mode = 0);
    ResMuon* m_resMuon;
    ResElectron* m_resElectron;
    RecoilSmear* m_RecoilSmear;
    LocalSF* m_LocalSF;
    D0RecoilGenerator* m_d0smearing;
    TF1* m_leakdist;

    TString m_path;
    double m_elResolScaling = 1.;
    double m_muResolScaling = 1.;
    double m_utResolScaling = 1.;
};
#endif  //> !SMEARINGTOOL_H
