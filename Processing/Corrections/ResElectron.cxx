// ResElectron includes
#ifndef RESELECTRON_CXX
#define RESELECTRON_CXX

#include "ResElectron.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

#include "TMath.h"
#include "TString.h"
using namespace std;

ResElectron::ResElectron() {}

ResElectron::~ResElectron() {}

void ResElectron::initialize(TString ResElecPath) {

    TFile* m_file0 =
        TFile::Open(ResElecPath + "resolutionFit_electron_run2_pre.root");

    if (!m_file0) {
        std::cout << " electron resolution file not found ! " << std::endl;
        exit(10);
    }
    m_hSampling = (TH1F*)m_file0->Get("hsampling90");
    m_hNoise = (TH1F*)m_file0->Get("hnoise90");
    m_hConst = (TH1F*)m_file0->Get("hconst90");

    TAxis* aa = m_hSampling->GetXaxis();
    m_etaBins = aa->GetXbins();
}

//============================================================================
// inputs are //            energy in MeV
//            eta
// returned value is sigmaE/E
//
void ResElectron::getElectronResolution(TLorentzVector truth_electron,
                                        double& expERes) {

    double eta = truth_electron.Eta();
    double energy = truth_electron.E();
    if (eta > 2.4)
        eta = 2.4;
    else if (eta < -2.4)
        eta = -2.4;

    const float aeta = fabs(eta);

    int ibinEta = m_etaBins->GetSize() - 2;

    for (int i = 1; i < m_etaBins->GetSize(); ++i) {
        if (aeta < m_etaBins->GetAt(i)) {
            ibinEta = i - 1;
            break;
        }
    }

    if (ibinEta < 0 || ibinEta >= m_etaBins->GetSize()) {
        std::cout << "wrong eta bin in electron resolution smearing function"
                  << std::endl;
    }

    const double energyGeV = energy * 1E-3;
    const double rsampling = m_hSampling->GetBinContent(ibinEta + 1);
    const double rnoise = m_hNoise->GetBinContent(ibinEta + 1);
    const double rconst = m_hConst->GetBinContent(ibinEta + 1);

    const double sigma2 = rsampling * rsampling / energyGeV +
                          rnoise * rnoise / energyGeV / energyGeV +
                          rconst * rconst;

    expERes = sqrt(sigma2);
    return;
}

#endif
