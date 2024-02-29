#ifndef ZVTXWEIGHT_H
#define ZVTXWEIGHT_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>

#include <cmath>
#include <string>
#include <vector>

#include "TLorentzVector.h"
#include "TRandom3.h"

class ZvtxWeight {
   public:
    ZvtxWeight();
    virtual ~ZvtxWeight();
    virtual double getZvtxWeight(double sqrts, double vxp_z0);
};
#endif  //> !ZVTXWEIGHT_H
