#ifndef LHAPDFREWEIGHTER_CXX
#define LHAPDFREWEIGHTER_CXX

#include "LHAPDFReweighter.h"

using namespace std;
using namespace LHAPDF;

LHAPDFReweighter::LHAPDFReweighter(MiniTreeMakerCommon* treeIn,
                                   TransientTree* treeOut, string name,
                                   ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = abs(m_config->getIntParam("DEBUGLHAPDF", 0));
    string pdfset_source = m_config->getStringParam("LHAPDF_SOURCE", "");
    int pdfset_source_id = m_config->getIntParam("LHAPDF_SOURCE_ID", 0);
    vector<string> pdfset_targets =
        m_config->getStringParamVec("LHAPDF_TARGET");
    vector<int> pdfset_targets_ids =
        m_config->getIntParamVec("LHAPDF_TARGET_ID");

    // check consistency of inputs
    assert((pdfset_targets_ids.size() == 0 ||
            pdfset_targets.size() == pdfset_targets_ids.size()) &&
           "LHAPDF_TARGET and LHAPDF_TARGET_ID vectors should have the same "
           "size (or LHAPDF_TARGET_ID should be empty to include all member "
           "sets).");

    m_pdf_source = mkPDF(pdfset_source, pdfset_source_id);

    for (unsigned int i = 0; i < pdfset_targets.size(); i++) {
        string pdf_target = pdfset_targets[i];
        int pdf_id = pdfset_targets_ids[i];
        if (pdf_id < 0) {
            unsigned int nmembers = PDFSet(pdf_target).size();
            for (unsigned int j = 0; j < nmembers; j++) {
                m_pdf_targets.push_back(mkPDF(pdf_target, j));
                m_weightNames.push_back(pdf_target + "_" + to_string(j));
                m_weightValues.push_back(1.);
            }
        } else {
            m_pdf_targets.push_back(mkPDF(pdf_target, pdf_id));
            m_weightNames.push_back(pdf_target + "_" + to_string(pdf_id));
            m_weightValues.push_back(1.);
        }
    }

    cout << endl << "LHAPDFReweighter initialization" << endl;
    cout << " - source LHAPDF set: " << pdfset_source << " (set nb. "
         << pdfset_source_id << ")" << endl;
    cout << " - list of LHAPDF variations..." << endl;
    for (auto const& var : m_weightNames)
        cout << "   * " << var << endl;
}

void LHAPDFReweighter::calculateWeights() {

    // colliding partons
    int id1 = m_treeIn->tparton_pdgId1;
    int id2 = m_treeIn->tparton_pdgId2;
    float x1 = m_treeIn->tparton_x1;
    float x2 = m_treeIn->tparton_x2;
    float q = m_treeIn->tparton_q;
    // sanity check
    bool ok_truth = (x1 > 0. && x1 < 1. && x2 > 0. && x2 < 1. && q > 0);

    // now the actual filling of weights
    double pdf_source_wt = 1.;
    if (ok_truth)
        pdf_source_wt =
            m_pdf_source->xfxQ(id1, x1, q) * m_pdf_source->xfxQ(id2, x2, q);
    for (unsigned int i = 0; i < m_pdf_targets.size(); i++) {
        auto pdf = m_pdf_targets[i];
        double pdf_target_wt = 1.;
        if (ok_truth)
            pdf_target_wt = pdf->xfxQ(id1, x1, q) * pdf->xfxQ(id2, x2, q);
        m_weightValues[i] = pdf_target_wt / pdf_source_wt;
    }

    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);
    if (print_debug) {
        cout << "LHAPDFReweighter weights: run " << m_treeIn->RunNumber
             << " event " << m_treeIn->EvtNumber << endl;
        cout << "id1=" << id1 << " x1=" << x1 << " ; id2=" << id2
             << " x2=" << x2 << " ; q=" << q << endl;
        for (unsigned int i = 0; i < m_weightNames.size(); i++) {
            cout << m_weightNames[i] << ": " << m_weightValues[i] << endl;
            cout << "("
                 << m_pdf_targets[i]->xfxQ(id1, x1, q) *
                        m_pdf_targets[i]->xfxQ(id2, x2, q)
                 << "/" << pdf_source_wt << ")" << endl;
        }
    }
}

#endif
