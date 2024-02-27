// GeneratorSysRC includes
#ifndef GENERATORSYSRC_CXX
#define GENERATORSYSRC_CXX

#include "GeneratorSysRC.h"

#include <cmath>
#include <iostream>
#include <vector>

#include "TMath.h"

GeneratorSysRC::GeneratorSysRC(Generator gen) {
    m_gen = gen;
}

GeneratorSysRC::~GeneratorSysRC() {}

void GeneratorSysRC::initialize(TString calibFile, TString abFile, Proc p,
                                bool doAfterBurner, bool debug) {

    m_DEBUG = debug;
    m_doAfterBurner = doAfterBurner;
    m_binned = true;
    std::cout << "***********************************" << std::endl;
    std::cout << std::endl;
    std::cout << "Initialising  GeneratorSysRC tool**" << std::endl;
    std::cout << "Using calibration file : " << calibFile << std::endl;
    calibfile = TFile::Open(calibFile);
    if (calibfile == NULL) {
        std::cout << "no calibration file " << calibFile << " found ! "
                  << std::endl;
        exit(10);
    }
    std::cout << "getting histograms and TF1s" << std::endl;

    //				//
    //				//
    //	pT_truth_reweighting	//
    //				//
    std::string dircal = (toString(m_gen) + "/" + toString(p));

    std::cout << "Using calibration directory  : " << dircal << std::endl;

    // in principle useless
    h_pt_1d = (TH1D*)calibfile->Get((dircal + "/pT_truth_reweighting").c_str());

    //				//
    //				//
    //	SET vs pT_truth_reweighting	//
    //				//

    h_set_pt_2d =
        (TH2D*)calibfile->Get((dircal + "/pttruth_setue_2Drew").c_str());
    if (h_set_pt_2d == NULL) {
        std::cout << " missing pttruth_setue_2Drew input" << std::endl;
        exit(33);
    }

    //			//
    //			//
    //	RESPONSE	//
    //			//

    f_bias_diff = (TF1*)calibfile->Get((dircal + "/biasCorr").c_str());
    f_upar = (TF1*)calibfile->Get((dircal + "/UparCorr").c_str());
    h_bias_diff = (TH1D*)calibfile->Get((dircal + "/hbias").c_str());
    h_upar = (TProfile*)calibfile->Get((dircal + "/UparCorr_binned").c_str());
    if (f_bias_diff == NULL || f_upar == NULL || h_bias_diff == NULL ||
        h_upar == NULL) {
        std::cout << " missing response input" << std::endl;
        exit(33);
    }

    //			//
    //			//
    //	RESOLUTION	//
    //			//

    f_resol_corr = (TF1*)calibfile->Get((dircal + "/resolCorr").c_str());
    f_resol_corr_bias =
        (TF1*)calibfile->Get((dircal + "/resolBiasCorr").c_str());
    h_resol_corr =
        (TH1D*)calibfile->Get((dircal + "/resolCorr_binned").c_str());
    h_resol_corr_bias =
        (TH1D*)calibfile->Get((dircal + "/resolBiasCorr_binned").c_str());
    if (f_resol_corr == NULL || f_resol_corr_bias == NULL ||
        h_resol_corr == NULL || h_resol_corr_bias == NULL) {
        std::cout << " missing resolution input" << std::endl;
        exit(33);
    }

    // Afterburner
    //
    //
    if (m_doAfterBurner) {
        fpar0 = new TF1("fpar",
                        "([2]+[3]*x+[4]*x*x)  + "
                        "[5]*[0]/[1]*log(1+exp([1]*(x/[0]-1)))+[6]*[0]/"
                        "[1]*log(1+exp([1]*(-1.*x/[0]-1)))",
                        -50e3, 50e3);
        fper0 = new TF1("fper",
                        "[2]*x  + "
                        "[3]*[0]/[1]*log(1+exp([1]*(x/[0]-1)))-[3]*[0]/"
                        "[1]*log(1+exp([1]*(-1.*x/[0]-1)))",
                        -50e3, 50e3);
        if (m_gen == SHERPA) {
            std::cout << "Trying out Raimund's afterburner for non gaussian "
                         "tails in the recoil (Sherpa only ATM)"
                      << std::endl;
            f_afterBurner = TFile::Open(abFile);
            if (f_afterBurner == NULL) {
                std::cout << "no calibration file " << abFile << " found ! "
                          << std::endl;
                exit(10);
            }

            fpar = (TF1*)f_afterBurner->Get("fpar");
            fper = (TF1*)f_afterBurner->Get("fper");

            HCorPer = (TH2D*)f_afterBurner->Get("HCorPer");
            HCorPar = (TH2D*)f_afterBurner->Get("HCorPar");
            kpar0 = HCorPar->GetNbinsY() + 1;
            kper0 = HCorPer->GetNbinsY() + 1;
        }
    }

    std::cout << "Completed GeneratorSysRC initialisation!" << std::endl;
    std::cout << "***********************************" << std::endl;
    std::cout << std::endl;

    return;
}
void GeneratorSysRC::getCalibratedRecoil(TLorentzVector trueboson,
                                         TLorentzVector& u) {
    // applyUX(sumet, u, var);
    // applyUY(sumet, u, var);
    applyResponseAndResolCorr(trueboson, u);
    if (m_gen == SHERPA && m_doAfterBurner)
        applyTailAfterburner(trueboson, u);
    return;
}

