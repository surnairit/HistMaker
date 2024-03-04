#ifndef PTYMREWEIGHTINGTOOL_H
#define PTYMREWEIGHTINGTOOL_H

#include <TF1.h>
#include <TH1.h>
#include <TH2.h>
#include <TH3.h>
#include <TLorentzVector.h>
#include <TVector3.h>

#include <string>
#include <vector>

#include "TLVUtils.h"

/*
  Successor of BosonPtReweightingTool originally written for W,Z 2010 analysis
  by Jochen Hartert Major extensions by Jan Kretzschmar Further updates by
  J-B.Blanchard, M.Boonekamp

  Purpose : reweighting of W and Z boson pT/y/M distributions.

  Important: in accordance with ATLAS standards,
  all energies, momenta and four vectors are to be given in MeV.

  All distributions should be provided in full phase (no cuts).

*/

class PtYMReweightingTool {

   public:
    PtYMReweightingTool(std::string source, std::string target,
                        std::string filename = "WZBosonKinematicsReweight.root",
                        std::string RwtMode = "0");

    ~PtYMReweightingTool();

    double GetPtWeightWplus(double ptWGen) const;
    double GetPtWeightWminus(double ptWGen) const;
    double GetPtWeightZ(double ptZGen, double mZGen = 91000) const;

    double GetPtYWeightWplus(double mGen, double ptWGen, double yWGen);
    double GetPtYWeightWminus(double mGen, double ptWGen, double yWGen);
    double GetPtYWeightZ(double mGen, double ptZGen, double yZGen);

    double GetRapidityWeightWplus(double mGen, double yWGen);
    double GetRapidityWeightWminus(double mGen, double yWGen);
    double GetRapidityWeightZ(double mGen, double yZGen);

   private:
    TH1* m_h_Ptweights_Wplus;
    TH1* m_h_Ptweights_Wminus;
    TH1* m_h_Ptweights_Z;

    std::vector<TH1*> m_h_PtYweights_Wplus;
    std::vector<TH1*> m_h_PtYweights_Wminus;
    std::vector<TH1*> m_h_PtYweights_Z;

    TH2* m_h_PtY_source_Wplus;
    TH2* m_h_PtY_source_Wminus;
    TH2* m_h_PtY_source_Z;

    TH2* m_h_PtY_target_Wplus;
    TH2* m_h_PtY_target_Wminus;
    TH2* m_h_PtY_target_Z;

    TH3 *m_h_MPtY_source_Wplus, *m_h_MPtY_source_Wminus, *m_h_MPtY_source_Z;
    TH3 *m_h_MPtY_target_Wplus, *m_h_MPtY_target_Wminus, *m_h_MPtY_target_Z;

    TH2* m_h_MY_source_Wplus;
    TH2* m_h_MY_source_Wminus;
    TH2* m_h_MY_source_Z;

    TH2* m_h_MY_target_Wplus;
    TH2* m_h_MY_target_Wminus;
    TH2* m_h_MY_target_Z;

    TH1* m_h_Y_source_Wplus;
    TH1* m_h_Y_source_Wminus;
    TH1* m_h_Y_source_Z;

    TH1* m_h_Y_target_Wplus;
    TH1* m_h_Y_target_Wminus;
    TH1* m_h_Y_target_Z;

    std::vector<TH1*> m_h_Ptweights_Z_massbinned;
    static const unsigned int m_nMassBins = 11;
    static const double m_MassCenters[m_nMassBins];
    std::vector<double> m_PtzCenters;

    bool m_rwt2D, m_rwt3D;
};

#endif  // BOSONPTREWEIGHTINGTOOL_H
