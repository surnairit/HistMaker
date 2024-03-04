// SmearingTool includes
#ifndef ZVTXWEIGHT_CXX
#define ZVTXWEIGHT_CXX

#include "ZvtxWeight.h"

#include <cmath>
#include <iostream>
#include <vector>

#include "TF1.h"
#include "TMath.h"
#include "TString.h"
#include "Utils/DBGUtils.h"

ZvtxWeight::ZvtxWeight() {

    // WHEREAMI_INFO();
    // std::cout << "Z vertex reweighting started for Zvtx value = " <<
    // std::endl << std::endl;
}

ZvtxWeight::~ZvtxWeight() {}

double ZvtxWeight::getZvtxWeight(double sqrts, double vxp_z0) {
    double zWeight = 1.;

    if (sqrts == 13) {
        // double ratioFitGausParams[3] = {1.37035, 45.2558, 68.829}; //obtained
        // by fitting the ratio of the data/MC gaussias
        double ratioFitGausParams[3] = {
            1.17840, 5.89943,
            67.2957};  // obtained by fitting the ratio of the data/MC gaussians

        zWeight =
            ratioFitGausParams[0] *
            exp(-0.5 *
                pow(((vxp_z0 - ratioFitGausParams[1]) / ratioFitGausParams[2]),
                    2));

        return zWeight;
    }

    if (sqrts == 5) {
        zWeight = 1.;  // in 5TeV Data and MC perfectrly coinside, no need for
                       // reweighting
        return zWeight;
    } else {
        std::cout << "Strange value of sqrt. Z weight set to 1." << std::endl;
        return 1.;
    }
}

#endif