void GeneratorSysRC::getWeight(double setue, double truebosonPt,
                               float& weight) {
    // applyPtReweighting(truebosonPt, weight);
    apply2DReweighting(setue, truebosonPt, weight);
}

void GeneratorSysRC::applyPtReweighting(double ptv, float& weight) {
    // std::cout << histname << std::endl;
    weight = 1.;
    GeneratorSysRC::getbinc(ptv / GeV, h_pt_1d, weight);  // nominal weight
    if (weight < 1e-5)
        weight = 1.;  // set lower limit to get reasonable weight
    else if (weight > 30)
        weight = 1.;  // set higher limit to get reasonable weight
    return;
}
void GeneratorSysRC::apply2DReweighting(double setue, double ptv,
                                        float& weight) {
    // std::cout << histname << std::endl;
    weight = 1.;
    GeneratorSysRC::getbinc(ptv / GeV, setue / GeV, h_set_pt_2d,
                            weight);  // nominal weight
    if (weight < 1e-2)
        weight = 1.;  // set lower limit to get reasonable weight
    else if (weight > 10)
        weight = 1.;  // set higher limit to get reasonable weight
    return;
}

void GeneratorSysRC::applyTailAfterburner(TLorentzVector trueboson,
                                          TLorentzVector& u) {

    // u_parallel
    int j = HCorPar->GetXaxis()->FindBin(trueboson.Pt() / GeV);
    if (j < 1)
        j = 1;
    if (j > HCorPar->GetNbinsX())
        j = HCorPar->GetNbinsX();
    for (int k = 0; k < kpar0; k++) {
        fpar0->SetParameter(k, HCorPar->GetBinContent(j, k));
        fpar->SetParameter(k, HCorPar->GetBinContent(j, k));
    }
    TVector2 uVec2 = TVector2(u.Px(), u.Py());
    TVector2 bosonT = TVector2(trueboson.Px(), trueboson.Py());
    TVector2 uparVec2 = uVec2.Proj(bosonT);
    double upar = uparVec2.Mod();
    if (uparVec2 * bosonT < 0)
        upar = -upar;
    double upar_cor0 = upar + fpar0->Eval(upar);
    double upar_cor = upar + fpar->Eval(upar);
    if (fabs(HCorPar->GetBinContent(0, 0) - 1.) < 0.1)
        upar_cor = upar + fpar->Eval(upar + (900. * trueboson.Pt() / GeV));

    if (m_DEBUG) {
        std::cout << "***** Generator sys ********** " << std::endl;
        std::cout << std::endl;
        std::cout << "upar before correction = " << upar << std::endl;
        std::cout << "upar after correction = " << upar_cor << std::endl;
        std::cout << "upar after correction (h-coded func)= " << upar_cor0
                  << std::endl;
        std::cout << std::endl;
        std::cout << "***** Generator sys ********** " << std::endl;
    }
    double newPhi = uparVec2.Phi();
    if (upar_cor * upar <
        0)  // check if new upar has the same sign w.r.t. true boson
        newPhi = uparVec2.Phi() - TMath::Pi();

    uparVec2.SetMagPhi(fabs(upar_cor), newPhi);

    // u_perp
    j = HCorPer->GetXaxis()->FindBin(trueboson.Pt() / GeV);
    if (j < 1)
        j = 1;
    if (j > HCorPer->GetNbinsX())
        j = HCorPer->GetNbinsX();
    for (int k = 0; k < kper0; k++) {
        fper->SetParameter(k, HCorPer->GetBinContent(j, k));
        fper0->SetParameter(k, HCorPer->GetBinContent(j, k));
    }

    TVector2 bosonperp = TVector2(trueboson.Px(), trueboson.Py());
    bosonperp = bosonperp.Rotate(TMath::Pi() / 2.);
    bosonperp /= bosonperp.Mod();
    TVector2 uPerpVec2 = uVec2.Proj(bosonperp);
    double uperp = uPerpVec2.Mod();
    if (uPerpVec2 * bosonperp < 0)
        uperp = -uperp;

    double uperp_cor0 = uperp + fper0->Eval(uperp);
    double uperp_cor = uperp + fper->Eval(uperp);
    if (fabs(HCorPer->GetBinContent(0, 0) - 1.) < 0.1)
        uperp_cor = uperp + fper->Eval(uperp + (900. * trueboson.Pt() / GeV));

    // uperp_cor += uperp;

    newPhi = uPerpVec2.Phi();

    if (uperp_cor * uperp <
        0)  // check if new upar has the same sign w.r.t. true boson
        newPhi = uPerpVec2.Phi() - TMath::Pi();
    if (m_DEBUG) {
        std::cout << "***** Generator sys ********** " << std::endl;
        std::cout << std::endl;
        std::cout << "uperp before correction = " << uperp << std::endl;
        std::cout << "uperp after correction = " << uperp_cor << std::endl;
        std::cout << "uperp after correction (h-coded func)= " << uperp_cor0
                  << std::endl;
        std::cout << std::endl;
        std::cout << "***** Generator sys ********** " << std::endl;
    }
    uPerpVec2.SetMagPhi(fabs(uperp_cor), newPhi);
    u.SetPx((uparVec2 + uPerpVec2).Px());
    u.SetPy((uparVec2 + uPerpVec2).Py());

    return;
}

