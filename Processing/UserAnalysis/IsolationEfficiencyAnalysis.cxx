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
    double lep_pt = -99;

    // std::cout << "Before accessing in UserAnalysis..." << std::endl;
    if (m_treeOut->mucut_tlv.size() > 0)
        lep_pt = (m_treeOut->mucut_tlv)[0].Pt() / 1000.;
    else if (m_treeOut->elcut_tlv.size() > 0)
        lep_pt = (m_treeOut->elcut_tlv)[0].Pt() / 1000.;

    m_hist_lep_pt->Fill(lep_pt);

    m_hist_nJets->Fill(m_treeOut->jetcut_n);
    // std::cout << "After accessing in UserAnalysis..." << std::endl;

    return true;
}

bool IsolationEfficiencyAnalysis::ExecuteAfterSelectionFail() {
    return true;
}

bool IsolationEfficiencyAnalysis::Initialize() {
    std::cout << "================================================" << std::endl;
    std::cout << "Initializing IsolationEfficiencyAnalysis..." << std::endl;
    std::cout << "================================================" << std::endl;

    m_hist_lep_pt = new TH1F("lep_pt", "lep_pt", 100, 0, 100);
    m_hist_lep_eta = new TH1F("lep_eta", "lep_eta", 100, -5, 5);
    m_hist_lep_phi = new TH1F("lep_phi", "lep_phi", 100, -3.14, 3.14);

    m_hist_nJets = new TH1F("nJets", "Number of Jets", 20, 0, 20);

    return true;
}

bool IsolationEfficiencyAnalysis::Finalize() {
    std::cout << "================================================" << std::endl;
    std::cout << "Finalizing IsolationEfficiencyAnalysis..." << std::endl;
    std::cout << "================================================" << std::endl;
    TDirectory* dir = gFile->mkdir("IsolationEfficiencyAnalysis");
    dir->cd();
    gDirectory->pwd();

    m_hist_lep_pt->Write();
    m_hist_lep_eta->Write();
    m_hist_lep_phi->Write();

    m_hist_nJets->Write();

    return true;
}

#endif