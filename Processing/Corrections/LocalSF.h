#ifndef LOCALSF_H
#define LOCALSF_H

#include <TFile.h>
#include <TH2.h>
#include <TH3.h>
#include <stdio.h>

#include <map>
#include <string>
#include <vector>

#include "EventLoop/ConfigTool.h"
#include "TLorentzVector.h"
#include "TRandom3.h"

class LocalSF {
   public:
    LocalSF(ConfigTool *config);
    virtual ~LocalSF();

    virtual void initialize(TString Name, TString sfFile, bool isel = true,
                            TString Type = "");
    virtual void execute();
    virtual void finalize();
    virtual void initialize_all();
    double GetElecSF(TLorentzVector *lep, std::string pfx);
    double GetElecMCEff(TLorentzVector *lep, std::string pfx);
    double GetMuonSF(TLorentzVector *lep, std::string pfx);
    double GetMuonMCEff(TLorentzVector *lep, std::string pfx);
    double GetSF(TLorentzVector *lep, std::string pfx, std::string type);
    double MatchAndGetZVetoSF(std::vector<TLorentzVector> reco_leps,
                              std::vector<TLorentzVector> truth_leps,
                              bool isel);
    double WCalculateEl(TLorentzVector *lep);
    double WCalculateEl_Extra_IsoUpar(double upar);
    double WCalculateMu(TLorentzVector *lep);
    double WCalculateMu_Extra_IsoUpar(double upar);
    double ZCalculateEl(TLorentzVector *lep1, TLorentzVector *lep2);
    double ZCalculateMu(TLorentzVector *lep1, TLorentzVector *lep2);
    double ZCalculateEl_Extra_IsoUpar(bool el1_isIsolated, bool el2_isIsolated,
                                      double upar1, double upar2, double dPhi,
                                      double dR);
    double ZCalculateMu_Extra_IsoUpar(bool mu1_isIsolated, bool mu2_isIsolated,
                                      double upar1, double upar2, double dPhi,
                                      double dR);
    void applyLocalSF(std::vector<TLorentzVector> *recoleps, double &weight,
                      bool isel);

    // for Syst Calculation
    double GetMuonSFSyst(TLorentzVector *lep, std::string pfx,
                         std::string syst);
    double WCalculateMuSyst(TLorentzVector *lep, std::string syst);
    double ZCalculateMuSyst(TLorentzVector *lep1, TLorentzVector *lep2,
                            std::string syst);

    std::vector<std::string> InitiaSysList(std::string ch, std::string pfx);
    int GetElecNBin(TLorentzVector *lep, std::string pfx);
    int GetElecSumNBins(std::string pfx);
    double GetElecSFSystDiff(TLorentzVector *lep, std::string pfx,
                             std::string syst);
    double GetElecSFSystUp(TLorentzVector *lep, std::string pfx,
                           std::string syst);
    double GetElecSFSystDown(TLorentzVector *lep, std::string pfx,
                             std::string syst);
    int GetMuonNBin(TLorentzVector *lep, std::string pfx);
    int GetMuonSumNBins(std::string pfx);
    double WCalculateElSystDiff(TLorentzVector *lep, std::string syst);
    double WCalculateElSystUp(TLorentzVector *lep, std::string syst);
    double WCalculateElSystDown(TLorentzVector *lep, std::string syst);
    double WCalculateMuSystDiff(TLorentzVector *lep, std::string syst);
    double WCalculateMuSystUp(TLorentzVector *lep, std::string syst);
    double WCalculateMuSystDown(TLorentzVector *lep, std::string syst);
    double ZCalculateElSystDiff(TLorentzVector *lep1, TLorentzVector *lep2,
                                std::string syst);
    double ZCalculateElSystUp(TLorentzVector *lep1, TLorentzVector *lep2,
                              std::string syst);
    double ZCalculateElSystDown(TLorentzVector *lep1, TLorentzVector *lep2,
                                std::string syst);
    double ZCalculateMuSystDiff(TLorentzVector *lep1, TLorentzVector *lep2,
                                std::string syst);
    double ZCalculateMuSystUp(TLorentzVector *lep1, TLorentzVector *lep2,
                              std::string syst);
    double ZCalculateMuSystDown(TLorentzVector *lep1, TLorentzVector *lep2,
                                std::string syst);

    void pickSFperiod();

