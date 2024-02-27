#ifndef RESELECTRON_H
#define RESELECTRON_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>

#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "TLorentzVector.h"
using namespace std;

class ResElectron {
   public:
    ResElectron();
    virtual ~ResElectron();
    virtual void getElectronResolution(TLorentzVector truth_electron,
                                       double& expE_res);
    virtual void initialize(TString name);
    TH1F* m_hSampling;
    TH1F* m_hNoise;
    TH1F* m_hConst;
    const TArrayD* m_etaBins;
};

#endif  //> !RESELECTRON_H
