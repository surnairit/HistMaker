#ifndef TRANSIENTTREE_CXX
#define TRANSIENTTREE_CXX

#include "TransientTree.h"

TransientTree::TransientTree(string name) {

    m_tree = new TTree(name.c_str(), name.c_str());

    clearElectrons();
    clearMuons();
    clearJets();
    clearEvent();
    clearTruth();
    clearTruthSmeared();
}

TransientTree::~TransientTree() {}

// Electrons

void TransientTree::branchElectrons() {

    m_tree->Branch("elcut_n", &elcut_n);
    m_tree->Branch("elcut_index", &elcut_index);
    m_tree->Branch("elcut_charge", &elcut_charge);
    m_tree->Branch("elcut_MediumID", &elcut_MediumID);
    m_tree->Branch("elcut_TightID", &elcut_TightID);
    m_tree->Branch("elcut_offlineWeight", &elcut_offlineWeight);
    m_tree->Branch("elcut_offlineMCEff", &elcut_offlineMCEff);
    m_tree->Branch("elcut_triggerWeight", &elcut_triggerWeight);
    m_tree->Branch("elcut_triggerMCEff", &elcut_triggerMCEff);
    m_tree->Branch("elcut_triggerMatched", &elcut_triggerMatched);
    m_tree->Branch("elcut_isIsolated", &elcut_isIsolated);
    m_tree->Branch("elcut_ptcone20", &elcut_ptcone20);
    m_tree->Branch("elcut_topoetcone20", &elcut_topoetcone20);
    m_tree->Branch("elcut_ptvarcone20topT", &elcut_ptvarcone20topT);

    elcut_tlv_branch = &elcut_tlv;
    m_tree->Branch("elcut_tlv", "vector<TLorentzVector>", &elcut_tlv_branch,
                   32000, 0);
}

void TransientTree::clearElectrons() {

    elcut_n = 0;
    elcut_index.clear();
    elcut_charge.clear();
    elcut_MediumID.clear();
    elcut_TightID.clear();
    elcut_offlineWeight.clear();
    elcut_offlineMCEff.clear();
    elcut_triggerWeight.clear();
    elcut_triggerMCEff.clear();
    elcut_triggerMatched.clear();
    elcut_isIsolated.clear();
    elcut_ptcone20.clear();
    elcut_topoetcone20.clear();
    elcut_ptvarcone20topT.clear();
    elcut_tlv.clear();
}

// Muons

void TransientTree::branchMuons() {

    m_tree->Branch("mucut_n", &mucut_n);
    m_tree->Branch("mucut_index", &mucut_index);
    m_tree->Branch("mucut_charge", &mucut_charge);
    m_tree->Branch("mucut_TightID", &mucut_TightID);
    m_tree->Branch("mucut_offlineWeight", &mucut_offlineWeight);
    m_tree->Branch("mucut_offlineMCEff", &mucut_offlineMCEff);
    m_tree->Branch("mucut_triggerWeight", &mucut_triggerWeight);
    m_tree->Branch("mucut_triggerMCEff", &mucut_triggerMCEff);
    m_tree->Branch("mucut_triggerMatched", &mucut_triggerMatched);
    m_tree->Branch("mucut_isIsolated", &mucut_isIsolated);
    m_tree->Branch("mucut_ptcone20", &mucut_ptcone20);
    m_tree->Branch("mucut_topoetcone20", &mucut_topoetcone20);
    m_tree->Branch("mucut_ptvarcone20topT", &mucut_ptvarcone20topT);

    mucut_tlv_branch = &mucut_tlv;
    m_tree->Branch("mucut_tlv", "vector<TLorentzVector>", &mucut_tlv_branch,
                   32000, 0);

    m_tree->Branch("murem_n", &murem_n);
    murem_tlv_branch = &murem_tlv;
    m_tree->Branch("murem_tlv", "vector<TLorentzVector>", &murem_tlv_branch,
                   32000, 0);
}

void TransientTree::clearMuons() {

    mucut_n = 0;
    mucut_index.clear();
    mucut_charge.clear();
    mucut_TightID.clear();
    mucut_offlineWeight.clear();
    mucut_offlineMCEff.clear();
    mucut_triggerWeight.clear();
    mucut_triggerMCEff.clear();
    mucut_triggerMatched.clear();
    mucut_isIsolated.clear();
    mucut_ptcone20.clear();
    mucut_topoetcone20.clear();
    mucut_ptvarcone20topT.clear();
    mucut_tlv.clear();

    murem_n = 0;
    murem_tlv.clear();
}

// Jets

void TransientTree::branchJets() {

    m_tree->Branch("jetcut_n", &jetcut_n);
    m_tree->Branch("jetcut_index", &jetcut_index);
    m_tree->Branch("jetcut_weight", &jetcut_weight);
    m_tree->Branch("jetcut_drmu", &jetcut_drmu);
    m_tree->Branch("jetcut_drel", &jetcut_drel);

    jetcut_tlv_branch = &jetcut_tlv;
    m_tree->Branch("jetcut_tlv", "vector<TLorentzVector>", &jetcut_tlv_branch,
                   32000, 0);
}

