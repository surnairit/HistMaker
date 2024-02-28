#ifndef GENERATORSYSRC_H
#define GENERATORSYSRC_H

#include <TF1.h>
#include <TFile.h>
#include <TH2.h>
#include <TProfile2D.h>
#include <TVector2.h>

#include <string>
#include <vector>

#include "TLorentzVector.h"

/*
//
//
//	This function is meant to apply the calibration to the recoil for W and
Z events
//	- getSETWeight gets the weight for SumET reweighting
//	- getCalibratedRecoil modifies the input recoil 4-vector by applying the
in-situ : ux, uy, resolution, response corrections
//	- no weight for W+/W- should be applied at the moment, just the in-situ
. For the Z the weight can/should be applied
//	- !!!!ONLY SET-uT (= SumETUE) should be used here !!! NOT SET
//	- !!!! use MeV input values, no GeV here !!!
//
//
*/

class GeneratorSysRC {

   public:
    enum Proc { Z, WPLUS, WMINUS };
    enum Generator { Unknown, POWHEGHERWIG7, SHERPA };
    static Generator toEnum(std::string mode);
    static std::string toString(GeneratorSysRC::Generator gen);
    static std::string toString(GeneratorSysRC::Proc p);
    GeneratorSysRC(Generator gen);
    virtual ~GeneratorSysRC();

    virtual void initialize(TString calibFile, TString abFile, Proc p,
                            bool doAfterBurner, bool debug = false);
    virtual void getCalibratedRecoil(TLorentzVector trueboson,
                                     TLorentzVector& u);
    virtual void applyTailAfterburner(TLorentzVector trueboson,
                                      TLorentzVector& u);
    virtual void getWeight(double setue, double truebosonPt, float& weight);
    virtual void finalize();

   private:
    TString m_chan;
    Generator m_gen;
    bool m_DEBUG;
    bool m_binned;
    bool m_doAfterBurner;
    void applyPtReweighting(double ptv,
                            float& weight);  // last bool is to switch on/off
                                             // the additional 1D pT-reweighting
    void apply2DReweighting(double setue, double ptv, float& weight);

    // void applyUX(double sumet, TLorentzVector& u, RecoilCalibration::SysVar
    // var); void applyUY(double sumet, TLorentzVector& u,
    // RecoilCalibration::SysVar var);

    void applyResponseAndResolCorr(TLorentzVector trueboson, TLorentzVector& u);

    void getbinc(float valx, TH1* h, float& c, bool freeze = true);
    void getbinc(float valx, float valy, TH2* h, float& c);
    void getfuncval(float valx, TF1* h, float& c, bool freeze = true);

    double GeV = 1000.;
    TFile* calibfile;

    // TProfile *hux, *huy;

    TF1 *f_resol_corr, *f_resol_corr_bias;   // histo for resolution correction
    TH1D *h_resol_corr, *h_resol_corr_bias;  // histo for resolution correction

    // TF1 *fux, *fuy; //uX, uY corrections

    TF1 *f_bias_diff, *f_upar;
    TH1D* h_bias_diff;
    TProfile* h_upar;

    // pT_truth reweighting (is this really needed ?)
    TH1D* h_pt_1d;
    TH2D* h_set_pt_2d;

    // Raimund's afterburner to correct for tail effects in sherpa
    TFile* f_afterBurner;
    TF1 *fpar0, *fper0;
    TF1 *fpar, *fper;
    int kpar0 = 7, kper0 = 5;
    TH2D *HCorPer, *HCorPar;
};

#endif  //> !GENERATORSYSRC_H
