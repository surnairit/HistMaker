#ifndef MICROTREEMAKER_CXX
#define MICROTREEMAKER_CXX

#include "MicroTreeMaker.h"

MicroTreeMaker::MicroTreeMaker(MiniTreeMakerCommon* treeIn,
                               TransientTree* treeOut, ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "MicroTreeMaker";
}

bool MicroTreeMaker::ExecuteBeforeSelection() {

    // Need to go here so they can access treeIn (?)
    tree_mu = (m_treeIn->actual_mu);
    tree_npv = (m_treeIn->npv);

    return true;
}

bool MicroTreeMaker::ExecuteAfterSelection() {

    tree_isReco = kTRUE;

    if (m_config->getStringParam("MICROTREE_BOSON", "") == "W") {
        FillTreeW(true);
        FillTreeWandZ();
    } else if (m_config->getStringParam("MICROTREE_BOSON", "") == "Z") {
        FillTreeZ(true);
        FillTreeWandZ();
    }

    microtree->Fill();

    return true;
}

bool MicroTreeMaker::ExecuteAfterSelectionFail() {

    tree_isReco = kFALSE;

    if (m_config->getStringParam("MICROTREE_BOSON", "") == "W") {
        FillTreeW(false);
        FillTreeWandZ();
    } else if (m_config->getStringParam("MICROTREE_BOSON", "") == "Z") {
        FillTreeZ(false);
        FillTreeWandZ();
    }

    microtree->Fill();
    return true;
}

bool MicroTreeMaker::Initialize() {

    microtree = new TTree("microtree", "microtree");
    microtree->SetDirectory(0);
    m_isSignal = m_config->getBoolParam("MICROTREE_SIGNAL", false);
    std::cout << "LOL " << m_isSignal << std::endl;

    if (m_config->getStringParam("MICROTREE_BOSON", "") == "W") {
        InitializeTreeWandZ();
        InitializeTreeW();
    }

    if (m_config->getStringParam("MICROTREE_BOSON", "") == "Z") {
        InitializeTreeWandZ();
        InitializeTreeZ();
    }

    return true;
}

bool MicroTreeMaker::Finalize() {

    TDirectory* dir = gFile->mkdir("MicroTree");
    dir->cd();
    gDirectory->pwd();
    microtree->Write();

    return true;
}

bool MicroTreeMaker::InitializeTreeWandZ() {

    microtree->Branch("genWeight", &tree_genWeight);
    microtree->Branch("evtWeight", &tree_evtWeight);
    microtree->Branch("isSignalMC", &tree_isSignalMC);
    microtree->Branch("isTruth", &tree_isTruth);
    microtree->Branch("boson_pT_truth", &tree_boson_pT_truth);
    microtree->Branch("boson_pTx_truth", &tree_boson_pTx_truth);
    microtree->Branch("boson_pTy_truth", &tree_boson_pTy_truth);
    microtree->Branch("boson_phi_truth", &tree_boson_phi_truth);
    microtree->Branch("boson_m_truth", &tree_boson_m_truth);
    microtree->Branch("boson_theta_truth", &tree_boson_theta_truth);
    microtree->Branch("boson_rapidity_truth", &tree_boson_rapidity_truth);
    microtree->Branch("mu", &tree_mu);
    microtree->Branch("npv", &tree_npv);
    microtree->Branch("sumEt", &tree_sumEt);
    microtree->Branch("sumEtUE", &tree_sumEtUE);
    microtree->Branch("isReco", &tree_isReco);
    microtree->Branch("boson_pT_reco", &tree_boson_pT_reco);
    microtree->Branch("boson_pTx_reco", &tree_boson_pTx_reco);
    microtree->Branch("boson_pTy_reco", &tree_boson_pTy_reco);
    microtree->Branch("boson_phi_reco", &tree_boson_phi_reco);

    return true;
}