void TransientTree::clearJets() {

    jetcut_n = 0;
    jetcut_index.clear();
    jetcut_weight.clear();
    jetcut_drmu.clear();
    jetcut_drel.clear();
    jetcut_tlv.clear();
}

// Event variables

void TransientTree::branchEvent() {

    m_tree->Branch("eventWeight", &eventWeight);
    m_tree->Branch("pileupWeight", &pileupWeight);
    m_tree->Branch("sumetWeight", &sumetWeight);
    m_tree->Branch("vertexWeight", &vertexWeight);
    m_tree->Branch("pvlepWeight", &pvlepWeight);
    m_tree->Branch("objectWeight", &objectWeight);

    m_tree->Branch("sumEt", &sumEt);
    m_tree->Branch("sumEtUE", &sumEtUE);

    ut_tlv_branch = &ut_tlv;
    m_tree->Branch("ut_tlv", "TLorentzVector", &ut_tlv_branch, 32000, -1);

    met_tlv_branch = &met_tlv;
    m_tree->Branch("met_tlv", "TLorentzVector", &met_tlv_branch, 32000, -1);

    recoW_tlv_branch = &recoW_tlv;
    m_tree->Branch("recoW_charge", &recoW_charge);
    m_tree->Branch("recoW_mT", &recoW_mT);
    m_tree->Branch("recoW_tlv", "TLorentzVector", &recoW_tlv_branch, 32000, -1);

    recoZ_tlv_branch = &recoZ_tlv;
    m_tree->Branch("recoZ_mT", &recoZ_mT);
    m_tree->Branch("recoZ_mTPlus", &recoZ_mTPlus);
    m_tree->Branch("recoZ_mTPinus", &recoZ_mTMinus);
    m_tree->Branch("recoZ_metPlus", &recoZ_metPlus);
    m_tree->Branch("recoZ_metMinus", &recoZ_metMinus);
    m_tree->Branch("recoZ_tlv", "TLorentzVector", &recoZ_tlv_branch, 32000, -1);

    m_tree->Branch("recoCosThetaCS", &recoCosThetaCS);
    m_tree->Branch("recoPhiCS", &recoPhiCS);
    m_tree->Branch("recoPhiStar", &recoPhiStar);

    m_tree->Branch("uParBoson", &uParBoson);
    m_tree->Branch("uPerpBoson", &uPerpBoson);
    m_tree->Branch("uParGenBoson", &uParGenBoson);
    m_tree->Branch("uPerpGenBoson", &uPerpGenBoson);
    m_tree->Branch("uParLepton", &uParLepton);
    m_tree->Branch("uPerpLepton", &uPerpLepton);

    m_tree->Branch("mt_reco_map",          &mt_reco_map);
    m_tree->Branch("lpt_reco_map",          &lpt_reco_map);
    m_tree->Branch("nvpt_reco_map",          &nvpt_reco_map);
}

void TransientTree::clearEvent() {

    eventFilled = false;

    eventWeight = 1.;
    pileupWeight = 1.;
    sumetWeight = 1.;
    vertexWeight = 1.;
    pvlepWeight = 1.;
    objectWeight = 1.;

    sumEt = 0.;
    sumEtUE = 0.;

    ut_tlv.SetPxPyPzE(0., 0., 0., 0.);
    met_tlv.SetPxPyPzE(0., 0., 0., 0.);

    recoW_charge = 0;
    recoW_mT = 0;
    recoW_tlv.SetPxPyPzE(0., 0., 0., 0.);

    recoZ_mT = 0;
    recoZ_mTPlus = 0;
    recoZ_mTMinus = 0;
    recoZ_metPlus = 0;
    recoZ_metMinus = 0;
    recoZ_tlv.SetPxPyPzE(0., 0., 0., 0.);

    recoCosThetaCS = 0;
    recoPhiCS = 0;
    recoPhiStar = 0;

    uParBoson = 0;
    uPerpBoson = 0;
    uParGenBoson = 0;
    uPerpGenBoson = 0;
    uParLepton = 0;
    uPerpLepton = 0;
}

// Truth

