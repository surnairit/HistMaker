
#ifndef EXAMPLE_CXX
#define EXAMPLE_CXX

#include "Example.h"

Example::Example(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                 ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "Example";
}

bool Example::ExecuteBeforeSelection() {

    m_histAll->Fill((*m_treeIn->u_pt)["el_loose_pfo"] / 1000.);

    // weight variations
    for (unsigned int iwt = 0; iwt < m_weights.size(); iwt++) {
        double w = m_weights[iwt];
        m_histAll_wt[iwt]->Fill((*m_treeIn->u_pt)["el_loose_pfo"] / 1000., w);
    }

    return true;
}

bool Example::ExecuteAfterSelection() {

    m_histSel->Fill((*m_treeIn->u_pt)["el_loose_pfo"] / 1000.);

    // weight variations
    for (unsigned int iwt = 0; iwt < m_weights.size(); iwt++) {
        double w = m_weights[iwt];
        m_histSel_wt[iwt]->Fill((*m_treeIn->u_pt)["el_loose_pfo"] / 1000., w);
    }

    return true;
}

bool Example::ExecuteAfterSelectionFail() {

    return true;
}

bool Example::Initialize() {

    // Initialize your own histograms.

    m_histAll = new TH1F("plotAll", "plotAll", 100, 0, 100);
    m_histSel = new TH1F("plotSel", "plotSel", 100, 0, 100);

    // If there are reweighters: initialize weighted histos
    for (auto s : m_weightnames) {
        TH1F* histAll_wt = (TH1F*)m_histAll->Clone(
            Form("%s_%s", m_histAll->GetName(), s.c_str()));
        TH1F* histSel_wt = (TH1F*)m_histSel->Clone(
            Form("%s_%s", m_histSel->GetName(), s.c_str()));

        m_histAll_wt.push_back(histAll_wt);
        m_histSel_wt.push_back(histSel_wt);
    }

    return true;
}

bool Example::Finalize() {

    // Uncomment to create the folder that correspondto your algo and then wrtie
    // your own histos.
    TDirectory* dir = gFile->mkdir("Example");
    dir->cd();
    gDirectory->pwd();

    m_histAll->Write();
    m_histSel->Write();

    TDirectory* dir_var = NULL;
    if (m_histAll_wt.size() > 0) {
        dir_var = gFile->mkdir("Example_WeightVariations");
        dir_var->cd();
        gDirectory->pwd();

        for (unsigned int i = 0; i < m_histAll_wt.size(); i++) {
            m_histAll_wt[i]->Write();
            m_histSel_wt[i]->Write();
        }
    }

    return true;
}

#endif
