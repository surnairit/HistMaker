
#ifndef CHARGEFLIP_H
#define CHARGEFLIP_H

#include <cmath>
#include <iostream>

#include "TFile.h"
#include "TH2F.h"
#include "TRandom3.h"

class ChargeFlip {

   public:
    ChargeFlip();
    virtual ~ChargeFlip();
    void initialize(TString file);
    bool GetChargeFlipBool(double pT, double eta, bool isflipped);

   private:
    TH2F* f_right = nullptr;
    TH2F* f_wrong = nullptr;
    TRandom3 rng;
};

#endif