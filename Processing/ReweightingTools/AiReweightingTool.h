#ifndef AIREWEIGHTINGTOOL_H
#define AIREWEIGHTINGTOOL_H

#include <TF1.h>
#include <TH1.h>
#include <TH2.h>
#include <TH3.h>
#include <TLorentzVector.h>
#include <TVector3.h>

#include <string>
#include <vector>

#include "Utils/TLVUtils.h"

/*  Successor of AiReweightingTool originally written for W,Z 2010 analysis by
   Jochen Hartert Major extensions by Jan Kretzschmar Further updates by
   J-B.Blanchard, M.Boonekamp

    Purpose : reweighting of W and Z boson angular distributions

    Important: all energies, momenta and four vectors are to be given in MeV. */

class AiReweightingTool {

   public:
    AiReweightingTool(std::string source, std::string target,
                      std::string filename = "WZBosonKinematicsReweight.root",
                      bool debug = false /*, TString aiList="01234"*/);

    ~AiReweightingTool();

    // main function for W or Z Polarisation weight with direct input
    double GetPolarisationWeight(double ptGen, double yGen, double mGen,
                                 const std::vector<double> &aimom, int qgen)
        const;  // use truth boson pt and mass in MeV

    // auxiliary functions for W Polarisation weight using 4-vectors
    double GetPolarisationWeightWplus(const TLorentzVector &lep1,
                                      const TLorentzVector &lep2, int lepcharge,
                                      double ebeam) const {

        TLorentzVector boson = lep1 + lep2;
        static std::vector<double> aimom(8, 0.);
        double costhcs = 0, phics = 0;
        TLVUtils::getCSFAngles(lep1, lepcharge, lep2, ebeam, costhcs, phics);
        if (costhcs > 1. || costhcs < -1. || TMath::IsNaN(costhcs) ||
            TMath::IsNaN(phics))
            return 1.;
        TLVUtils::getAiPolynoms(costhcs, phics, aimom);

        return GetPolarisationWeight(boson.Pt(), boson.Rapidity(), boson.M(),
                                     aimom, +1);
    }

    double GetPolarisationWeightWminus(const TLorentzVector &lep1,
                                       const TLorentzVector &lep2,
                                       int lepcharge, double ebeam) const {

        TLorentzVector boson = lep1 + lep2;
        static std::vector<double> aimom(8, 0.);
        double costhcs = 0, phics = 0;
        TLVUtils::getCSFAngles(lep1, lepcharge, lep2, ebeam, costhcs, phics);
        if (costhcs > 1. || costhcs < -1. || TMath::IsNaN(costhcs) ||
            TMath::IsNaN(phics))
            return 1.;
        TLVUtils::getAiPolynoms(costhcs, phics, aimom);

        return GetPolarisationWeight(boson.Pt(), boson.Rapidity(), boson.M(),
                                     aimom, -1);
    }

    double GetPolarisationWeightZ(const TLorentzVector &lep1,
                                  const TLorentzVector &lep2, int lepcharge,
                                  double ebeam) const {

        TLorentzVector boson = lep1 + lep2;
        static std::vector<double> aimom(8, 0.);
        double costhcs = 0, phics = 0;
        TLVUtils::getCSFAngles(lep1, lepcharge, lep2, ebeam, costhcs, phics);
        if (costhcs > 1. || costhcs < -1. || TMath::IsNaN(costhcs) ||
            TMath::IsNaN(phics))
            return 1.;
        TLVUtils::getAiPolynoms(costhcs, phics, aimom);

        return GetPolarisationWeight(boson.Pt(), boson.Rapidity(), boson.M(),
                                     aimom, 0);
    }

    void setUseAbsY(bool in) {
        m_useAbsY = in;
        cout << "Ai Reweighting : m_useAbsY = " << m_useAbsY << endl;
    }

    void setInterpolation(bool in) {
        m_interpolate = in;
        cout << "Ai Reweighting : m_interpolate = " << m_interpolate << endl;
    }

    void SetImposePhysicalPolConstraint(bool in) {
        m_impose_physical_pol_constraint = in;
    }

    void SetAiList(TString aiList = "01234") { m_aiList = aiList; }

   private:
    std::vector<TH1 *> m_h_aimom_source;
    std::vector<TH1 *> m_h_aimom_target;

    bool m_debug;
    bool m_interpolate, m_impose_physical_pol_constraint, m_useAbsY;
    unsigned int m_ainb, m_runoverai;
    int m_ipolvar;
    TString m_aiList;
};

#endif  // AIREWEIGHTINGTOOL_H
