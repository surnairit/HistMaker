#ifndef ISOLATIONEFFICIENCYANALYSIS_H
#define ISOLATIONEFFICIENCYANALYSIS_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "UserBase.h"

#define DECLARE_1D_EFFICIENCY_HISTS(var) \
    TH1D* m_hist_##var##_lep_total; \
    TH1D* m_hist_##var##_lep_pass; \
    TH1D* m_hist_##var##_lepPos_total; \
    TH1D* m_hist_##var##_lepPos_pass; \
    TH1D* m_hist_##var##_lepNeg_total; \
    TH1D* m_hist_##var##_lepNeg_pass;

#define DECLARE_2D_EFFICIENCY_HISTS(var1, var2) \
    TH2D* m_hist_##var1##_##var2##_lep_total; \
    TH2D* m_hist_##var1##_##var2##_lep_pass; \
    TH2D* m_hist_##var1##_##var2##_lepPos_total; \
    TH2D* m_hist_##var1##_##var2##_lepPos_pass; \
    TH2D* m_hist_##var1##_##var2##_lepNeg_total; \
    TH2D* m_hist_##var1##_##var2##_lepNeg_pass;

#define INITIALIZE_1D_EFFICIENCY_HISTS(var, nbins, xmin, xmax) \
    m_hist_##var##_lep_total = new TH1D(#var "_lep_total", #var "_lep_total", nbins, xmin, xmax); \
    m_hist_##var##_lep_pass = new TH1D(#var "_lep_pass", #var "_lep_pass", nbins, xmin, xmax); \
    m_hist_##var##_lepPos_total = new TH1D(#var "_lepPos_total", #var "_lepPos_total", nbins, xmin, xmax); \
    m_hist_##var##_lepPos_pass = new TH1D(#var "_lepPos_pass", #var "_lepPos_pass", nbins, xmin, xmax); \
    m_hist_##var##_lepNeg_total = new TH1D(#var "_lepNeg_total", #var "_lepNeg_total", nbins, xmin, xmax); \
    m_hist_##var##_lepNeg_pass = new TH1D(#var "_lepNeg_pass", #var "_lepNeg_pass", nbins, xmin, xmax);

#define INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(var, ...) \
    Double_t bins_##var[] = {__VA_ARGS__}; \
    Int_t nbins_##var = sizeof(bins_##var)/sizeof(bins_##var[0]) - 1; \
    m_hist_##var##_lep_total = new TH1D(#var "_lep_total", #var "_lep_total", nbins_##var, bins_##var); \
    m_hist_##var##_lep_pass = new TH1D(#var "_lep_pass", #var "_lep_pass", nbins_##var, bins_##var); \
    m_hist_##var##_lepPos_total = new TH1D(#var "_lepPos_total", #var "_lepPos_total", nbins_##var, bins_##var); \
    m_hist_##var##_lepPos_pass = new TH1D(#var "_lepPos_pass", #var "_lepPos_pass", nbins_##var, bins_##var); \
    m_hist_##var##_lepNeg_total = new TH1D(#var "_lepNeg_total", #var "_lepNeg_total", nbins_##var, bins_##var); \
    m_hist_##var##_lepNeg_pass = new TH1D(#var "_lepNeg_pass", #var "_lepNeg_pass", nbins_##var, bins_##var);

#define INITIALIZE_2D_EFFICIENCY_HISTS(var1, var2, nbins1, xmin1, xmax1, nbins2, xmin2, xmax2) \
    m_hist_##var1##_##var2##_lep_total = new TH2D(#var1 "_" #var2 "_lep_total", #var1 "_" #var2 "_lep_total", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2); \
    m_hist_##var1##_##var2##_lep_pass = new TH2D(#var1 "_" #var2 "_lep_pass", #var1 "_" #var2 "_lep_pass", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2); \
    m_hist_##var1##_##var2##_lepPos_total = new TH2D(#var1 "_" #var2 "_lepPos_total", #var1 "_" #var2 "_lepPos_total", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2); \
    m_hist_##var1##_##var2##_lepPos_pass = new TH2D(#var1 "_" #var2 "_lepPos_pass", #var1 "_" #var2 "_lepPos_pass", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2); \
    m_hist_##var1##_##var2##_lepNeg_total = new TH2D(#var1 "_" #var2 "_lepNeg_total", #var1 "_" #var2 "_lepNeg_total", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2); \
    m_hist_##var1##_##var2##_lepNeg_pass = new TH2D(#var1 "_" #var2 "_lepNeg_pass", #var1 "_" #var2 "_lepNeg_pass", nbins1, xmin1, xmax1, nbins2, xmin2, xmax2);