bool MicroTreeMaker::InitializeTreeW() {

    microtree->Branch("boson_mT_truth", &tree_boson_mT_truth);
    microtree->Branch("lep_pT_truth", &tree_lep_pT_truth);
    microtree->Branch("lep_eta_truth", &tree_lep_eta_truth);
    microtree->Branch("lep_charge_truth", &tree_lep_charge_truth);
    microtree->Branch("DeltaPhi_truth", &tree_DeltaPhi_truth);
    microtree->Branch("nu_pT", &tree_nu_pT);
    microtree->Branch("boson_mT_reco", &tree_boson_mT_reco);
    microtree->Branch("lep_pT_reco", &tree_lep_pT_reco);
    microtree->Branch("lep_eta_reco", &tree_lep_eta_reco);
    microtree->Branch("lep_charge_reco", &tree_lep_charge_reco);
    microtree->Branch("DeltaPhi_reco", &tree_DeltaPhi_reco);
    microtree->Branch("met", &tree_met);

    return true;
}

bool MicroTreeMaker::InitializeTreeZ() {

    microtree->Branch("boson_m_reco", &tree_boson_m_reco);
    microtree->Branch("boson_rapidity_reco", &tree_boson_rapidity_reco);
    microtree->Branch("dilep_pT", &tree_dilep_pT);
    microtree->Branch("dilep_pTx", &tree_dilep_pTx);
    microtree->Branch("dilep_pTy", &tree_dilep_pTy);

    microtree->Branch("lep1_eta_truth", &tree_lep1_eta_truth);
    microtree->Branch("lep2_eta_truth", &tree_lep2_eta_truth);
    microtree->Branch("lep1_eta_reco", &tree_lep1_eta_reco);
    microtree->Branch("lep2_eta_reco", &tree_lep2_eta_reco);
    microtree->Branch("lep1_pt_truth", &tree_lep1_pt_truth);
    microtree->Branch("lep2_pt_truth", &tree_lep2_pt_truth);
    microtree->Branch("lep1_pt_reco", &tree_lep1_pt_reco);
    microtree->Branch("lep2_pt_reco", &tree_lep2_pt_reco);
    microtree->Branch("lep1_charge_reco", &tree_lep1_charge_reco);
    microtree->Branch("lep2_charge_reco", &tree_lep2_charge_reco);
    microtree->Branch("lep1_quality_reco", &tree_lep1_quality_reco);
    microtree->Branch("lep2_quality_reco", &tree_lep2_quality_reco);
    microtree->Branch("lep1_ptvarcone20", &tree_lep1_ptvarcone20);
    microtree->Branch("lep2_ptvarcone20", &tree_lep2_ptvarcone20);
    microtree->Branch("lep1_topoetcone20", &tree_lep1_topoetcone20);
    microtree->Branch("lep2_topoetcone20", &tree_lep2_topoetcone20);

    return true;
}

bool MicroTreeMaker::FillTreeWandZ() {

    tree_isSignalMC = (m_isSignal) ? kTRUE : kFALSE;
    tree_genWeight = (m_isSignal) ? (m_treeOut->genWeight) : 0.;
    tree_evtWeight = (m_isSignal) ? (m_treeOut->eventWeight) : 0.;
    tree_boson_pT_truth = (m_isSignal) ? (m_treeOut->genBoson_tlv).Pt() : 0.;
    tree_boson_pTx_truth = (m_isSignal) ? (m_treeOut->genBoson_tlv).Px() : 0.;
    tree_boson_pTy_truth = (m_isSignal) ? (m_treeOut->genBoson_tlv).Py() : 0.;
    tree_boson_phi_truth = (m_isSignal) ? (m_treeOut->genBoson_tlv).Phi() : 0.;
    tree_boson_m_truth = (m_isSignal) ? (m_treeOut->genBoson_tlv).M() : 0.;
    tree_boson_theta_truth =
        (m_isSignal) ? (m_treeOut->genBoson_tlv).Theta() : 0.;
    tree_boson_rapidity_truth =
        (m_isSignal) ? (m_treeOut->genBoson_tlv).Rapidity() : 0.;

    UT_rotate = -m_treeOut->ut_tlv;
    tree_sumEt = (m_treeOut->sumEt);
    tree_sumEtUE = (m_treeOut->sumEtUE);
    tree_boson_pT_reco = (m_treeOut->ut_tlv).Pt();
    tree_boson_pTx_reco = UT_rotate.Px();
    tree_boson_pTy_reco = UT_rotate.Py();
    tree_boson_phi_reco = UT_rotate.Phi();
    tree_met = (m_treeOut->met_tlv).Pt();

    return true;
}

