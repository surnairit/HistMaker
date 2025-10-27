#ifndef ISOLATIONEFFICIENCYANALYSIS_CXX
#define ISOLATIONEFFICIENCYANALYSIS_CXX

#include "IsolationEfficiencyAnalysis.h"

IsolationEfficiencyAnalysis::IsolationEfficiencyAnalysis(MiniTreeMakerCommon* treeIn,
                                                         TransientTree* treeOut,
                                                         ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {
    m_AlgName = "IsolationEfficiencyAnalysis";
}

bool IsolationEfficiencyAnalysis::ExecuteBeforeSelection() {
    return true;
}

bool IsolationEfficiencyAnalysis::ExecuteAfterSelection() {
    m_weight_event = m_treeOut->eventWeight;
    m_weight_event_pass = m_weight_event;

    m_hist_crosscheck_invariantMass->Fill(m_treeOut->recoZ_tlv.M()/1e3, m_weight_event);

    if (!((m_treeOut->mucut_n == 2) || (m_treeOut->elcut_n == 2))) {
        return false;
    }

    // std::cout << "------- Filling leptons" << std::endl;
    std::vector<LeptonInfo> leptons(2);
    if (m_treeOut->mucut_n == 2) {
        for (unsigned int i = 0; i < 2; i++) {
            // std::cout << "------- Storing muon " << i << std::endl;
            leptons[i].charge = m_treeOut->mucut_charge[i];
            leptons[i].pdgId = 13;
            leptons[i].LooseID = 0;
            leptons[i].MediumID = 0;
            leptons[i].TightID = m_treeOut->mucut_TightID[i];
            leptons[i].offlineWeight = m_treeOut->mucut_offlineWeight[i];
            leptons[i].offlineMCEff = m_treeOut->mucut_offlineMCEff[i];
            leptons[i].triggerWeight = m_treeOut->mucut_triggerWeight[i];
            leptons[i].triggerMCEff = m_treeOut->mucut_triggerMCEff[i];
            leptons[i].triggerMatched = m_treeOut->mucut_triggerMatched[i];
            leptons[i].isIsolated = m_treeOut->mucut_isIsolated[i];
            leptons[i].isolation = m_treeOut->mucut_ptcone20[i] / (m_treeOut->mucut_tlv[i].Pt() > 50000 ? 50000 : m_treeOut->mucut_tlv[i].Pt());
            leptons[i].ptcone20 = m_treeOut->mucut_ptcone20[i];
            leptons[i].topoetcone20 = m_treeOut->mucut_topoetcone20[i];
            leptons[i].ptvarcone20topT = m_treeOut->mucut_ptvarcone20topT[i];
            leptons[i].tlv = m_treeOut->mucut_tlv[i];
        }
    } else if (m_treeOut->elcut_n == 2) {
        for (unsigned int i = 0; i < 2; i++) {
            // std::cout << "------- Storing electron " << i << std::endl;
            leptons[i].charge = m_treeOut->elcut_charge[i];
            leptons[i].pdgId = 11;
            leptons[i].LooseID = 0;
            leptons[i].MediumID = 0;
            leptons[i].TightID = m_treeOut->elcut_TightID[i];
            leptons[i].offlineWeight = m_treeOut->elcut_offlineWeight[i];
            leptons[i].offlineMCEff = m_treeOut->elcut_offlineMCEff[i];
            leptons[i].triggerWeight = m_treeOut->elcut_triggerWeight[i];
            leptons[i].triggerMCEff = m_treeOut->elcut_triggerMCEff[i];
            leptons[i].triggerMatched = m_treeOut->elcut_triggerMatched[i];
            leptons[i].isIsolated = m_treeOut->elcut_isIsolated[i];
            leptons[i].isolation = m_treeOut->elcut_ptcone20[i] / (m_treeOut->elcut_tlv[i].Pt() > 50000 ? 50000 : m_treeOut->elcut_tlv[i].Pt());
            leptons[i].ptcone20 = m_treeOut->elcut_ptcone20[i];
            leptons[i].topoetcone20 = m_treeOut->elcut_topoetcone20[i];
            leptons[i].ptvarcone20topT = m_treeOut->elcut_ptvarcone20topT[i];
            leptons[i].tlv = m_treeOut->elcut_tlv[i];
        }
    }
    for (unsigned int i = 0; i < 2; i++) {
        leptons[i].deltaR_jet = 9999.;
        for (int i = 0; i < m_treeOut->jetcut_n; i++) {
            const double dr = leptons[i].tlv.DeltaR(m_treeOut->jetcut_tlv[i]);
            if (dr < leptons[i].deltaR_jet) {
                leptons[i].deltaR_jet = dr;
            }
        }

        leptons[i].uParBoson = m_treeOut->uParBoson;

        leptons[i].deltaR_ut = leptons[i].tlv.DeltaR(m_treeOut->ut_tlv);
        leptons[i].deltaPhi_ut = TVector2::Phi_mpi_pi(leptons[i].tlv.Phi() - m_treeOut->ut_tlv.Phi());
        leptons[i].ut = m_treeOut->ut_tlv;
    }

    // std::cout << "------- Event Selection" << std::endl;
    // Event selection
    if (!eventSelection(leptons)) {
        return false;
    }

    // std::cout << "------- Probe pass selection" << std::endl;
    // Testing the selection criteria
    leptons[0].passSelection = passesSelection(leptons[0]);
    leptons[1].passSelection = passesSelection(leptons[1]);

    leptons[0].sf_iso = getIsolationScaleFactor(leptons[0]);
    leptons[1].sf_iso = getIsolationScaleFactor(leptons[1]);

    m_weight_event *= leptons[0].sf_iso * leptons[1].sf_iso;

    // std::cout << "------- Filling" << std::endl;
    // Filling the histograms
    fill(leptons);

    // std::cout << "-------<<<<<<<<<<<<<" << std::endl;
    return true;
}

bool IsolationEfficiencyAnalysis::ExecuteAfterSelectionFail() {
    return true;
}

bool IsolationEfficiencyAnalysis::eventSelection(std::vector<LeptonInfo>& leptons) {
    m_hist_cutflow_TagEventSelection->Fill(0.0, m_weight_event);

    // Opposite charges
    if (leptons[0].charge * leptons[1].charge > 0) {
        // std::cout << "Failed charge selection: " << leptons[0].charge << " and "
        //           << leptons[1].charge << std::endl;
        return false;
    }
    m_hist_cutflow_TagEventSelection->Fill(1.0, m_weight_event);
    // Invariant mass cut
    const double invariantMass = (leptons[0].tlv + leptons[1].tlv).M() / 1000.0;
    m_hist_cutflow_control_invariantMass->Fill(invariantMass, m_weight_event);
    if (invariantMass < 81.0 || invariantMass > 101.0) {
        // std::cout << "Failed invariant mass selection: " << invariantMass
        //           << std::endl;
        return false;
    }
    m_hist_cutflow_TagEventSelection->Fill(2.0, m_weight_event);

    // Tag-probe separation
    // Ensure leptons are separated by at least 0.2 in delta R
    double deltaR = leptons[0].tlv.DeltaR(leptons[1].tlv);
    m_hist_cutflow_control_TagProbeSeparation->Fill(deltaR, m_weight_event);
    if (deltaR < 0.2) {
        // std::cout << "Failed delta R selection: " << deltaR << std::endl;
        return false;
    }
    m_hist_cutflow_TagEventSelection->Fill(3.0, m_weight_event);

    // Tagging
    leptons[0].isTag = isTag(leptons[0]);
    leptons[1].isTag = isTag(leptons[1]);

    // Probe cuts
    leptons[0].isProbe = isProbe(leptons[0]);
    leptons[1].isProbe = isProbe(leptons[1]);

    const unsigned int nValidTagPairs = leptons[0].isTag * leptons[1].isProbe
                                      + leptons[1].isTag * leptons[0].isProbe;
    m_hist_cutflow_control_nTaggedLeptons->Fill(nValidTagPairs, m_weight_event);

    // Applying selection criteria
    if (nValidTagPairs == 0) {
        // std::cout << "No leptons tagged." << std::endl;
        return false;
    }

    m_hist_cutflow_TagEventSelection->Fill(4.0, m_weight_event);

    m_hist_cutflow_control_nTriggerMatchedLeptons->Fill((leptons[0].triggerMatched > 0.5) + (leptons[1].triggerMatched > 0.5), m_weight_event);
    m_hist_cutflow_control_nJets->Fill(m_treeOut->jetcut_n, m_weight_event);

    return true;
}

bool IsolationEfficiencyAnalysis::isTag(const LeptonInfo& lepton) {
    // Implement the logic to determine if the lepton is a tag

    m_hist_cutflow_TagLeptonSelection->Fill(0.0, m_weight_event);

    // ID cut
    // Leptons automatically pass the Medium ID cut, because only Medium ID
    // leptons are included in the minitrees.
    m_hist_cutflow_TagLeptonSelection->Fill(1.0, m_weight_event);

    // Kinematics
    m_hist_cutflow_control_Tag_Eta->Fill(lepton.tlv.Eta(), m_weight_event);
    m_hist_cutflow_control_Tag_Pt->Fill(lepton.tlv.Pt() / 1000.0, m_weight_event);
    if (lepton.tlv.Pt() < 28.0 || std::abs(lepton.tlv.Eta()) > 2.5) {
        return false;
    }
    m_hist_cutflow_TagLeptonSelection->Fill(2.0, m_weight_event);

    // Impact parameter
    m_hist_cutflow_TagLeptonSelection->Fill(3.0, m_weight_event);

    // Trigger match
    if (lepton.triggerMatched < 0.5) {
        return false;
    }
    m_hist_cutflow_TagLeptonSelection->Fill(4.0, m_weight_event);

    // Isolation
    // ToDo: This should be loose working point
    if (lepton.isIsolated < 0.5) {
        return false;
    }
    m_hist_cutflow_TagLeptonSelection->Fill(5.0, m_weight_event);

    return true;
}

bool IsolationEfficiencyAnalysis::isProbe(const LeptonInfo& lepton) {
    // Implement the logic to determine if the lepton is selected

    m_hist_cutflow_ProbeLeptonSelection->Fill(0.0, m_weight_event);

    // ID
    // Leptons automatically pass the Medium ID cut, because only Medium ID
    // leptons are included in the minitrees.
    m_hist_cutflow_ProbeLeptonSelection->Fill(1.0, m_weight_event);

    // Kinematics
    m_hist_cutflow_control_Probe_Eta->Fill(lepton.tlv.Eta(), m_weight_event);
    m_hist_cutflow_control_Probe_Pt->Fill(lepton.tlv.Pt() / 1000.0, m_weight_event);
    if (lepton.tlv.Pt() < 4.0 || std::abs(lepton.tlv.Eta()) > 2.4) {
        return false;
    }
    m_hist_cutflow_ProbeLeptonSelection->Fill(2.0, m_weight_event);

    // Impact parameter
    m_hist_cutflow_ProbeLeptonSelection->Fill(3.0, m_weight_event);

    // Jet separation
    // Take the closest jet to the lepton and check if it is separated
    // from the lepton by at least 0.4 in delta R
    m_hist_cutflow_control_Probe_DeltaRJet->Fill(lepton.deltaR_jet, m_weight_event);
    if (lepton.deltaR_jet < 0.3) {
        // std::cout << "Failed jet separation: " << lepton.deltaR_jet << std::endl;
        return false;
    }
    m_hist_cutflow_ProbeLeptonSelection->Fill(4.0, m_weight_event);

    return true;
}

bool IsolationEfficiencyAnalysis::passesSelection(const LeptonInfo& lepton) {
    // Implement the logic to determine if the lepton passes the selection criteria

    if (lepton.isIsolated < 0.5) {
        return false;
    } else {
        return true;
    }
}

bool IsolationEfficiencyAnalysis::Initialize() {
    m_hist_cutflow_TagEventSelection = new TH1D("cutflow_TagEventSelection", "cutflow_TagEventSelection", 10, 0, 10);
    m_hist_cutflow_TagEventSelection->GetXaxis()->SetBinLabel(1, "Total");
    m_hist_cutflow_TagEventSelection->GetXaxis()->SetBinLabel(2, "Opposite charge");
    m_hist_cutflow_TagEventSelection->GetXaxis()->SetBinLabel(3, "Invariant mass cut");
    m_hist_cutflow_TagEventSelection->GetXaxis()->SetBinLabel(4, "Tag-probe separation");
    m_hist_cutflow_TagEventSelection->GetXaxis()->SetBinLabel(5, "Tagging");

    m_hist_cutflow_TagLeptonSelection = new TH1D("cutflow_TagLeptonSelection", "cutflow_TagLeptonSelection", 10, 0, 10);
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(1, "Total");
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(2, "ID");
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(3, "Kinematics");
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(4, "Impact parameter");
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(5, "Trigger match");
    m_hist_cutflow_TagLeptonSelection->GetXaxis()->SetBinLabel(6, "Isolation");

    m_hist_cutflow_ProbeLeptonSelection = new TH1D("cutflow_ProbeLeptonSelection", "cutflow_ProbeLeptonSelection", 10, 0, 10);
    m_hist_cutflow_ProbeLeptonSelection->GetXaxis()->SetBinLabel(1, "Total");
    m_hist_cutflow_ProbeLeptonSelection->GetXaxis()->SetBinLabel(2, "ID");
    m_hist_cutflow_ProbeLeptonSelection->GetXaxis()->SetBinLabel(3, "Kinematics");
    m_hist_cutflow_ProbeLeptonSelection->GetXaxis()->SetBinLabel(4, "Impact parameter");
    m_hist_cutflow_ProbeLeptonSelection->GetXaxis()->SetBinLabel(5, "Jet separation");

    m_hist_cutflow_control_invariantMass = new TH1D("cutflow_control_invariantMass", "cutflow_control_invariantMass", 100, 50, 120);
    m_hist_cutflow_control_TagProbeSeparation = new TH1D("cutflow_control_TagProbeSeparation", "cutflow_control_TagProbeSeparation", 100, 0, 5);
    m_hist_cutflow_control_Tag_Pt = new TH1D("cutflow_control_Tag_Pt", "cutflow_control_Tag_Pt", 100, 0, 100);
    m_hist_cutflow_control_Tag_Eta = new TH1D("cutflow_control_Tag_Eta", "cutflow_control_Tag_Eta", 100, -3.5, 3.5);
    m_hist_cutflow_control_Probe_Pt = new TH1D("cutflow_control_Probe_Pt", "cutflow_control_Probe_Pt", 100, 0, 100);
    m_hist_cutflow_control_Probe_Eta = new TH1D("cutflow_control_Probe_Eta", "cutflow_control_Probe_Eta", 100, -3.5, 3.5);
    m_hist_cutflow_control_Probe_DeltaRJet = new TH1D("cutflow_control_Probe_DeltaRJet", "cutflow_control_Probe_DeltaRJet", 100, 0, 5);

    m_hist_cutflow_control_nTaggedLeptons = new TH1D("cutflow_control_nTaggedLeptons", "cutflow_control_nTaggedLeptons", 4, 0, 4);
    m_hist_cutflow_control_nTriggerMatchedLeptons = new TH1D("cutflow_control_nTriggerMatchedLeptons", "cutflow_control_nTriggerMatchedLeptons", 4, 0, 4);
    m_hist_cutflow_control_nJets = new TH1D("cutflow_control_nJets", "cutflow_control_nJets", 10, 0, 10);

    INITIALIZE_1D_EFFICIENCY_HISTS(eta, 100, -3.5, 3.5);
    INITIALIZE_1D_EFFICIENCY_HISTS(pt, 100, 0, 100);
    INITIALIZE_1D_EFFICIENCY_HISTS(phi, 100, -3.14, 3.14);
    INITIALIZE_1D_EFFICIENCY_HISTS(uParBoson, 100, -50, 50);
    INITIALIZE_1D_EFFICIENCY_HISTS(DeltaRLepUt, 100, 0, 5);
    INITIALIZE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt, 100, 0, 3.15);
    INITIALIZE_1D_EFFICIENCY_HISTS(isolation, 80, 0, 2.0);

    INITIALIZE_2D_EFFICIENCY_HISTS(pt, eta, 100, 0, 100, 100, -3.5, 3.5);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt, phi, 100, 0, 100, 100, -3.14, 3.14);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt, uParBoson, 100, 0, 100, 100, -50, 50);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt, DeltaRLepUt, 100, 0, 100, 100, 0, 5);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt, DeltaPhiLepUt, 100, 0, 100, 100, 0, 3.15);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta, phi, 100, -3.5, 3.5, 100, -3.14, 3.14);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta, uParBoson, 100, -3.5, 3.5, 100, -50, 50);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta, DeltaRLepUt, 100, -3.5, 3.5, 100, 0, 5);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta, DeltaPhiLepUt, 100, -3.5, 3.5, 100, 0, 3.15);
    INITIALIZE_2D_EFFICIENCY_HISTS(phi, uParBoson, 100, -3.14, 3.14, 100, -50, 50);
    INITIALIZE_2D_EFFICIENCY_HISTS(phi, DeltaRLepUt, 100, -3.14, 3.14, 100, 0, 5);
    INITIALIZE_2D_EFFICIENCY_HISTS(phi, DeltaPhiLepUt, 100, -3.14, 3.14, 100, 0, 3.15);
    INITIALIZE_2D_EFFICIENCY_HISTS(uParBoson, DeltaRLepUt, 100, -50, 50, 100, 0, 5);
    INITIALIZE_2D_EFFICIENCY_HISTS(uParBoson, DeltaPhiLepUt, 100, -50, 50, 100, 0, 3.15);
    INITIALIZE_2D_EFFICIENCY_HISTS(DeltaRLepUt, DeltaPhiLepUt, 100, 0, 5, 100, 0, 3.15);

    INITIALIZE_1D_EFFICIENCY_HISTS(eta_pTWBinning, 24, -2.47, 2.47);
    INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(pt_pTWBinning, 8, 10, 15, 20, 25, 30, 35, 40, 45, 50, 60, 80, 120, 200);

    INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(pt_mWBinning, 8, 10, 15, 20, 25, 30, 35, 40, 45, 50, 60, 80, 120, 200);
    // INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(pt_mWBinning, 4, 5, 6, 7, 8, 9, 10, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 1000);
    // INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(eta_mWBinning, -2.4, -1.918, -1.348, -1.1479, -1.05,  -0.908, -0.476, 0, 0.476, 0.908, 1.05, 1.1479, 1.348, 1.918, 2.4);
    INITIALIZE_1D_EFFICIENCY_HISTS_CUSTOM_BINNING(eta_mWBinning, -2.5, -2.4, -2.18, -1.95, -1.74, -1.52, -1.37, -1.05, -0.84, -0.63, -0.42, -0.21, 0.00, 0.21, 0.42, 0.63, 0.84, 1.05, 1.37, 1.52, 1.74, 1.95, 2.18, 2.4, 2.5);
    INITIALIZE_1D_EFFICIENCY_HISTS(uParBoson_mWBinning, 20, -50, 50);
    INITIALIZE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt_mWBinning, 20, 0, 3.15);
    
    INITIALIZE_2D_EFFICIENCY_HISTS(pt_mWBinning, eta_mWBinning, 20, 0, 100, 20, -2.4, 2.4);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt_mWBinning, uParBoson_mWBinning, 20, 0, 100, 100, 0, 1);
    INITIALIZE_2D_EFFICIENCY_HISTS(pt_mWBinning, DeltaPhiLepUt_mWBinning, 20, 0, 100, 100, 0, 1);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta_mWBinning, uParBoson_mWBinning, 100, 0, 1, 100, 0, 1);
    INITIALIZE_2D_EFFICIENCY_HISTS(eta_mWBinning, DeltaPhiLepUt_mWBinning, 100, 0, 1, 100, 0, 1);
    INITIALIZE_2D_EFFICIENCY_HISTS(uParBoson_mWBinning, DeltaPhiLepUt_mWBinning, 100, 0, 1, 100, 0, 1);

    m_hist_weight_eventWeight = new TH1D("weight_eventWeight", "weight_eventWeight", 100, -2, 4);
    m_hist_weight_pileupWeight = new TH1D("weight_pileupWeight", "weight_pileupWeight", 100, -10, 10);
    m_hist_weight_sumetWeight = new TH1D("weight_sumetWeight", "weight_sumetWeight", 100, -10, 10);
    m_hist_weight_vertexWeight = new TH1D("weight_vertexWeight", "weight_vertexWeight", 100, -10, 10);
    m_hist_weight_pvlepWeight = new TH1D("weight_pvlepWeight", "weight_pvlepWeight", 100, -10, 10);
    m_hist_weight_objectWeight = new TH1D("weight_objectWeight", "weight_objectWeight", 100, -10, 10);
    m_hist_weight_vxp_z0Rew = new TH1D("weight_vxp_z0Rew", "weight_vxp_z0Rew", 100, -10, 10);

    m_hist_weight_sf_iso = new TH1D("weight_sf_iso", "weight_sf_iso", 1000, 0.90, 1.10);

    m_hist_crosscheck_invariantMass = new TH1D("crosscheck_invariantMass", "crosscheck_invariantMass", 60, 60, 120);

    // Load scale factor corrections
    std::cout << "Loading scale factor corrections..." << std::endl;
    TString m_calibPath = m_config->getStringParam("CALIBCORRPATH", "");

    TString elecSFFile = m_config->getStringParam("ELECSF_USR_ISO_UPARBOSON_FILE", "");
    if (elecSFFile != "") {
        TFile * sffile = TFile::Open(m_calibPath + "CalibCorr/" + elecSFFile);
        if (!sffile->IsOpen()) {
            std::cerr << "Error: Could not open scale factor file: " << m_calibPath + "CalibCorr/" + elecSFFile << std::endl;
            exit(10);
        }

        TString elecSFWP = m_config->getStringParam("ELECSF_USR_ISO_UPARBOSON_WP", "");
        if (elecSFWP == "") {
            std::cerr << "Error: No working point specified for electron isolation scale factors." << std::endl;
            exit(11);
        }

        m_hist_scaleFactor_elec_correction = (TH1D *) sffile->Get(elecSFWP);
    } else {
        std::cout << "No electron scale factor file provided." << std::endl;
    }

    TString muonSFFile = m_config->getStringParam("MUONSF_USR_ISO_UPARBOSON_FILE", "");
    if (muonSFFile != "") {
        TFile * sffile = TFile::Open(m_calibPath + "CalibCorr/" + muonSFFile);
        if (!sffile->IsOpen()) {
            std::cerr << "Error: Could not open scale factor file: " << m_calibPath + "CalibCorr/" + elecSFFile << std::endl;
            exit(10);
        }

        TString muonSFWP = m_config->getStringParam("MUONSF_USR_ISO_UPARBOSON_WP", "");
        if (muonSFWP == "") {
            std::cerr << "Error: No working point specified for muon isolation scale factors." << std::endl;
            exit(11);
        }

        m_hist_scaleFactor_muon_correction = (TH1D *) sffile->Get(muonSFWP);
    } else {
        std::cout << "No muon scale factor file provided." << std::endl;
    }
    return true;
}

