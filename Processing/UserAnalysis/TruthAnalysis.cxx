
#ifndef TRUTHANALYSIS_CXX
#define TRUTHANALYSIS_CXX

#include "TruthAnalysis.h"

TruthAnalysis::TruthAnalysis(MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "TruthAnalysis";

    m_aimom = new AiMoments(m_AlgName);
}

bool TruthAnalysis::ExecuteBeforeSelection() {

    //  cout << "TruthAnalysis " << m_treeOut->genWeight << " " <<
    //  m_treeOut->truthWeight << endl;

    double weight = m_treeOut->kinWeight;
    double ebeam = 6500.;     // TODO : this shouldn't matter, remove
    TLorentzVector lv1, lv2;  // TODO : convert AiMoments to MeV (switchable)

    if (m_treeOut->genLeptons_n == 1 && m_treeOut->genNeutrinos_n == 1) {

        lv1.SetPtEtaPhiM(m_treeOut->genLeptons_tlv[0].Pt() / 1000.,
                         m_treeOut->genLeptons_tlv[0].Eta(),
                         m_treeOut->genLeptons_tlv[0].Phi(),
                         m_treeOut->genLeptons_tlv[0].M() / 1000.);
        lv2.SetPtEtaPhiM(m_treeOut->genNeutrinos_tlv[0].Pt() / 1000.,
                         m_treeOut->genNeutrinos_tlv[0].Eta(),
                         m_treeOut->genNeutrinos_tlv[0].Phi(),
                         m_treeOut->genNeutrinos_tlv[0].M() / 1000.);

        m_aimom->Execute(lv1, m_treeOut->genLeptons_type[0], lv2,
                         m_treeOut->genNeutrinos_type[0],
                         m_treeIn->tparton_pdgId1, m_treeIn->tparton_pdgId2,
                         ebeam, weight);

    } else if (m_treeOut->genLeptons_n == 2) {

        lv1.SetPtEtaPhiM(m_treeOut->genLeptons_tlv[0].Pt() / 1000.,
                         m_treeOut->genLeptons_tlv[0].Eta(),
                         m_treeOut->genLeptons_tlv[0].Phi(),
                         m_treeOut->genLeptons_tlv[0].M() / 1000.);
        lv2.SetPtEtaPhiM(m_treeOut->genLeptons_tlv[1].Pt() / 1000.,
                         m_treeOut->genLeptons_tlv[1].Eta(),
                         m_treeOut->genLeptons_tlv[1].Phi(),
                         m_treeOut->genLeptons_tlv[1].M() / 1000.);

        m_aimom->Execute(lv1, m_treeOut->genLeptons_type[0], lv2,
                         m_treeOut->genLeptons_type[1],
                         m_treeIn->tparton_pdgId1, m_treeIn->tparton_pdgId2,
                         ebeam, weight);
    }

    return true;
}

bool TruthAnalysis::ExecuteAfterSelection() {

    return true;
}

bool TruthAnalysis::ExecuteAfterSelectionFail() {

    return true;
}

bool TruthAnalysis::Initialize() {

    m_aimom->Initialize();

    return true;
}

bool TruthAnalysis::Finalize() {

    m_aimom->Finalize();

    return true;
}

#endif