bool MicroTreeMaker::FillTreeW(bool reco) {

    tree_boson_mT_truth = (m_isSignal) ? (m_treeOut->genBoson_mT) : 0.;
    tree_lep_pT_truth = (m_isSignal) ? (m_treeOut->genLeptons_tlv)[0].Pt() : 0.;
    tree_lep_eta_truth =
        (m_isSignal) ? (m_treeOut->genLeptons_tlv)[0].Eta() : 0.;
    tree_lep_charge_truth = (m_isSignal)
                                ? -((m_treeOut->genLeptons_type)[0]) /
                                      abs((m_treeOut->genLeptons_type)[0])
                                : 0.;
    tree_DeltaPhi_truth = (m_isSignal)
                              ? (m_treeOut->genNeutrinos_tlv)[0].DeltaPhi(
                                    (m_treeOut->genLeptons_tlv)[0])
                              : 0.;
    tree_nu_pT = (m_isSignal) ? ((m_treeOut->genNeutrinos_tlv)[0]).Pt() : 0.;

    if (m_isSignal) {
        if ((m_treeOut->genLeptons_tlv)[0].Pt() > 25000 &&
            abs((m_treeOut->genLeptons_tlv)[0].Eta()) < 2.5 &&
            (m_treeOut->genNeutrinos_tlv)[0].Pt() > 25000 &&
            m_treeOut->genBoson_mT > 50000) {
            tree_isTruth = kTRUE;
        } else {
            tree_isTruth = kFALSE;
        }
    }

    if ((m_treeOut->elcut_charge).size() == 1) {
        tree_lep_pT_reco = (reco) ? (m_treeOut->elcut_tlv)[0].Pt() : 0.;
        tree_lep_eta_reco = (reco) ? (m_treeOut->elcut_tlv)[0].Eta() : 0.;
        tree_lep_charge_reco = (reco) ? (m_treeOut->elcut_charge)[0] : 0.;
        tree_DeltaPhi_reco =
            (reco) ? (m_treeOut->ut_tlv).DeltaPhi((m_treeOut->elcut_tlv)[0])
                   : 0.;
    } else if ((m_treeOut->mucut_charge).size() == 1) {
        tree_lep_pT_reco = (reco) ? (m_treeOut->mucut_tlv)[0].Pt() : 0.;
        tree_lep_eta_reco = (reco) ? (m_treeOut->mucut_tlv)[0].Eta() : 0.;
        tree_lep_charge_reco = (reco) ? (m_treeOut->mucut_charge)[0] : 0.;
        tree_DeltaPhi_reco =
            (reco) ? (m_treeOut->ut_tlv).DeltaPhi((m_treeOut->mucut_tlv)[0])
                   : 0.;
    }

    tree_boson_mT_reco = (reco) ? (m_treeOut->recoW_mT) : 0.;

    return true;
}

