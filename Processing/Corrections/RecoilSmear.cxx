// RecoilSmear includes
#ifndef RECOILSMEAR_CXX
#define RECOILSMEAR_CXX

#include "RecoilSmear.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

#include "TMath.h"
#include "TString.h"
using namespace std;

RecoilSmear::RecoilSmear() {}

RecoilSmear::~RecoilSmear() {}

void RecoilSmear::initialize(TString mapPath, double sqrts) {

    if (sqrts == 2)
        RecoilFile = mapPath + "CombinationDBs/RecoilSmearing_Tevatron.root";
    else if (sqrts == 5)
        RecoilFile = mapPath + "CombinationDBs/RecoilSmearing_5TeV.root";
    else if (sqrts == 7)
        RecoilFile = mapPath + "CombinationDBs/RecoilSmearing_7TeV.root";
    else if (sqrts == 13)
        RecoilFile =
            mapPath +
            "CombinationDBs/RecoilSmearing_13TeV.root";  // for the moment 5 TeV
                                                         // is treated like 13
                                                         // TeV
    //  else if (sqrts==27) RecoilFile =
    //  "/afs/cern.ch/user/a/andari/private/plots_lowmu/recoil_27.root";

    infile = TFile::Open(RecoilFile);
    std::cout << " recoil file " << RecoilFile << std::endl;
    if (infile == NULL) {
        std::cout << "no recoil file " << infile << " found ! " << std::endl;
        exit(10);
    }

    histo_res = (TH1F*)infile->Get("resol1d");
    histo_resPar = (TH1F*)infile->Get("resolPar");
    histo_resPerp = (TH1F*)infile->Get("resolPerp");
    histo_bias = (TH1F*)infile->Get("hbias");
}

void RecoilSmear::getRecoilCorr(TLorentzVector truth_boson, double& expRes,
                                double& expScale) {

    expRes = 0.;
    expScale = 0.;

    if (histo_res) {
        int bin1 = histo_res->GetXaxis()->FindBin(truth_boson.Pt() / 1000.);
        expRes = 1000. * (histo_res->GetBinContent(bin1));
    } else
        std::cout << std::endl
                  << " RecoilSmear::getRecoilCorr called but histo_res = "
                  << histo_res << std::endl;

    if (histo_bias) {
        int bin2 = histo_bias->GetXaxis()->FindBin(truth_boson.Pt() / 1000.);
        expScale = 1000. * (histo_bias->GetBinContent(bin2));
    }

    return;
}

void RecoilSmear::getRecoilCorr2D(TLorentzVector truth_boson, double& expResPar,
                                  double& expResPerp, double& expScale) {

    double resUE = 0.;
    double randUE = 1;  // gRandom->Gaus(1., 0.21);
    expResPar = 0.;
    expResPerp = 0.;
    expScale = 0.;

    if (histo_resPar) {
        resUE = 1000. * (histo_resPar->GetBinContent(1));
        int bin1 = histo_resPar->GetXaxis()->FindBin(truth_boson.Pt() / 1000.);
        expResPar = 1000. * (histo_resPar->GetBinContent(bin1));
        expResPar = sqrt(expResPar * expResPar - resUE * resUE);
        resUE *= randUE;
        expResPar = sqrt(expResPar * expResPar + resUE * resUE);
    } else
        std::cout << std::endl
                  << " RecoilSmear::getRecoilCorr2D called but histo_resPar = "
                  << histo_resPar << std::endl;

    if (histo_resPerp) {
        resUE = 1000. * (histo_resPerp->GetBinContent(1));
        int bin1 = histo_resPerp->GetXaxis()->FindBin(truth_boson.Pt() / 1000.);
        expResPerp = 1000. * (histo_resPerp->GetBinContent(bin1));
        expResPerp = sqrt(expResPerp * expResPerp - resUE * resUE);
        resUE *= randUE;
        expResPerp = sqrt(expResPerp * expResPerp + resUE * resUE);
    } else
        std::cout << std::endl
                  << " RecoilSmear::getRecoilCorr2D called but histo_resPerp = "
                  << histo_resPerp << std::endl;

    if (histo_bias) {
        int bin2 = histo_bias->GetXaxis()->FindBin(truth_boson.Pt() / 1000.);
        expScale = 1000. * (histo_bias->GetBinContent(bin2));
        //    std::cout << expScale << std::endl;
    }

    return;
}

void RecoilSmear::finalize() {

    infile->Close();
}

#endif
