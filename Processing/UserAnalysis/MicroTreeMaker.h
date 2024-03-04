
#ifndef MICROTREEMAKER_H
#define MICROTREEMAKER_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "TFile.h"
#include "TLorentzVector.h"
#include "TTree.h"
#include "UserBase.h"

class MicroTreeMaker : public UserBase {

   public:
    MicroTreeMaker(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                   ConfigTool* config);

    bool ExecuteBeforeSelection();
    bool ExecuteAfterSelection();
    bool ExecuteAfterSelectionFail();
    bool Initialize();
    bool Finalize();

    bool FillTreeWandZ();
    bool FillTreeW(bool reco);
    bool FillTreeZ(bool reco);

    bool InitializeTreeWandZ();
    bool InitializeTreeW();
    bool InitializeTreeZ();

   private:
    // Define your histos here

    TTree* microtree;

    TLorentzVector UT_rotate;
    Bool_t m_isSignal;

    Float_t tree_mu, tree_npv, tree_sumEt, tree_sumEtUE;
    Float_t tree_genWeight, tree_evtWeight;
    Bool_t tree_isReco, tree_isTruth, tree_isSignalMC;

    Float_t tree_boson_pT_truth, tree_boson_pT_reco;
    Float_t tree_boson_pTx_truth, tree_boson_pTx_reco;
    Float_t tree_boson_pTy_truth, tree_boson_pTy_reco;
    Float_t tree_boson_phi_truth, tree_boson_phi_reco;
    Float_t tree_boson_mT_truth, tree_boson_mT_reco;
    Float_t tree_boson_m_truth, tree_boson_m_reco;
    Float_t tree_boson_theta_truth;

    Float_t tree_lep_pT_reco, tree_lep_eta_reco, tree_lep_charge_reco;
    Float_t tree_lep_pT_truth, tree_lep_eta_truth, tree_lep_charge_truth;

    Float_t tree_DeltaPhi_truth, tree_DeltaPhi_reco;

    Float_t tree_lep1_eta_truth, tree_lep2_eta_truth;
    Float_t tree_lep1_eta_reco, tree_lep2_eta_reco;
    Float_t tree_lep1_pt_truth, tree_lep2_pt_truth;
    Float_t tree_lep1_pt_reco, tree_lep2_pt_reco;
    Float_t tree_lep1_charge_reco, tree_lep2_charge_reco;
    Float_t tree_lep1_quality_reco, tree_lep2_quality_reco;
    Float_t tree_boson_rapidity_truth, tree_boson_rapidity_reco;

    Float_t tree_lep1_ptvarcone20, tree_lep2_ptvarcone20;
    Float_t tree_lep1_topoetcone20, tree_lep2_topoetcone20;
    Float_t tree_dilep_pT, tree_dilep_pTx, tree_dilep_pTy;
    Float_t tree_nu_pT;
    Float_t tree_met;
};

#endif