bool MicroTreeMaker::FillTreeZ(bool reco) {

    tree_boson_rapidity_truth =
        (m_isSignal) ? (m_treeOut->genBoson_tlv).Rapidity() : 0.;
    if (m_isSignal) {
        if ((m_treeOut->genLeptons_tlv).size() > 1) {
            tree_lep1_eta_truth = (m_treeOut->genLeptons_tlv)[0].Eta();
            tree_lep2_eta_truth = (m_treeOut->genLeptons_tlv)[1].Eta();
            tree_lep1_pt_truth = (m_treeOut->genLeptons_tlv)[0].Pt();
            tree_lep2_pt_truth = (m_treeOut->genLeptons_tlv)[1].Pt();
        }
    }
    // tree_lep1_eta_truth = (m_isSignal) ? (m_treeOut->genLeptons_tlv)[0].Eta()
    // : 0.; tree_lep2_eta_truth = (m_isSignal) ?
    // (m_treeOut->genLeptons_tlv)[1].Eta() : 0.;

    if (m_isSignal) {
        // testing next line
        if ((m_treeOut->genLeptons_type).size() > 1) {

            if (((m_treeOut->genLeptons_type)[0]) *
                        ((m_treeOut->genLeptons_type)[1]) <
                    0 &&
                (m_treeOut->genBoson_tlv).M() > 66000 &&
                (m_treeOut->genBoson_tlv).M() < 116000) {
                tree_isTruth = kTRUE;
            }
        } else {
            tree_isTruth = kFALSE;
        }
    }

    if ((m_treeOut->elcut_charge).size() == 2) {
        tree_lep1_eta_reco = (reco) ? (m_treeOut->elcut_tlv)[0].Eta() : 0.;
        tree_lep2_eta_reco = (reco) ? (m_treeOut->elcut_tlv)[1].Eta() : 0.;
        tree_lep1_pt_reco = (reco) ? (m_treeOut->elcut_tlv)[0].Pt() : 0.;
        tree_lep2_pt_reco = (reco) ? (m_treeOut->elcut_tlv)[1].Pt() : 0.;
        tree_lep1_charge_reco = (reco) ? (m_treeOut->elcut_charge)[0] : 0.;
        tree_lep2_charge_reco = (reco) ? (m_treeOut->elcut_charge)[1] : 0.;
        tree_lep1_quality_reco = (reco) ? (m_treeOut->elcut_MediumID)[0] : 0.;
        tree_lep2_quality_reco = (reco) ? (m_treeOut->elcut_MediumID)[1] : 0.;
        tree_lep1_ptvarcone20 =
            (reco) ? (*m_treeIn->el_isolation)[m_treeOut->elcut_index[0]]
                                              ["ptvarcone20"]
                   : 0;
        tree_lep2_ptvarcone20 =
            (reco) ? (*m_treeIn->el_isolation)[m_treeOut->elcut_index[1]]
                                              ["ptvarcone20"]
                   : 0;
        tree_lep1_topoetcone20 =
            (reco) ? (*m_treeIn->el_isolation)[m_treeOut->elcut_index[0]]
                                              ["topoetcone20"]
                   : 0;
        tree_lep2_topoetcone20 =
            (reco) ? (*m_treeIn->el_isolation)[m_treeOut->elcut_index[1]]
                                              ["topoetcone20"]
                   : 0;
        tree_dilep_pT = (reco) ? (m_treeOut->recoZ_tlv).Pt() : 0.;
        tree_dilep_pTx = (reco) ? (m_treeOut->recoZ_tlv).Px() : 0.;
        tree_dilep_pTy = (reco) ? (m_treeOut->recoZ_tlv).Py() : 0.;

    } else if ((m_treeOut->mucut_charge).size() == 2) {
        tree_lep1_eta_reco = (reco) ? (m_treeOut->mucut_tlv)[0].Eta() : 0.;
        tree_lep2_eta_reco = (reco) ? (m_treeOut->mucut_tlv)[1].Eta() : 0.;
        tree_lep1_pt_reco = (reco) ? (m_treeOut->mucut_tlv)[0].Pt() : 0.;
        tree_lep2_pt_reco = (reco) ? (m_treeOut->mucut_tlv)[1].Pt() : 0.;
        tree_lep1_charge_reco = (reco) ? (m_treeOut->mucut_charge)[0] : 0.;
        tree_lep2_charge_reco = (reco) ? (m_treeOut->mucut_charge)[1] : 0.;
        tree_lep1_quality_reco = 0.;
        tree_lep2_quality_reco = 0.;
        tree_lep1_ptvarcone20 =
            (reco) ? (*m_treeIn->mu_isolation)[m_treeOut->mucut_index[0]]
                                              ["ptvarcone20"]
                   : 0;
        tree_lep2_ptvarcone20 =
            (reco) ? (*m_treeIn->mu_isolation)[m_treeOut->mucut_index[1]]
                                              ["ptvarcone20"]
                   : 0;
        tree_lep1_topoetcone20 =
            (reco) ? (*m_treeIn->mu_isolation)[m_treeOut->mucut_index[0]]
                                              ["topoetcone20"]
                   : 0;
        tree_lep2_topoetcone20 =
            (reco) ? (*m_treeIn->mu_isolation)[m_treeOut->mucut_index[1]]
                                              ["topoetcone20"]
                   : 0;
        tree_dilep_pT = (reco) ? (m_treeOut->recoZ_tlv).Pt() : 0.;
        tree_dilep_pTx = (reco) ? (m_treeOut->recoZ_tlv).Px() : 0.;
        tree_dilep_pTy = (reco) ? (m_treeOut->recoZ_tlv).Py() : 0.;
    }

    tree_boson_rapidity_reco = (reco) ? (m_treeOut->recoZ_tlv).Rapidity() : 0.;
    tree_boson_m_reco = (reco) ? (m_treeOut->recoZ_tlv).M() : 0.;

    return true;
}

#endif
