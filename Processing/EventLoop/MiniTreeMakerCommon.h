#ifndef MINITREEMAKERCOMMON_H
#define MINITREEMAKERCOMMON_H

#include <TTree.h>

#include <iostream>
#include <map>
#include <string>

class MiniTreeMakerCommon {

    friend class MiniTreeMaker;
    friend class MiniTreeMaker13TeV;
    friend class Anahelp;
    friend class ElectronSelector;
    friend class MuonSelector;
    friend class JetSelector;
    friend class EventSelector;
    friend class TruthSelector;
    friend class EventLoop;

   private:
    bool m_doRecoil = true;
    bool m_doElectrons = true;

   public:
    MiniTreeMakerCommon(){};
    virtual ~MiniTreeMakerCommon(){};

   public:
    void setDoRecoil(bool b) {
        m_doRecoil = b;
        return;
    }
    void setDoElectrons(bool b) {
        m_doElectrons = b;
        return;
    }

    bool m_isMC;

    // eventwise variables
    std::map<std::string, float> *EventWeight;
    unsigned long long RunNumber;
    unsigned long long EvtNumber;
    float vxp_z0;
    float npv;
    unsigned int nTracksPV;
    float nintime;
    float bcid;
    float lbn;
    float actual_mu;
    unsigned int mcChannelNumber;
    unsigned int nHadPart;
    unsigned int nHadChargedPart;
    float sumPtHadPart;
    float sumPtChargedPart;
    bool passTrigger_el;
    bool passTrigger_mu;
    bool tWZtop;

    // jets "just for fun"
    std::vector<float> *jet_pt;
    std::vector<float> *jet_eta;
    std::vector<float> *jet_phi;

    // muon kinematics and variables
    std::vector<std::vector<int> > *mu_trkSummType;
    std::vector<std::vector<int> > *mu_trkMuonSummType;
    std::vector<float> *mu_pt;
    std::vector<float> *mu_uncalib_pt;
    std::vector<float> *mu_idpt;
    std::vector<float> *mu_uncalib_idpt;
    std::vector<float> *mu_uncalib_ideta;
    std::vector<float> *mu_uncalib_idphi;
    std::vector<float> *mu_mspt;
    std::vector<float> *mu_uncalib_mspt;
    std::vector<float> *mu_uncalib_mseta;
    std::vector<float> *mu_uncalib_msphi;
    // MB -- remove
    /* std::vector<float> * mu_resolCB; */
    /* std::vector<float> * mu_resolID; */
    /* std::vector<float> * mu_resolMS; */
    /* std::vector<float> * mu_scaleCB; */
    /* std::vector<float> * mu_scaleID; */
    /* std::vector<float> * mu_scaleMS; */
    /* std::vector<float> * mu_elossMS; */
    /* std::vector<float> * mu_weightID; */
    /* std::vector<float> * mu_weightMS; */
    std::vector<float> *mu_ptloss;
    std::vector<float> *mu_eta;
    std::vector<float> *mu_phi;
    std::vector<float> *mu_charge;
    std::vector<float> *mu_d0sig;
    std::vector<float> *mu_d0;
    std::vector<float> *mu_delta_z0;
    std::vector<float> *mu_delta_z0sinth;
    std::vector<float> *mu_id_d0;
    std::vector<float> *mu_id_z0;
    std::vector<float> *mu_id_phi;
    std::vector<float> *mu_id_theta;
    std::vector<float> *mu_id_qOverP;
    std::vector<std::vector<float> > *mu_id_cov;
    std::vector<float> *mu_id_delta_z0;
    std::vector<float> *mu_id_delta_z0sinth;
    std::vector<float> *mu_ms_d0;
    std::vector<float> *mu_ms_z0;
    std::vector<float> *mu_ms_phi;
    std::vector<float> *mu_ms_theta;
    std::vector<float> *mu_ms_qOverP;
    std::vector<std::vector<float> > *mu_ms_cov;
    std::vector<float> *mu_ms_delta_z0;
    std::vector<float> *mu_ms_delta_z0sinth;
    std::vector<std::map<std::string, float> >
        *mu_isolation;  // string = e.g. ptvarcone30, topoetcone20 (13 TeV
                        // analysis)
    std::vector<int> *mu_author;
    std::vector<int> *mu_type;
    std::vector<bool> *mu_isTight;
    std::vector<float> *mu_medium_recosf;
    std::vector<float> *mu_medium_recodataeff;
    std::vector<float> *mu_tight_recosf;
    std::vector<float> *mu_ttvasf;
    std::vector<float> *mu_isodataeff;
    std::vector<float> *mu_isosf;
    std::vector<float> *mu_trigsf;
    std::vector<float> *mu_trigmceff;
    std::vector<bool> *mu_trigMatch;
    std::vector<bool> *mu_inrecoil;
    std::vector<float> *mu_UECorr_pt;
    std::vector<float> *mu_UECorr_eta;
    std::vector<float> *mu_UECorr_phi;
    std::vector<float> *mu_UECorr_m;

    // muon systematics
    std::vector<std::map<std::string, float> > *mu_syspt_vec;
    std::vector<std::map<std::string, float> > *mu_sysidpt_vec;
    std::vector<std::map<std::string, float> > *mu_systtvasf_vec;
    std::vector<std::map<std::string, float> > *mu_sys_medium_recosf_vec;
    std::vector<std::map<std::string, float> > *mu_sys_medium_recodataeff_vec;
    std::vector<std::map<std::string, float> > *mu_sys_tight_recosf_vec;
    std::vector<std::map<std::string, float> > *mu_sysisosf_vec;
    std::vector<std::map<std::string, float> > *mu_sysisodataeff_vec;
    std::vector<std::map<std::string, float> > *mu_systrigsf_vec;
    std::vector<std::map<std::string, float> > *mu_systrigmceff_vec;

    // electron kinematics and variables
    std::vector<float> *el_pt;
    std::vector<float> *el_uncalib_pt;
    // MB -- remove
    /* std::vector<float> * el_resol; */
    std::vector<float> *el_eta;
    std::vector<float> *el_phi;
    std::vector<float> *el_qOverP;
    std::vector<float> *el_charge;
    std::vector<float> *el_d0sig;
    std::vector<float> *el_d0;
    std::vector<float> *el_delta_z0;
    std::vector<float> *el_delta_z0sinth;
    std::vector<std::map<std::string, float> >
        *el_isolation;  // string = e.g. ptvarcone20, topoetcone20 (13 TeV
                        // analysis)
    std::vector<bool> *el_isTight;
    std::vector<bool> *el_isMedium;
    std::vector<float> *el_recosf;
    std::vector<float> *el_loose_idsf;
    std::vector<float> *el_medium_idsf;
    std::vector<float> *el_tight_idsf;
    std::vector<float> *el_loose_isosf;
    std::vector<float> *el_medium_isosf;
    std::vector<float> *el_tight_isosf;
    std::vector<float> *el_loose_trigsf;
    std::vector<float> *el_loose_trigmceff;
    std::vector<float> *el_medium_trigsf;
    std::vector<float> *el_medium_trigmceff;
    std::vector<float> *el_tight_trigsf;
    std::vector<float> *el_tight_trigmceff;
    std::vector<bool> *el_trigMatch;
    std::vector<bool> *el_inrecoil;
    std::vector<float> *el_UECorr_pt;
    std::vector<float> *el_UECorr_eta;
    std::vector<float> *el_UECorr_phi;
    std::vector<float> *el_UECorr_m;
    std::vector<bool> *el_inrecoil_loose;
    std::vector<bool> *el_inrecoil_medium;
    std::vector<float> *fwdel_pt;
    std::vector<float> *fwdel_eta;
    std::vector<float> *fwdel_phi;