   private:
    double WCalculateEl(double pt, double eta);
    TH2F *DefineMuonSystHist(TH2F *hsf, std::string pfx);
    std::vector<std::string> LoopMuonSyst(TH2F *hsys, std::string pfx,
                                          bool do_uncorr = false);
    std::vector<std::string> LoopElecSyst(std::map<std::string, TH2F *> *hsys,
                                          std::string type, std::string pfx,
                                          bool do_uncorr = false);
    std::vector<std::string> LoopElecUncorrSyst(TH2F *hsys, std::string pfx);
    double ZCalculateEl(double pt1, double eta1, double pt2, double eta2);
    double CalculateMuVetoSF(TLorentzVector *lep);
    double CalculateElVetoSF(TLorentzVector *lep);
    double toMuTrigPhi(double eta, double phi);
    double GetMuonPtDepSys(TLorentzVector *lep, std::string updown);
    std::vector<TFile *> sffiles;
    std::map<std::string, std::map<std::string, TH2F *> *> elSystHists,
        elSystHistsRemap;  // Full Hists List for elec Official Full model
    std::string syspfx_elreco = "ElRecoSys";
    std::string syspfx_elid = "ElIDSys";
    std::string syspfx_eliso = "ElIsoSys";
    std::string syspfx_eltrig = "ElTrigSys";
    TH2F *elreco_sf = NULL, *elreco_mceff = NULL, *elid_sf = NULL,
         *elid_mceff = NULL, *eliso_sf = NULL, *eliso_mceff = NULL,
         *eltrig_sf = NULL, *eltrig_mceff = NULL;  // histo for truth sfs
    TH1F *elisoextra_sf = NULL, *muisoextra_sf = NULL;
    bool elreco_sf_issmooth = false, elid_sf_issmooth = false,
         eliso_sf_issmooth = false, eltrig_sf_issmooth = false;
    TH2F *elreco_sfsys = NULL, *elid_sfsys = NULL, *eliso_sfsys = NULL,
         *eltrig_sfsys = NULL;  // histo for truth sfs
    TH2F *elreco_sfuncorrsys = NULL, *elid_sfuncorrsys = NULL,
         *eliso_sfuncorrsys = NULL, *eltrig_sfuncorrsys = NULL;
    TH2F *muiso_mceff = NULL, *muiso_sf = NULL, *muttva_sf = NULL,
         *muttva_mceff = NULL;  // histo for truth sfs
    TH2F *muiso_sfsys = NULL, *muttva_sfsys = NULL, *mutrig_sfsys = NULL,
         *mutrig_sfsys_etaphi_barrel = NULL,
         *mutrig_sfsys_etaphi_endcap = NULL;  // histo for truth sfs
    TH2F *mutrig_sf = NULL, *mutrig_mceff = NULL;
    TH2F *mutrig_sf_etaphi_barrel = NULL, *mutrig_mceff_etaphi_barrel = NULL;
    TH2F *mutrig_sf_etaphi_endcap = NULL, *mutrig_mceff_etaphi_endcap = NULL;
    // TH3F *mureco_mceff = NULL;
    TH2F *mureco_mceff = NULL, *mureco_sf = NULL, *mureco_sfsys = NULL;
    bool mutrig_sf_issmooth = false, muiso_sf_issmooth = false;
    const double smooth_sf_minpt = 15e3;

    std::map<std::string, TH2F *> mu_recosf_vars;
    TH1F *h_mu_ptdep;
    TH1F *h_mu_flatness_up;
    TH1F *h_mu_flatness_dn;

    TH2F *mureco_mceff_v[2] = {NULL, NULL}, *mureco_sf_v[2] = {NULL, NULL},
         *mureco_sfsys_v[2] = {NULL, NULL};
    std::map<std::string, TH2F *> mu_recosf_vars_v[2];
    TH1F *h_mu_ptdep_v[2];
    TH1F *h_mu_flatness_up_v[2];
    TH1F *h_mu_flatness_dn_v[2];

    std::vector<string> mu_recosf_vars_names = {"QCDTEMPLATE_1DN",
                                                "BKGFRACTION_1DN",
                                                "LUMIUNCERT_1DN",
                                                "MCXSEC_1DN",
                                                "SUPRESSIONSCALE_1DN",
                                                "QCDTEMPLATE_1UP",
                                                "BKGFRACTION_1UP",
                                                "LUMIUNCERT_1UP",
                                                "MCXSEC_1UP",
                                                "SUPRESSIONSCALE_1UP",
                                                "MATCHING_SYM_1UP",
                                                "TRUTH_SYM_1UP",
                                                "MATCHING_SYM_1DN",
                                                "TRUTH_SYM_1DN",
                                                "HIGHTOLOWEXTRAPOLATION_1UP",
                                                "HIGHTOLOWEXTRAPOLATION_1DN"};
    std::vector<std::string> mu_recosf_ptsys_hists = {
        "PtDep_sys", "PtFlatness_1DN", "PtFlatness_1UP"};

    std::vector<string> mu_trigsf_vars_names = {"iso_loose", "dPhi", "noIP",
                                                "iso_tight", "mlltight"};
    std::map<std::string, TH2F *> mu_trigsf_vars;

    std::vector<string> mu_isosf_vars_names = {
        "etaUp",     "etaDown",     "massUp",     "massDown", "tpdRUp",
        "tpdRDown",  "isoBkgUp",    "isoBkgDown", "probeQUp", "probeQDown",
        "tagIsolUp", "tagIsolDown", "dRmujUp",    "dRmujDown"};
    std::map<std::string, TH2F *> mu_isosf_vars;

    std::vector<string> mu_ttvasf_vars_names{
        "QCDTEMPLATE_1DN",    "LUMIUNCERT_1DN",      "BKGFRACTION_1DN",
        "MCXSEC_1DN",         "SUPRESSIONSCALE_1DN", "QCDTEMPLATE_1UP",
        "LUMIUNCERT_1UP",     "BKGFRACTION_1UP",     "MCXSEC_1UP",
        "SUPRESSIONSCALE_1UP"};
    std::map<std::string, TH2F *> mu_ttvasf_vars;

    std::vector<std::string> muonsf_usr_dosys;
    std::vector<std::string> elecsf_usr_dosys;

    std::string m_calibPath;
    std::string m_calibTag;

    ConfigTool *m_config;

    bool mutrig_doEtaPhi = false;
    void getMuonRecoHists(TString Name, TFile *sffile, int index);
    bool doMergedMuonRecoMaps = false;
    TRandom3 *r;
};

#endif  //> !LOCALSF_H
