#ifndef SAGITTACORRECTION_H
#define SAGITTACORRECTION_H

#include <TFile.h>
#include <TH1.h>
#include <TH2.h>

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include "Common/include/HistUtils.h"
#include "TMath.h"
#include "TString.h"

class SagittaCorrection {

   public:
    // variations
    enum VariationType {
        Nominal,
        statUp,
        statDown,
        OffsetUp,
        OffsetDown,
        None
    };
    static VariationType toEnum(std::string mode);
    static std::string toString(SagittaCorrection::VariationType var);

    SagittaCorrection();
    virtual ~SagittaCorrection();

    void initialize(TString File, std::string histo_name_Sagitta,
                    std::string histo_name_uncOffset,
                    std::string CalibrationType, bool applyOnData = true);
    void finalize();

    double getSagittaBias(float eta, float phi);
    float getSagittaCorrection(float pt, float eta, float phi, float charge,
                               bool isMC = false, VariationType var = Nominal,
                               int binsyst = -1);
    void applySagittaCorrection(std::vector<float>* mu_pt,
                                std::vector<float>* mu_eta,
                                std::vector<float>* mu_phi,
                                std::vector<float>* mu_charge,
                                std::vector<float>* mu_pt_corr);
    int getDeltaBin(double eta, double phi);

   private:
    TFile* m_file;
    TH2D* m_sagittaBias;
    TH2D* m_uncOffset;
    bool m_applyOnData;
    TString m_CalibrationStyle;
};

#endif