/*
void GeneratorSysRC::applyUX(double sumet, TLorentzVector& u,
GeneratorSysRC::SysVar var){ if(fux==NULL){ std::cout<<"no function uxcorr found
! " << std::endl; exit(10);
    }
  double corr=fux->Eval(sumet/GeV);
  if(var == HADRONISATION){
    if(fuxSherpa==NULL){
      std::cout<<"no function uxcorrSherpa found ! " << std::endl;
      exit(10);
      }
    corr=fuxSherpa->Eval(sumet/GeV);
    }
  u.SetPx( u.Px() + corr*GeV );
  return;

}


void GeneratorSysRC::applyUY(double sumet, TLorentzVector& u,
GeneratorSysRC::SysVar var){ if(fuy==NULL){ std::cout<<"no function uycorr found
! " << std::endl; exit(10);
    }
  double corr=fuy->Eval(sumet/GeV);
  if(var == HADRONISATION){
    if(fuySherpa==NULL){
      std::cout<<"no function uycorrSherpa found ! " << std::endl;
      exit(10);
      }
    corr=fuySherpa->Eval(sumet/GeV);
    }
  u.SetPy( u.Py() + corr*GeV );
  return;
}
*/
void GeneratorSysRC::applyResponseAndResolCorr(TLorentzVector trueboson,
                                               TLorentzVector& u) {

    if (f_resol_corr == NULL) {
        std::cout << "no calibration histogram resol_corr found ! "
                  << std::endl;
        exit(10);
    }
    if (f_resol_corr_bias == NULL) {
        std::cout << "no calibration histogram resol_corr_bias found ! "
                  << std::endl;
        exit(10);
    }
    if (h_bias_diff == NULL) {
        std::cout << "no calibration histogram h_bias_diff found ! "
                  << std::endl;
        exit(10);
    }
    if (h_bias_diff == NULL) {
        std::cout << "no calibration histogram h_bias_diff found ! "
                  << std::endl;
        exit(10);
    }
    // get bias
    float bias = 0.;
    if (m_binned == true)
        GeneratorSysRC::getbinc(trueboson.Pt() / GeV, h_bias_diff, bias);
    else
        GeneratorSysRC::getfuncval(trueboson.Pt() / GeV, f_bias_diff, bias);
    // get upar_data
    float upar_data = 0.;
    if (m_binned == true)
        GeneratorSysRC::getbinc(trueboson.Pt() / GeV, h_upar, upar_data);
    else
        GeneratorSysRC::getfuncval(trueboson.Pt() / GeV, f_upar, upar_data);

    // get resol
    float resol = 1.;
    if (m_binned == true)
        GeneratorSysRC::getbinc(trueboson.Pt() / GeV, h_resol_corr, resol);
    else
        GeneratorSysRC::getfuncval(trueboson.Pt() / GeV, f_resol_corr, resol);
    float resol_bias = 1.;
    if (m_binned == true)
        GeneratorSysRC::getbinc(trueboson.Pt() / GeV, h_resol_corr_bias,
                                resol_bias);
    else
        GeneratorSysRC::getfuncval(trueboson.Pt() / GeV, f_resol_corr_bias,
                                   resol_bias);

    if (resol_bias < 1.e-4)
        resol_bias = 1.;
    if (resol < 1.e-4)
        resol = 1.;

    TVector2 upfoT = TVector2(u.Px(), u.Py());
    TVector2 bosonT = TVector2(trueboson.Px(), trueboson.Py());
    TVector2 proj = upfoT.Proj(bosonT);

    // upfoT = upfoT.Rotate(-bosonT.Phi() );
    // eq. 12 of
    // https://cds.cern.ch/record/2013274/files/ATL-COM-PHYS-2015-344.pdf
    double factor = proj.Mod() - upar_data * GeV;
    if (proj * bosonT < 0.)
        factor = -1. * (proj.Mod() + upar_data * GeV);

    // double factor = proj.Mod() ;
    // if( proj*bosonT < 0.)factor = -1.* proj.Mod() ;

    // factor = -1.* (proj.Mod() + upar_data);
    // if( proj*bosonT < 0. )factor = -factor;

    double newUpar = upar_data * GeV + bias * GeV * resol + factor * resol;
    // use resol_bias !!
    newUpar = upar_data * GeV + bias * GeV * resol_bias + factor * resol_bias;

    double newPhi = proj.Phi();
    if (newUpar * (proj * bosonT) < 0) {
        /*
        std::cout<< "new upar negatove !!, bosonT*proj is = " << proj*bosonT
        <<std::endl; std::cout<< "new upar negatove resol =  = " << resol
        <<std::endl; std::cout<< "new upar negatove factor =  = " << factor
        <<std::endl; std::cout<< "new upar   = " << newUpar <<std::endl;
        */
        newPhi = proj.Phi() - TMath::Pi();
    }
    proj.SetMagPhi(fabs(newUpar), newPhi);

    TVector2 bosonperp = TVector2(trueboson.Px(), trueboson.Py());
    bosonperp = bosonperp.Rotate(TMath::Pi() / 2.);
    bosonperp /= bosonperp.Mod();
    TVector2 projPerp = upfoT.Proj(bosonperp);
    // eq.6 of the W mass paper arXiV:1701.07240
    projPerp.SetMagPhi(projPerp.Mod() * resol, projPerp.Phi());
    u.SetPx((proj + projPerp).Px());
    u.SetPy((proj + projPerp).Py());

    return;
}