#define FILL_1D_EFFICIENCY_HISTS(var, value_expr) \
    do { \
        const double pos_value = leptons[index_lepPos].value_expr; \
        const double neg_value = leptons[index_lepNeg].value_expr; \
        \
        if (leptons[index_lepPos].isTag && leptons[index_lepNeg].isProbe) { \
            m_hist_##var##_lep_total->Fill(neg_value, m_weight_event); \
            m_hist_##var##_lepPos_total->Fill(neg_value, m_weight_event); \
            if (leptons[index_lepNeg].passSelection) { \
                m_hist_##var##_lep_pass->Fill(neg_value, m_weight_event_pass); \
                m_hist_##var##_lepPos_pass->Fill(neg_value, m_weight_event_pass); \
            } \
        } \
        \
        if (leptons[index_lepNeg].isTag && leptons[index_lepPos].isProbe) { \
            m_hist_##var##_lep_total->Fill(pos_value, m_weight_event); \
            m_hist_##var##_lepNeg_total->Fill(pos_value, m_weight_event); \
            if (leptons[index_lepPos].passSelection) { \
                m_hist_##var##_lep_pass->Fill(pos_value, m_weight_event_pass); \
                m_hist_##var##_lepNeg_pass->Fill(pos_value, m_weight_event_pass); \
            } \
        } \
    } while(0)

#define FILL_2D_EFFICIENCY_HISTS(var1, var2, value_expr1, value_expr2) \
    do { \
        const double pos_value1 = leptons[index_lepPos].value_expr1; \
        const double neg_value1 = leptons[index_lepNeg].value_expr1; \
        const double pos_value2 = leptons[index_lepPos].value_expr2; \
        const double neg_value2 = leptons[index_lepNeg].value_expr2; \
        \
        if (leptons[index_lepPos].isTag && leptons[index_lepNeg].isProbe) { \
            m_hist_##var1##_##var2##_lep_total->Fill(neg_value1, neg_value2, m_weight_event); \
            m_hist_##var1##_##var2##_lepPos_total->Fill(neg_value1, neg_value2, m_weight_event); \
            if (leptons[index_lepNeg].passSelection) { \
                m_hist_##var1##_##var2##_lep_pass->Fill(neg_value1, neg_value2, m_weight_event_pass); \
                m_hist_##var1##_##var2##_lepPos_pass->Fill(neg_value1, neg_value2, m_weight_event_pass); \
            } \
        } \
        \
        if (leptons[index_lepNeg].isTag && leptons[index_lepPos].isProbe) { \
            m_hist_##var1##_##var2##_lep_total->Fill(pos_value1, pos_value2, m_weight_event); \
            m_hist_##var1##_##var2##_lepNeg_total->Fill(pos_value1, pos_value2, m_weight_event); \
            if (leptons[index_lepPos].passSelection) { \
                m_hist_##var1##_##var2##_lep_pass->Fill(pos_value1, pos_value2, m_weight_event_pass); \
                m_hist_##var1##_##var2##_lepNeg_pass->Fill(pos_value1, pos_value2, m_weight_event_pass); \
            } \
        } \
    } while(0)

