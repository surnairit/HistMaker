#ifndef MOMENTUMCORRECTION_CXX
#define MOMENTUMCORRECTION_CXX

#include "MomentumCorrection.h"

MomentumCorrection::MomentumCorrection() {}

MomentumCorrection::~MomentumCorrection() {}

void MomentumCorrection::initialize(std::string file, ScaleCorrectionType stype,
                                    ResolutionCorrectionType rtype, bool isMC) {

    m_random = new TRandom3();
    m_scaleType = stype;
    m_resolType = rtype;
    m_isMC = isMC;

    std::cout << std::endl << "Initializing MomentumCorrection" << std::endl;

    m_file = TFile::Open(file.c_str());
    if (m_file == NULL) {
        std::cout << "Calibration file " << file << " not found!" << std::endl;
        exit(10);
    }

    m_alpha = (TH2D*)m_file->Get("alpha");
    if (m_alpha)
        m_alphaNbins = m_alpha->GetNbinsX();
    m_alpha_up = (TH2D*)m_file->Get("alpha_up");
    m_alpha_down = (TH2D*)m_file->Get("alpha_down");

    m_shift = (TH2D*)m_file->Get("shift");
    if (m_shift)
        m_shiftNbins = m_shift->GetNbinsX();

    m_aCalo = (TH2D*)m_file->Get("aCalo");
    if (m_aCalo)
        m_aCaloNbins = m_aCalo->GetNbinsX();

    m_bCalo = (TH2D*)m_file->Get("bCalo");
    if (m_bCalo)
        m_bCaloNbins = m_bCalo->GetNbinsX();

    m_cCalo = (TH2D*)m_file->Get("cCalo");
    if (m_cCalo)
        m_cCaloNbins = m_cCalo->GetNbinsX();

    m_s0Trk = (TH2D*)m_file->Get("s0Trk");
    if (m_s0Trk)
        m_s0TrkNbins = m_s0Trk->GetNbinsX();

    m_s1Trk = (TH2D*)m_file->Get("s1Trk");
    if (m_s1Trk)
        m_s1TrkNbins = m_s1Trk->GetNbinsX();
    m_s1Trk_up = (TH2D*)m_file->Get("s1Trk_up");
    m_s1Trk_down = (TH2D*)m_file->Get("s1Trk_down");

    m_s2Trk = (TH2D*)m_file->Get("s2Trk");
    if (m_s2Trk)
        m_s2TrkNbins = m_s2Trk->GetNbinsX();
    m_s2Trk_up = (TH2D*)m_file->Get("s2Trk_up");
    m_s2Trk_down = (TH2D*)m_file->Get("s2Trk_down");

    std::cout << " - from file : " << file << std::endl;
    std::cout << " - found histograms : " << std::endl;
    std::cout << "     alpha : " << m_alpha << std::endl;
    std::cout << "     shift : " << m_shift << std::endl;
    std::cout << "     aCalo : " << m_aCalo << std::endl;
    std::cout << "     bCalo : " << m_bCalo << std::endl;
    std::cout << "     cCalo : " << m_cCalo << std::endl;
    std::cout << "     s0Trk : " << m_s0Trk << std::endl;
    std::cout << "     s1Trk : " << m_s1Trk << std::endl;
    std::cout << "     s2Trk : " << m_s2Trk << std::endl;
    std::cout << " - scale type : " << m_scaleType << std::endl;
    std::cout << " - resolution type : " << m_resolType << std::endl;
    std::cout << " - MC/Data (1/0)   : " << m_isMC << std::endl;

    return;
}

void MomentumCorrection::finalize() {

    m_file->Close();
    return;
}