double IsolationEfficiencyAnalysis::getIsolationScaleFactor(const LeptonInfo& lepton) {
    double sf = 1.0;
    if (lepton.pdgId == 11 && m_hist_scaleFactor_elec_correction != nullptr) {  // Electron
        const int bin = m_hist_scaleFactor_elec_correction->FindBin(lepton.uParBoson / 1000.0);
        if (!m_hist_scaleFactor_elec_correction->IsBinUnderflow(bin) && !m_hist_scaleFactor_elec_correction->IsBinOverflow(bin)) {
            sf = m_hist_scaleFactor_elec_correction->GetBinContent(bin);
        }
    } else if (lepton.pdgId == 13 && m_hist_scaleFactor_muon_correction != nullptr) {  // Muon
        const int bin = m_hist_scaleFactor_muon_correction->FindBin(lepton.uParBoson / 1000.0);
        if (!m_hist_scaleFactor_muon_correction->IsBinUnderflow(bin) && !m_hist_scaleFactor_muon_correction->IsBinOverflow(bin)) {
            sf = m_hist_scaleFactor_muon_correction->GetBinContent(bin);
        }
    }
    // std::cout << "Isolation scale factor for lepton with PDG ID " << lepton.pdgId << " and uParBoson " << lepton.uParBoson / 1000.0  << ": " << sf << std::endl;
    return sf;
}

