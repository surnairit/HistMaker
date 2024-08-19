#ifndef SAGITTACORRECTION_CXX
#define SAGITTACORRECTION_CXX

#include "SagittaCorrection.h"

SagittaCorrection::SagittaCorrection() {}

SagittaCorrection::~SagittaCorrection() {}

void SagittaCorrection::initialize(TString File, bool applyOnData) {

    m_file = TFile::Open(File);
    if (m_file == NULL) {
        std::cout << "Sagitta correction file " << File << " not found!"
                  << std::endl;
        exit(10);
    }

    m_sagittaBias = (TH2D *)m_file->Get("deltas_GeV_varmin_Data17_ID");
    if (m_sagittaBias == NULL) {
        std::cout << "Sagitta correction histogram not found!" << std::endl;
        exit(10);
    }

    m_uncOffset = (TH2D *)m_file->Get("deltas_GeV_varmin_Data17_CB");
    if (m_uncOffset == NULL) {
        std::cout << "Sagitta correction uncertainty histogram not found!"
                  << std::endl;
        exit(10);
    }

    m_applyOnData = applyOnData;

    return;
}

void SagittaCorrection::finalize() {

    m_file->Close();
    return;
}

double SagittaCorrection::getSagittaBias(float eta, float phi) {

    return m_sagittaBias->GetBinContent(m_sagittaBias->FindBin(eta, phi));
}

float SagittaCorrection::getSagittaCorrection(float pt, float eta, float phi,
                                              float charge, bool isMC,
                                              VariationType var, int binsyst) {
    // std::cout<<"Apply On Data " << m_applyOnData << std::endl;
    int bin = m_sagittaBias->FindBin(eta, phi);
    float deltaS =
        m_sagittaBias->GetBinContent(bin) / 1000;  // unit GeV-1 to MeV -1

    if (!isMC && m_applyOnData) {
        //   std::cout<<"THIS WHAT I CHOOSE " << std::endl;
        return pt / (1. + deltaS * charge * pt);
    } else if (isMC && !m_applyOnData) {
        if (var == Nominal)
            return pt / (1. + deltaS * charge * pt);
        else if (var == OffsetUp) {
            deltaS += m_uncOffset->GetBinContent(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        } else if (var == OffsetDown) {
            deltaS -= m_uncOffset->GetBinContent(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        } else if (var > Nominal && binsyst > 0 && bin == binsyst) {
            if (var == statUp)
                deltaS += m_sagittaBias->GetBinError(bin) / 1000000.;
            if (var == statDown)
                deltaS -= m_sagittaBias->GetBinError(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        }
    } else if (isMC && m_applyOnData) {
        if (var == Nominal)
            return pt;
        else if (var == OffsetUp) {
            deltaS = m_uncOffset->GetBinContent(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        } else if (var == OffsetDown) {
            deltaS = -1. * m_uncOffset->GetBinContent(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        } else if (var > Nominal && binsyst > 0 && bin == binsyst) {
            if (var == statUp)
                deltaS = m_sagittaBias->GetBinError(bin) / 1000000.;
            if (var == statDown)
                deltaS = -1. * m_sagittaBias->GetBinError(bin) / 1000000.;
            return pt / (1. - deltaS * charge * pt);
        }
    }
    // case !isMC and !m_applyOnData
    return pt;
}

void SagittaCorrection::applySagittaCorrection(std::vector<float> *mu_pt,
                                               std::vector<float> *mu_eta,
                                               std::vector<float> *mu_phi,
                                               std::vector<float> *mu_charge,
                                               std::vector<float> *mu_pt_corr) {

    float temp_pt;
    mu_pt_corr->clear();
    for (unsigned int i = 0; i < mu_pt->size(); i++) {
        temp_pt = getSagittaCorrection((*mu_pt)[i], (*mu_eta)[i], (*mu_phi)[i],
                                       (int)(*mu_charge)[i]);
        mu_pt_corr->push_back(temp_pt);
    }

    return;
}
int SagittaCorrection::getDeltaBin(double eta, double phi) {

    int bin = -1;
    if (m_sagittaBias)
        bin = m_sagittaBias->FindBin(eta, phi);
    return bin;
}

SagittaCorrection::VariationType SagittaCorrection::toEnum(std::string mode) {

    if (mode == "Nominal")
        return Nominal;
    if (mode == "statUp")
        return statUp;
    if (mode == "statDown")
        return statDown;
    if (mode == "OffsetUp")
        return OffsetUp;
    if (mode == "OffsetDown")
        return OffsetDown;
    return None;
}

std::string SagittaCorrection::toString(SagittaCorrection::VariationType var) {

    if (var == Nominal)
        return "Nominal";
    if (var == statUp)
        return "statUp";
    if (var == statDown)
        return "statDown";
    if (var == OffsetUp)
        return "OffsetUp";
    if (var == OffsetDown)
        return "OffsetDown";
    return "None";
}

#endif