    // electron systematics
    std::vector<std::map<std::string, float> > *el_syspt_vec;
    std::vector<std::map<std::string, float> > *el_sysrecosf_vec;
    std::vector<std::map<std::string, float> > *el_sys_loose_idsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_loose_isosf_vec;
    std::vector<std::map<std::string, float> > *el_sys_loose_trigsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_loose_trigmceff_vec;
    std::vector<std::map<std::string, float> > *el_sys_medium_idsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_medium_isosf_vec;
    std::vector<std::map<std::string, float> > *el_sys_medium_trigsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_medium_trigmceff_vec;
    std::vector<std::map<std::string, float> > *el_sys_tight_trigsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_tight_trigmceff_vec;
    std::vector<std::map<std::string, float> > *el_sys_tight_idsf_vec;
    std::vector<std::map<std::string, float> > *el_sys_tight_isosf_vec;

    // recoil variables
    std::map<std::string, float> *u_pt;
    std::map<std::string, float> *u_phi;
    std::map<std::string, float> *u_sumet;
    int el_loose_u_ncones_removed;
    int el_medium_u_ncones_removed;
    int u_nPFO_charged;
    int u_nPFO_neutral;
    std::vector<float> *incl_mu_pt;
    std::vector<float> *incl_mu_idpt;
    std::vector<float> *incl_mu_ptloss;
    std::vector<float> *incl_mu_eta;
    std::vector<float> *incl_mu_phi;
    std::vector<float> *incl_mu_d0sig;
    std::vector<float> *incl_mu_d0;
    std::vector<float> *incl_mu_delta_z0;
    std::vector<float> *incl_mu_delta_z0sinth;

    // truth variables
    // truth recoil
    std::map<std::string, float> *tu_pt;
    std::map<std::string, float> *tu_phi;
    std::map<std::string, float> *tu_sumet;
    // truth leptons
    std::vector<float> *tlep_dressed_pt;
    std::vector<float> *tlep_dressed_eta;
    std::vector<float> *tlep_dressed_phi;
    std::vector<float> *tlep_dressed_e;
    std::vector<int> *tlep_dressed_pdgId;
    std::vector<float> *tlep_bare_pt;
    std::vector<float> *tlep_bare_eta;
    std::vector<float> *tlep_bare_phi;
    std::vector<float> *tlep_bare_e;
    std::vector<int> *tlep_bare_pdgId;
    std::vector<float> *tlep_born_pt;
    std::vector<float> *tlep_born_eta;
    std::vector<float> *tlep_born_phi;
    std::vector<float> *tlep_born_e;
    std::vector<int> *tlep_born_pdgId;
    std::vector<float> *tneutrino_pt;
    std::vector<float> *tneutrino_eta;
    std::vector<float> *tneutrino_phi;
    std::vector<float> *tneutrino_e;
    std::vector<int> *tneutrino_pdgId;
    std::vector<float> *tbornneutrino_pt;
    std::vector<float> *tbornneutrino_eta;
    std::vector<float> *tbornneutrino_phi;
    std::vector<float> *tbornneutrino_e;
    std::vector<int> *tbornneutrino_pdgId;
    // truth photons
    std::vector<float> *tphoton_pt;
    std::vector<float> *tphoton_eta;
    std::vector<float> *tphoton_phi;
    std::vector<float> *tphoton_e;
    // truth jets
    std::vector<float> *tjet_pt;
    std::vector<float> *tjet_eta;
    std::vector<float> *tjet_phi;
    std::vector<float> *tjet_e;
    // truth boson
    float tboson_pt;
    float tboson_eta;
    float tboson_phi;
    float tboson_e;
    int tboson_pdgId;
    // incoming partons
    int tparton_pdgId1;
    int tparton_pdgId2;
    float tparton_x1;
    float tparton_x2;
    float tparton_q;

    TTree *t;