bool IsolationEfficiencyAnalysis::fill(std::vector<LeptonInfo>& leptons) {
    unsigned int index_lepPos = 0;
    unsigned int index_lepNeg = 0;
    if (leptons[0].charge > 0) {
        index_lepPos = 0;
        index_lepNeg = 1;
    } else {
        index_lepPos = 1;
        index_lepNeg = 0;
    }

    FILL_1D_EFFICIENCY_HISTS(pt, tlv.Pt() / 1000.0);
    FILL_1D_EFFICIENCY_HISTS(eta, tlv.Eta());
    FILL_1D_EFFICIENCY_HISTS(phi, tlv.Phi());
    FILL_1D_EFFICIENCY_HISTS(uParBoson, uParBoson / 1000.0);
    FILL_1D_EFFICIENCY_HISTS(DeltaRLepUt, deltaR_ut);
    FILL_1D_EFFICIENCY_HISTS(DeltaPhiLepUt, deltaPhi_ut);
    FILL_1D_EFFICIENCY_HISTS(isolation, isolation);

    FILL_2D_EFFICIENCY_HISTS(pt, eta, tlv.Pt() / 1000.0, tlv.Eta());
    FILL_2D_EFFICIENCY_HISTS(pt, phi, tlv.Pt() / 1000.0, tlv.Phi());
    FILL_2D_EFFICIENCY_HISTS(pt, uParBoson, tlv.Pt() / 1000.0, uParBoson / 1000.0);
    FILL_2D_EFFICIENCY_HISTS(pt, DeltaRLepUt, tlv.Pt() / 1000.0, deltaR_ut);
    FILL_2D_EFFICIENCY_HISTS(pt, DeltaPhiLepUt, tlv.Pt() / 1000.0, deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(eta, phi, tlv.Eta(), tlv.Phi());
    FILL_2D_EFFICIENCY_HISTS(eta, uParBoson, tlv.Eta(), uParBoson / 1000.0);
    FILL_2D_EFFICIENCY_HISTS(eta, DeltaRLepUt, tlv.Eta(), deltaR_ut);
    FILL_2D_EFFICIENCY_HISTS(eta, DeltaPhiLepUt, tlv.Eta(), deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(phi, uParBoson, tlv.Phi(), uParBoson / 1000.0);
    FILL_2D_EFFICIENCY_HISTS(phi, DeltaRLepUt, tlv.Phi(), deltaR_ut);
    FILL_2D_EFFICIENCY_HISTS(phi, DeltaPhiLepUt, tlv.Phi(), deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(uParBoson, DeltaRLepUt, uParBoson / 1000.0, deltaR_ut);
    FILL_2D_EFFICIENCY_HISTS(uParBoson, DeltaPhiLepUt, uParBoson / 1000.0, deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(DeltaRLepUt, DeltaPhiLepUt, deltaR_ut, deltaPhi_ut);

    FILL_1D_EFFICIENCY_HISTS(pt_pTWBinning, tlv.Pt() / 1000.0);
    FILL_1D_EFFICIENCY_HISTS(eta_pTWBinning, tlv.Eta());

    FILL_1D_EFFICIENCY_HISTS(pt_mWBinning, tlv.Pt() / 1000.0);
    FILL_1D_EFFICIENCY_HISTS(eta_mWBinning, tlv.Eta());
    FILL_1D_EFFICIENCY_HISTS(uParBoson_mWBinning, uParBoson / 1000.0);
    FILL_1D_EFFICIENCY_HISTS(DeltaPhiLepUt_mWBinning, deltaPhi_ut);

    FILL_2D_EFFICIENCY_HISTS(pt_mWBinning, eta_mWBinning, tlv.Pt() / 1000.0, tlv.Eta());
    FILL_2D_EFFICIENCY_HISTS(pt_mWBinning, uParBoson_mWBinning, tlv.Pt() / 1000.0, uParBoson / 1000.0);
    FILL_2D_EFFICIENCY_HISTS(pt_mWBinning, DeltaPhiLepUt_mWBinning, tlv.Pt() / 1000.0, deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(eta_mWBinning, uParBoson_mWBinning, tlv.Eta(), uParBoson / 1000.0);
    FILL_2D_EFFICIENCY_HISTS(eta_mWBinning, DeltaPhiLepUt_mWBinning, tlv.Eta(), deltaPhi_ut);
    FILL_2D_EFFICIENCY_HISTS(uParBoson_mWBinning, DeltaPhiLepUt_mWBinning, uParBoson / 1000.0, deltaPhi_ut);

    m_hist_weight_eventWeight->Fill(m_treeOut->eventWeight);
    m_hist_weight_pileupWeight->Fill(m_treeOut->pileupWeight);
    m_hist_weight_sumetWeight->Fill(m_treeOut->sumetWeight);
    m_hist_weight_vertexWeight->Fill(m_treeOut->vertexWeight);
    m_hist_weight_pvlepWeight->Fill(m_treeOut->pvlepWeight);
    m_hist_weight_objectWeight->Fill(m_treeOut->objectWeight);
    m_hist_weight_vxp_z0Rew->Fill(m_treeOut->vxp_z0Rew);

    m_hist_weight_sf_iso->Fill(leptons[index_lepNeg].sf_iso);
    m_hist_weight_sf_iso->Fill(leptons[index_lepPos].sf_iso);

    return true;
}

bool IsolationEfficiencyAnalysis::Finalize() {
    TDirectory* dir = gFile->mkdir("IsolationEfficiencyAnalysis");
    dir->cd();
    gDirectory->pwd();
    {
        // Norm all MC histograms to the appropriate integrated luminosity
        m_hist_cutflow_TagEventSelection->Scale(m_normFactor);
        m_hist_cutflow_TagLeptonSelection->Scale(m_normFactor);
        m_hist_cutflow_ProbeLeptonSelection->Scale(m_normFactor);

        m_hist_cutflow_control_invariantMass->Scale(m_normFactor);
        m_hist_cutflow_control_TagProbeSeparation->Scale(m_normFactor);
        m_hist_cutflow_control_Tag_Pt->Scale(m_normFactor);
        m_hist_cutflow_control_Tag_Eta->Scale(m_normFactor);
        m_hist_cutflow_control_Probe_Pt->Scale(m_normFactor);
        m_hist_cutflow_control_Probe_Eta->Scale(m_normFactor);
        m_hist_cutflow_control_Probe_DeltaRJet->Scale(m_normFactor);
        
        m_hist_cutflow_control_nTaggedLeptons->Scale(m_normFactor);
        m_hist_cutflow_control_nTriggerMatchedLeptons->Scale(m_normFactor);
        m_hist_cutflow_control_nJets->Scale(m_normFactor);

        SCALE_1D_EFFICIENCY_HISTS(eta);
        SCALE_1D_EFFICIENCY_HISTS(pt);
        SCALE_1D_EFFICIENCY_HISTS(phi);
        SCALE_1D_EFFICIENCY_HISTS(uParBoson);
        SCALE_1D_EFFICIENCY_HISTS(DeltaRLepUt);
        SCALE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt);
        SCALE_1D_EFFICIENCY_HISTS(isolation);

        SCALE_2D_EFFICIENCY_HISTS(pt, eta);
        SCALE_2D_EFFICIENCY_HISTS(pt, phi);
        SCALE_2D_EFFICIENCY_HISTS(pt, uParBoson);
        SCALE_2D_EFFICIENCY_HISTS(pt, DeltaRLepUt);
        SCALE_2D_EFFICIENCY_HISTS(pt, DeltaPhiLepUt);
        SCALE_2D_EFFICIENCY_HISTS(eta, phi);
        SCALE_2D_EFFICIENCY_HISTS(eta, uParBoson);
        SCALE_2D_EFFICIENCY_HISTS(eta, DeltaRLepUt);
        SCALE_2D_EFFICIENCY_HISTS(eta, DeltaPhiLepUt);
        SCALE_2D_EFFICIENCY_HISTS(phi, uParBoson);
        SCALE_2D_EFFICIENCY_HISTS(phi, DeltaRLepUt);
        SCALE_2D_EFFICIENCY_HISTS(phi, DeltaPhiLepUt);
        SCALE_2D_EFFICIENCY_HISTS(uParBoson, DeltaRLepUt);
        SCALE_2D_EFFICIENCY_HISTS(uParBoson, DeltaPhiLepUt);
        SCALE_2D_EFFICIENCY_HISTS(DeltaRLepUt, DeltaPhiLepUt);

        SCALE_1D_EFFICIENCY_HISTS(eta_pTWBinning);
        SCALE_1D_EFFICIENCY_HISTS(pt_pTWBinning);

        SCALE_1D_EFFICIENCY_HISTS(eta_mWBinning);
        SCALE_1D_EFFICIENCY_HISTS(pt_mWBinning);
        SCALE_1D_EFFICIENCY_HISTS(uParBoson_mWBinning);
        SCALE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt_mWBinning);

        SCALE_2D_EFFICIENCY_HISTS(pt_mWBinning, eta_mWBinning);
        SCALE_2D_EFFICIENCY_HISTS(pt_mWBinning, uParBoson_mWBinning);
        SCALE_2D_EFFICIENCY_HISTS(pt_mWBinning, DeltaPhiLepUt_mWBinning);
        SCALE_2D_EFFICIENCY_HISTS(eta_mWBinning, uParBoson_mWBinning);
        SCALE_2D_EFFICIENCY_HISTS(eta_mWBinning, DeltaPhiLepUt_mWBinning);
        SCALE_2D_EFFICIENCY_HISTS(uParBoson_mWBinning, DeltaPhiLepUt_mWBinning);

        m_hist_crosscheck_invariantMass->Scale(m_normFactor);
    }

    m_hist_cutflow_TagEventSelection->Write();
    m_hist_cutflow_TagLeptonSelection->Write();
    m_hist_cutflow_ProbeLeptonSelection->Write();

    m_hist_cutflow_control_invariantMass->Write();
    m_hist_cutflow_control_TagProbeSeparation->Write();
    m_hist_cutflow_control_Tag_Pt->Write();
    m_hist_cutflow_control_Tag_Eta->Write();
    m_hist_cutflow_control_Probe_Pt->Write();
    m_hist_cutflow_control_Probe_Eta->Write();
    m_hist_cutflow_control_Probe_DeltaRJet->Write();
    
    m_hist_cutflow_control_nTaggedLeptons->Write();
    m_hist_cutflow_control_nTriggerMatchedLeptons->Write();
    m_hist_cutflow_control_nJets->Write();

    WRITE_1D_EFFICIENCY_HISTS(eta);
    WRITE_1D_EFFICIENCY_HISTS(pt);
    WRITE_1D_EFFICIENCY_HISTS(phi);
    WRITE_1D_EFFICIENCY_HISTS(uParBoson);
    WRITE_1D_EFFICIENCY_HISTS(DeltaRLepUt);
    WRITE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt);
    WRITE_1D_EFFICIENCY_HISTS(isolation);

    WRITE_2D_EFFICIENCY_HISTS(pt, eta);
    WRITE_2D_EFFICIENCY_HISTS(pt, phi);
    WRITE_2D_EFFICIENCY_HISTS(pt, uParBoson);
    WRITE_2D_EFFICIENCY_HISTS(pt, DeltaRLepUt);
    WRITE_2D_EFFICIENCY_HISTS(pt, DeltaPhiLepUt);
    WRITE_2D_EFFICIENCY_HISTS(eta, phi);
    WRITE_2D_EFFICIENCY_HISTS(eta, uParBoson);
    WRITE_2D_EFFICIENCY_HISTS(eta, DeltaRLepUt);
    WRITE_2D_EFFICIENCY_HISTS(eta, DeltaPhiLepUt);
    WRITE_2D_EFFICIENCY_HISTS(phi, uParBoson);
    WRITE_2D_EFFICIENCY_HISTS(phi, DeltaRLepUt);
    WRITE_2D_EFFICIENCY_HISTS(phi, DeltaPhiLepUt);
    WRITE_2D_EFFICIENCY_HISTS(uParBoson, DeltaRLepUt);
    WRITE_2D_EFFICIENCY_HISTS(uParBoson, DeltaPhiLepUt);
    WRITE_2D_EFFICIENCY_HISTS(DeltaRLepUt, DeltaPhiLepUt);

    WRITE_1D_EFFICIENCY_HISTS(eta_pTWBinning);
    WRITE_1D_EFFICIENCY_HISTS(pt_pTWBinning);

    WRITE_1D_EFFICIENCY_HISTS(eta_mWBinning);
    WRITE_1D_EFFICIENCY_HISTS(pt_mWBinning);
    WRITE_1D_EFFICIENCY_HISTS(uParBoson_mWBinning);
    WRITE_1D_EFFICIENCY_HISTS(DeltaPhiLepUt_mWBinning);

    WRITE_2D_EFFICIENCY_HISTS(pt_mWBinning, eta_mWBinning);
    WRITE_2D_EFFICIENCY_HISTS(pt_mWBinning, uParBoson_mWBinning);
    WRITE_2D_EFFICIENCY_HISTS(pt_mWBinning, DeltaPhiLepUt_mWBinning);
    WRITE_2D_EFFICIENCY_HISTS(eta_mWBinning, uParBoson_mWBinning);
    WRITE_2D_EFFICIENCY_HISTS(eta_mWBinning, DeltaPhiLepUt_mWBinning);
    WRITE_2D_EFFICIENCY_HISTS(uParBoson_mWBinning, DeltaPhiLepUt_mWBinning);

    m_hist_weight_eventWeight->Write();
    m_hist_weight_pileupWeight->Write();
    m_hist_weight_sumetWeight->Write();
    m_hist_weight_vertexWeight->Write();
    m_hist_weight_pvlepWeight->Write();
    m_hist_weight_objectWeight->Write();
    m_hist_weight_vxp_z0Rew->Write();

    m_hist_weight_sf_iso->Write();

    m_hist_crosscheck_invariantMass->Write();

    return true;
}

#endif