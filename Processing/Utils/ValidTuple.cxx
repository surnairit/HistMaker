#include "ValidTuple.h"

#include <iostream>

ValidTuple::ValidTuple()
    : m_file(nullptr),
      m_tree(nullptr),
      m_RunNumber(0),
      m_EvtNumber(0),
      m_reco_charge(0),
      m_true_pt(0),
      m_uncor_pt(0),
      m_uncor_eta(0),
      m_uncor_phi(0),
      m_sagcor_pt(0),
      m_sagcor_eta(0),
      m_sagcor_phi(0),
      m_wmcor_pt(0),
      m_wmcor_eta(0),
      m_wmcor_phi(0),
      m_final_pt(0),
      m_final_eta(0),
      m_final_phi(0) {}

ValidTuple::~ValidTuple() {
    // if (m_tree) delete m_tree;
    if (m_file) {
        if (m_file->IsOpen())
            m_file->Close();
        delete m_file;
    }
}

void ValidTuple::initialize(const char* filename) {
    m_file = TFile::Open(filename, "RECREATE");
    m_file->cd();
    m_tree = new TTree("ValidTuple", "Tuple for validation");

    m_tree->Branch("RunNumber", &m_RunNumber, "RunNumber/i");
    m_tree->Branch("EvtNumber", &m_EvtNumber, "EvtNumber/l");
    m_tree->Branch("reco_charge", &m_reco_charge, "reco_charge/s");
    m_tree->Branch("true_pt", &m_true_pt, "true_pt/D");
    m_tree->Branch("uncor_pt", &m_uncor_pt, "uncor_pt/D");
    m_tree->Branch("uncor_eta", &m_uncor_eta, "uncor_eta/D");
    m_tree->Branch("uncor_phi", &m_uncor_phi, "uncor_phi/D");
    m_tree->Branch("sagcor_pt", &m_sagcor_pt, "sagcor_pt/D");
    m_tree->Branch("sagcor_eta", &m_sagcor_eta, "sagcor_eta/D");
    m_tree->Branch("sagcor_phi", &m_sagcor_phi, "sagcor_phi/D");
    m_tree->Branch("wmcor_pt", &m_wmcor_pt, "wmcor_pt/D");
    m_tree->Branch("wmcor_eta", &m_wmcor_eta, "wmcor_eta/D");
    m_tree->Branch("wmcor_phi", &m_wmcor_phi, "wmcor_phi/D");
    m_tree->Branch("final_pt", &m_final_pt, "final_pt/D");
    m_tree->Branch("final_eta", &m_final_eta, "final_eta/D");
    m_tree->Branch("final_phi", &m_final_phi, "final_phi/D");
}

void ValidTuple::clear() {
    if (m_tree) {
        m_RunNumber = 0;
        m_EvtNumber = 0;
        m_reco_charge = 0;
        m_true_pt = 0;
        m_uncor_pt = 0;
        m_uncor_eta = 0;
        m_uncor_phi = 0;
        m_sagcor_pt = 0;
        m_sagcor_eta = 0;
        m_sagcor_phi = 0;
        m_wmcor_pt = 0;
        m_wmcor_eta = 0;
        m_wmcor_phi = 0;
        m_final_pt = 0;
        m_final_eta = 0;
        m_final_phi = 0;
    }
}

void ValidTuple::fill() {
    if (m_tree)
        m_tree->Fill();
}

void ValidTuple::finalize() {
    if (m_file && m_file->IsOpen()) {
        m_file->cd();

        if (m_tree)
            m_tree->Write();
        m_file->Close();
        std::cout << "Closed validation tuple " << m_file->GetName()
                  << std::endl;
    }
}