void TransientTree::branchTruth() {

    m_tree->Branch("genWeight", &genWeight);
    m_tree->Branch("kinWeight", &kinWeight);
    m_tree->Branch("truthWeight", &truthWeight);

    genBoson_tlv_branch = &genBoson_tlv;
    m_tree->Branch("genBoson_type", &genBoson_type);
    m_tree->Branch("genBoson_mT", &genBoson_mT);
    m_tree->Branch("genBoson_tlv", "TLorentzVector", &genBoson_tlv_branch,
                   32000, -1);

    genLeptons_tlv_branch = &genLeptons_tlv;
    m_tree->Branch("genLeptons_n", &genLeptons_n);
    m_tree->Branch("genLeptons_type", &genLeptons_type);
    m_tree->Branch("genLeptons_tlv", "vector<TLorentzVector>",
                   &genLeptons_tlv_branch, 32000, 0);

    genNeutrinos_tlv_branch = &genNeutrinos_tlv;
    m_tree->Branch("genNeutrinos_n", &genNeutrinos_n);
    m_tree->Branch("genNeutrinos_type", &genNeutrinos_type);
    m_tree->Branch("genNeutrinos_tlv", "vector<TLorentzVector>",
                   &genNeutrinos_tlv_branch, 32000, 0);

    genPhotons_tlv_branch = &genPhotons_tlv;
    m_tree->Branch("genPhotons_n", &genPhotons_n);
    m_tree->Branch("genPhotons_tlv", "vector<TLorentzVector>",
                   &genPhotons_tlv_branch, 32000, 0);

    m_tree->Branch("genCosThetaCS", &genCosThetaCS);
    m_tree->Branch("genPhiCS", &genPhiCS);
    m_tree->Branch("genPhiStar", &genPhiStar);

    m_tree->Branch("mt_truth_map",            &mt_truth_map);
    m_tree->Branch("lpt_truth_map",            &lpt_truth_map);
    m_tree->Branch("nvpt_truth_map",            &nvpt_truth_map);
}

void TransientTree::clearTruth() {

    truthFilled = false;

    genWeight = 1.;
    kinWeight = 1.;
    truthWeight = 1.;

    genBoson_type = 0;
    genBoson_tlv.SetPxPyPzE(0., 0., 0., 0.);
    genBoson_mT = 0;

    genLeptons_n = 0;
    genLeptons_type.clear();
    genLeptons_tlv.clear();

    genNeutrinos_n = 0;
    genNeutrinos_type.clear();
    genNeutrinos_tlv.clear();

    genPhotons_n = 0;
    genPhotons_tlv.clear();

    genCosThetaCS = 0;
    genPhiCS = 0;
    genPhiStar = 0;

    lpt_truth_map=-999;
    mt_truth_map=-999;
    nvpt_truth_map=-999;

}

// Smeared truth

void TransientTree::branchTruthSmeared() {

    smearedBoson_tlv_branch = &smearedBoson_tlv;
    smearedRecoil_tlv_branch = &smearedRecoil_tlv;
    m_tree->Branch("smearedBoson_type", &smearedBoson_type);
    m_tree->Branch("smearedBoson_mT", &smearedBoson_mT);
    m_tree->Branch("smearedBoson_tlv", "TLorentzVector",
                   &smearedBoson_tlv_branch, 32000, -1);
    m_tree->Branch("smearedRecoil_tlv", "TLorentzVector",
                   &smearedRecoil_tlv_branch, 32000, -1);

    smearedLeptons_tlv_branch = &smearedLeptons_tlv;
    m_tree->Branch("smearedLeptons_n", &smearedLeptons_n);
    m_tree->Branch("smearedLeptons_type", &smearedLeptons_type);
    m_tree->Branch("smearedLeptons_offlineWeight",
                   &smearedLeptons_offlineWeight);
    m_tree->Branch("smearedLeptons_triggerWeight",
                   &smearedLeptons_triggerWeight);
    m_tree->Branch("smearedLeptons_tlv", "vector<TLorentzVector>",
                   &smearedLeptons_tlv_branch, 32000, 0);

    smearedNeutrinos_tlv_branch = &smearedNeutrinos_tlv;
    m_tree->Branch("smearedNeutrinos_n", &smearedNeutrinos_n);
    m_tree->Branch("smearedNeutrinos_type", &smearedNeutrinos_type);
    m_tree->Branch("smearedNeutrinos_tlv", "vector<TLorentzVector>",
                   &smearedNeutrinos_tlv_branch, 32000, 0);

    smearedPhotons_tlv_branch = &smearedPhotons_tlv;
    m_tree->Branch("smearedPhotons_n", &smearedPhotons_n);
    m_tree->Branch("smearedPhotons_tlv", "vector<TLorentzVector>",
                   &smearedPhotons_tlv_branch, 32000, 0);

    m_tree->Branch("smearedUParGenBoson", &smearedUParGenBoson);
    m_tree->Branch("smearedUPerpGenBoson", &smearedUPerpGenBoson);
    m_tree->Branch("smearedUParGenLepton", &smearedUParGenLepton);
    m_tree->Branch("smearedUPerpGenLepton", &smearedUPerpGenLepton);
}

void TransientTree::clearTruthSmeared() {

    smearedBoson_type = 0;
    smearedBoson_mT = 0;
    smearedBoson_tlv.SetPxPyPzE(0., 0., 0., 0.);
    smearedRecoil_tlv.SetPxPyPzE(0., 0., 0., 0.);

    smearedLeptons_n = 0;
    smearedLeptons_type.clear();
    smearedLeptons_tlv.clear();
    smearedLeptons_offlineWeight.clear();
    smearedLeptons_triggerWeight.clear();

    smearedNeutrinos_n = 0;
    smearedNeutrinos_type.clear();
    smearedNeutrinos_tlv.clear();

    smearedPhotons_n = 0;
    smearedPhotons_tlv.clear();

    smearedUParGenBoson = 0;
    smearedUPerpGenBoson = 0;
    smearedUParGenLepton = 0;
    smearedUPerpGenLepton = 0;
}

#endif