    void initialiseTree(TTree *tree = NULL) {

        if (tree == NULL) {

            std::cout << "MiniTreeMakerCommon : creating tree for output"
                      << std::endl;
            t = new TTree("treeAnaWZ", "Tree for W mass analysis");

            t->Branch("EventWeight", &EventWeight);
            t->Branch("RunNumber", &RunNumber);
            t->Branch("EvtNumber", &EvtNumber);
            t->Branch("vxp_z0", &vxp_z0);
            t->Branch("npv", &npv);
            t->Branch("nTracksPV", &nTracksPV);
            t->Branch("nintime", &nintime);
            t->Branch("bcid", &bcid);
            t->Branch("lbn", &lbn);
            t->Branch("actual_mu", &actual_mu);
            t->Branch("mcChannelNumber", &mcChannelNumber);
            t->Branch("nHadPart", &nHadPart);
            t->Branch("nHadChargedPart", &nHadChargedPart);
            t->Branch("sumPtHadPart", &sumPtHadPart);
            t->Branch("sumPtChargedPart", &sumPtChargedPart);
            t->Branch("passTrigger_el", &passTrigger_el);
            t->Branch("passTrigger_mu", &passTrigger_mu);

            t->Branch("mu_trkSummType", &mu_trkSummType);
            t->Branch("mu_trkMuonSummType", &mu_trkMuonSummType);
            t->Branch("mu_pt", &mu_pt);
            t->Branch("mu_uncalib_pt", &mu_uncalib_pt);
            t->Branch("mu_idpt", &mu_idpt);
            t->Branch("mu_uncalib_idpt", &mu_uncalib_idpt);
            t->Branch("mu_uncalib_ideta", &mu_uncalib_ideta);
            t->Branch("mu_uncalib_idphi", &mu_uncalib_idphi);
            t->Branch("mu_mspt", &mu_mspt);
            t->Branch("mu_uncalib_mspt", &mu_uncalib_mspt);
            t->Branch("mu_uncalib_mseta", &mu_uncalib_mseta);
            t->Branch("mu_uncalib_msphi", &mu_uncalib_msphi);
            // MB -- remove
            /* t->Branch("mu_resolCB",&mu_resolCB); */
            /* t->Branch("mu_resolID",&mu_resolID); */
            /* t->Branch("mu_resolMS",&mu_resolMS); */
            /* t->Branch("mu_scaleCB",&mu_scaleCB); */
            /* t->Branch("mu_scaleID",&mu_scaleID); */
            /* t->Branch("mu_scaleMS",&mu_scaleMS); */
            /* t->Branch("mu_elossMS",&mu_elossMS); */
            /* t->Branch("mu_weightID",&mu_weightID); */
            /* t->Branch("mu_weightMS",&mu_weightMS); */
            t->Branch("mu_ptloss", &mu_ptloss);
            t->Branch("mu_eta", &mu_eta);
            t->Branch("mu_phi", &mu_phi);
            t->Branch("mu_charge", &mu_charge);
            t->Branch("mu_d0sig", &mu_d0sig);
            t->Branch("mu_d0", &mu_d0);
            t->Branch("mu_delta_z0", &mu_delta_z0);
            t->Branch("mu_delta_z0sinth", &mu_delta_z0sinth);
            t->Branch("mu_id_d0", &mu_id_d0);
            t->Branch("mu_id_z0", &mu_id_z0);
            t->Branch("mu_id_phi", &mu_id_phi);
            t->Branch("mu_id_theta", &mu_id_theta);
            t->Branch("mu_id_qOverP", &mu_id_qOverP);
            t->Branch("mu_id_cov", &mu_id_cov);
            t->Branch("mu_id_delta_z0", &mu_id_delta_z0);
            t->Branch("mu_id_delta_z0sinth", &mu_id_delta_z0sinth);
            t->Branch("mu_ms_d0", &mu_ms_d0);
            t->Branch("mu_ms_z0", &mu_ms_z0);
            t->Branch("mu_ms_phi", &mu_ms_phi);
            t->Branch("mu_ms_theta", &mu_ms_theta);
            t->Branch("mu_ms_qOverP", &mu_ms_qOverP);
            t->Branch("mu_ms_cov", &mu_ms_cov);
            t->Branch("mu_ms_delta_z0", &mu_ms_delta_z0);
            t->Branch("mu_ms_delta_z0sinth", &mu_ms_delta_z0sinth);
            t->Branch("mu_isolation", &mu_isolation);
            t->Branch("mu_author", &mu_author);
            t->Branch("mu_type", &mu_type);
            t->Branch("mu_isTight", &mu_isTight);
            t->Branch("mu_medium_recodataeff", &mu_medium_recodataeff);
            t->Branch("mu_medium_recosf", &mu_medium_recosf);
            t->Branch("mu_tight_recosf", &mu_tight_recosf);
            t->Branch("mu_ttvasf", &mu_ttvasf);
            t->Branch("mu_isodataeff", &mu_isodataeff);
            t->Branch("mu_isosf", &mu_isosf);
            t->Branch("mu_trigsf", &mu_trigsf);
            t->Branch("mu_trigmceff", &mu_trigmceff);
            t->Branch("mu_trigMatch", &mu_trigMatch);
            t->Branch("mu_inrecoil", &mu_inrecoil);
            t->Branch("mu_UECorr_pt", &mu_UECorr_pt);
            t->Branch("mu_UECorr_eta", &mu_UECorr_eta);
            t->Branch("mu_UECorr_phi", &mu_UECorr_phi);
            t->Branch("mu_UECorr_m", &mu_UECorr_m);
            t->Branch("mu_syspt_vec", &mu_syspt_vec);
            t->Branch("mu_sysidpt_vec", &mu_sysidpt_vec);
            t->Branch("mu_sys_medium_recosf_vec", &mu_sys_medium_recosf_vec);
            t->Branch("mu_sys_medium_recodataeff_vec",
                      &mu_sys_medium_recodataeff_vec);
            t->Branch("mu_sys_tight_recosf_vec", &mu_sys_tight_recosf_vec);
            t->Branch("mu_systtvasf_vec", &mu_systtvasf_vec);
            t->Branch("mu_sysisodataeff_vec", &mu_sysisodataeff_vec);
            t->Branch("mu_sysisosf_vec", &mu_sysisosf_vec);
            t->Branch("mu_systrigsf_vec", &mu_systrigsf_vec);
            t->Branch("mu_systrigmceff_vec", &mu_systrigmceff_vec);
            if (m_doElectrons) {
                t->Branch("el_pt", &el_pt);
                t->Branch("el_uncalib_pt", &el_uncalib_pt);
                // MB -- remove
                // t->Branch("el_resol",&el_resol);
                t->Branch("el_eta", &el_eta);
                t->Branch("el_phi", &el_phi);
                t->Branch("el_qOverP", &el_qOverP);
                t->Branch("el_charge", &el_charge);
                t->Branch("el_d0sig", &el_d0sig);
                t->Branch("el_d0", &el_d0);
                t->Branch("el_delta_z0", &el_delta_z0);
                t->Branch("el_delta_z0sinth", &el_delta_z0sinth);
                t->Branch("el_isolation", &el_isolation);
                t->Branch("el_isTight", &el_isTight);
                t->Branch("el_isMedium", &el_isMedium);
                t->Branch("el_recosf", &el_recosf);
                t->Branch("el_loose_idsf", &el_loose_idsf);
                t->Branch("el_loose_isosf", &el_loose_isosf);
                t->Branch("el_loose_trigsf", &el_loose_trigsf);
                t->Branch("el_loose_trigmceff", &el_loose_trigmceff);
                t->Branch("el_medium_idsf", &el_medium_idsf);
                t->Branch("el_medium_isosf", &el_medium_isosf);
                t->Branch("el_medium_trigsf", &el_medium_trigsf);
                t->Branch("el_medium_trigmceff", &el_medium_trigmceff);
                t->Branch("el_tight_trigsf", &el_tight_trigsf);
                t->Branch("el_tight_trigmceff", &el_tight_trigmceff);
                t->Branch("el_tight_idsf", &el_tight_idsf);
                t->Branch("el_tight_isosf", &el_tight_isosf);
                t->Branch("el_trigMatch", &el_trigMatch);
                t->Branch("el_inrecoil", &el_inrecoil);
                t->Branch("el_UECorr_pt", &el_UECorr_pt);
                t->Branch("el_UECorr_eta", &el_UECorr_eta);
                t->Branch("el_UECorr_phi", &el_UECorr_phi);
                t->Branch("el_UECorr_m", &el_UECorr_m);
                t->Branch("el_inrecoil_loose", &el_inrecoil_loose);
                t->Branch("el_inrecoil_medium", &el_inrecoil_medium);
                t->Branch("el_syspt_vec", &el_syspt_vec);
                t->Branch("el_sysrecosf_vec", &el_sysrecosf_vec);
                t->Branch("el_sys_loose_idsf_vec", &el_sys_loose_idsf_vec);
                t->Branch("el_sys_loose_isosf_vec", &el_sys_loose_isosf_vec);
                t->Branch("el_sys_loose_trigsf_vec", &el_sys_loose_trigsf_vec);
                t->Branch("el_sys_loose_trigmceff_vec",
                          &el_sys_loose_trigmceff_vec);
                t->Branch("el_sys_medium_idsf_vec", &el_sys_medium_idsf_vec);
                t->Branch("el_sys_medium_isosf_vec", &el_sys_medium_isosf_vec);
                t->Branch("el_sys_medium_trigsf_vec",
                          &el_sys_medium_trigsf_vec);
                t->Branch("el_sys_medium_trigmceff_vec",
                          &el_sys_medium_trigmceff_vec);
                t->Branch("el_sys_tight_trigsf_vec", &el_sys_tight_trigsf_vec);
                t->Branch("el_sys_tight_trigmceff_vec",
                          &el_sys_tight_trigmceff_vec);
                t->Branch("el_sys_tight_idsf_vec", &el_sys_tight_idsf_vec);
                t->Branch("el_sys_tight_isosf_vec", &el_sys_tight_isosf_vec);
                t->Branch("fwdel_pt", &fwdel_pt);
                t->Branch("fwdel_eta", &fwdel_eta);
                t->Branch("fwdel_phi", &fwdel_phi);
            }
            if (m_doRecoil) {
                t->Branch("u_pt", &u_pt);
                t->Branch("u_phi", &u_phi);
                t->Branch("u_sumet", &u_sumet);
                t->Branch("el_loose_u_ncones_removed",
                          &el_loose_u_ncones_removed);
                t->Branch("el_medium_u_ncones_removed",
                          &el_medium_u_ncones_removed);
                t->Branch("u_nPFO_charged", &u_nPFO_charged);
                t->Branch("u_nPFO_neutral", &u_nPFO_neutral);
            }
            // all medium muons with pT > 5 GeV
            t->Branch("incl_mu_pt", &incl_mu_pt);
            t->Branch("incl_mu_ptloss", &incl_mu_ptloss);
            t->Branch("incl_mu_idpt", &incl_mu_idpt);
            t->Branch("incl_mu_eta", &incl_mu_eta);
            t->Branch("incl_mu_phi", &incl_mu_phi);
            t->Branch("incl_mu_d0sig", &incl_mu_d0sig);
            t->Branch("incl_mu_d0", &incl_mu_d0);
            t->Branch("incl_mu_delta_z0", &incl_mu_delta_z0);
            t->Branch("incl_mu_delta_z0sinth", &incl_mu_delta_z0sinth);

            t->Branch("jet_pt", &jet_pt);
            t->Branch("jet_eta", &jet_eta);
            t->Branch("jet_phi", &jet_phi);

            if (m_isMC) {

                t->Branch("tu_pt", &tu_pt);
                t->Branch("tu_phi", &tu_phi);
                t->Branch("tu_sumet", &tu_sumet);

                t->Branch("tjet_pt", &tjet_pt);
                t->Branch("tjet_eta", &tjet_eta);
                t->Branch("tjet_phi", &tjet_phi);
                t->Branch("tjet_e", &tjet_e);

                t->Branch("tboson_pt", &tboson_pt);
                t->Branch("tboson_eta", &tboson_eta);
                t->Branch("tboson_phi", &tboson_phi);
                t->Branch("tboson_e", &tboson_e);
                t->Branch("tboson_pdgId", &tboson_pdgId);

                t->Branch("tphoton_pt", &tphoton_pt);
                t->Branch("tphoton_eta", &tphoton_eta);
                t->Branch("tphoton_phi", &tphoton_phi);
                t->Branch("tphoton_e", &tphoton_e);

                t->Branch("tlep_dressed_pt", &tlep_dressed_pt);
                t->Branch("tWZtop", &tWZtop);
                t->Branch("tlep_dressed_eta", &tlep_dressed_eta);
                t->Branch("tlep_dressed_phi", &tlep_dressed_phi);
                t->Branch("tlep_dressed_e", &tlep_dressed_e);
                t->Branch("tlep_dressed_pdgId", &tlep_dressed_pdgId);

                t->Branch("tlep_bare_pt", &tlep_bare_pt);
                t->Branch("tlep_bare_eta", &tlep_bare_eta);
                t->Branch("tlep_bare_phi", &tlep_bare_phi);
                t->Branch("tlep_bare_e", &tlep_bare_e);
                t->Branch("tlep_bare_pdgId", &tlep_bare_pdgId);

                t->Branch("tlep_born_pt", &tlep_born_pt);
                t->Branch("tlep_born_eta", &tlep_born_eta);
                t->Branch("tlep_born_phi", &tlep_born_phi);
                t->Branch("tlep_born_e", &tlep_born_e);
                t->Branch("tlep_born_pdgId", &tlep_born_pdgId);

                t->Branch("tneutrino_pt", &tneutrino_pt);
                t->Branch("tneutrino_eta", &tneutrino_eta);
                t->Branch("tneutrino_phi", &tneutrino_phi);
                t->Branch("tneutrino_e", &tneutrino_e);
                t->Branch("tneutrino_pdgId", &tneutrino_pdgId);

                t->Branch("tbornneutrino_pt", &tbornneutrino_pt);
                t->Branch("tbornneutrino_eta", &tbornneutrino_eta);
                t->Branch("tbornneutrino_phi", &tbornneutrino_phi);
                t->Branch("tbornneutrino_e", &tbornneutrino_e);
                t->Branch("tbornneutrino_pdgId", &tbornneutrino_pdgId);

                t->Branch("tparton_pdgId1", &tparton_pdgId1);
                t->Branch("tparton_pdgId2", &tparton_pdgId2);
                t->Branch("tparton_x1", &tparton_x1);
                t->Branch("tparton_x2", &tparton_x2);
                t->Branch("tparton_q", &tparton_q);
                t->Branch("tWZtop", &tWZtop);

            }  // isMC

        } else {

            std::cout << "MiniTreeMakerCommon : reading tree on input"
                      << std::endl;
            t = tree;

            t->SetBranchAddress("EventWeight", &EventWeight);
            t->SetBranchAddress("RunNumber", &RunNumber);
            t->SetBranchAddress("EvtNumber", &EvtNumber);
            t->SetBranchAddress("vxp_z0", &vxp_z0);
            t->SetBranchAddress("npv", &npv);
            t->SetBranchAddress("nTracksPV", &nTracksPV);
            t->SetBranchAddress("nintime", &nintime);
            t->SetBranchAddress("bcid", &bcid);
            t->SetBranchAddress("lbn", &lbn);
            t->SetBranchAddress("actual_mu", &actual_mu);
            t->SetBranchAddress("mcChannelNumber", &mcChannelNumber);
            t->SetBranchAddress("nHadPart", &nHadPart);
            t->SetBranchAddress("nHadChargedPart", &nHadChargedPart);
            t->SetBranchAddress("sumPtHadPart", &sumPtHadPart);
            t->SetBranchAddress("sumPtChargedPart", &sumPtChargedPart);
            t->SetBranchAddress("passTrigger_el", &passTrigger_el);
            t->SetBranchAddress("passTrigger_mu", &passTrigger_mu);

            t->SetBranchAddress("mu_trkSummType", &mu_trkSummType);
            t->SetBranchAddress("mu_trkMuonSummType", &mu_trkMuonSummType);
            t->SetBranchAddress("mu_pt", &mu_pt);
            t->SetBranchAddress("mu_uncalib_pt", &mu_uncalib_pt);
            t->SetBranchAddress("mu_idpt", &mu_idpt);
            t->SetBranchAddress("mu_uncalib_idpt", &mu_uncalib_idpt);
            t->SetBranchAddress("mu_uncalib_ideta", &mu_uncalib_ideta);
            t->SetBranchAddress("mu_uncalib_idphi", &mu_uncalib_idphi);
            t->SetBranchAddress("mu_mspt", &mu_mspt);
            t->SetBranchAddress("mu_uncalib_mspt", &mu_uncalib_mspt);
            t->SetBranchAddress("mu_uncalib_mseta", &mu_uncalib_mseta);
            t->SetBranchAddress("mu_uncalib_msphi", &mu_uncalib_msphi);
            // MB -- remove
            /* t->SetBranchAddress("mu_resolCB",&mu_resolCB); */
            /* t->SetBranchAddress("mu_resolID",&mu_resolID); */
            /* t->SetBranchAddress("mu_resolMS",&mu_resolMS); */
            /* t->SetBranchAddress("mu_scaleCB",&mu_scaleCB); */
            /* t->SetBranchAddress("mu_scaleID",&mu_scaleID); */
            /* t->SetBranchAddress("mu_scaleMS",&mu_scaleMS); */
            /* t->SetBranchAddress("mu_elossMS",&mu_elossMS); */
            /* t->SetBranchAddress("mu_weightID",&mu_weightID); */
            /* t->SetBranchAddress("mu_weightMS",&mu_weightMS); */
            t->SetBranchAddress("mu_ptloss", &mu_ptloss);
            t->SetBranchAddress("mu_eta", &mu_eta);
            t->SetBranchAddress("mu_phi", &mu_phi);
            t->SetBranchAddress("mu_charge", &mu_charge);
            t->SetBranchAddress("mu_d0sig", &mu_d0sig);
            t->SetBranchAddress("mu_d0", &mu_d0);
            t->SetBranchAddress("mu_delta_z0", &mu_delta_z0);
            t->SetBranchAddress("mu_delta_z0sinth", &mu_delta_z0sinth);
            t->SetBranchAddress("mu_id_d0", &mu_id_d0);
            t->SetBranchAddress("mu_id_z0", &mu_id_z0);
            t->SetBranchAddress("mu_id_phi", &mu_id_phi);
            t->SetBranchAddress("mu_id_theta", &mu_id_theta);
            t->SetBranchAddress("mu_id_qOverP", &mu_id_qOverP);
            t->SetBranchAddress("mu_id_cov", &mu_id_cov);
            t->SetBranchAddress("mu_id_delta_z0", &mu_id_delta_z0);
            t->SetBranchAddress("mu_id_delta_z0sinth", &mu_id_delta_z0sinth);
            t->SetBranchAddress("mu_ms_d0", &mu_ms_d0);
            t->SetBranchAddress("mu_ms_z0", &mu_ms_z0);
            t->SetBranchAddress("mu_ms_phi", &mu_ms_phi);
            t->SetBranchAddress("mu_ms_theta", &mu_ms_theta);
            t->SetBranchAddress("mu_ms_qOverP", &mu_ms_qOverP);
            t->SetBranchAddress("mu_ms_cov", &mu_ms_cov);
            t->SetBranchAddress("mu_ms_delta_z0", &mu_ms_delta_z0);
            t->SetBranchAddress("mu_ms_delta_z0sinth", &mu_ms_delta_z0sinth);
            t->SetBranchAddress("mu_isolation", &mu_isolation);
            t->SetBranchAddress("mu_author", &mu_author);
            t->SetBranchAddress("mu_type", &mu_type);
            t->SetBranchAddress("mu_isTight", &mu_isTight);
            t->SetBranchAddress("mu_medium_recosf", &mu_medium_recosf);
            t->SetBranchAddress("mu_tight_recosf", &mu_tight_recosf);
            t->SetBranchAddress("mu_ttvasf", &mu_ttvasf);
            t->SetBranchAddress("mu_isosf", &mu_isosf);
            t->SetBranchAddress("mu_trigsf", &mu_trigsf);
            t->SetBranchAddress("mu_trigmceff", &mu_trigmceff);
            t->SetBranchAddress("mu_trigMatch", &mu_trigMatch);
            t->SetBranchAddress("mu_inrecoil", &mu_inrecoil);
            t->SetBranchAddress("mu_UECorr_pt", &mu_UECorr_pt);
            t->SetBranchAddress("mu_UECorr_eta", &mu_UECorr_eta);
            t->SetBranchAddress("mu_UECorr_phi", &mu_UECorr_phi);
            t->SetBranchAddress("mu_UECorr_m", &mu_UECorr_m);
            t->SetBranchAddress("mu_syspt_vec", &mu_syspt_vec);
            t->SetBranchAddress("mu_sysidpt_vec", &mu_sysidpt_vec);
            t->SetBranchAddress("mu_sys_medium_recodataeff_vec",
                                &mu_sys_medium_recodataeff_vec);
            t->SetBranchAddress("mu_sys_medium_recosf_vec",
                                &mu_sys_medium_recosf_vec);
            t->SetBranchAddress("mu_sys_tight_recosf_vec",
                                &mu_sys_tight_recosf_vec);
            t->SetBranchAddress("mu_systtvasf_vec", &mu_systtvasf_vec);
            t->SetBranchAddress("mu_sysisosf_vec", &mu_sysisosf_vec);
            t->SetBranchAddress("mu_sysisodataeff_vec", &mu_sysisodataeff_vec);
            t->SetBranchAddress("mu_systrigsf_vec", &mu_systrigsf_vec);
            t->SetBranchAddress("mu_systrigmceff_vec", &mu_systrigmceff_vec);
            if (m_doElectrons) {
                t->SetBranchAddress("el_pt", &el_pt);
                t->SetBranchAddress("el_uncalib_pt", &el_uncalib_pt);
                // MB -- remove
                // t->SetBranchAddress("el_resol",&el_resol);
                t->SetBranchAddress("el_eta", &el_eta);
                t->SetBranchAddress("el_phi", &el_phi);
                t->SetBranchAddress("el_qOverP", &el_qOverP);
                t->SetBranchAddress("el_charge", &el_charge);
                t->SetBranchAddress("el_d0sig", &el_d0sig);
                t->SetBranchAddress("el_d0", &el_d0);
                t->SetBranchAddress("el_delta_z0", &el_delta_z0);
                t->SetBranchAddress("el_delta_z0sinth", &el_delta_z0sinth);
                t->SetBranchAddress("el_isolation", &el_isolation);
                t->SetBranchAddress("el_isTight", &el_isTight);
                t->SetBranchAddress("el_isMedium", &el_isMedium);
                t->SetBranchAddress("el_recosf", &el_recosf);
                t->SetBranchAddress("el_loose_idsf", &el_loose_idsf);
                t->SetBranchAddress("el_loose_isosf", &el_loose_isosf);
                t->SetBranchAddress("el_loose_trigsf", &el_loose_trigsf);
                t->SetBranchAddress("el_loose_trigmceff", &el_loose_trigmceff);
                t->SetBranchAddress("el_medium_idsf", &el_medium_idsf);
                t->SetBranchAddress("el_medium_isosf", &el_medium_isosf);
                t->SetBranchAddress("el_medium_trigsf", &el_medium_trigsf);
                t->SetBranchAddress("el_medium_trigmceff",
                                    &el_medium_trigmceff);
                t->SetBranchAddress("el_tight_trigsf", &el_tight_trigsf);
                t->SetBranchAddress("el_tight_trigmceff", &el_tight_trigmceff);
                t->SetBranchAddress("el_tight_idsf", &el_tight_idsf);
                t->SetBranchAddress("el_tight_isosf", &el_tight_isosf);
                t->SetBranchAddress("el_trigMatch", &el_trigMatch);
                t->SetBranchAddress("el_inrecoil", &el_inrecoil);
                t->SetBranchAddress("el_UECorr_pt", &el_UECorr_pt);
                t->SetBranchAddress("el_UECorr_eta", &el_UECorr_eta);
                t->SetBranchAddress("el_UECorr_phi", &el_UECorr_phi);
                t->SetBranchAddress("el_UECorr_m", &el_UECorr_m);
                t->SetBranchAddress("el_inrecoil_loose", &el_inrecoil_loose);
                t->SetBranchAddress("el_inrecoil_medium", &el_inrecoil_medium);
                t->SetBranchAddress("el_syspt_vec", &el_syspt_vec);
                t->SetBranchAddress("el_sysrecosf_vec", &el_sysrecosf_vec);
                t->SetBranchAddress("el_sys_loose_idsf_vec",
                                    &el_sys_loose_idsf_vec);
                t->SetBranchAddress("el_sys_loose_isosf_vec",
                                    &el_sys_loose_isosf_vec);
                t->SetBranchAddress("el_sys_loose_trigsf_vec",
                                    &el_sys_loose_trigsf_vec);
                t->SetBranchAddress("el_sys_loose_trigmceff_vec",
                                    &el_sys_loose_trigmceff_vec);
                t->SetBranchAddress("el_sys_medium_idsf_vec",
                                    &el_sys_medium_idsf_vec);
                t->SetBranchAddress("el_sys_medium_isosf_vec",
                                    &el_sys_medium_isosf_vec);
                t->SetBranchAddress("el_sys_medium_trigsf_vec",
                                    &el_sys_medium_trigsf_vec);
                t->SetBranchAddress("el_sys_medium_trigmceff_vec",
                                    &el_sys_medium_trigmceff_vec);
                t->SetBranchAddress("el_sys_tight_trigsf_vec",
                                    &el_sys_tight_trigsf_vec);
                t->SetBranchAddress("el_sys_tight_trigmceff_vec",
                                    &el_sys_tight_trigmceff_vec);
                t->SetBranchAddress("el_sys_tight_idsf_vec",
                                    &el_sys_tight_idsf_vec);
                t->SetBranchAddress("el_sys_tight_isosf_vec",
                                    &el_sys_tight_isosf_vec);
                t->SetBranchAddress("fwdel_pt", &fwdel_pt);
                t->SetBranchAddress("fwdel_eta", &fwdel_eta);
                t->SetBranchAddress("fwdel_phi", &fwdel_phi);
            }
            if (m_doRecoil) {
                t->SetBranchAddress("u_pt", &u_pt);
                t->SetBranchAddress("u_phi", &u_phi);
                t->SetBranchAddress("u_sumet", &u_sumet);
                t->SetBranchAddress("el_loose_u_ncones_removed",
                                    &el_loose_u_ncones_removed);
                t->SetBranchAddress("el_medium_u_ncones_removed",
                                    &el_medium_u_ncones_removed);
                t->SetBranchAddress("u_nPFO_charged", &u_nPFO_charged);
                t->SetBranchAddress("u_nPFO_neutral", &u_nPFO_neutral);
            }
            // all medium muons with pT > 5 GeV
            t->SetBranchAddress("incl_mu_pt", &incl_mu_pt);
            t->SetBranchAddress("incl_mu_ptloss", &incl_mu_ptloss);
            t->SetBranchAddress("incl_mu_idpt", &incl_mu_idpt);
            t->SetBranchAddress("incl_mu_eta", &incl_mu_eta);
            t->SetBranchAddress("incl_mu_phi", &incl_mu_phi);
            t->SetBranchAddress("incl_mu_d0sig", &incl_mu_d0sig);
            t->SetBranchAddress("incl_mu_d0", &incl_mu_d0);
            t->SetBranchAddress("incl_mu_delta_z0", &incl_mu_delta_z0);
            t->SetBranchAddress("incl_mu_delta_z0sinth",
                                &incl_mu_delta_z0sinth);

            t->SetBranchAddress("jet_pt", &jet_pt);
            t->SetBranchAddress("jet_eta", &jet_eta);
            t->SetBranchAddress("jet_phi", &jet_phi);

            if (m_isMC) {

                t->SetBranchAddress("tu_pt", &tu_pt);
                t->SetBranchAddress("tu_phi", &tu_phi);
                t->SetBranchAddress("tu_sumet", &tu_sumet);

                t->SetBranchAddress("tjet_pt", &tjet_pt);
                t->SetBranchAddress("tjet_eta", &tjet_eta);
                t->SetBranchAddress("tjet_phi", &tjet_phi);
                t->SetBranchAddress("tjet_e", &tjet_e);

                t->SetBranchAddress("tboson_pt", &tboson_pt);
                t->SetBranchAddress("tboson_eta", &tboson_eta);
                t->SetBranchAddress("tboson_phi", &tboson_phi);
                t->SetBranchAddress("tboson_e", &tboson_e);
                t->SetBranchAddress("tboson_pdgId", &tboson_pdgId);

                t->SetBranchAddress("tphoton_pt", &tphoton_pt);
                t->SetBranchAddress("tphoton_eta", &tphoton_eta);
                t->SetBranchAddress("tphoton_phi", &tphoton_phi);
                t->SetBranchAddress("tphoton_e", &tphoton_e);

                t->SetBranchAddress("tlep_dressed_pt", &tlep_dressed_pt);
                t->SetBranchAddress("tlep_dressed_eta", &tlep_dressed_eta);
                t->SetBranchAddress("tlep_dressed_phi", &tlep_dressed_phi);
                t->SetBranchAddress("tlep_dressed_e", &tlep_dressed_e);
                t->SetBranchAddress("tlep_dressed_pdgId", &tlep_dressed_pdgId);

                t->SetBranchAddress("tlep_bare_pt", &tlep_bare_pt);
                t->SetBranchAddress("tlep_bare_eta", &tlep_bare_eta);
                t->SetBranchAddress("tlep_bare_phi", &tlep_bare_phi);
                t->SetBranchAddress("tlep_bare_e", &tlep_bare_e);
                t->SetBranchAddress("tlep_bare_pdgId", &tlep_bare_pdgId);

                t->SetBranchAddress("tlep_born_pt", &tlep_born_pt);
                t->SetBranchAddress("tlep_born_eta", &tlep_born_eta);
                t->SetBranchAddress("tlep_born_phi", &tlep_born_phi);
                t->SetBranchAddress("tlep_born_e", &tlep_born_e);
                t->SetBranchAddress("tlep_born_pdgId", &tlep_born_pdgId);

                t->SetBranchAddress("tneutrino_pt", &tneutrino_pt);
                t->SetBranchAddress("tneutrino_eta", &tneutrino_eta);
                t->SetBranchAddress("tneutrino_phi", &tneutrino_phi);
                t->SetBranchAddress("tneutrino_e", &tneutrino_e);
                t->SetBranchAddress("tneutrino_pdgId", &tneutrino_pdgId);

                t->SetBranchAddress("tbornneutrino_pt", &tbornneutrino_pt);
                t->SetBranchAddress("tbornneutrino_eta", &tbornneutrino_eta);
                t->SetBranchAddress("tbornneutrino_phi", &tbornneutrino_phi);
                t->SetBranchAddress("tbornneutrino_e", &tbornneutrino_e);
                t->SetBranchAddress("tbornneutrino_pdgId",
                                    &tbornneutrino_pdgId);

                t->SetBranchAddress("tparton_pdgId1", &tparton_pdgId1);
                t->SetBranchAddress("tparton_pdgId2", &tparton_pdgId2);
                t->SetBranchAddress("tparton_x1", &tparton_x1);
                t->SetBranchAddress("tparton_x2", &tparton_x2);
                t->SetBranchAddress("tparton_q", &tparton_q);
                t->SetBranchAddress("tWZtop", &tWZtop);

            }  // isMC
        }
    }