double MomentumCorrection::getScale(double eta, double phi, VariationType var,
                                    int binsyst) {

    // set default and exit if there nothing to do
    double scale = 1.;
    if (!m_alpha || var == None)
        return scale;

    int bin = m_alpha->FindBin(eta, phi);

    // std::cout << " BIN " << eta << " " << bin <<  " / " << std::endl;
    // m_alpha->GetBinCenter(binsyst) << " " << binsyst << std::endl;

    // correction defined as Edata = (1+alpha)*Emc; applied to data; systematics
    // on MC
    if (m_scaleType == DataRel) {

        if (!m_isMC)  // data
            scale = 1. + m_alpha->GetBinContent(bin);
        else {  // MC
            scale = 1.;
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                //	std::cout << " BOUH!! " << std::endl;
                if (var == scaleUp)
                    scale += m_alpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= m_alpha->GetBinError(bin);
            }
        }

        // correction defined as Edata = alpha*Emc; applied to data; systematics
        // on MC
    } else if (m_scaleType == DataAbs) {

        if (!m_isMC)  // data
            scale = m_alpha->GetBinContent(bin);
        else {  // MC
            scale = 1.;
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp)
                    scale += m_alpha->GetBinError(bin);
                else if (var == scaleDown)
                    scale -= m_alpha->GetBinError(bin);
            }
        }

        // correction defined as Edata = (1+alpha)*Emc; everything applied on MC
    } else if (m_scaleType == MCRel) {

        if (!m_isMC)  // data
            scale = 1.;
        else {  // MC
            scale = 1. + m_alpha->GetBinContent(bin);
            std::cout << "Scale NOMINAL-->" << scale << std::endl;
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp) {
                    scale = 1 + m_alpha_up->GetBinContent(bin);
                    std::cout << "SCALE UP -->  " << scale
                              << "  AND NOMINAL -->  "
                              << 1. + m_alpha->GetBinContent(bin) << std::endl;
                } else if (var == scaleDown) {
                    scale = 1 + m_alpha_down->GetBinContent(bin);
                    std::cout << "SCALE DOwn -->  " << scale
                              << "  AND NOMINAL -->  "
                              << 1. + m_alpha->GetBinContent(bin) << std::endl;
                }
            }
        }

        // correction defined as Edata = alpha*Emc; everything applied on MC
    } else if (m_scaleType == MCAbs) {

        if (!m_isMC)  // data
            scale = 1.;
        else {  // MC
            scale = m_alpha->GetBinContent(bin);
            if (var > Nominal && binsyst > 0 && bin == binsyst) {
                if (var == scaleUp) {
                    scale = m_alpha_up->GetBinContent(bin);
                } else if (var == scaleDown) {
                    scale = m_alpha_down->GetBinContent(bin);
                }
            }
        }
    }

    return scale;
}

double MomentumCorrection::getShift(double eta, double phi, VariationType var,
                                    int binsyst) {

    // set default and exit if there nothing to do
    double shift = 0.;
    if (!m_shift || var == None)
        return shift;

    // get value
    int bin = m_shift->FindBin(eta, phi);
    shift = m_shift->GetBinContent(bin);

    if (var == Nominal)
        return shift;

    // systematic variation if requested
    if (m_isMC && binsyst > 0 && bin == binsyst) {

        if (var == shiftUp)
            shift += m_shift->GetBinError(bin);
        else if (var == shiftDown)
            shift -= m_shift->GetBinError(bin);
    }

    return shift;
}

// conventions : Edata = shift + scale * Emc
// - correction on Data : E --> (E - shift) / scale
// - correction on MC   : E --> shift + scale * Emc

double MomentumCorrection::getScaleCorrection(double pt, double eta, double phi,
                                              VariationType var, int binsyst) {

    double ptcorr = pt;
    if (var == None)
        return ptcorr;
    double scale = getScale(eta, phi, var, binsyst);
    double shift = getShift(eta, phi, var, binsyst);
    // shift = pt;
    if (m_scaleType == DataRel || DataAbs)
        ptcorr = (pt - shift) / scale;
    else if (m_scaleType == MCRel || m_scaleType == MCAbs)
        ptcorr = pt * scale;
    return ptcorr;
}

// the returned resolution is always a smearing correction applied to the MC
// - Calo : sigma/E = a/sqrt(E) ++ b/E ++ c
// - Tracker : sigma/pT = s0/pT ++ s1 ++ s2*pT

double MomentumCorrection::getResolution(double pt, double eta, double phi,
                                         VariationType var, int binsyst) {

    double sigma2 = 0.;

    if (m_resolType == Calo) {

        double a = -9999.;
        if (m_aCalo) {
            int bin = m_aCalo->FindBin(eta, phi);
            a = m_aCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == aUp)
                    a += m_aCalo->GetBinError(bin);
                else if (var == aDown)
                    a -= m_aCalo->GetBinError(bin);
            }
        }

        double b = -9999.;
        if (m_bCalo) {
            int bin = m_bCalo->FindBin(eta, phi);
            b = m_bCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == bUp)
                    b += m_bCalo->GetBinError(bin);
                else if (var == bDown)
                    b -= m_bCalo->GetBinError(bin);
            }
        }

        double c = -9999.;
        if (m_cCalo) {
            int bin = m_cCalo->FindBin(eta, phi);
            c = m_cCalo->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == cUp)
                    c += m_cCalo->GetBinError(bin);
                else if (var == cDown)
                    c -= m_cCalo->GetBinError(bin);
            }
        }

        if (a > 0)
            sigma2 += pow(a, 2) / (pt * cosh(eta));
        if (b > 0)
            sigma2 += pow(b / (pt * cosh(eta)), 2);
        if (c > 0)
            sigma2 += pow(c, 2);

    } else if (m_resolType == Tracker) {

        double s0 = -9999.;
        if (m_s0Trk) {
            int bin = m_s0Trk->FindBin(eta, phi);
            s0 = m_s0Trk->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == s0Up)
                    s0 += m_s0Trk->GetBinError(bin);
                else if (var == s0Down)
                    s0 -= m_s0Trk->GetBinError(bin);
            }
        }

        double s1 = -9999.;
        if (m_s1Trk) {
            int bin = m_s1Trk->FindBin(eta, phi);
            s1 = m_s1Trk->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == s1Up)
                    s1 = m_s1Trk_up->GetBinContent(bin);
                else if (var == s1Down)
                    s1 = m_s1Trk_down->GetBinContent(bin);
            }
        }

        double s2 = -9999.;
        if (m_s2Trk) {
            int bin = m_s2Trk->FindBin(eta, phi);
            s2 = m_s2Trk->GetBinContent(bin);
            if (binsyst < 0 || (binsyst > 0 && bin == binsyst)) {
                if (var == s2Up)
                    s2 = m_s2Trk_up->GetBinContent(bin);
                else if (var == s2Down)
                    s2 = m_s2Trk_down->GetBinContent(bin);
            }
        }

        if (s0 > 0)
            sigma2 += pow(s0 / pt, 2);
        if (s1 > 0)
            sigma2 += pow(s1, 2);
        if (s2 > 0)