void GeneratorSysRC::getbinc(float valx, float valy, TH2* h, float& c) {
    //
    //  valx and valy in GeV!
    //
    if (h == NULL) {
        std::cout << "RECOILCALIBRATION : no histogram  found ! " << std::endl;
        std::cout << __FUNCTION__ << ", " << __LINE__ << std::endl;
        exit(10);
    }
    int binx = h->GetXaxis()->FindBin(valx);
    if (binx > h->GetNbinsX()) {
        // std::cout<< " Warning : value of valx off limits : " << valx <<
        // std::endl; std::cout<< " Using last bin" << std::endl;
        binx = h->GetNbinsX();
    }
    int biny = h->GetYaxis()->FindBin(valy);
    if (biny > h->GetNbinsY()) {
        // std::cout<< " Warning : value of valy off limits : " << valy <<
        // std::endl; std::cout<< " Using last bin" << std::endl;
        biny = h->GetNbinsY();
    }
    c = h->GetBinContent(binx, biny);
    return;
}

void GeneratorSysRC::getbinc(float valx, TH1* h, float& c, bool freeze) {
    //
    //  valx  in GeV!
    //
    if (h == NULL) {
        std::cout << "GeneratorSysRC : no histogram  found ! " << std::endl;
        std::cout << __FUNCTION__ << ", " << __LINE__ << std::endl;
        exit(10);
    }
    int binx = h->GetXaxis()->FindBin(valx);
    if (binx > h->GetNbinsX() && freeze)
        binx = h->GetNbinsX();
    else if (binx > h->GetNbinsX()) {  // carfeul to use this with weights only
        c = 1.;
        return;
    }
    c = h->GetBinContent(binx);
    return;
}