#define SCALE_1D_EFFICIENCY_HISTS(var) \
    m_hist_##var##_lep_total->Scale(m_normFactor); \
    m_hist_##var##_lep_pass->Scale(m_normFactor); \
    m_hist_##var##_lepPos_total->Scale(m_normFactor); \
    m_hist_##var##_lepPos_pass->Scale(m_normFactor); \
    m_hist_##var##_lepNeg_total->Scale(m_normFactor); \
    m_hist_##var##_lepNeg_pass->Scale(m_normFactor); \

#define SCALE_2D_EFFICIENCY_HISTS(var1, var2) \
    m_hist_##var1##_##var2##_lep_total->Scale(m_normFactor); \
    m_hist_##var1##_##var2##_lep_pass->Scale(m_normFactor); \
    m_hist_##var1##_##var2##_lepPos_total->Scale(m_normFactor); \
    m_hist_##var1##_##var2##_lepPos_pass->Scale(m_normFactor); \
    m_hist_##var1##_##var2##_lepNeg_total->Scale(m_normFactor); \
    m_hist_##var1##_##var2##_lepNeg_pass->Scale(m_normFactor);

#define WRITE_1D_EFFICIENCY_HISTS(var) \
    m_hist_##var##_lep_total->Write(); \
    m_hist_##var##_lep_pass->Write(); \
    m_hist_##var##_lepPos_total->Write(); \
    m_hist_##var##_lepPos_pass->Write(); \
    m_hist_##var##_lepNeg_total->Write(); \
    m_hist_##var##_lepNeg_pass->Write();

#define WRITE_2D_EFFICIENCY_HISTS(var1, var2) \
    m_hist_##var1##_##var2##_lep_total->Write(); \
    m_hist_##var1##_##var2##_lep_pass->Write(); \
    m_hist_##var1##_##var2##_lepPos_total->Write(); \
    m_hist_##var1##_##var2##_lepPos_pass->Write(); \
    m_hist_##var1##_##var2##_lepNeg_total->Write(); \
    m_hist_##var1##_##var2##_lepNeg_pass->Write();

struct LeptonInfo {
    // Basic properties
    int pdgId;
    int charge;
    TLorentzVector tlv;
    TLorentzVector ut;
    double uParBoson;

    // ID criteria
    double LooseID;
    double MediumID;
    double TightID;

    // Weights and efficiencies
    double offlineWeight;
    double offlineMCEff;
    double triggerWeight;
    double triggerMCEff;
    double triggerMatched;

    double sf_iso;

    // Isolation variables
    double isIsolated;
    double isolation; // This is the quantity on which isolation is cut
    double ptcone20;
    double topoetcone20;
    double ptvarcone20topT;

    double deltaR_jet; // Delta R to the closest jet
    double deltaR_ut;
    double deltaPhi_ut;

    // Tag and selection
    bool isTag;
    bool isProbe;
    bool passSelection;
};

class IsolationEfficiencyAnalysis : public UserBase {

    public:
        IsolationEfficiencyAnalysis(MiniTreeMakerCommon* treeIn,
                                    TransientTree* treeOut,
                                    ConfigTool* config);

        bool ExecuteBeforeSelection();
        bool ExecuteAfterSelection();
        bool ExecuteAfterSelectionFail();
        bool Initialize();
        bool Finalize();

        bool eventSelection(std::vector<LeptonInfo>& leptons);
        bool isTag(const LeptonInfo& lepton);
        bool isProbe(const LeptonInfo& lepton);
        bool passesSelection(const LeptonInfo& lepton);
        
        double getIsolationScaleFactor(const LeptonInfo& lepton);
        bool fill(std::vector<LeptonInfo>& leptons);

    private:
        double m_weight_event;
        double m_weight_event_pass;

        // Scale factor correction histograms
        TH1D* m_hist_scaleFactor_elec_correction = nullptr;
        TH1D* m_hist_scaleFactor_muon_correction = nullptr;

        // Define your histos here

