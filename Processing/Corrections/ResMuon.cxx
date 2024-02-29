// ResMuon includes
#ifndef RESMUON_CXX
#define RESMUON_CXX

#include "ResMuon.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

#include "TMath.h"
#include "TString.h"
using namespace std;

ResMuon::ResMuon() {}
ResMuon::~ResMuon() {}

void ResMuon::initialize(TString mapPath) {
    TString inRegionFile = mapPath + "RegionsPhi18.dat";
    TString mc_val = mapPath + "MC_values_muons_Data17_Recs2018_05_20.dat";

    std::string tmpname;
    double tmpval;
    int i = 0;
    bool m_loadNames = false;
    inFile.open(inRegionFile);

    while (!inFile.eof()) {
        tmpval = 0;
        tmpname = "";
        if (i == 0) {
            getline(inFile, tmpname);
            if (tmpname.find("name") != std::string::npos && !m_loadNames)
                m_loadNames = true;
        } else {
            inFile >> tmpval;
            if (inFile.eof())
                break;  // this will break immediatly as soon as the new line is
                        // empty
            m_eta_min.push_back(tmpval);
            inFile >> tmpval;
            m_eta_max.push_back(tmpval);
            inFile >> tmpval;
            m_phi_min.push_back(tmpval);
            inFile >> tmpval;
            m_phi_max.push_back(tmpval);
            if (m_loadNames) {  // Fill the name vector only if you have them!
                inFile >> tmpname;
                m_names.push_back(tmpname);
            }
        }
        ++i;
    }

    m_nb_regions = (int)m_eta_min.size();

    double etaMin = -999., etaMax = -999.;
    int macroRegionIdx = 0;

    for (int k = 0; k < m_nb_regions; ++k) {
        if (etaMin != m_eta_min[k] || etaMax != m_eta_max[k]) {
            // Build a new macroRegion
            etaMin = m_eta_min[k];
            etaMax = m_eta_max[k];
            macroRegionIdx += 2;
        }
        if (m_names[k].find("EL") != std::string::npos ||
            m_names[k].find("BL") != std::string::npos)
            m_MacroRegionIdxMap[k] = macroRegionIdx - 2;  // Large sectors
        if (m_names[k].find("ES") != std::string::npos ||
            m_names[k].find("BS") != std::string::npos)
            m_MacroRegionIdxMap[k] = macroRegionIdx - 1;  // Small sectors
    }

    InValues.open(mc_val);
    i = 0;
    tmpval = 0;

    while (InValues.good() && i < m_nb_regions) {
        tmpval = 0;
        if (i == 0) {
            getline(InValues, tmpname);
        }
        InValues >> tmpval;
        m_MC_p1_ID.push_back(tmpval);
        InValues >> tmpval;
        m_MC_p2_ID.push_back(tmpval);
        InValues >> tmpval;
        InValues >> tmpval;
        InValues >> tmpval;
        InValues >> tmpval;
    }
}

void ResMuon::getMuonResolution(TLorentzVector truth_muon, double& expRes) {

    double muon_ptid = truth_muon.Pt() / 1000.;
    double muon_phi = truth_muon.Phi();
    double muon_eta = truth_muon.Eta();

    int muon_detRegion = 0;

    for (int k = 0; k < m_nb_regions; ++k) {
        if (muon_eta >= m_eta_min[k] && muon_eta < m_eta_max[k]) {
            if (m_phi_min[k] <= m_phi_max[k]) {  // Standard case
                if (muon_phi >= m_phi_min[k] && muon_phi < m_phi_max[k]) {
                    muon_detRegion = k;
                    break;
                }
            } else {  // Circular closure of Phi, min and max are excanged in
                      // the .dat file
                if (muon_phi >= m_phi_min[k] || muon_phi < m_phi_max[k]) {
                    muon_detRegion = k;
                    break;
                }
            }
        }
    }
    muon_detRegion = m_MacroRegionIdxMap.find(muon_detRegion)->second;

    if (muon_ptid == 0)
        return;
    double p1 = m_MC_p1_ID[muon_detRegion];
    double p2 = m_MC_p2_ID[muon_detRegion];
    expRes = sqrt(pow(p1, 2) + pow(p2 * muon_ptid, 2));
    return;
}

void ResMuon::finalize() {
    inFile.close();
    InValues.close();
    InValues.clear();

    m_eta_min.clear();
    m_eta_max.clear();
    m_phi_min.clear();
    m_phi_max.clear();
    m_names.clear();
}
#endif