   public:
    void initVec() {

        EventWeight = new std::map<std::string, float>();
        u_pt = new std::map<std::string, float>();
        u_phi = new std::map<std::string, float>();
        u_sumet = new std::map<std::string, float>();

        jet_pt = new std::vector<float>();
        jet_eta = new std::vector<float>();
        jet_phi = new std::vector<float>();

        mu_trkSummType = new std::vector<std::vector<int> >();
        mu_trkMuonSummType = new std::vector<std::vector<int> >();
        mu_pt = new std::vector<float>();
        mu_uncalib_pt = new std::vector<float>();
        mu_idpt = new std::vector<float>();
        mu_uncalib_idpt = new std::vector<float>();
        mu_uncalib_ideta = new std::vector<float>();
        mu_uncalib_idphi = new std::vector<float>();
        mu_mspt = new std::vector<float>();
        mu_uncalib_mspt = new std::vector<float>();
        mu_uncalib_mseta = new std::vector<float>();
        mu_uncalib_msphi = new std::vector<float>();
        // MB -- remove
        /* mu_resolCB = new std::vector<float>(); */
        /* mu_resolID = new std::vector<float>(); */
        /* mu_resolMS = new std::vector<float>(); */
        /* mu_scaleCB = new std::vector<float>(); */
        /* mu_scaleID = new std::vector<float>(); */
        /* mu_scaleMS = new std::vector<float>(); */
        /* mu_elossMS = new std::vector<float>(); */
        /* mu_weightID = new std::vector<float>(); */
        /* mu_weightMS = new std::vector<float>(); */
        mu_ptloss = new std::vector<float>();
        mu_eta = new std::vector<float>();
        mu_phi = new std::vector<float>();
        mu_charge = new std::vector<float>();
        mu_d0sig = new std::vector<float>();
        mu_d0 = new std::vector<float>();
        mu_delta_z0 = new std::vector<float>();
        mu_delta_z0sinth = new std::vector<float>();
        mu_id_d0 = new std::vector<float>();
        mu_id_z0 = new std::vector<float>();
        mu_id_phi = new std::vector<float>();
        mu_id_theta = new std::vector<float>();
        mu_id_qOverP = new std::vector<float>();
        mu_id_cov = new std::vector<std::vector<float> >();
        mu_id_delta_z0 = new std::vector<float>();
        mu_id_delta_z0sinth = new std::vector<float>();
        mu_ms_d0 = new std::vector<float>();
        mu_ms_z0 = new std::vector<float>();
        mu_ms_phi = new std::vector<float>();
        mu_ms_theta = new std::vector<float>();
        mu_ms_qOverP = new std::vector<float>();
        mu_ms_cov = new std::vector<std::vector<float> >();
        mu_ms_delta_z0 = new std::vector<float>();
        mu_ms_delta_z0sinth = new std::vector<float>();
        mu_isolation = new std::vector<std::map<std::string, float> >();
        mu_author = new std::vector<int>();
        mu_type = new std::vector<int>();
        mu_isTight = new std::vector<bool>();
        mu_medium_recosf = new std::vector<float>();
        mu_medium_recodataeff = new std::vector<float>();
        mu_tight_recosf = new std::vector<float>();
        mu_ttvasf = new std::vector<float>();
        mu_isosf = new std::vector<float>();
        mu_isodataeff = new std::vector<float>();
        mu_trigsf = new std::vector<float>();
        mu_trigmceff = new std::vector<float>();
        mu_trigMatch = new std::vector<bool>();
        mu_inrecoil = new std::vector<bool>();
        mu_UECorr_pt = new std::vector<float>();
        mu_UECorr_eta = new std::vector<float>();
        mu_UECorr_phi = new std::vector<float>();
        mu_UECorr_m = new std::vector<float>();
        mu_syspt_vec = new std::vector<std::map<std::string, float> >();
        mu_sysidpt_vec = new std::vector<std::map<std::string, float> >();
        mu_sys_medium_recodataeff_vec =
            new std::vector<std::map<std::string, float> >();
        mu_sys_medium_recosf_vec =
            new std::vector<std::map<std::string, float> >();
        mu_sys_tight_recosf_vec =
            new std::vector<std::map<std::string, float> >();
        mu_systtvasf_vec = new std::vector<std::map<std::string, float> >();
        mu_sysisosf_vec = new std::vector<std::map<std::string, float> >();
        mu_sysisodataeff_vec = new std::vector<std::map<std::string, float> >();
        mu_systrigsf_vec = new std::vector<std::map<std::string, float> >();
        mu_systrigmceff_vec = new std::vector<std::map<std::string, float> >();

        el_pt = new std::vector<float>();
        el_uncalib_pt = new std::vector<float>();
        // MB -- remove
        // el_resol = new std::vector<float>();
        el_eta = new std::vector<float>();
        el_phi = new std::vector<float>();
        el_qOverP = new std::vector<float>();
        el_charge = new std::vector<float>();
        el_d0sig = new std::vector<float>();
        el_d0 = new std::vector<float>();
        el_delta_z0 = new std::vector<float>();
        el_delta_z0sinth = new std::vector<float>();
        el_isolation = new std::vector<std::map<std::string, float> >();
        el_isTight = new std::vector<bool>();
        el_isMedium = new std::vector<bool>();
        el_recosf = new std::vector<float>();
        el_loose_idsf = new std::vector<float>();
        el_loose_isosf = new std::vector<float>();
        el_loose_trigsf = new std::vector<float>();
        el_loose_trigmceff = new std::vector<float>();
        el_medium_idsf = new std::vector<float>();
        el_medium_isosf = new std::vector<float>();
        el_medium_trigsf = new std::vector<float>();
        el_medium_trigmceff = new std::vector<float>();
        el_tight_trigsf = new std::vector<float>();
        el_tight_trigmceff = new std::vector<float>();
        el_tight_idsf = new std::vector<float>();
        el_tight_isosf = new std::vector<float>();
        el_trigMatch = new std::vector<bool>();
        el_inrecoil = new std::vector<bool>();
        el_UECorr_pt = new std::vector<float>();
        el_UECorr_eta = new std::vector<float>();
        el_UECorr_phi = new std::vector<float>();
        el_UECorr_m = new std::vector<float>();
        el_inrecoil_loose = new std::vector<bool>();
        el_inrecoil_medium = new std::vector<bool>();

        fwdel_pt = new std::vector<float>();
        fwdel_eta = new std::vector<float>();
        fwdel_phi = new std::vector<float>();

        el_syspt_vec = new std::vector<std::map<std::string, float> >();
        el_sysrecosf_vec = new std::vector<std::map<std::string, float> >();
        el_sys_loose_idsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_loose_isosf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_loose_trigsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_loose_trigmceff_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_medium_idsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_medium_isosf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_medium_trigsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_medium_trigmceff_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_tight_trigsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_tight_trigmceff_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_tight_idsf_vec =
            new std::vector<std::map<std::string, float> >();
        el_sys_tight_isosf_vec =
            new std::vector<std::map<std::string, float> >();

        incl_mu_pt = new std::vector<float>();
        incl_mu_idpt = new std::vector<float>();
        incl_mu_ptloss = new std::vector<float>();
        incl_mu_eta = new std::vector<float>();
        incl_mu_phi = new std::vector<float>();
        incl_mu_d0sig = new std::vector<float>();
        incl_mu_d0 = new std::vector<float>();
        incl_mu_delta_z0 = new std::vector<float>();
        incl_mu_delta_z0sinth = new std::vector<float>();

        if (m_isMC) {

            tu_pt = new std::map<std::string, float>();
            tu_phi = new std::map<std::string, float>();
            tu_sumet = new std::map<std::string, float>();

            tlep_dressed_pt = new std::vector<float>();
            tlep_dressed_eta = new std::vector<float>();
            tlep_dressed_phi = new std::vector<float>();
            tlep_dressed_e = new std::vector<float>();
            tlep_dressed_pdgId = new std::vector<int>();
            tlep_bare_pt = new std::vector<float>();
            tlep_bare_eta = new std::vector<float>();
            tlep_bare_phi = new std::vector<float>();
            tlep_bare_e = new std::vector<float>();
            tlep_bare_pdgId = new std::vector<int>();
            tlep_born_pt = new std::vector<float>();
            tlep_born_eta = new std::vector<float>();
            tlep_born_phi = new std::vector<float>();
            tlep_born_e = new std::vector<float>();
            tlep_born_pdgId = new std::vector<int>();
            tneutrino_pt = new std::vector<float>();
            tneutrino_eta = new std::vector<float>();
            tneutrino_phi = new std::vector<float>();
            tneutrino_e = new std::vector<float>();
            tneutrino_pdgId = new std::vector<int>();
            tbornneutrino_pt = new std::vector<float>();
            tbornneutrino_eta = new std::vector<float>();
            tbornneutrino_phi = new std::vector<float>();
            tbornneutrino_e = new std::vector<float>();
            tbornneutrino_pdgId = new std::vector<int>();
            tphoton_pt = new std::vector<float>();
            tphoton_eta = new std::vector<float>();
            tphoton_phi = new std::vector<float>();
            tphoton_e = new std::vector<float>();
            tjet_pt = new std::vector<float>();
            tjet_eta = new std::vector<float>();
            tjet_phi = new std::vector<float>();
            tjet_e = new std::vector<float>();
        }
    };

