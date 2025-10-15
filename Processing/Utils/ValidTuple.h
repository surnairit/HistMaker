#ifndef ValidTuple_h
#define ValidTuple_h

#include "TTree.h"
#include "TFile.h"

class ValidTuple {
    public:
      ValidTuple();

      // destructor: delete pointers if they are not NULL
      ~ValidTuple();

      // initialize: open m_file, initialize tree by setting branch addresses
      void initialize(const char* filename);

      // fill tree
      void fill();

      // finalize: write tree, close file
      void finalize();

      // setters
      inline void set_run_event(const unsigned int run, const unsigned long long evt) {
        m_RunNumber = run;
        m_EvtNumber = evt;
      }
      inline void set_charge(const unsigned short int &true_charge, const unsigned short int &reco_charge) {
        m_true_charge = true_charge;
        m_reco_charge = reco_charge;
      }
      inline void set_true_mom(const float &pt, const float &eta, const float &phi) {
        m_true_pt = pt;
        m_true_eta = eta;
        m_true_phi = phi;
      }
      inline void set_uncor_mom(const float &pt, const float &eta, const float &phi) {
        m_uncor_pt = pt;
        m_uncor_eta = eta;
        m_uncor_phi = phi;
      }
      inline void set_sagcor_mom(const float &pt, const float &eta, const float &phi) {
        m_sagcor_pt = pt;
        m_sagcor_eta = eta;
        m_sagcor_phi = phi;
      }
      inline void set_wmcor_mom(const float &pt, const float &eta, const float &phi) {
        m_wmcor_pt = pt;
        m_wmcor_eta = eta;
        m_wmcor_phi = phi;
      }
      inline void set_final_mom(const float &pt, const float &eta, const float &phi) {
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
      unsigned short int m_true_charge, m_reco_charge;
      float m_true_pt, m_true_eta, m_true_phi;
      float m_uncor_pt, m_uncor_eta, m_uncor_phi;
      float m_sagcor_pt, m_sagcor_eta, m_sagcor_phi;
      float m_wmcor_pt, m_wmcor_eta, m_wmcor_phi;
      float m_final_pt, m_final_eta, m_final_phi;
};

#endif // #ifndef ValidTuple_h