        // Efficiency histograms are declared using pre-processor macros
        DECLARE_1D_EFFICIENCY_HISTS(eta);
        DECLARE_1D_EFFICIENCY_HISTS(pt);
        DECLARE_1D_EFFICIENCY_HISTS(phi);
        DECLARE_1D_EFFICIENCY_HISTS(uParBoson);
        DECLARE_1D_EFFICIENCY_HISTS(DeltaRLepUt);
        DECLARE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt);
        DECLARE_1D_EFFICIENCY_HISTS(isolation);

        DECLARE_2D_EFFICIENCY_HISTS(pt, eta);
        DECLARE_2D_EFFICIENCY_HISTS(pt, phi);
        DECLARE_2D_EFFICIENCY_HISTS(pt, uParBoson);
        DECLARE_2D_EFFICIENCY_HISTS(pt, DeltaRLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(pt, DeltaPhiLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(eta, phi);
        DECLARE_2D_EFFICIENCY_HISTS(eta, uParBoson);
        DECLARE_2D_EFFICIENCY_HISTS(eta, DeltaRLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(eta, DeltaPhiLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(phi, uParBoson);
        DECLARE_2D_EFFICIENCY_HISTS(phi, DeltaRLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(phi, DeltaPhiLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(uParBoson, DeltaRLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(uParBoson, DeltaPhiLepUt);
        DECLARE_2D_EFFICIENCY_HISTS(DeltaRLepUt, DeltaPhiLepUt);

        DECLARE_1D_EFFICIENCY_HISTS(eta_pTWBinning);
        DECLARE_1D_EFFICIENCY_HISTS(pt_pTWBinning);

        DECLARE_1D_EFFICIENCY_HISTS(eta_mWBinning);
        DECLARE_1D_EFFICIENCY_HISTS(pt_mWBinning);
        DECLARE_1D_EFFICIENCY_HISTS(uParBoson_mWBinning);
        DECLARE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt_mWBinning);

        DECLARE_2D_EFFICIENCY_HISTS(pt_mWBinning, eta_mWBinning);
        DECLARE_2D_EFFICIENCY_HISTS(pt_mWBinning, uParBoson_mWBinning);
        DECLARE_2D_EFFICIENCY_HISTS(pt_mWBinning, DeltaPhiLepUt_mWBinning);
        DECLARE_2D_EFFICIENCY_HISTS(eta_mWBinning, uParBoson_mWBinning);
        DECLARE_2D_EFFICIENCY_HISTS(eta_mWBinning, DeltaPhiLepUt_mWBinning);
        DECLARE_2D_EFFICIENCY_HISTS(uParBoson_mWBinning, DeltaPhiLepUt_mWBinning);

        // Cutflow histograms
        TH1D* m_hist_cutflow_TagEventSelection;
        TH1D* m_hist_cutflow_TagLeptonSelection;
        TH1D* m_hist_cutflow_ProbeLeptonSelection;

        TH1D* m_hist_cutflow_control_invariantMass;
        TH1D* m_hist_cutflow_control_TagProbeSeparation;
        TH1D* m_hist_cutflow_control_Tag_Pt;
        TH1D* m_hist_cutflow_control_Tag_Eta;
        TH1D* m_hist_cutflow_control_Probe_Pt;
        TH1D* m_hist_cutflow_control_Probe_Eta;
        TH1D* m_hist_cutflow_control_Probe_DeltaRJet;

        TH1D* m_hist_cutflow_control_nTaggedLeptons;
        TH1D* m_hist_cutflow_control_nTriggerMatchedLeptons;
        TH1D* m_hist_cutflow_control_nJets;

        // Weights
        TH1D* m_hist_weight_eventWeight;
        TH1D* m_hist_weight_pileupWeight;
        TH1D* m_hist_weight_sumetWeight;
        TH1D* m_hist_weight_vertexWeight;
        TH1D* m_hist_weight_pvlepWeight;
        TH1D* m_hist_weight_objectWeight;
        TH1D* m_hist_weight_vxp_z0Rew;

        TH1D* m_hist_weight_sf_iso;

        // Crosscheck histograms
        TH1D* m_hist_crosscheck_invariantMass;
};

#endif
