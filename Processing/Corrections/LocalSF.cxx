// LocalSF includes
#ifndef LOCALSF_CXX
#define LOCALSF_CXX

#include "LocalSF.h"

#include <cmath>
#include <iostream>
#include <vector>

#include "TClass.h"
#include "TDirectory.h"
#include "TKey.h"
#include "TMath.h"
#include "TString.h"

LocalSF::LocalSF(ConfigTool *config) {
    m_config = config;

    // retrieve from config which systs we want to do
    elecsf_usr_dosys = m_config->getStringParamVec(
        "ELECSF_USR_DOSYS");  //{"reco", "id", "iso", "trig"};
    muonsf_usr_dosys = m_config->getStringParamVec(
        "MUONSF_USR_DOSYS");  //{"reco", "iso", "trig", "ttva"};

    mutrig_doEtaPhi = m_config->getIntParam("MUONSF_USR_TRIG_DOETAPHI", 0);

    r = new TRandom3();
}

LocalSF::~LocalSF() {}

void LocalSF::initialize(TString Name, TString sfFile, bool isel,
                         TString Type) {

    TFile *sffile = TFile::Open(sfFile);

    sffiles.push_back(sffile);
    if (sffile == NULL) {
        std::cout << "no sf file " << sfFile << " found ! " << std::endl;
        exit(10);
    }

    if (isel) {
        TIter nextkey(sffile->GetListOfKeys());
        TKey *key;
        std::map<std::string, TH2F *> *_mapSysts =
            new std::map<std::string, TH2F *>();
        while ((key = (TKey *)nextkey())) {
            TObject *obj = key->ReadObj();
            if (!(obj->IsA()->InheritsFrom(TDirectory::Class())) ||
                obj->GetName() != Name)
                continue;  // only load TH2
            TDirectoryFile *dir = (TDirectoryFile *)sffile->Get(obj->GetName());
            TIter m_nextkey(dir->GetListOfKeys());
            TKey *m_key;
            while ((m_key = (TKey *)m_nextkey())) {
                TString keyname = m_key->GetName();
                if (Type.Contains("id")) {
                    if (keyname.Contains("sf")) {
                        std::cout << "Loading user elec id sf: " + keyname
                                  << std::endl;
                        elid_sf = (TH2F *)dir->Get(keyname);  // store SF Hist
                    }
                    if (keyname.Contains("eff"))
                        elid_mceff = (TH2F *)dir->Get(keyname);
                    if (keyname.Contains("_corr") ||
                        (keyname.Contains("_smoothvar") &&
                         elid_sf_issmooth) ||  // smoothing variations (treated
                                               // like "corr"
                                               // systs)
                        (keyname.Contains("_uncorr") &&
                         !elid_sf_issmooth)) {  // Store Full Model Hists
                        TH2F *_tempHist = (TH2F *)dir->Get(keyname);
                        if (_tempHist->Integral() == 0)
                            continue;
                        (*_mapSysts)[keyname.Data()] = _tempHist;
                        if (keyname.Contains("_uncorr"))
                            elid_sfuncorrsys =
                                _tempHist;  // uncorr is hardcoded for speed
                    }
                }
                if (Type.Contains("iso")) {
                    if (keyname.Contains("sf")) {
                        std::cout << "Loading user elec iso sf: " + keyname
                                  << std::endl;
                        eliso_sf = (TH2F *)dir->Get(keyname);  // store SF Hist
                    }
                    if (keyname.Contains("eff"))
                        eliso_mceff = (TH2F *)dir->Get(keyname);
                    if (keyname.Contains("_corr") ||
                        (keyname.Contains("_smoothvar") &&
                         eliso_sf_issmooth) ||  // smoothing variations
                        (keyname.Contains("_uncorr") &&
                         !eliso_sf_issmooth)) {  // Store Full Model Hists
                        TH2F *_tempHist = (TH2F *)dir->Get(keyname);
                        if (_tempHist->Integral() == 0)
                            continue;
                        (*_mapSysts)[keyname.Data()] = _tempHist;
                        if (keyname.Contains("_uncorr"))
                            eliso_sfuncorrsys =
                                _tempHist;  // uncorr is hardcoded for speed
                    }
                }
                if (Type.Contains("trig")) {
                    if (keyname.Contains("sf")) {
                        std::cout << "Loading user elec trig sf: " + keyname
                                  << std::endl;
                        eltrig_sf = (TH2F *)dir->Get(keyname);  // store SF Hist
                    }
                    if (keyname.Contains("eff"))
                        eltrig_mceff = (TH2F *)dir->Get(keyname);
                    if (keyname.Contains("_corr") ||
                        (keyname.Contains("_smoothvar") &&
                         eltrig_sf_issmooth) ||  // smoothing variations
                        (keyname.Contains("_uncorr") &&
                         !eltrig_sf_issmooth)) {  // Store Full Model Hists
                        TH2F *_tempHist = (TH2F *)dir->Get(keyname);
                        if (_tempHist->Integral() == 0)
                            continue;
                        (*_mapSysts)[keyname.Data()] = _tempHist;
                        if (keyname.Contains("_uncorr"))
                            eltrig_sfuncorrsys =
                                _tempHist;  // uncorr is hardcoded for speed
                    }
                }
                if (Type.Contains("reco")) {
                    if (keyname.Contains("sf")) {
                        std::cout << "Loading user elec reco sf: " + keyname
                                  << std::endl;
                        elreco_sf = (TH2F *)dir->Get(keyname);  // store SF Hist
                    }
                    if (keyname.Contains("eff"))
                        elreco_mceff = (TH2F *)dir->Get(keyname);
                    if (keyname.Contains("_corr") ||
                        (keyname.Contains("_smoothvar") &&
                         elreco_sf_issmooth) ||  // smoothing variations
                        (keyname.Contains("_uncorr") &&
                         !elreco_sf_issmooth)) {  // Store Full Model Hists
                        TH2F *_tempHist = (TH2F *)dir->Get(keyname);
                        if (_tempHist->Integral() == 0)
                            continue;
                        (*_mapSysts)[keyname.Data()] = _tempHist;
                        if (keyname.Contains("_uncorr"))
                            elreco_sfuncorrsys =
                                _tempHist;  // uncorr is hardcoded for speed
                    }
                }
            }
        }
        elSystHists.insert(make_pair(Type.Data(), _mapSysts));
    }

    // muons
    if (!isel) {

        if (Name.Contains("Reco")) {

            if (Name.Contains("2017") && Name.Contains("2018")) {
                TString name_2017 = Name;
                TString name_2018 = Name;
                name_2017.ReplaceAll("2018", "");
                name_2018.ReplaceAll("2017", "");
                getMuonRecoHists(name_2017, sffile, 0);
                getMuonRecoHists(name_2018, sffile, 1);

                doMergedMuonRecoMaps = true;
            } else {
                getMuonRecoHists(Name, sffile, 0);
            }

            // default
            mureco_mceff = mureco_mceff_v[0];
            mureco_sf = mureco_sf_v[0];
            mureco_sfsys = mureco_sfsys_v[0];
            mu_recosf_vars = mu_recosf_vars_v[0];
            h_mu_ptdep = h_mu_ptdep_v[0];
            h_mu_flatness_up = h_mu_flatness_up_v[0];
            h_mu_flatness_dn = h_mu_flatness_dn_v[0];
        }

        if (Name.Contains("Iso")) {
            std::cout << "Loading user mu iso sf: " << Name << std::endl;
            muiso_sf = (TH2F *)sffile->Get(Name + "_PtEta_All_nom");

            // this is the stat variation on the SF
            muiso_sfsys = DefineMuonSystHist(muiso_sf, "iso");

            // check whether we want to do systematics for and then define stat
            // variation histogram and load other variated histograms from SF
            // file
            if (std::find(muonsf_usr_dosys.begin(), muonsf_usr_dosys.end(),
                          "iso") != muonsf_usr_dosys.end()) {
                for (auto sys : mu_isosf_vars_names) {
                    std::cout << ("MuIsoSys_corr_" + sys) << "    "
                              << ("Iso_SF_sys_" + sys) << std::endl;
                    std::cout << "getting this: ...   "
                              << (Name + "_PtEta_All_" + sys) << std::endl;
                    string hm_sys = sys;
                    if (hm_sys.find("Up") != std::string::npos)
                        hm_sys.replace(hm_sys.find("Up"), 2, "_up");
                    if (hm_sys.find("Down") != std::string::npos)
                        hm_sys.replace(hm_sys.find("Down"), 4, "_down");

                    if (hm_sys.find("smoothvar") != std::string::npos) {
                        mu_isosf_vars["MuIsoSys_" + hm_sys] =
                            (TH2F *)sffile->Get((Name + "_PtEta_All_" + sys));
                    } else {
                        mu_isosf_vars["MuIsoSys_corr_" + hm_sys] =
                            (TH2F *)sffile->Get((Name + "_PtEta_All_" + sys));
                    }
                }
                // Load smoothed Iso SFs variations
                // get  iso systs with '_smoothvar_' in name -- used for
                // smoothed SFs
                if (muiso_sf_issmooth) {
                    for (auto *k : *sffile->GetListOfKeys()) {
                        TString basename = Name + "_PtEta_All_smoothvar_";
                        string fullname = k->GetName();
                        if (fullname.find(basename) != std::string::npos) {
                            // Name without 'Name+"_PtEta_All_corr_"', e.g.,
                            // 'EtaBin7_var3'
                            string sysname = fullname.substr(basename.Length());
                            // The systematic names in this vector don't match
                            // they key names
                            // in the map holding systematic histograms
                            // The part MuIsoSys_ will be added later (as
                            // is the case for
                            // other mu iso variations)
                            mu_isosf_vars_names.push_back("smoothvar_" +
                                                          sysname + "_up");
                            mu_isosf_vars_names.push_back("smoothvar_" +
                                                          sysname + "_down");
                            string upsys =
                                "MuIsoSys_smoothvar_" + sysname + "_up";
                            string downsys =
                                "MuIsoSys_smoothvar_" + sysname + "_down";

                            // The 'smoothvar' Histograms are defined as
                            // difference to
                            // nominal, as is the case in the electron channel
                            // Add nominal here and create up and down
                            // variations using the
                            // same covention as muon systematics
                            TH2F *hup = (TH2F *)sffile->Get(fullname.c_str())
                                            ->Clone(upsys.c_str());
                            hup->Add(muiso_sf);
                            mu_isosf_vars[upsys] = hup;
                            TH2F *hdown = (TH2F *)sffile->Get(fullname.c_str())
                                              ->Clone(downsys.c_str());
                            hdown->Scale(-1.);
                            hdown->Add(muiso_sf);
                            mu_isosf_vars[downsys] = hdown;
                        }
                    }
                }
                // End loading smoothed SFs variations
            }
            TString mceffname = Name.Replace(4, 2, "MCEff") + "_PtEta_All";
            muiso_mceff = (TH2F *)sffile->Get(mceffname);
        }

        if (Name.Contains("Trig")) {
            std::cout << "Loading user mu trig sf: " << Name << std::endl;
            if (!mutrig_doEtaPhi) {
                mutrig_sf = (TH2F *)sffile->Get(Name + "_PtEta_All");
                // this is the stat variation on the SF
                mutrig_sfsys = DefineMuonSystHist(mutrig_sf, "trig");
            }

            if (mutrig_doEtaPhi) {
                mutrig_sf_etaphi_barrel =
                    (TH2F *)sffile->Get(Name + "_EtaPhi_Barrel_coarse_All");
                mutrig_sf_etaphi_endcap =
                    (TH2F *)sffile->Get(Name + "_EtaPhi_Endcap_coarse_All");

                mutrig_sfsys_etaphi_barrel =
                    DefineMuonSystHist(mutrig_sf_etaphi_barrel, "trig_barrel");
                mutrig_sfsys_etaphi_endcap =
                    DefineMuonSystHist(mutrig_sf_etaphi_endcap, "trig_endcap");

                // just to make sure this histogram is not NULL because other
                // parts of
                // the code check for it... not so clean but easy
                // the function that retrieves the SF picks up the proper
                // histogram...
                mutrig_sf = mutrig_sf_etaphi_barrel;
                mutrig_sfsys = mutrig_sfsys_etaphi_barrel;
            }

            // check whether we want to do systematics for and then define stat
            // variation histogram and load other variated histograms from SF
            // file
            if (std::find(muonsf_usr_dosys.begin(), muonsf_usr_dosys.end(),
                          "trig") != muonsf_usr_dosys.end()) {
                for (auto sys : mu_trigsf_vars_names) {
                    if (!mutrig_doEtaPhi) {
                        // std::cout << ("MuTrigSys_corr_"+sys) << "    " <<
                        // ("Trig_SF_sys_PtEta_"+sys) << std::endl;
                        mu_trigsf_vars["MuTrigSys_PtEta_corr_" + sys + "_avg"] =
                            (TH2F *)sffile->Get(
                                ("Trig_SF_sys_PtEta_" + sys).c_str());
                    }
                    if (mutrig_doEtaPhi) {
                        // std::cout << ("MuTrigSys_EtaPhi_Barrel_corr_"+sys) <<
                        // "    " <<
                        // ("Trig_SF_sys_EtaPhi_Barrel_coarse_"+sys) <<
                        // std::endl;
                        mu_trigsf_vars["MuTrigSys_EtaPhi_Barrel_corr_" + sys +
                                       "_avg"] =
                            (TH2F *)sffile->Get(
                                ("Trig_SF_sys_EtaPhi_Barrel_coarse_" + sys)
                                    .c_str());
                        mu_trigsf_vars["MuTrigSys_EtaPhi_Endcap_corr_" + sys +
                                       "_avg"] =
                            (TH2F *)sffile->Get(
                                ("Trig_SF_sys_EtaPhi_Endcap_coarse_" + sys)
                                    .c_str());
                    }
                }
            }
            // Load smoothed Trig SFs variations
            // In principle the same as for Iso and could be handled by common
            // function.
            // However, magic names slightly different here
            if (mutrig_sf_issmooth) {
                for (auto *k : *sffile->GetListOfKeys()) {
                    TString basename = Name + "_PtEta_All_smoothvar_";
                    string fullname = k->GetName();
                    if (fullname.find(basename) != std::string::npos) {
                        // Name without 'Name+"_PtEta_All_smoothvar_"', e.g.,
                        // 'EtaBin7_var3'
                        string sysname = fullname.substr(basename.Length());
                        mu_trigsf_vars_names.push_back("smoothvar_" + sysname +
                                                       "_up");
                        mu_trigsf_vars_names.push_back("smoothvar_" + sysname +
                                                       "_down");
                        string upsys =
                            "MuTrigSys_PtEta_smoothvar_" + sysname + "_up";
                        string downsys =
                            "MuTrigSys_PtEta_smoothvar_" + sysname + "_down";
                        // The '*_smoothvar_*' Histograms are defined as
                        // difference to
                        // nominal, as is the case in the electron channel
                        // Add nominal here and create up and down variations
                        // using the same
                        // covention as muon systematics
                        TH2F *hup = (TH2F *)sffile->Get(fullname.c_str())
                                        ->Clone(upsys.c_str());
                        hup->Add(mutrig_sf);
                        mu_trigsf_vars[upsys] = hup;
                        TH2F *hdown = (TH2F *)sffile->Get(fullname.c_str())
                                          ->Clone(downsys.c_str());
                        hdown->Scale(-1.);
                        hdown->Add(mutrig_sf);
                        mu_trigsf_vars[downsys] = hdown;
                    }
                }
            }
            // End loading smoothed SFs variations

            if (!mutrig_doEtaPhi) {
                TString mceffname = Name.Replace(5, 2, "MCEff") + "_PtEta_All";
                mutrig_mceff = (TH2F *)sffile->Get(mceffname);
            }
            if (mutrig_doEtaPhi) {
                TString mceffname = Name.Replace(5, 2, "MCEff");
                mutrig_mceff_etaphi_barrel = (TH2F *)sffile->Get(
                    mceffname + "_EtaPhi_Barrel_coarse_All");
                mutrig_mceff_etaphi_endcap = (TH2F *)sffile->Get(
                    mceffname + "_EtaPhi_Endcap_coarse_All");

                // just to make sure this histogram is not NULL because other
                // parts of
                // the code check for it... not so clean but easy
                // the function that retrieves the efficiency picks up the
                // proper
                // histogram...
                mutrig_mceff = mutrig_mceff_etaphi_endcap;
            }
        }

        if (Name.Contains("TTVA")) {
            std::cout << "Loading user mu TTVA sf: " << Name << std::endl;
            TString muttvaname = Name.Replace(0, 5, "");

            // SF_2017_N SF_2017_M SF_2018
            muttva_sf = (TH2F *)sffile->Get(muttvaname);

            TString _tmp = muttvaname;
            TString muttvamceffname = _tmp.Replace(0, 2, "MC_Eff");
            std::cout << "Getting TTVA MC eff map: " << muttvamceffname
                      << std::endl;
            muttva_mceff = (TH2F *)sffile->Get(muttvamceffname);

            muttva_sfsys = DefineMuonSystHist(muttva_sf, "ttva");

            if (std::find(muonsf_usr_dosys.begin(), muonsf_usr_dosys.end(),
                          "ttva") != muonsf_usr_dosys.end()) {
                // SF_$sys_1DN_2017_N  SF_2017_N
                // SF_$sys_1UP_2017_N
                for (auto sys : mu_ttvasf_vars_names) {

                    string hm_sys = sys;
                    if (hm_sys.find("1UP") != std::string::npos)
                        hm_sys.replace(hm_sys.find("1UP"), 3, "up");
                    if (hm_sys.find("1DN") != std::string::npos)
                        hm_sys.replace(hm_sys.find("1DN"), 3, "down");

                    TString _tmp_sys = muttvaname;
                    mu_ttvasf_vars["MuTTVASys_corr_" + hm_sys] =
                        (TH2F *)sffile->Get(
                            (_tmp_sys.Insert(3, (sys + "_").c_str())));
                    std::cout << "Loading mu TTVA sys hist:  " << _tmp_sys
                              << std::endl;
                }
            }
        }
    }
    return;
}