    void clearVec() {
        RunNumber = 0;
        EvtNumber = 0;
        vxp_z0 = -9999;
        npv = 0;
        nTracksPV = 0;
        nintime = 0;
        bcid = 0;
        lbn = 0;
        actual_mu = -1;
        nHadPart = 0;
        nHadChargedPart = 0;
        sumPtHadPart = 0;
        sumPtChargedPart = 0;
        passTrigger_el = false;
        passTrigger_mu = false;
        jet_pt->clear();
        jet_eta->clear();
        jet_phi->clear();
        mcChannelNumber = 0;
        EventWeight->clear();

        mu_trkSummType->clear();
        mu_trkMuonSummType->clear();
        mu_pt->clear();
        mu_uncalib_pt->clear();
        mu_idpt->clear();
        mu_uncalib_idpt->clear();
        mu_uncalib_ideta->clear();
        mu_uncalib_idphi->clear();
        mu_mspt->clear();
        mu_uncalib_mspt->clear();
        mu_uncalib_mseta->clear();
        mu_uncalib_msphi->clear();
        // MB -- remove
        /* mu_resolCB->clear(); */
        /* mu_resolID->clear(); */
        /* mu_resolMS->clear(); */
        /* mu_scaleCB->clear(); */
        /* mu_scaleID->clear(); */
        /* mu_scaleMS->clear(); */
        /* mu_elossMS->clear(); */
        /* mu_weightID->clear(); */
        /* mu_weightMS->clear(); */
        mu_ptloss->clear();
        mu_eta->clear();
        mu_phi->clear();
        mu_charge->clear();
        mu_d0sig->clear();
        mu_d0->clear();
        mu_delta_z0->clear();
        mu_delta_z0sinth->clear();
        mu_id_d0->clear();
        mu_id_z0->clear();
        mu_id_phi->clear();
        mu_id_theta->clear();
        mu_id_qOverP->clear();
        mu_id_cov->clear();
        mu_id_delta_z0->clear();
        mu_id_delta_z0sinth->clear();
        mu_ms_d0->clear();
        mu_ms_z0->clear();
        mu_ms_phi->clear();
        mu_ms_theta->clear();
        mu_ms_qOverP->clear();
        mu_ms_cov->clear();
        mu_ms_delta_z0->clear();
        mu_ms_delta_z0sinth->clear();
        mu_isolation->clear();
        mu_author->clear();
        mu_type->clear();
        mu_isTight->clear();
        mu_medium_recodataeff->clear();
        mu_medium_recosf->clear();
        mu_tight_recosf->clear();
        mu_ttvasf->clear();
        mu_isosf->clear();
        mu_isodataeff->clear();
        mu_trigsf->clear();
        mu_trigmceff->clear();
        mu_trigMatch->clear();
        mu_inrecoil->clear();
        mu_UECorr_pt->clear();
        mu_UECorr_eta->clear();
        mu_UECorr_phi->clear();
        mu_UECorr_m->clear();
        mu_syspt_vec->clear();
        mu_sysidpt_vec->clear();
        mu_sys_medium_recosf_vec->clear();
        mu_sys_medium_recodataeff_vec->clear();
        mu_sys_tight_recosf_vec->clear();
        mu_systtvasf_vec->clear();
        mu_sysisosf_vec->clear();
        mu_sysisodataeff_vec->clear();
        mu_systrigsf_vec->clear();
        mu_systrigmceff_vec->clear();

        el_pt->clear();
        el_uncalib_pt->clear();
        // MB -- remove
        /* el_resol->clear(); */
        el_eta->clear();
        el_phi->clear();
        el_qOverP->clear();
        el_charge->clear();
        el_d0sig->clear();
        el_d0->clear();
        el_delta_z0->clear();
        el_delta_z0sinth->clear();
        el_isolation->clear();
        el_isTight->clear();
        el_isMedium->clear();
        el_recosf->clear();
        el_loose_idsf->clear();
        el_loose_isosf->clear();
        el_loose_trigsf->clear();
        el_loose_trigmceff->clear();
        el_medium_idsf->clear();
        el_medium_isosf->clear();
        el_medium_trigsf->clear();
        el_medium_trigmceff->clear();
        el_tight_trigsf->clear();
        el_tight_trigmceff->clear();
        el_tight_idsf->clear();
        el_tight_isosf->clear();
        el_trigMatch->clear();
        el_inrecoil->clear();
        el_UECorr_pt->clear();
        el_UECorr_eta->clear();
        el_UECorr_phi->clear();
        el_UECorr_m->clear();
        el_inrecoil_loose->clear();
        el_inrecoil_medium->clear();
        fwdel_pt->clear();
        fwdel_eta->clear();
        fwdel_phi->clear();

        el_syspt_vec->clear();
        el_sysrecosf_vec->clear();
        el_sys_loose_idsf_vec->clear();
        el_sys_loose_isosf_vec->clear();
        el_sys_loose_trigsf_vec->clear();
        el_sys_loose_trigmceff_vec->clear();
        el_sys_medium_idsf_vec->clear();
        el_sys_medium_isosf_vec->clear();
        el_sys_medium_trigsf_vec->clear();
        el_sys_medium_trigmceff_vec->clear();
        el_sys_tight_trigsf_vec->clear();
        el_sys_tight_trigmceff_vec->clear();
        el_sys_tight_idsf_vec->clear();
        el_sys_tight_isosf_vec->clear();

        u_pt->clear();
        el_loose_u_ncones_removed = -1;
        el_medium_u_ncones_removed = -1;
        u_nPFO_charged = -1;
        u_nPFO_neutral = -1;
        u_phi->clear();
        u_sumet->clear();
        incl_mu_pt->clear();
        incl_mu_idpt->clear();
        incl_mu_ptloss->clear();
        incl_mu_eta->clear();
        incl_mu_phi->clear();
        incl_mu_d0sig->clear();
        incl_mu_d0->clear();
        incl_mu_delta_z0->clear();
        incl_mu_delta_z0sinth->clear();

        if (m_isMC) {

            tu_pt->clear();
            tu_phi->clear();
            tu_sumet->clear();

            tlep_dressed_pt->clear();
            tlep_dressed_eta->clear();
            tlep_dressed_phi->clear();
            tlep_dressed_e->clear();
            tlep_dressed_pdgId->clear();
            tlep_bare_pt->clear();
            tlep_bare_eta->clear();
            tlep_bare_phi->clear();
            tlep_bare_e->clear();
            tlep_bare_pdgId->clear();
            tlep_born_pt->clear();
            tlep_born_eta->clear();
            tlep_born_phi->clear();
            tlep_born_e->clear();
            tlep_born_pdgId->clear();
            tneutrino_pt->clear();
            tneutrino_eta->clear();
            tneutrino_phi->clear();
            tneutrino_e->clear();
            tneutrino_pdgId->clear();
            tbornneutrino_pt->clear();
            tbornneutrino_eta->clear();
            tbornneutrino_phi->clear();
            tbornneutrino_e->clear();
            tbornneutrino_pdgId->clear();
            tphoton_pt->clear();
            tphoton_eta->clear();
            tphoton_phi->clear();
            tphoton_e->clear();
            tjet_pt->clear();
            tjet_eta->clear();
            tjet_phi->clear();
            tjet_e->clear();
            tparton_pdgId1 = -9999;
            tparton_pdgId2 = -9999;
            tparton_x1 = -9999;
            tparton_x2 = -9999;
            tparton_q = -9999;
            tboson_pt = -9999;
            tboson_eta = -9999;
            tboson_phi = -9999;
            tboson_e = -9999;
            tboson_pdgId = -9999;
            tWZtop = false;
        }
    };

   public:
    TTree *getTree() { return t; };

    void initialise(bool isMC, TTree *tree = NULL) {
        m_isMC = isMC;
        initVec();
        clearVec();
        initialiseTree(tree);
    };

    void finaliseEvent() { clearVec(); };
};

#endif  // MINITREEMAKERCOMMON_H
