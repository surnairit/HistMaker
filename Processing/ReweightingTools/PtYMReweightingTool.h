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

#include "Utils/TLVUtils.h"

/*  Successor of BosonPtReweightingTool originally written for W,Z 2010 analysis
   by Jochen Hartert Major extensions by Jan Kretzschmar Further updates by
   J-B.Blanchard, M.Boonekamp

    Purpose : reweighting of W and Z boson pT/y/M distributions.

    Important: all energies, momenta and four vectors are to be given in MeV. */

class PtYMReweightingTool {

   public:
    enum RwtMode {
        Dim1_pT,
        Dim1_Y,
        Dim1_M,
        Dim2_pTY,
        Dim2_YM,
        Dim3_pTYM,
        Unknown
    };

    static RwtMode toEnum(std::string mode);
    static std::string toString(RwtMode mode);

    PtYMReweightingTool(std::string source, std::string target,
                        std::string filename, RwtMode mode, bool debug = false);
    ~PtYMReweightingTool();

    bool initialize(string btype, double sqrts = 0.);

    double GetPtWeight(double ptGen) const;
    double GetPtYWeight(double mGen, double ptGen, double yGen);
    double GetRapidityWeight(double mGen, double yGen);

    // most general function. Remove the others, ultimately
    double GetWeight(double mGen, double ptGen, double yGen);

    void setUseAbsY(bool in) {
        m_useAbsY = in;
        cout << "PtYM Reweighting : m_useAbsY = " << m_useAbsY << endl;
    }

    void setUseNorm(bool in) {
        m_useNorm = in;
        cout << "PtYM Reweighting : m_useNorm = " << m_useNorm << endl;
    }

    void setInterpolation(bool in) {
        m_interpolate = in;
        cout << "PtYM Reweighting : m_interpolate = " << m_interpolate << endl;
    }

   private:
    // initialization parameters
    bool m_debug;
    bool m_interpolate, m_useAbsY, m_useNorm;
    RwtMode m_mode;
    std::string m_source;
    std::string m_target;
    std::string m_weightsFileName;

    // 1D weights

    TH1* m_h_Ptweights;
    TH1* m_h_Yweights;
    TH1* m_h_Mweights;

    // 2D and 3D weights

    TH2* m_h_PtY_source;
    TH2* m_h_PtY_target;

    TH2* m_h_YM_source;
    TH2* m_h_YM_target;

    TH3* m_h_PtYM_source;
    TH3* m_h_PtYM_target;
};

#endif  // BOSONPTREWEIGHTINGTOOL_H
