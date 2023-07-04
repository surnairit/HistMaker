#ifndef GENERICWEIGHT_H
#define GENERICWEIGHT_H

#include <iostream>
#include <vector>
#include <string>
#include <map>

#include "TFile.h"
#include "TH1D.h"
#include "TKey.h"
#include "TCollection.h"

using namespace std;

class genericweight {

 public:
  
  genericweight(string file, string hist, string var);
  ~genericweight() {}

  double getWeight(double x);

 private:

  bool m_initialized = false;
  TH1* h_weight = NULL;

};

#endif
