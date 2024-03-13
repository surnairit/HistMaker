
#ifndef PHICS_CXX
#define PHICS_CXX

#include "PhiCS.h"

#include "TRandom.h"

// beam energy (MeV)
#define ebeam 6.5e3

PhiCS::PhiCS(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
             ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "PhiCS";

    m_isMC = config->getBoolParam("ISMC", true);
    if (!m_isMC) {
        m_betavalues = vector<float>(1);
        m_betavalues[0] = 0;
    } else
        m_betavalues = config->getFloatParamVec("PHICS_BETAS");
    m_etabins = config->getFloatParamVec("PHICS_ETAS");
    m_2Detabinning = config->getBoolParam("PHICS_2DETA", false);
    m_nsmear = config->getIntParam("PHICS_NSMEAR", 50);
}

bool PhiCS::ExecuteBeforeSelection() {

    return true;
}

bool PhiCS::ExecuteAfterSelection() {
    if (m_etabins.size() == 0)
        return true;

    TLorentzVector p0 = m_treeOut->mucut_tlv[0];
    TLorentzVector p1 = m_treeOut->mucut_tlv[1];
    int ch0 = m_treeIn->mu_charge->at(m_treeOut->mucut_index[0]);

    double pt0 = p0.Pt();
    double pt1 = p1.Pt();

    TLorentzVector s0, s1;
    double k0, k1;
    double costhetaCS, phiCS;

    unsigned int i0 = 0, i1 = 0;
    float eta0 = p0.Eta();
    float eta1 = p1.Eta();

    // ignore if eta out of range
    if (eta0 < m_etabins[0] || eta0 > m_etabins[m_etabins.size() - 1])
        return true;
    if (eta1 < m_etabins[0] || eta1 > m_etabins[m_etabins.size() - 1])
        return true;

    // find the eta bins
    for (; i0 < m_etabins.size() - 1; i0++)
        if (eta0 >= m_etabins[i0] && eta0 < m_etabins[i0 + 1])
            break;
    if (m_2Detabinning)
        for (; i1 < m_etabins.size() - 1; i1++)
            if (eta1 >= m_etabins[i1] && eta1 < m_etabins[i1 + 1])
                break;

    // loop over beta values
    for (unsigned int ib = 0; ib < m_betavalues.size(); ib++) {
        auto beta = m_betavalues[ib];
        Triplet idx(i0, i1, ib);

        // do the smearing
        for (unsigned int j = 0; j < m_nsmear; j++) {
            k0 = max(0., 1. + beta * gRandom->Gaus(0, 1) * pt0 *
                                  1e-3);  // beta in GeV-1
            k1 = max(0., 1. + beta * gRandom->Gaus(0, 1) * pt1 *
                                  1e-3);  // beta in GeV-1
            s0 = p0;
            s1 = p1;
            s0.SetPerp(k0 * pt0);
            s1.SetPerp(k1 * pt1);

            // compute phiCS
            TLVUtils::getCSFAngles(s0, ch0, s1, ebeam, costhetaCS, phiCS);
            m_hists[idx]->Fill(phiCS);
        }
    }

    return true;
}

bool PhiCS::ExecuteAfterSelectionFail() {

    return true;
}

bool PhiCS::Initialize() {

    // Initialize your own histos.
    unsigned int nbins1 = m_etabins.size() - 1;
    unsigned int nbins2 = m_2Detabinning ? m_etabins.size() - 1 : 1;
    for (unsigned int i1 = 0; i1 < nbins1; i1++) {
        for (unsigned int i2 = 0; i2 < nbins2; i2++) {
            for (unsigned int ib = 0; ib < m_betavalues.size(); ib++) {
                TString title;
                if (m_2Detabinning)
                    title = Form(
                        "%.1f<#eta_{1}<%.1f, %.1f<#eta_{2}<%.1f, #beta=%.2fe-4",
                        m_etabins[i1], m_etabins[i1 + 1], m_etabins[i2],
                        m_etabins[i2 + 1], m_betavalues[ib]);
                else
                    title = Form("%.1f<#eta{1,2}<%.1f, #beta=%.2fe-3",
                                 m_etabins[i1], m_etabins[i1 + 1],
                                 m_betavalues[ib] * 1e3);
                TH1F* hc = new TH1F(Form("phiCS_%d_%d_%d", i1, i2, ib), title,
                                    100, -TMath::Pi(), TMath::Pi());
                Triplet idx(i1, i2, ib);
                m_hists[idx] = hc;
            }
        }
    }

    return true;
}

bool PhiCS::Finalize() {

    // Uncomment to create the folder that correspondto your algo and then wrtie
    // your own histos.
    TDirectory* dir = gFile->mkdir("PhiCS");
    dir->cd();
    gDirectory->pwd();

    for (auto h : m_hists) {
        h.second->Write();
    }
    return true;
}

#endif