void LocalSF::initialize_all() {

    m_calibPath = m_config->getStringParam(
        "CALIBCORRPATH",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/");
    m_calibTag = m_config->getStringParam("CALIBCORRTAG", "2018_v00/");
    elreco_sf_issmooth = m_config->getBoolParam("ELECSF_USR_RECO_SMOOTHED");
    eliso_sf_issmooth = m_config->getBoolParam("ELECSF_USR_ISO_SMOOTHED");
    elid_sf_issmooth = m_config->getBoolParam("ELECSF_USR_ID_SMOOTHED");
    eltrig_sf_issmooth = m_config->getBoolParam("ELECSF_USR_TRIG_SMOOTHED");
    muiso_sf_issmooth = m_config->getBoolParam("MUONSF_USR_ISO_SMOOTHED");
    mutrig_sf_issmooth = m_config->getBoolParam("MUONSF_USR_TRIG_SMOOTHED");

    if (mutrig_doEtaPhi && mutrig_sf_issmooth) {
        std::cerr << "Smoothing of eta phi SFs not implemented" << std::endl;
    }
    if (m_config->getBoolParam("MUONSF_USR_RECO_SMOOTHED") or
        m_config->getBoolParam("MUONSF_USR_TTVA_SMOOTHED")) {
        std::cerr << "Smoothing of muon reco or ttva SF not implemented"
                  << std::endl;
    }
    // ttva and reco SF not as a function of pt(?), so smoothing makes little
    // sense
    // if they should be smoothed in the future, it needs to be implemented
    // below
    // (in particular in 'initialize')

    std::string correctionFile;
    correctionFile = m_config->getStringParam("ELECSF_USR_RECO", "");
    if (correctionFile != "") {
        std::cout << std::endl
                  << " - Reco :    "
                  << m_calibPath + m_calibTag + correctionFile << std::endl;
        initialize(m_config->getStringParam("ELECSF_USR_RECO_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 1, "reco");
    }

    correctionFile = m_config->getStringParam("ELECSF_USR_ISO", "");
    if (correctionFile != "") {
        std::cout << std::endl
                  << " - Iso :     "
                  << m_calibPath + m_calibTag + correctionFile << std::endl;
        initialize(m_config->getStringParam("ELECSF_USR_ISO_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 1, "iso");
    }

    correctionFile = m_config->getStringParam("ELECSF_USR_ISO_EXTRAUPAR", "");
    if (correctionFile != "") {
        cout << endl
             << " - Iso Extra Upar : "
             << m_calibPath + m_calibTag + correctionFile << endl;
        TFile *sffile =
            TFile::Open(TString(m_calibPath + m_calibTag + correctionFile));
        sffiles.push_back(sffile);
        if (sffile == NULL) {
            std::cout << "no correction file " << correctionFile << " found ! "
                      << std::endl;
            exit(10);
        }

        TString cfile = m_config->getStringParam("ELECSF_USR_ISO_EXTRAUPAR_WP");
        elisoextra_sf = (TH1F *)sffile->Get(cfile);
        if (elisoextra_sf == NULL) {
            std::cout << "no correction file " << cfile << " found ! "
                      << std::endl;
            exit(10);
        }
    }

    correctionFile = m_config->getStringParam("ELECSF_USR_ID", "");
    if (correctionFile != "") {
        std::cout << std::endl
                  << " - ID :      "
                  << m_calibPath + m_calibTag + correctionFile << std::endl;
        initialize(m_config->getStringParam("ELECSF_USR_ID_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 1, "id");
    }

    correctionFile = m_config->getStringParam("ELECSF_USR_TRIG", "");
    if (correctionFile != "") {
        std::cout << std::endl
                  << " - Trigger : "
                  << m_calibPath + m_calibTag + correctionFile << std::endl;
        initialize(m_config->getStringParam("ELECSF_USR_TRIG_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 1, "trig");
    }

    correctionFile = m_config->getStringParam("MUONSF_USR_RECO", "");
    if (correctionFile != "") {
        cout << endl
             << " - Reco :    " << m_calibPath + m_calibTag + correctionFile
             << endl;
        initialize(m_config->getStringParam("MUONSF_USR_RECO_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 0);
    }

    correctionFile = m_config->getStringParam("MUONSF_USR_ISO", "");
    if (correctionFile != "") {
        cout << endl
             << " - Iso :     " << m_calibPath + m_calibTag + correctionFile
             << endl;
        initialize(m_config->getStringParam("MUONSF_USR_ISO_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 0);
    }

    correctionFile = m_config->getStringParam("MUONSF_USR_ISO_EXTRAUPAR", "");
    if (correctionFile != "") {
        cout << endl
             << " - Iso Extra Upar : "
             << m_calibPath + m_calibTag + correctionFile << endl;
        TFile *sffile =
            TFile::Open(TString(m_calibPath + m_calibTag + correctionFile));
        sffiles.push_back(sffile);
        if (sffile == NULL) {
            std::cout << "no correction file " << correctionFile << " found ! "
                      << std::endl;
            exit(10);
        }

        TString cfile = m_config->getStringParam("MUONSF_USR_ISO_EXTRAUPAR_WP");
        muisoextra_sf = (TH1F *)sffile->Get(cfile);
    }

    correctionFile = m_config->getStringParam("MUONSF_USR_TRIG", "");
    if (correctionFile != "") {
        cout << endl
             << " - Trigger : " << m_calibPath + m_calibTag + correctionFile
             << endl;
        initialize(m_config->getStringParam("MUONSF_USR_TRIG_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 0);
    }

    correctionFile = m_config->getStringParam("MUONSF_USR_TTVA", "");
    if (correctionFile != "") {
        cout << endl
             << " - TTVA : " << m_calibPath + m_calibTag + correctionFile
             << endl;
        initialize(m_config->getStringParam("MUONSF_USR_TTVA_WP", ""),
                   m_calibPath + m_calibTag + correctionFile, 0);
    }
}

TH2F *LocalSF::DefineMuonSystHist(TH2F *hsf, std::string pfx) {
    TH2F *_hsys = (TH2F *)hsf->Clone(("musys" + pfx).c_str());
    for (int i = 0; i < hsf->GetNcells(); i++)
        _hsys->SetBinContent(i, hsf->GetBinError(i));
    return _hsys;
}

void LocalSF::execute() {}

void LocalSF::applyLocalSF(std::vector<TLorentzVector> *recoleps,
                           double &weight, bool isel) {
    if (recoleps->size() == 1) {
        if (isel)
            weight *= WCalculateEl(&recoleps->at(0));
        if (!isel)
            weight *= WCalculateMu(&recoleps->at(0));
    } else {
        if (isel)
            weight *= ZCalculateEl(&recoleps->at(0), &recoleps->at(1));
        if (!isel)
            weight *= ZCalculateMu(&recoleps->at(0), &recoleps->at(1));
    }
    return;
}

double LocalSF::GetElecSF(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    double temp = 1.;
    double pt = lep->Pt();
    double eta = lep->Eta();

    // smoothing fit only down to 15 GeV
    bool any_issmooth = eltrig_sf_issmooth || eliso_sf_issmooth ||
                        elreco_sf_issmooth || elid_sf_issmooth;
    if (any_issmooth && pt < smooth_sf_minpt) {
        pt = smooth_sf_minpt + 1e-3;
        // some grace, we seem to have a few events just below the threshold
        // these should be ultimately irrelevant anyway
        if (pt < smooth_sf_minpt * 0.95) {
            std::cerr << "Smoothed el SF do not support pt < "
                      << smooth_sf_minpt / 1e3 << " GeV" << std::endl;
            std::cerr << "pT is " << lep->Pt() << std::endl;
        }
    }

    if (tpfx.Contains("reco") && elreco_sf) {
        temp = elreco_sf->GetBinContent(elreco_sf->FindBin(pt, eta));
    }
    if (tpfx.Contains("id") && elid_sf) {
        temp = elid_sf->GetBinContent(elid_sf->FindBin(pt, eta));
    }
    if (tpfx.Contains("iso") && eliso_sf) {
        temp = eliso_sf->GetBinContent(eliso_sf->FindBin(pt, eta));
    }
    if (tpfx.Contains("trig") && eltrig_sf) {  // !tpfx.Contains("eff"))
        temp = eltrig_sf->GetBinContent(eltrig_sf->FindBin(pt, eta));
    }
    // if(tpfx.Contains("trigmceff"))
    // return eltrig_mceff->GetBinContent(eltrig_mceff->FindBin(lep->Pt(),
    // lep->Eta()));
    if (temp != 0.)
        return temp;
    else
        return 1.;
}

double LocalSF::GetMuonSF(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    double temp = 1.;
    if (tpfx.Contains("reco") && mureco_sf != NULL) {
        temp = mureco_sf->GetBinContent(
            mureco_sf->FindBin(lep->Eta(), lep->Phi()));

        // HIGH MU TO LOW MU EXTRAPOLATION CORRECTION
        temp += 0.0007;
    }
    if (tpfx.Contains("iso") && muiso_sf) {
        temp = muiso_sf->GetBinContent(
            muiso_sf->FindBin(lep->Pt() / 1000., lep->Eta()));
        if (muiso_sf_issmooth && lep->Pt() < smooth_sf_minpt) {
            //            std::cerr << "Smoothed mu iso  SF does not support pt
            //            < "
            //                      << smooth_sf_minpt / 1e3 << " GeV" <<
            //                      std::endl;
            //            std::cerr << "pT is " << lep->Pt() << std::endl;
            temp = muiso_sf->GetBinContent(
                muiso_sf->FindBin(smooth_sf_minpt / 1000. + 1e-3, lep->Eta()));
        }
    }
    if (tpfx.Contains("trig") && mutrig_sf) {
        if (!mutrig_doEtaPhi) {
            temp = mutrig_sf->GetBinContent(
                mutrig_sf->FindBin(lep->Pt() / 1000., lep->Eta()));
            if (mutrig_sf_issmooth && lep->Pt() < smooth_sf_minpt) {
                //                std::cerr << "Smoothed mu trig  SF does not
                //                support pt < "
                //                          << smooth_sf_minpt / 1e3 << " GeV"
                //                          << std::endl;
                //                std::cerr << "pT is " << lep->Pt() <<
                //                std::endl;
                temp = mutrig_sf->GetBinContent(mutrig_sf->FindBin(
                    smooth_sf_minpt / 1000. + 1e-3, lep->Eta()));
            }
        }
        if (mutrig_doEtaPhi) {
            if (fabs(lep->Eta()) < 1.05) {
                temp = mutrig_sf_etaphi_barrel->GetBinContent(
                    mutrig_sf_etaphi_barrel->FindBin(
                        lep->Eta(), toMuTrigPhi(lep->Eta(), lep->Phi())));
            } else {
                temp = mutrig_sf_etaphi_endcap->GetBinContent(
                    mutrig_sf_etaphi_endcap->FindBin(
                        lep->Eta(), toMuTrigPhi(lep->Eta(), lep->Phi())));
            }
        }
    }
    if (tpfx.Contains("ttva") && muttva_sf) {
        temp = muttva_sf->GetBinContent(
            muttva_sf->FindBin(fabs(lep->Eta()), lep->Pt() / 1000.));
    }

    if (temp != 0.)
        return temp;
    return 1.;
}

double LocalSF::WCalculateEl(TLorentzVector *el) {
    double reco_sf = 1., id_sf = 1., iso_sf = 1., trig_sf = 1.;
    if (elreco_sf)
        reco_sf = GetElecSF(el, "reco");
    if (elid_sf)
        id_sf = GetElecSF(el, "id");
    if (eliso_sf)
        iso_sf = GetElecSF(el, "iso");
    if (eltrig_sf)
        trig_sf = GetElecSF(el, "trig");
    return reco_sf * id_sf * iso_sf * trig_sf;
}

double LocalSF::WCalculateEl_Extra_IsoUpar(double upar) {
    double iso_sf = 1;
    if (elisoextra_sf) {
        iso_sf =
            elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(upar / 1000.));
    }
    if (iso_sf > 0 && iso_sf < 2)
        return iso_sf;
    else
        return 1.;
}

double LocalSF::WCalculateMu(TLorentzVector *mu) {
    double reco_sf = 1., iso_sf = 1., trig_sf = 1., ttva_sf = 1.;
    if (mureco_sf)
        reco_sf = GetMuonSF(mu, "reco");
    if (muiso_sf)
        iso_sf = GetMuonSF(mu, "iso");
    if (mutrig_sf)
        trig_sf = GetMuonSF(mu, "trig");
    if (muttva_sf)
        ttva_sf = GetMuonSF(mu, "ttva");
    return reco_sf * iso_sf * trig_sf * ttva_sf;
}

double LocalSF::WCalculateMu_Extra_IsoUpar(double upar) {
    double iso_sf = 1;
    if (muisoextra_sf) {
        iso_sf =
            muisoextra_sf->GetBinContent(elisoextra_sf->FindBin(upar / 1000.));
    }
    if (iso_sf > 0 && iso_sf < 2)
        return iso_sf;
    else
        return 1.;
}

double LocalSF::ZCalculateEl(TLorentzVector *el1, TLorentzVector *el2) {
    double reco_sf1 = 1., id_sf1 = 1., iso_sf1 = 1., trig_sf1 = 1.,
           trig_eff1 = 1.;
    double reco_sf2 = 1., id_sf2 = 1., iso_sf2 = 1., trig_sf2 = 1.,
           trig_eff2 = 1.;
    if (elreco_sf) {
        reco_sf1 = GetElecSF(el1, "reco");
        reco_sf2 = GetElecSF(el2, "reco");
    }
    if (elid_sf) {
        id_sf1 = GetElecSF(el1, "id");
        id_sf2 = GetElecSF(el2, "id");
    }
    if (eliso_sf) {
        iso_sf1 = GetElecSF(el1, "iso");
        iso_sf2 = GetElecSF(el2, "iso");
    }
    if (eltrig_sf) {
        trig_sf1 = GetElecSF(el1, "trig");
        trig_sf2 = GetElecSF(el2, "trig");
        // trig_eff1 = GetElecSF(el1, "trigmceff");
        // trig_eff2 = GetElecSF(el2, "trigmceff");
        trig_eff1 = GetElecMCEff(el1, "trig");
        trig_eff2 = GetElecMCEff(el2, "trig");
    }
    double _sf =
        reco_sf1 * reco_sf2 * id_sf1 * id_sf2 * iso_sf1 * iso_sf2 *
        (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 - trig_sf1 * trig_sf2) /
        ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (_sf > 0 && _sf < 2)
        return _sf;
    else
        return 1.;
}

double LocalSF::ZCalculateMu(TLorentzVector *mu1, TLorentzVector *mu2) {
    double reco_sf1 = 1., iso_sf1 = 1., ttva_sf1 = 1., trig_sf1 = 1.,
           trig_eff1 = 1.;
    double reco_sf2 = 1., iso_sf2 = 1., ttva_sf2 = 1., trig_sf2 = 1.,
           trig_eff2 = 1.;
    if (mureco_sf) {
        reco_sf1 = GetMuonSF(mu1, "reco");
        reco_sf2 = GetMuonSF(mu2, "reco");
    }
    if (muiso_sf) {
        iso_sf1 = GetMuonSF(mu1, "iso");
        iso_sf2 = GetMuonSF(mu2, "iso");
    }
    if (muttva_sf) {
        ttva_sf1 = GetMuonSF(mu1, "ttva");
        ttva_sf2 = GetMuonSF(mu2, "ttva");
    }
    if (mutrig_sf) {
        trig_sf1 = GetMuonSF(mu1, "trig");
        trig_sf2 = GetMuonSF(mu2, "trig");
    }
    if (mutrig_mceff) {
        trig_eff1 = GetMuonMCEff(mu1, "trig");
        trig_eff2 = GetMuonMCEff(mu2, "trig");
    }
    double sf =
        reco_sf1 * reco_sf2 * iso_sf1 * iso_sf2 * ttva_sf1 * ttva_sf2 *
        (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 - trig_sf1 * trig_sf2) /
        ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (sf > 0 && sf < 2)
        return sf;
    else
        return 1.;
}

double LocalSF::ZCalculateEl_Extra_IsoUpar(bool el1_isIsolated,
                                           bool el2_isIsolated, double upar1,
                                           double upar2, double dPhi,
                                           double dR) {
    double iso_sf1 = 1., iso_sf2 = 1.;
    if (elisoextra_sf) {
        if (el1_isIsolated && el2_isIsolated) {
            // iso_sf1 =
            // elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(upar1 /
            // 1000.)); iso_sf1 =
            // elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(dPhi));
            iso_sf1 = elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(dR));
        }
        if (el2_isIsolated && upar2 > 1e19 && upar2 < 1e19) {
            iso_sf2 = elisoextra_sf->GetBinContent(
                elisoextra_sf->FindBin(upar1 / 1000.));
            iso_sf2 = elisoextra_sf->GetBinContent(
                elisoextra_sf->FindBin(upar2 / 1000.));
            iso_sf2 =
                elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(dPhi));
            iso_sf2 = elisoextra_sf->GetBinContent(elisoextra_sf->FindBin(dR));
        }
    }
    const double sf = iso_sf1 * iso_sf2;
    if (sf > 0 && sf < 2)
        return sf;
    else
        return 1.;
}

double LocalSF::ZCalculateMu_Extra_IsoUpar(bool mu1_isIsolated,
                                           bool mu2_isIsolated, double upar1,
                                           double upar2, double dPhi,
                                           double dR) {
    double iso_sf1 = 1., iso_sf2 = 1.;
    if (muisoextra_sf) {
        if (mu1_isIsolated && mu2_isIsolated) {
            // iso_sf1 =
            // muisoextra_sf->GetBinContent(muisoextra_sf->FindBin(upar1 /
            // 1000.)); iso_sf1 =
            // muisoextra_sf->GetBinContent(muisoextra_sf->FindBin(dPhi));
            iso_sf1 = muisoextra_sf->GetBinContent(muisoextra_sf->FindBin(dR));
        }
        if (mu2_isIsolated && upar2 > 1e19 && upar2 < 1e19) {
            iso_sf2 = muisoextra_sf->GetBinContent(
                muisoextra_sf->FindBin(upar1 / 1000.));
            iso_sf2 = muisoextra_sf->GetBinContent(
                muisoextra_sf->FindBin(upar2 / 1000.));
            iso_sf2 =
                muisoextra_sf->GetBinContent(muisoextra_sf->FindBin(dPhi));
            iso_sf2 = muisoextra_sf->GetBinContent(muisoextra_sf->FindBin(dR));
        }
    }
    const double sf = iso_sf1 * iso_sf2;
    // cout << "ZCalculateMu_Extra_IsoUpar: sf = " << sf << " with upar = " <<
    // upar1/1000. << endl;
    if (sf > 0 && sf < 2)
        return sf;
    else
        return 1.;
}

double LocalSF::GetMuonMCEff(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && mureco_sf) {
        // return mureco_mceff->GetBinContent(mureco_mceff->FindBin( lep->Eta(),
        // lep->Phi(), lep->Pt()));
        return mureco_mceff->GetBinContent(
            mureco_mceff->FindBin(lep->Eta(), lep->Phi()));
    }
    if (tpfx.Contains("iso") && muiso_sf) {
        return muiso_mceff->GetBinContent(
                   muiso_mceff->FindBin(lep->Pt() / 1000., lep->Eta())) *
               1.e-2;
    }

    if (tpfx.Contains("ttva") && muttva_sf) {
        return muttva_mceff->GetBinContent(
            muttva_mceff->FindBin(fabs(lep->Eta()), lep->Pt() / 1000.));
    }
    if (tpfx.Contains("trig") && mutrig_sf) {
        if (!mutrig_doEtaPhi)
            return mutrig_mceff->GetBinContent(
                       mutrig_mceff->FindBin(lep->Pt() / 1000., lep->Eta())) *
                   1.e-2;
        if (mutrig_doEtaPhi) {
            if (fabs(lep->Eta()) < 1.05)
                return mutrig_mceff_etaphi_barrel->GetBinContent(
                           mutrig_mceff_etaphi_barrel->FindBin(
                               lep->Eta(),
                               toMuTrigPhi(lep->Eta(), lep->Phi()))) *
                       1.e-2;
            else
                return mutrig_mceff_etaphi_endcap->GetBinContent(
                           mutrig_mceff_etaphi_endcap->FindBin(
                               lep->Eta(),
                               toMuTrigPhi(lep->Eta(), lep->Phi()))) *
                       1.e-2;
        }
    }

    return 1.;
}

double LocalSF::GetElecMCEff(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && elreco_sf) {
        return elreco_mceff->GetBinContent(
            elreco_mceff->FindBin(lep->Pt(), lep->Eta()));
    }
    if (tpfx.Contains("id") && elid_sf) {
        return elid_mceff->GetBinContent(
            elid_mceff->FindBin(lep->Pt(), lep->Eta()));
    }
    if (tpfx.Contains("iso") && eliso_sf) {
        return eliso_mceff->GetBinContent(
            eliso_mceff->FindBin(lep->Pt(), lep->Eta()));
    }
    if (tpfx.Contains("trig") && eltrig_sf) {
        return eltrig_mceff->GetBinContent(
            eltrig_mceff->FindBin(lep->Pt(), lep->Eta()));
    } else
        return 1.;
}

double LocalSF::CalculateMuVetoSF(TLorentzVector *lep) {

    double reco_mceff = 1., reco_sf = 1.,  // iso_mceff = 1., iso_sf = 1.,
        ttva_sf = 1., ttva_mceff = 1.;
    if (mureco_mceff)
        reco_mceff = GetMuonMCEff(lep, "reco");
    if (mureco_sf)
        reco_sf = GetMuonSF(lep, "reco");
    // if (muiso_mceff)
    //     iso_mceff = GetMuonMCEff(lep, "iso");
    // if (muiso_sf)
    //     iso_sf = GetMuonSF(lep, "iso");
    if (muttva_mceff)
        ttva_mceff = GetMuonMCEff(lep, "ttva");
    if (muttva_sf)
        ttva_sf = GetMuonSF(lep, "ttva");

    // if(reco_mceff * iso_mceff * ttva_mceff == 1.){
    if (reco_mceff * ttva_mceff == 1.) {
        return 1.;
    }

    // std::cout << "getting veto SF for this truthlepton...." << lep->Pt() << "
    // "
    // << lep->Eta() <<" "<< lep->Phi() << std::endl;

    // double sf = ( 1 -
    // reco_sf*iso_sf*reco_mceff*iso_mceff*ttva_sf*ttva_mceff)/(1-reco_mceff*iso_mceff*ttva_mceff
    // );
    double sf = (1 - reco_sf * reco_mceff * ttva_sf * ttva_mceff) /
                (1 - reco_mceff * ttva_mceff);
    return sf;
}

double LocalSF::CalculateElVetoSF(TLorentzVector *lep) {

    double reco_mceff = 1., reco_sf = 1., id_mceff = 1., id_sf = 1.;
    // iso_mceff = 1., iso_sf = 1.;
    if (elreco_mceff)
        reco_mceff = GetElecMCEff(lep, "reco");
    if (elreco_sf)
        reco_sf = GetElecSF(lep, "reco");
    // if (eliso_mceff)
    //     iso_mceff = GetElecMCEff(lep, "iso");
    // if (eliso_sf)
    //     iso_sf = GetElecSF(lep, "iso");
    if (elid_mceff)
        id_mceff = GetElecMCEff(lep, "id");
    if (elid_sf)
        id_sf = GetElecSF(lep, "id");
    // if(reco_mceff * iso_mceff * id_mceff == 1.) return 1.;
    if (reco_mceff * id_mceff == 1.)
        return 1.;
    // double sf = ( 1 -
    // reco_sf*iso_sf*id_sf*reco_mceff*iso_mceff*id_mceff)/(1-reco_mceff*iso_mceff*id_mceff
    // );
    double sf = (1 - reco_sf * id_sf * reco_mceff * id_mceff) /
                (1 - reco_mceff * id_mceff);
    return sf;
}

double LocalSF::MatchAndGetZVetoSF(std::vector<TLorentzVector> reco_leps,
                                   std::vector<TLorentzVector> truth_leps,
                                   bool isel) {
    bool has_recomatch = true;
    TLorentzVector unmatchedtruthlep;

    for (auto tr_lep : truth_leps) {
        // check whether truth lepton is inside fiducial region
        if (tr_lep.Pt() < 25000 || fabs(tr_lep.Eta()) > 2.4)
            continue;
        has_recomatch = false;
        // loop over reco leptons and look for a match
        for (unsigned int i = 0; i < reco_leps.size(); i++) {
            if (tr_lep.DeltaR(reco_leps[i]) < 0.1)
                has_recomatch = true;
        }

        if (!has_recomatch) {
            unmatchedtruthlep = tr_lep;
            // electron
            if (isel && !has_recomatch)
                return CalculateElVetoSF(&unmatchedtruthlep);
            // muon
            if (!isel && !has_recomatch)
                return CalculateMuVetoSF(&unmatchedtruthlep);
        }
    }

    return 1.;
}

double LocalSF::WCalculateEl(double pt, double eta) {
    double reco_sf = 1., id_sf = 1., iso_sf = 1., trig_sf = 1.;
    if (elreco_sf)
        reco_sf = elreco_sf->GetBinContent(elreco_sf->FindBin(pt, eta));
    if (elid_sf)
        id_sf = elid_sf->GetBinContent(elid_sf->FindBin(pt, eta));
    if (eliso_sf)
        iso_sf = eliso_sf->GetBinContent(eliso_sf->FindBin(pt, eta));
    if (eltrig_sf)
        trig_sf = eltrig_sf->GetBinContent(eltrig_sf->FindBin(pt, eta));

    return reco_sf * id_sf * iso_sf * trig_sf;
}

double LocalSF::ZCalculateEl(double pt1, double eta1, double pt2, double eta2) {
    double reco_sf1 = 1., id_sf1 = 1., iso_sf1 = 1., trig_sf1 = 1.,
           trig_eff1 = 1.;
    double reco_sf2 = 1., id_sf2 = 1., iso_sf2 = 1., trig_sf2 = 1.,
           trig_eff2 = 1.;
    if (elreco_sf) {
        reco_sf1 = elreco_sf->GetBinContent(elreco_sf->FindBin(pt1, eta1));
        reco_sf2 = elreco_sf->GetBinContent(elreco_sf->FindBin(pt2, eta2));
    }
    if (elid_sf) {
        id_sf1 = elid_sf->GetBinContent(elid_sf->FindBin(pt1, eta1));
        id_sf2 = elid_sf->GetBinContent(elid_sf->FindBin(pt2, eta2));
    }
    if (eliso_sf) {
        iso_sf1 = eliso_sf->GetBinContent(eliso_sf->FindBin(pt1, eta1));
        iso_sf2 = eliso_sf->GetBinContent(eliso_sf->FindBin(pt2, eta2));
    }
    if (eltrig_sf) {
        trig_sf1 = eltrig_sf->GetBinContent(eltrig_sf->FindBin(pt1, eta1));
        trig_sf2 = eltrig_sf->GetBinContent(eltrig_sf->FindBin(pt2, eta2));
        trig_eff1 = eltrig_mceff->GetBinContent(eltrig_sf->FindBin(pt1, eta1));
        trig_eff2 = eltrig_mceff->GetBinContent(eltrig_sf->FindBin(pt2, eta2));
    }
    double _sf =
        reco_sf1 * reco_sf2 * id_sf1 * id_sf2 * iso_sf1 * iso_sf2 *
        (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 - trig_sf1 * trig_sf2) /
        ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (_sf > 0 && _sf < 2)
        return _sf;
    else
        return 1.;
}

double LocalSF::GetSF(TLorentzVector *lep, std::string pfx, std::string type) {
    if (type == "el")
        return GetElecSF(lep, pfx);
    if (type == "mu")
        return GetMuonSF(lep, pfx);
    else
        return 999.;
}

std::vector<std::string> LocalSF::InitiaSysList(
    std::string ch, std::string pfx) {  // initialize and return sys list
    TString tpfx(pfx);
    std::vector<std::string> _vsys;
    if (ch == "el") {
        std::map<std::string, std::map<std::string, TH2F *> *>::const_iterator
            hist_iter;
        for (hist_iter = elSystHists.begin(); hist_iter != elSystHists.end();
             hist_iter++) {
            TString TSys = hist_iter->first;
            if (tpfx.Contains("reco") && TSys.Contains("reco"))
                return LoopElecSyst(hist_iter->second, "reco", syspfx_elreco,
                                    !elreco_sf_issmooth);
            if (tpfx.Contains("id") && TSys.Contains("id"))
                return LoopElecSyst(hist_iter->second, "id", syspfx_elid,
                                    !elid_sf_issmooth);
            if (tpfx.Contains("iso") && TSys.Contains("iso"))
                return LoopElecSyst(hist_iter->second, "iso", syspfx_eliso,
                                    !eliso_sf_issmooth);
            if (tpfx.Contains("trig") && TSys.Contains("trig"))
                return LoopElecSyst(hist_iter->second, "trig", syspfx_eltrig,
                                    !eltrig_sf_issmooth);
        }
    }
    if (ch == "mu") {
        if (tpfx.Contains("reco") && mureco_sfsys)
            return LoopMuonSyst(mureco_sf, "MuRecoSys");
        if (tpfx.Contains("iso") && muiso_sfsys)
            return LoopMuonSyst(muiso_sf, "MuIsoSys", !muiso_sf_issmooth);
        if (tpfx.Contains("ttva") && muttva_sfsys)
            return LoopMuonSyst(muttva_sf, "MuTTVASys");
        if (tpfx.Contains("trig") && mutrig_sfsys) {
            if (!mutrig_doEtaPhi)
                return LoopMuonSyst(mutrig_sf, "MuTrigSys_PtEta",
                                    !mutrig_sf_issmooth);
            if (mutrig_doEtaPhi) {
                std::cout << "doing barrel systs...." << std::endl;
                std::vector<std::string> barrel = LoopMuonSyst(
                    mutrig_sf_etaphi_barrel, "MuTrigSys_EtaPhi_Barrel");

                std::cout << "doing endcap systs...." << std::endl;
                std::vector<std::string> endcap = LoopMuonSyst(
                    mutrig_sf_etaphi_endcap, "MuTrigSys_EtaPhi_Endcap");
                barrel.insert(barrel.end(), endcap.begin(), endcap.end());
                return barrel;
            }
        }
        return _vsys;
    }
    return _vsys;
}

////generate Corr and Uncorr sys list for elec, insert to new map
std::vector<std::string> LocalSF::LoopElecSyst(
    std::map<std::string, TH2F *> *hsys, std::string type, std::string pfx,
    bool do_uncorr) {
    std::vector<std::string> _vsys;
    std::map<std::string, TH2F *>::const_iterator hist_iter;
    std::map<std::string, TH2F *> *_newmap =
        new std::map<std::string, TH2F *>();
    for (hist_iter = hsys->begin(); hist_iter != hsys->end(); hist_iter++) {
        TString TSys = hist_iter->first;
        // only create bin-by-bin uncorr systematics if no smoothing is applied
        if (do_uncorr && TSys.Contains("uncorr")) {
            std::vector<std::string> _UncorrList =
                LoopElecUncorrSyst(hist_iter->second, pfx);
            _vsys.insert(_vsys.end(), _UncorrList.begin(), _UncorrList.end());
            (*_newmap)["uncorr"] = hist_iter->second;
        } else {
            _vsys.push_back(pfx + "_" + hist_iter->first);
            (*_newmap)[pfx + "_" + hist_iter->first] = hist_iter->second;
        }
    }
    elSystHistsRemap[type] = _newmap;  // new map to read custom prefix
    return _vsys;
}

std::vector<std::string> LocalSF::LoopElecUncorrSyst(
    TH2F *hsys, std::string pfx) {  // generate sys list for Elec Uncorr Systs
    std::vector<std::string> _vsys;
    std::string sysprx = pfx + "_uncorr_";
    for (int i = 0; i < hsys->GetNcells(); i++) {
        _vsys.push_back(sysprx + Form("%dBin", i));
    }
    return _vsys;
}

int LocalSF::GetElecNBin(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && elreco_sf)
        return elreco_sf->FindBin(lep->Pt(), lep->Eta());
    if (tpfx.Contains("id") && elid_sf)
        return elid_sf->FindBin(lep->Pt(), lep->Eta());
    if (tpfx.Contains("iso") && eliso_sf)
        return eliso_sf->FindBin(lep->Pt(), lep->Eta());
    if (tpfx.Contains("trig") && eltrig_sf)  // !tpfx.Contains("eff"))
        return eltrig_sf->FindBin(lep->Pt(), lep->Eta());
    else
        return -1;
}

int LocalSF::GetElecSumNBins(std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && elreco_sf)
        return elreco_sf->GetNcells();
    if (tpfx.Contains("id") && elid_sf)
        return elid_sf->GetNcells();
    if (tpfx.Contains("iso") && eliso_sf)
        return eliso_sf->GetNcells();
    if (tpfx.Contains("trig") && eltrig_sf)  // !tpfx.Contains("eff"))
        return eltrig_sf->GetNcells();
    else
        return -1;
}

double LocalSF::GetElecSFSystDiff(TLorentzVector *lep, std::string pfx,
                                  std::string syst) {  // get elec sys with
                                                       // giving sys name
    TString tpfx(pfx);
    TString tsyst(syst);
    if (tpfx.Contains("reco") && elreco_sf) {
        if (!tsyst.Contains(syspfx_elreco))
            return 0.;
        int _nbin = elreco_sf->FindBin(lep->Pt(), lep->Eta());
        if (tsyst.Contains("uncorr") && elreco_sfuncorrsys) {
            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return 0.;
            else
                return elreco_sfuncorrsys->GetBinContent(_nbin);
            //	else return
            //(*(elSystHistsRemap["reco"]))["uncorr"]->GetBinContent(_nbin);
        } else
            return (*(elSystHistsRemap["reco"]))[syst]->GetBinContent(_nbin);
    }
    if (tpfx.Contains("id") && elid_sf) {
        if (!tsyst.Contains(syspfx_elid))
            return 0.;
        int _nbin = elid_sf->FindBin(lep->Pt(), lep->Eta());
        if (tsyst.Contains("uncorr")) {

            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return 0.;
            else
                return elid_sfuncorrsys->GetBinContent(_nbin);
            //	else return
            //(*(elSystHistsRemap["id"]))["uncorr"]->GetBinContent(_nbin);
        } else
            return (*(elSystHistsRemap["id"]))[syst]->GetBinContent(_nbin);
    }
    if (tpfx.Contains("iso") && eliso_sf) {
        if (!tsyst.Contains(syspfx_eliso))
            return 0.;
        int _nbin = eliso_sf->FindBin(lep->Pt(), lep->Eta());
        if (tsyst.Contains("uncorr")) {
            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return 0.;
            else
                return eliso_sfuncorrsys->GetBinContent(_nbin);
            //	else return
            //(*(elSystHistsRemap["iso"]))["uncorr"]->GetBinContent(_nbin);
        } else
            return (*(elSystHistsRemap["iso"]))[syst]->GetBinContent(_nbin);
    }
    if (tpfx.Contains("trig") && eltrig_sf) {
        if (!tsyst.Contains(syspfx_eltrig))
            return 0.;
        int _nbin = eltrig_sf->FindBin(lep->Pt(), lep->Eta());
        if (tsyst.Contains("uncorr")) {
            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return 0.;
            else
                return eltrig_sfuncorrsys->GetBinContent(_nbin);
            //	else return
            //(*(elSystHistsRemap["trig"]))["uncorr"]->GetBinContent(_nbin);
        } else
            return (*(elSystHistsRemap["trig"]))[syst]->GetBinContent(_nbin);
    }
    return 0.;
}

double LocalSF::GetElecSFSystUp(TLorentzVector *lep, std::string pfx,
                                std::string syst) {  // get elec sys UP with
                                                     // giving sys name
    return GetElecSF(lep, pfx) + GetElecSFSystDiff(lep, pfx, syst);
}

double LocalSF::GetElecSFSystDown(TLorentzVector *lep, std::string pfx,
                                  std::string syst) {  // get elec sys UP with
                                                       // giving sys name
    return GetElecSF(lep, pfx) - GetElecSFSystDiff(lep, pfx, syst);
}

std::vector<std::string> LocalSF::LoopMuonSyst(
    TH2F *hsys, std::string pfx,
    bool do_uncorr) {  // generate sys list for muon
    std::vector<std::string> _vsys;
    std::vector<std::string> tmp_sysnames = mu_trigsf_vars_names;
    std::string sysprx_up = pfx + "_up_";
    std::string sysprx_down = pfx + "_down_";

    // only create bin-by-bin uncorr systematics if no smoothing is applied
    if (do_uncorr) {
        for (int i = 0; i < hsys->GetNcells(); i++) {
            _vsys.push_back(sysprx_up + Form("%dBin", i));
            _vsys.push_back(sysprx_down + Form("%dBin", i));
        }
    }
    if (pfx == "MuRecoSys") {
        for (auto &sysname : mu_recosf_vars_names)
            sysname = pfx + "_corr_" + sysname;
        _vsys.insert(_vsys.end(), mu_recosf_vars_names.begin(),
                     mu_recosf_vars_names.end());
        _vsys.push_back(pfx + "_corr_" + "PtDEPENDENCY_1UP");
        _vsys.push_back(pfx + "_corr_" + "PtDEPENDENCY_1DN");
    }

    if (pfx.find("MuTrigSys") != std::string::npos) {
        for (auto &sysname : tmp_sysnames) {
            // smooth variations are defined as _up and _down
            if (sysname.find("smoothvar") != std::string::npos) {
                sysname = pfx + "_" + sysname;
            } else {
                sysname = pfx + "_corr_" + sysname + "_avg";
            }
        }
        _vsys.insert(_vsys.end(), tmp_sysnames.begin(), tmp_sysnames.end());
    }

    if (pfx == "MuIsoSys") {
        for (auto &sysname : mu_isosf_vars_names)
            if (sysname.find("smoothvar") != std::string::npos) {
                sysname = pfx + "_" + sysname;
            } else {
                sysname = pfx + "_corr_" + sysname;
            }
        _vsys.insert(_vsys.end(), mu_isosf_vars_names.begin(),
                     mu_isosf_vars_names.end());
    }
    if (pfx == "MuTTVASys") {
        for (auto &sysname : mu_ttvasf_vars_names)
            sysname = pfx + "_corr_" + sysname;
        _vsys.insert(_vsys.end(), mu_ttvasf_vars_names.begin(),
                     mu_ttvasf_vars_names.end());
    }

    for (unsigned int i = 0; i < _vsys.size(); i++) {
        if (_vsys[i].find("1UP") != std::string::npos)
            _vsys[i].replace(_vsys[i].find("1UP"), 3, "up");
        if (_vsys[i].find("1DN") != std::string::npos)
            _vsys[i].replace(_vsys[i].find("1DN"), 3, "down");

        if (_vsys[i].find("Up") != std::string::npos)
            _vsys[i].replace(_vsys[i].find("Up"), 2, "_up");
        if (_vsys[i].find("Down") != std::string::npos)
            _vsys[i].replace(_vsys[i].find("Down"), 4, "_down");
    }

    return _vsys;
}

int LocalSF::GetMuonNBin(TLorentzVector *lep, std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && mureco_sf)
        return mureco_sf->FindBin(lep->Eta(), lep->Phi());
    if (tpfx.Contains("iso") && muiso_sf)
        return muiso_sf->FindBin(lep->Pt() / 1000., lep->Eta());
    if (tpfx.Contains("trig") && mutrig_sf)
        return mutrig_sf->FindBin(lep->Pt() / 1000., lep->Eta());
    else
        return -1;
}

int LocalSF::GetMuonSumNBins(std::string pfx) {
    TString tpfx(pfx);
    if (tpfx.Contains("reco") && mureco_sf)
        return mureco_sf->GetNcells();
    if (tpfx.Contains("iso") && muiso_sf)
        return muiso_sf->GetNcells();
    if (tpfx.Contains("trig") && mutrig_sf)
        return mutrig_sf->GetNcells();
    if (tpfx.Contains("ttva") && muttva_sf)
        return muttva_sf->GetNcells();
    else
        return -1;
}

double LocalSF::GetMuonSFSyst(TLorentzVector *lep, std::string pfx,
                              std::string syst) {  // get muec sys with giving
                                                   // sys name
    TString tpfx(pfx);
    TString tsyst(syst);

    if (tpfx.Contains("iso")) {
        int _nbin = muiso_sf->FindBin(lep->Pt() / 1000., lep->Eta());

        // systematic not related to isolation SF, return nominal SF
        if (!tsyst.Contains("MuIso"))
            return muiso_sf->GetBinContent(_nbin);

        if (tsyst.Contains("MuIso") && muiso_sfsys) {
            if (tsyst.Contains("corr") || tsyst.Contains("smoothvar"))
                return mu_isosf_vars[syst]->GetBinContent(_nbin);

            // uncorr syst, wrong bin
            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return muiso_sf->GetBinContent(_nbin);

            else {
                if (tsyst.Contains("up"))
                    return muiso_sf->GetBinContent(_nbin) +
                           muiso_sfsys->GetBinContent(_nbin);
                if (tsyst.Contains("down"))
                    return muiso_sf->GetBinContent(_nbin) -
                           muiso_sfsys->GetBinContent(_nbin);
            }
        }
    }

    if (tpfx.Contains("trig")) {
        int _nbin;
        TH2F *sfhist;
        TH2F *sfhist_sys;
        TString maptype;
        if (!mutrig_doEtaPhi) {
            _nbin = mutrig_sf->FindBin(lep->Pt() / 1000., lep->Eta());
            sfhist = mutrig_sf;
            sfhist_sys = mutrig_sfsys;
        }
        if (mutrig_doEtaPhi) {
            if (fabs(lep->Eta()) < 1.05) {
                _nbin = mutrig_sf_etaphi_barrel->FindBin(
                    lep->Eta(), toMuTrigPhi(lep->Eta(), lep->Phi()));
                sfhist = mutrig_sf_etaphi_barrel;
                sfhist_sys = mutrig_sfsys_etaphi_barrel;
            } else {
                _nbin = mutrig_sf_etaphi_endcap->FindBin(
                    lep->Eta(), toMuTrigPhi(lep->Eta(), lep->Phi()));
                sfhist = mutrig_sf_etaphi_endcap;
                sfhist_sys = mutrig_sfsys_etaphi_endcap;
            }
        }

        // systematic not related to trigger SF, return nominal SF
        if (!tsyst.Contains("MuTrig"))
            return sfhist->GetBinContent(_nbin);

        if (tsyst.Contains("MuTrig") && sfhist_sys) {
            // corr systs
            // etaphi but wrong part of detector, so return nominal
            if (mutrig_doEtaPhi &&
                ((tsyst.Contains("Barrel") && fabs(lep->Eta()) >= 1.05) ||
                 (tsyst.Contains("Endcap") && fabs(lep->Eta()) < 1.05)))
                return sfhist->GetBinContent(_nbin);

            if (tsyst.Contains("corr") || tsyst.Contains("smoothvar")) {
                mu_trigsf_vars[syst]->GetBinContent(_nbin);
                return mu_trigsf_vars[syst]->GetBinContent(_nbin);
            }

            // uncorr syst, wrong bin
            if (!tsyst.Contains(Form("_%dBin", _nbin))) {
                return sfhist->GetBinContent(_nbin);
            } else {
                if (tsyst.Contains("up"))
                    return sfhist->GetBinContent(_nbin) +
                           sfhist_sys->GetBinContent(_nbin);
                if (tsyst.Contains("down"))
                    return sfhist->GetBinContent(_nbin) -
                           sfhist_sys->GetBinContent(_nbin);
            }
        }
    }

    if (tpfx.Contains("reco")) {
        int _nbin = mureco_sf->FindBin(lep->Eta(), lep->Phi());

        // not a reco SF syst... return nominal SF
        if (!tsyst.Contains("MuReco")) {
            return GetMuonSF(lep, "reco");
        }

        if (tsyst.Contains("MuReco") && mureco_sfsys) {
            if (tsyst.Contains("corr")) {
                // do pt dependent syst first
                if (tsyst.Contains("PtDEP")) {
                    if (tsyst.Contains("up"))
                        return GetMuonSF(lep, "reco") +
                               GetMuonSF(lep, "reco") *
                                   GetMuonPtDepSys(lep, "up");
                    if (tsyst.Contains("down"))
                        return GetMuonSF(lep, "reco") -
                               GetMuonSF(lep, "reco") *
                                   GetMuonPtDepSys(lep, "down");
                }

                if (tsyst.Contains("HIGHTOLOW")) {
                    if (tsyst.Contains("up"))
                        return GetMuonSF(lep, "reco") + 0.0007;
                    if (tsyst.Contains("down"))
                        return GetMuonSF(lep, "reco") - 0.0007;
                }

                if (tsyst.Contains("up"))
                    return GetMuonSF(lep, "reco") +
                           mu_recosf_vars[syst]->GetBinContent(_nbin);
                if (tsyst.Contains("down")) {
                    return GetMuonSF(lep, "reco") -
                           mu_recosf_vars[syst]->GetBinContent(_nbin);
                }
            }

            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return GetMuonSF(lep, "reco");
            else {
                if (tsyst.Contains("up"))
                    return GetMuonSF(lep, "reco") +
                           mureco_sfsys->GetBinContent(_nbin);
                if (tsyst.Contains("down"))
                    return GetMuonSF(lep, "reco") -
                           mureco_sfsys->GetBinContent(_nbin);
            }
        }
    }

    if (tpfx.Contains("ttva")) {
        int _nbin = muttva_sf->FindBin(fabs(lep->Eta()), lep->Pt() / 1000.);

        // systematic not related to ttva SF, return nominal SF
        if (!tsyst.Contains("MuTTVA"))
            return muttva_sf->GetBinContent(_nbin);

        if (tsyst.Contains("MuTTVA") && muttva_sfsys) {
            if (tsyst.Contains("corr")) {
                if (tsyst.Contains("up"))
                    return muttva_sf->GetBinContent(_nbin) +
                           mu_ttvasf_vars[syst]->GetBinContent(_nbin);
                if (tsyst.Contains("down")) {
                    return muttva_sf->GetBinContent(_nbin) -
                           mu_ttvasf_vars[syst]->GetBinContent(_nbin);
                }
            }

            // uncorr syst, wrong bin
            if (!tsyst.Contains(Form("_%dBin", _nbin)))
                return muttva_sf->GetBinContent(_nbin);

            else {
                if (tsyst.Contains("up"))
                    return muttva_sf->GetBinContent(_nbin) +
                           muttva_sfsys->GetBinContent(_nbin);
                if (tsyst.Contains("down"))
                    return muttva_sf->GetBinContent(_nbin) -
                           muttva_sfsys->GetBinContent(_nbin);
            }
        }
    }

    return 1.;
}

double LocalSF::WCalculateElSystDiff(TLorentzVector *el, std::string syst) {
    TString TSys(syst);
    double reco_sf = 1., id_sf = 1., iso_sf = 1., trig_sf = 1.;
    if (elreco_sf)
        reco_sf =
            elreco_sf->GetBinContent(elreco_sf->FindBin(el->Pt(), el->Eta()));
    if (elid_sf)
        id_sf = elid_sf->GetBinContent(elid_sf->FindBin(el->Pt(), el->Eta()));
    if (eliso_sf)
        iso_sf =
            eliso_sf->GetBinContent(eliso_sf->FindBin(el->Pt(), el->Eta()));
    if (eltrig_sf)
        trig_sf =
            eltrig_sf->GetBinContent(eltrig_sf->FindBin(el->Pt(), el->Eta()));

    if (TSys.Contains(syspfx_elreco))
        return GetElecSFSystDiff(el, "reco", syst) * id_sf * iso_sf * trig_sf;
    if (TSys.Contains(syspfx_elid))
        return GetElecSFSystDiff(el, "id", syst) * reco_sf * iso_sf * trig_sf;
    if (TSys.Contains(syspfx_eliso))
        return GetElecSFSystDiff(el, "iso", syst) * id_sf * reco_sf * trig_sf;
    if (TSys.Contains(syspfx_eltrig))
        return GetElecSFSystDiff(el, "trig", syst) * id_sf * iso_sf * reco_sf;
    return 0.;
}

double LocalSF::WCalculateElSystUp(TLorentzVector *el, std::string syst) {
    return WCalculateElSystDiff(el, syst) + WCalculateEl(el);
}

double LocalSF::WCalculateElSystDown(TLorentzVector *el, std::string syst) {
    return WCalculateEl(el) - WCalculateElSystDiff(el, syst);
}

double LocalSF::WCalculateMuSyst(TLorentzVector *mu, std::string syst) {
    double reco_sf = 1., iso_sf = 1., trig_sf = 1., ttva_sf = 1.;
    if (mureco_sf && mureco_sfsys)
        reco_sf = GetMuonSFSyst(mu, "reco", syst);
    if (muiso_sf && muiso_sfsys)
        iso_sf = GetMuonSFSyst(mu, "iso", syst);
    if (mutrig_sf && mutrig_sfsys)
        trig_sf = GetMuonSFSyst(mu, "trig", syst);
    if (muttva_sf && muttva_sfsys)
        ttva_sf = GetMuonSFSyst(mu, "ttva", syst);

    return reco_sf * iso_sf * trig_sf * ttva_sf;
}

double LocalSF::ZCalculateElSystDiff(TLorentzVector *el1, TLorentzVector *el2,
                                     std::string syst) {
    TString TSys(syst);
    double reco_sf1 = 1., id_sf1 = 1., iso_sf1 = 1., trig_sf1 = 1.,
           trig_eff1 = 1.;
    double reco_sf2 = 1., id_sf2 = 1., iso_sf2 = 1., trig_sf2 = 1.,
           trig_eff2 = 1.;
    if (elreco_sf) {
        reco_sf1 =
            elreco_sf->GetBinContent(elreco_sf->FindBin(el1->Pt(), el1->Eta()));
        reco_sf2 =
            elreco_sf->GetBinContent(elreco_sf->FindBin(el2->Pt(), el2->Eta()));
    }
    if (elid_sf) {
        id_sf1 =
            elid_sf->GetBinContent(elid_sf->FindBin(el1->Pt(), el1->Eta()));
        id_sf2 =
            elid_sf->GetBinContent(elid_sf->FindBin(el2->Pt(), el2->Eta()));
    }
    if (eliso_sf) {
        iso_sf1 =
            eliso_sf->GetBinContent(eliso_sf->FindBin(el1->Pt(), el1->Eta()));
        iso_sf2 =
            eliso_sf->GetBinContent(eliso_sf->FindBin(el2->Pt(), el2->Eta()));
    }
    if (eltrig_sf) {
        trig_sf1 =
            eltrig_sf->GetBinContent(eltrig_sf->FindBin(el1->Pt(), el1->Eta()));
        trig_sf2 =
            eltrig_sf->GetBinContent(eltrig_sf->FindBin(el2->Pt(), el2->Eta()));
        trig_eff1 = GetElecMCEff(el1, "trig");
        trig_eff2 = GetElecMCEff(el2, "trig");
    }

    if (TSys.Contains(syspfx_elreco))
        return (GetElecSFSystDiff(el1, "reco", syst) +
                GetElecSFSystDiff(el2, "reco", syst) +
                GetElecSFSystDiff(el1, "reco", syst) *
                    GetElecSFSystDiff(el2, "reco", syst)) *
               id_sf1 * id_sf2 * iso_sf1 * iso_sf2 *
               (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 -
                trig_sf1 * trig_sf2) /
               ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (TSys.Contains(syspfx_elid))
        return (GetElecSFSystDiff(el1, "id", syst) +
                GetElecSFSystDiff(el2, "id", syst) +
                GetElecSFSystDiff(el1, "id", syst) *
                    GetElecSFSystDiff(el2, "id", syst)) *
               reco_sf1 * reco_sf2 * iso_sf1 * iso_sf2 *
               (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 -
                trig_sf1 * trig_sf2) /
               ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (TSys.Contains(syspfx_eliso))
        return (GetElecSFSystDiff(el1, "iso", syst) +
                GetElecSFSystDiff(el2, "iso", syst) +
                GetElecSFSystDiff(el1, "iso", syst) *
                    GetElecSFSystDiff(el2, "iso", syst)) *
               id_sf1 * id_sf2 * reco_sf1 * reco_sf2 *
               (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 -
                trig_sf1 * trig_sf2) /
               ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (TSys.Contains(syspfx_eltrig))
        return reco_sf1 * reco_sf2 * id_sf1 * id_sf2 *
               (GetElecSFSystDiff(el1, "trig", syst) / trig_eff2 +
                GetElecSFSystDiff(el2, "trig", syst) / trig_eff1 -
                (GetElecSFSystUp(el1, "trig", syst) *
                     GetElecSFSystUp(el2, "trig", syst) -
                 trig_sf1 * trig_sf2)) /
               ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    return 0.;
}

double LocalSF::ZCalculateMuSyst(TLorentzVector *mu1, TLorentzVector *mu2,
                                 std::string syst) {
    double reco_sf1 = 1., iso_sf1 = 1., ttva_sf1 = 1., trig_sf1 = 1.,
           trig_eff1 = 1.;
    double reco_sf2 = 1., iso_sf2 = 1., ttva_sf2 = 1., trig_sf2 = 1.,
           trig_eff2 = 1.;
    if (mureco_sf && mureco_sfsys) {
        reco_sf1 = GetMuonSFSyst(mu1, "reco", syst);
        reco_sf2 = GetMuonSFSyst(mu2, "reco", syst);
    }
    if (muiso_sf && muiso_sfsys) {
        iso_sf1 = GetMuonSFSyst(mu1, "iso", syst);
        iso_sf2 = GetMuonSFSyst(mu2, "iso", syst);
    }

    if (muttva_sf && muttva_sfsys) {
        ttva_sf1 = GetMuonSFSyst(mu1, "ttva", syst);
        ttva_sf2 = GetMuonSFSyst(mu2, "ttva", syst);
    }
    if (mutrig_sf && mutrig_sfsys) {
        trig_sf1 = GetMuonSFSyst(mu1, "trig", syst);
        trig_sf2 = GetMuonSFSyst(mu2, "trig", syst);
    }
    if (mutrig_mceff) {
        trig_eff1 = GetMuonMCEff(mu1, "trig");
        trig_eff2 = GetMuonMCEff(mu2, "trig");
    }
    double sf =
        reco_sf1 * reco_sf2 * iso_sf1 * iso_sf2 * ttva_sf1 * ttva_sf2 *
        (trig_sf1 / trig_eff2 + trig_sf2 / trig_eff1 - trig_sf1 * trig_sf2) /
        ((1 / trig_eff2 + 1 / trig_eff1 - 1));
    if (sf > 0 && sf < 2)
        return sf;
    else
        return 1.;
}

double LocalSF::GetMuonPtDepSys(TLorentzVector *lep, std::string updown) {
    // this syst is called PTDEPENDENCY by MCP
    TH1F *h_loss = h_mu_ptdep;
    TH1F *h_flat = NULL;
    if (updown == "up")
        h_flat = h_mu_flatness_up;
    if (updown == "down")
        h_flat = h_mu_flatness_dn;

    int bin_loss = h_loss->FindBin(fabs(lep->Eta()));
    int bin_flat = h_flat->FindBin(lep->Pt() / 1000);

    double eloss_syst =
        std::fabs(h_loss->GetBinContent(bin_loss) * lep->Pt() / 1.0e6);

    std::string type;
    double syst = 1.;
    if (lep->Pt() / 1000 < 200) {
        syst = eloss_syst;
        type = "loss, pt<200";
    } else {
        double abs_err = h_flat->GetBinError(bin_flat);
        if (eloss_syst < abs_err || abs_err == 0 || lep->Pt() / 1000. > 500.) {
            syst = eloss_syst;
            type = "loss, abserr";
        } else {
            syst = h_flat->GetBinContent(bin_flat);
            type = "flat";
        }
    }
    // if(lep->Pt()/1000 > 200) std::cout << updown << "  "<< syst<<  "  " <<
    // type
    // <<  " bin_loss, bin_flat:  "<< bin_loss<< " , " << bin_flat << "   pt,
    // eta:
    // " << lep->Pt()/1000<< " " <<lep->Eta() << std::endl;
    return syst;
}

double LocalSF::toMuTrigPhi(double eta, double phi) {
    // Muon trigger sectors are binned asymmetrically in phi, in different ways
    // for barrel and endcap, thus the trigger SF maps are also binned like
    // this.
    // Need to convert regular phi to trigger sector phi to find the proper bin
    // on
    // the efficiency and SF maps.
    // barrel trigger sector phi bins
    //-2.9453  -2.1598 -0.9817  -0.1963  0.9817  2.1598  3.3380
    // endcap trigger sector phi bins
    //-3.403392 -2.87979325 -2.3561945 -1.83259575 -1.308997 -0.78539825
    //-0.2617995 0.26179925 0.785398 1.30899675 1.8325955 2.35619425 2.879793

    double triggerphi = phi;

    // barrel
    if (fabs(eta) < 1.05) {
        if (phi < -2.9453)
            triggerphi = triggerphi + 2 * TMath::Pi();
    }
    // endcap
    if (fabs(eta) >= 1.05) {
        if (phi > 2.879793)
            triggerphi = triggerphi - 2 * TMath::Pi();
    }

    return triggerphi;
}

void LocalSF::getMuonRecoHists(TString Name, TFile *sffile, int index) {

    std::cout << "Loading user mu Reco sf: " << Name << std::endl;
    TString mureconame = Name.Replace(0, 5, "");

    // SF_2017 SF_2018

    TString _tmp = mureconame;
    TString murecomceffname = _tmp.Replace(0, 2, "MC_Eff");
    std::cout << "Getting muon reco mc eff map: " << murecomceffname
              << std::endl;

    mureco_mceff_v[index] = (TH2F *)sffile->Get(murecomceffname);
    mureco_sf_v[index] = (TH2F *)sffile->Get(mureconame);
    mureco_sfsys_v[index] = DefineMuonSystHist(mureco_sf_v[index], "reco");

    if (std::find(muonsf_usr_dosys.begin(), muonsf_usr_dosys.end(), "reco") !=
        muonsf_usr_dosys.end()) {
        for (auto sys : mu_recosf_vars_names) {
            TString _tmp_sys = mureconame;

            std::string _sys = sys.c_str();
            // systematic is symmetrical, we keep the UP/DN names for the list
            // to run
            // over, but retrieve only one hist from SF file
            // thus get rid of _1UP and _1DN
            if (_sys.find("SYM") != std::string::npos)
                _sys.replace(sys.length() - 4, 4, "");

            // changing to common convention for sys names, 1UP and 1DN (MCP
            // style)
            // become up/down. this is relevant for histograms
            // in the variation folder
            string hm_sys = sys;
            if (hm_sys.find("1UP") != std::string::npos)
                hm_sys.replace(hm_sys.find("1UP"), 3, "up");
            if (hm_sys.find("1DN") != std::string::npos)
                hm_sys.replace(hm_sys.find("1DN"), 3, "down");

            mu_recosf_vars_v[index]["MuRecoSys_corr_" + hm_sys] =
                (TH2F *)sffile->Get((_tmp_sys.Insert(3, (_sys + "_").c_str())));
            std::cout << "Loading mu Reco sys hist:  " << _tmp_sys << std::endl;
        }

        for (auto hist : mu_recosf_ptsys_hists) {
            TString _tmp_sys = mureconame;
            // mureconame = "SF_2017"    insert eg PtDep_sys to get the name as
            // in MCP
            // SF File:  "SF_PtDep_sys_2017"
            _tmp_sys.Insert(3, (hist + "_").c_str());

            if (hist.find("PtDep_sys") != std::string::npos)
                h_mu_ptdep_v[index] = (TH1F *)sffile->Get(_tmp_sys);
            if (hist.find("PtFlatness_1DN") != std::string::npos)
                h_mu_flatness_dn_v[index] = (TH1F *)sffile->Get(_tmp_sys);
            if (hist.find("PtFlatness_1UP") != std::string::npos)
                h_mu_flatness_up_v[index] = (TH1F *)sffile->Get(_tmp_sys);
        }
    }
}

void LocalSF::pickSFperiod() {
    if (!doMergedMuonRecoMaps)
        return;

    double lumi17 = 44278.5;
    double lumi18 = 59936.12;

    int index = r->Binomial(1, lumi18 / (lumi17 + lumi18));

    mureco_mceff = mureco_mceff_v[index];
    mureco_sf = mureco_sf_v[index];
    mureco_sfsys = mureco_sfsys_v[index];
    mu_recosf_vars = mu_recosf_vars_v[index];
    h_mu_ptdep = h_mu_ptdep_v[index];
    h_mu_flatness_up = h_mu_flatness_up_v[index];
    h_mu_flatness_dn = h_mu_flatness_dn_v[index];
}

void LocalSF::finalize() {
    for (auto _f : sffiles)
        _f->Close();
}

#endif
