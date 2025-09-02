// ChargeFlip includes
#ifndef CHARGEFLIP_CXX
#define CHARGEFLIP_CXX

#include "ChargeFlip.h"

ChargeFlip::ChargeFlip() : rng(21) {}

ChargeFlip::~ChargeFlip() {}

void ChargeFlip::initialize(TString filename) {

    // Load histograms
    TFile* file = TFile::Open(filename, "READ");
    if (!file || file->IsZombie()) {
        std::cerr << "Error: Could not open file " << filename << std::endl;
    }

    f_right =
        dynamic_cast<TH2F*>(file->Get("SFCentral_RunNumber276262_311481_OS"));
    f_wrong =
        dynamic_cast<TH2F*>(file->Get("SFCentral_RunNumber276262_311481_SS"));

    if (!f_right || !f_wrong) {
        std::cerr << "Error: Could not load histograms from file." << std::endl;
    }

    file->Close();
    delete file;
}

bool ChargeFlip::GetChargeFlipBool(double pT, double eta, bool isflipped) {

    // static TRandom3 rng(0);
    double randNum = rng.Uniform(0.0, 1.0);
    double diff = 0;

    // Get bin index for (pT, y)
    int binx = f_right->GetXaxis()->FindBin(pT / 1e3);
    int biny = f_right->GetYaxis()->FindBin(abs(eta));

    // Get scale factors
    double v_right = f_right->GetBinContent(binx, biny);
    double v_wrong = f_wrong->GetBinContent(binx, biny);

    // Flip according to the scale factors
    if (isflipped)
        diff = 1 - v_wrong;
    else
        diff = 1 - v_right;

    return randNum < diff;
}

#endif