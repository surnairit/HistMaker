#ifndef PTWEIGHT_H
#define PTWEIGHT_H

#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "TCollection.h"
#include "TFile.h"
#include "TH1D.h"
#include "TKey.h"

using namespace std;

class ptweight {

   public:
    ptweight(TFile* f, bool debug = false);
    ~ptweight() {}

    double getWeight(string setname, double pt, double y = 0.);

   private:
    bool m_debug;
    std::map<std::string, TH1*> m_Weights;
};

#endif
