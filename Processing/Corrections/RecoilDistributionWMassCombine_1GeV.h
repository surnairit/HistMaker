// Developed by Chen Wang
// If you have any problem
// please let me know!
// Email: chen.w@cern.ch
// 2020.08.04

#include <iostream>

#include "TRandom3.h"
#include "TMath.h"
#include "TFile.h"
#include "TH2D.h"
#include "TH1D.h"

using namespace std;

class D0RecoilGenerator
{
private:
    TFile *inputfile;
    TH2D *Phi_Map;
    TH2D *Recoil_Map[22];

    TH1D *temp_dPhi;
    TH1D *temp_Recoil;
    TH2D *temp_2D;

    const int dphibinnum = 22;
    const double dphibindiv[23] = {0 * TMath::Pi() / 64, 16 * TMath::Pi() / 64, 23 * TMath::Pi() / 64,
                                   30 * TMath::Pi() / 64, 35 * TMath::Pi() / 64, 40 * TMath::Pi() / 64,
                                   43 * TMath::Pi() / 64, 46 * TMath::Pi() / 64, 48 * TMath::Pi() / 64,
                                   50 * TMath::Pi() / 64, 52 * TMath::Pi() / 64, 53 * TMath::Pi() / 64,
                                   54 * TMath::Pi() / 64, 55 * TMath::Pi() / 64, 56 * TMath::Pi() / 64,
                                   57 * TMath::Pi() / 64, 58 * TMath::Pi() / 64, 59 * TMath::Pi() / 64,
                                   60 * TMath::Pi() / 64, 61 * TMath::Pi() / 64, 62 * TMath::Pi() / 64,
                                   63 * TMath::Pi() / 64, 64 * TMath::Pi() / 64};

    const int ptwbinnum = 19;
    const double ptwbindiv[20] = {0, 1, 2, 3, 4,        //
                                  5, 6, 7, 8, 9,        //
                                  10, 11, 12, 13, 14,   //
                                  15, 20, 30, 50, 100}; //

    TRandom3 *rnd;

public:
    void GetRecoilVector(double ptw, double phi, double &recoil, double &recoil_phi);
    D0RecoilGenerator(const char *name); // Config With input file name
    ~D0RecoilGenerator();
    void setRandomSeed(int seed) { rnd->SetSeed(seed); };

private:
    bool CheckBinDiv(TH1D *ptw_hist);
    int GetDPhiBin(double ptw);
    int GetPtwBin(double ptw);
};
