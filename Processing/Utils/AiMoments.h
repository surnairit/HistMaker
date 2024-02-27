#ifndef AIMOMENTS_H
#define AIMOMENTS_H

#include <iostream>
#include <sstream>
#include <vector>

#include "TFile.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TH3D.h"
#include "TLVUtils.h"
#include "TLorentzVector.h"
#include "TMath.h"
#include "TProfile.h"
#include "TProfile2D.h"

using namespace std;

class AiMoments {

   public:
    AiMoments(string AlgoName = "AiMoments");
    ~AiMoments();

    bool Initialize();
    bool Finalize();
    bool Execute(TLorentzVector lv1, int type1, TLorentzVector lv2, int type2,
                 int qtype1, int qtype2, double ebeam, double weight = 1);

   private:
    vector<double> m_Corr;

    vector<TProfile*> aimomTruthCS_vs_pt, aimomTruthCS_vs_y, aimomTruthZD_vs_pt,
        aimomTruthZD_vs_y;
    vector<TProfile2D*> aimomTruthCS_vs_pty, aimomTruthZD_vs_pty;

    TH2D *m_yvspt, *m_yvsm;
    TH1D *m_mass, *m_pt, *m_yint, *m_ycut1, *m_ycut2, *m_ycut3, *m_ycut4;
    TH1D *m_ptlp, *m_ptlm, *m_etap, *m_etam;

    TH2D* m_costhcs_vs_pt;
    TH2D* m_costhcs_vs_y;
    TH3D* m_costhcs_vs_pty;
    TH2D* m_phics_vs_pt;
    TH2D* m_phics_vs_y;
    TH3D* m_phics_vs_pty;

    TH1D* m_itype;
    TH1D* m_weight;

    TH1D* m_ytot;
    TH1D* m_y12;
    TH1D* m_y14;
    TH1D* m_y32;
    TH1D* m_y34;
    TH1D* m_y11;
    TH1D* m_y22;
    TH1D* m_y33;
    TH1D* m_y44;
    TH1D* m_y55;

    TH1D* m_pttot;
    TH1D* m_pt12;
    TH1D* m_pt14;
    TH1D* m_pt32;
    TH1D* m_pt34;
    TH1D* m_pt11;
    TH1D* m_pt22;
    TH1D* m_pt33;
    TH1D* m_pt44;
    TH1D* m_pt55;

    TH1D *m_ptfid_inc, *m_ptfid_yb1, *m_ptfid_yb2, *m_ptfid_yb3;

    TH3D* m_yvsptvsm;

    TFile* fOut;
    string m_algoname;
    float A0shift;
};

#endif