void GeneratorSysRC::getfuncval(float valx, TF1* f, float& c, bool freeze) {
    //
    //  valx  in GeV!
    //
    if (f == NULL) {
        std::cout << "GeneratorSysRC : no function  found ! " << std::endl;
        std::cout << __FUNCTION__ << ", " << __LINE__ << std::endl;
        exit(10);
    }
    double x1, x2;
    f->GetRange(x1, x2);
    if (valx > x2 && freeze) {
        c = f->Eval(x2);
        return;
    } else if (valx > x2) {  // carfeul to use this with weights only
        c = 1.;
        return;
    }
    // general case
    c = f->Eval(valx);
    return;
}

GeneratorSysRC::Generator GeneratorSysRC::toEnum(std::string mode) {
    if (mode == "POWHEGHERWIG7")
        return POWHEGHERWIG7;
    if (mode == "SHERPA")
        return SHERPA;
    return Unknown;
}

std::string GeneratorSysRC::toString(GeneratorSysRC::Generator gen) {
    if (gen == POWHEGHERWIG7)
        return "PowhegHerwig7";
    if (gen == SHERPA)
        return "Sherpa";
    return "Unknown";
}

std::string GeneratorSysRC::toString(GeneratorSysRC::Proc p) {
    if (p == WPLUS)
        return "wplus";
    if (p == WMINUS)
        return "wminus";
    if (p == Z)
        return "z";
    return "Unknown";
}

void GeneratorSysRC::finalize() {
    calibfile->Close();
    std::cout << "**** Finalizing Generator Systematic Recoil Calibration ****"
              << std::endl;
}

#endif
