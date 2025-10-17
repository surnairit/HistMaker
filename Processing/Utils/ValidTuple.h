#ifndef ValidTuple_h
#define ValidTuple_h

#include "TFile.h"
#include "TTree.h"

class ValidTuple {
   public:
    ValidTuple();

    // destructor: delete pointers if they are not NULL
    ~ValidTuple();

    // initialize: open m_file, initialize tree by setting branch addresses
    void initialize(const char *filename);

    // reset values
    void clear();

    // fill tree
    void fill();

    // finalize: write tree, close file
    void finalize();

    // is the tuple ready?
    inline bool isReady() { return (m_tree != NULL); }

    // setters
    inline void set_run_event(const unsigned int run,
                              const unsigned long long evt) {
        m_RunNumber = run;
        m_EvtNumber = evt;
    }
    inline void set_reco_charge(const unsigned short int charge) {
        m_reco_charge = charge;
    }
    inline void set_true_mom(const double pt) { m_true_pt = pt; }
    inline void set_uncor_mom(const double pt, const double eta,
                              const double phi) {
        m_uncor_pt = pt;
        m_uncor_eta = eta;
        m_uncor_phi = phi;
    }
    inline void set_sagcor_mom(const double pt, const double eta,
                               const double phi) {
        m_sagcor_pt = pt;
        m_sagcor_eta = eta;
        m_sagcor_phi = phi;
    }
    inline void set_wmcor_mom(const double pt, const double eta,
                              const double phi) {
        m_wmcor_pt = pt;
        m_wmcor_eta = eta;
        m_wmcor_phi = phi;
    }
    inline void set_final_mom(const double pt, const double eta,
                              const double phi) {
        m_final_pt = pt;
        m_final_eta = eta;
        m_final_phi = phi;
    }

   private:
    TFile *m_file;
    TTree *m_tree;

    // variables to be put into the TTree
    unsigned int m_RunNumber;
    unsigned long long m_EvtNumber;
    unsigned short int m_reco_charge;
    double m_true_pt;
    double m_uncor_pt, m_uncor_eta, m_uncor_phi;
    double m_sagcor_pt, m_sagcor_eta, m_sagcor_phi;
    double m_wmcor_pt, m_wmcor_eta, m_wmcor_phi;
    double m_final_pt, m_final_eta, m_final_phi;
};

#endif  // #ifndef ValidTuple_h