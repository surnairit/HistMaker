#ifndef TESTUSERANALYSIS_CXX
#define TESTUSERANALYSIS_CXX

#include "TestUserAnalysis.h"

TestUserAnalysis::TestUserAnalysis(MiniTreeMakerCommon* treeIn,
                                                         TransientTree* treeOut,
                                                         ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {
    m_AlgName = "TestUserAnalysis";
}

bool TestUserAnalysis::ExecuteBeforeSelection() {
    return true;
}

bool TestUserAnalysis::ExecuteAfterSelection() {
    m_hist_mll->Fill(m_treeOut->recoZ_tlv.M()/1e3, m_treeOut->eventWeight);

    return true;
}

bool TestUserAnalysis::ExecuteAfterSelectionFail() {
    return true;
}

bool TestUserAnalysis::Initialize() {
    m_hist_mll = new TH1D("m_ll", "m_ll", 60, 60, 120);

    return true;
}

bool TestUserAnalysis::Finalize() {
    TDirectory* dir = gFile->mkdir("TestUserAnalysis");
    dir->cd();
    gDirectory->pwd();

    m_hist_mll->Scale(m_normFactor);
    m_hist_mll->Write();

    return true;
}
#endif