#ifndef ZVTXWEIGHT_H
#define ZVTXWEIGHT_H

#include <TH2.h>
#include <TH3.h>
#include <TFile.h>

#include "TLorentzVector.h"
#include "TRandom3.h"
#include <string>
#include <vector>
#include <cmath>

class ZvtxWeight {
 public:
 	ZvtxWeight();
  virtual ~ZvtxWeight();
  virtual double  getZvtxWeight (double sqrts, double vxp_z0); 
 

};
#endif //> !ZVTXWEIGHT_H                                                                                                                                                                                       
