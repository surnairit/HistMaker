#ifndef RESMUON_H
#define RESMUON_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>

#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "TLorentzVector.h"
using namespace std;

class ResMuon {
   public:
    ResMuon();
    virtual ~ResMuon();
    virtual void getMuonResolution(TLorentzVector truth_muon, double& exp_res);
    virtual void initialize(TString name);
    virtual void finalize();
    std::ifstream InValues;
    std::vector<std::string> m_names;
    std::ifstream inFile;
    int m_nb_regions;
    std::vector<double> m_eta_min, m_eta_max, m_phi_min, m_phi_max;
    std::vector<double> m_MC_p1_ID, m_MC_p2_ID;
    map<int, int> m_MacroRegionIdxMap;
};

#endif  //> !RESMUON_H