<<<<<<< HEAD
            sigma2 += pow(s2 * pt, 2);
=======
            sigma2 += pow(s2 * pt / 1000, 2);
>>>>>>> 2a25ff78331d503c84e69b63cc4eba5f42a68ee1
    }

    return sqrt(sigma2);
}

// Convention  : Emc -> Emc + Gaus(0, sigma)
// or (equiv.) : Emc -> Emc * (1 + sigma*Gaus(0, 1))

double MomentumCorrection::getResolutionCorrection(double pt, double eta,
                                                   double phi,
                                                   VariationType var,
                                                   int binsyst, int seed) {

    if (var == None)
        return pt;

    if (seed != -1)
        m_random->SetSeed(seed);
    m_rn = m_random->Gaus(0., 1.);
    double sigma = getResolution(pt, eta, phi, var, binsyst);

    return (1. + m_rn * sigma);
}

double MomentumCorrection::getSystVariationWeight(double pt, double eta,
                                                  double phi, VariationType var,
                                                  int binsyst) {

    double den = TMath::Gaus(m_rn, 0., 1.);
    double num = den;

    if (var > Nominal && var < aUp) {  // scale weight

        double da = getScaleCorrection(pt, eta, phi, var, binsyst) /
                        getScaleCorrection(pt, eta, phi) -
                    1.;
        num = TMath::Gaus(m_rn, da, 1.);

    } else if (var <= s2Down) {  // resolution weight

        double dc = getResolution(pt, eta, phi, var, binsyst) /
                    getResolution(pt, eta, phi);
        num = TMath::Gaus(m_rn, 0., dc);
    }

    return num / den;
}

int MomentumCorrection::getAlphaBin(double eta, double phi) {

    int bin = -1;
    if (m_alpha)
        bin = m_alpha->FindBin(eta, phi);
    return bin;
}

int MomentumCorrection::getCCaloBin(double eta, double phi) {

    int bin = -1;
    if (m_cCalo)
        bin = m_cCalo->FindBin(eta, phi);
    return bin;
}

MomentumCorrection::VariationType MomentumCorrection::toEnum(std::string mode) {

    if (mode == "Nominal")
        return Nominal;
    if (mode == "scaleUp")
        return scaleUp;
    if (mode == "scaleDown")
        return scaleDown;
    if (mode == "shiftUp")
        return shiftUp;
    if (mode == "shiftDown")
        return shiftDown;
    if (mode == "aUp")
        return aUp;
    if (mode == "aDown")
        return aDown;
    if (mode == "bUp")
        return bUp;
    if (mode == "bDown")
        return bDown;
    if (mode == "cUp")
        return cUp;
    if (mode == "cDown")
        return cDown;
    if (mode == "s0Up")
        return s0Up;
    if (mode == "s0Down")
        return s0Down;
    if (mode == "s1Up")
        return s1Up;
    if (mode == "s1Down")
        return s1Down;
    if (mode == "s2Up")
        return s2Up;
    if (mode == "s2Down")
        return s2Down;
    return None;
}

std::string MomentumCorrection::toString(
    MomentumCorrection::VariationType var) {

    if (var == Nominal)
        return "Nominal";
    if (var == scaleUp)
        return "scaleUp";
    if (var == scaleDown)
        return "scaleDown";
    if (var == shiftUp)
        return "shiftUp";
    if (var == shiftDown)
        return "shiftDown";
    if (var == aUp)
        return "aUp";
    if (var == aDown)
        return "aDown";
    if (var == bUp)
        return "bUp";
    if (var == bDown)
        return "bDown";
    if (var == cUp)
        return "cUp";
    if (var == cDown)
        return "cDown";
    if (var == s0Up)
        return "s0Up";
    if (var == s0Down)
        return "s0Down";
    if (var == s1Up)
        return "s1Up";
    if (var == s1Down)
        return "s1Down";
    if (var == s2Up)
        return "s2Up";
    if (var == s2Down)
        return "s2Down";
    return "None";
}

#endif
