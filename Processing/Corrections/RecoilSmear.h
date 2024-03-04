#ifndef RECOILSMEAR_H
#define RECOILSMEAR_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>
#include <TRandom.h>

#include <string>
#include <vector>

#include "TLorentzVector.h"

class RecoilSmear {
   public:
    RecoilSmear();
    virtual ~RecoilSmear();
    TString RecoilFile;
    virtual void getRecoilCorr(TLorentzVector truth_boson, double& exp_res,
                               double& exp_scale);
    virtual void getRecoilCorr2D(TLorentzVector truth_boson, double& exp_resPar,
                                 double& exp_resPerp, double& exp_scale);
    TFile* infile;
    TH1F* histo_bias;
    TH1F* histo_res;
    TH1F* histo_resPar;
    TH1F* histo_resPerp;
    virtual void finalize();
    virtual void initialize(TString Name, double sqrts);
};

#endif  //> !RECOILSMEAR_H
