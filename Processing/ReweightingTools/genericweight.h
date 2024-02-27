#ifndef GENERICWEIGHT_H
#define GENERICWEIGHT_H

#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "TCollection.h"
#include "TFile.h"
#include "TH1D.h"
#include "TKey.h"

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
