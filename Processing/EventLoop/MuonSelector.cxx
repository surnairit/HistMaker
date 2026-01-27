#ifndef MUONSELECTOR_CXX
#define MUONSELECTOR_CXX

#include "MuonSelector.h"

#include "Utils/TLVUtils.h"

int MuonSelector::m_counter = 0;

constexpr double mumass = 105.658;

MuonSelector::MuonSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                           string cutname, string cutfile, ConfigTool* config,
                           bool isMC, double sqrts, int year,
                           LocalSF* m_localSF)
    : Selector(treeIn, treeOut, cutname, cutfile, "Muon", config, isMC, sqrts,
               year) {

    stringstream ss;
    ss << "muon" << m_counter;
    string selectorName = ss.str();
    m_counter++;

    UpdateTTFNames(selectorName);

    // specific settings for this selector

    // ... kinematic

    m_kinType = toEnum(m_config->getStringParam("MUON_KINTYPE", "CB"));
    string trktype;
    if (m_kinType == CB || m_kinType == CB_uncalib)
        trktype = "CB";
    else if (m_kinType == ID || m_kinType == ID_uncalib)
        trktype = "ID";

    // ... pT systematic variations from CP tools

    m_muonPtSystCP = m_config->getStringParam("MUONPT_SYST_CP", "");

    // ... user muon SF corrections

    m_userMuonSFs = m_config->getIntParam("MUONSF_USR", 0);
    if (m_userMuonSFs && m_isMC) {

        cout << endl
             << "MuonSelector : Initializing Muon SF corrections" << endl;

        m_SF = m_localSF;
    }

    // ... user muon calibration corrections

    m_userMuonCalib = m_config->getIntParam("MUONCALIB_USR", 0);
    if (m_userMuonCalib) {

        // define defaults
        int yr = m_year - 2000;
        string sagdir_default = "";  // empty = default = $WZDIR/CalibCorr
        string mc16de = (yr == 17) ? "mc16d" : "mc16e";
        string sagfile_default = "muons/SagittaBias_Pseudomass_r21/Data" + to_string(yr) + "_vs_" + mc16de + "_minimalVars.root";
        string saghist_default = "dSagitta_withD0_" + trktype + "_m40_180";
        string saghist_err_default = "dSagittaErr_withD0_" + trktype + "_m40_180";
        string wkmfile_default = "muons/WeakModes_Run2_r21/Maps_BRs/" +
                                 trktype + "_" + to_string(yr) + "_Map.root";
        string momfile_default =
            "muons/ScaleRes_MatrixMethod/DiagJpsiQuasiDiagZ/" + trktype + "_" +
            to_string(yr) + ".root";

        string scaleres_style_default = "Wmass";
        // By default, the sagitta bias correction style is identical to the
        // scale-resolution one
        string sagcorr_style_default =
            m_config->getStringParam("MUONCALIB_STYLE", scaleres_style_default);

        // sagitta corrections
        cout << endl
             << "Initializing Muon Sagitta corrections" << endl;
        m_sagcorr = new SagittaCorrection();

        m_muonSagittaBiasSysVar = SagittaCorrection::toEnum(
            m_config->getStringParam("MUONCALIB_SAGCORR_SYSVAR", "Nominal"));
        m_muonSagittaBiasSysBinNb =
            m_config->getIntParam("MUONCALIB_SAGCORR_SYSBIN", -1);

        bool ondata = m_config->getIntParam("MUONCALIB_SAG_ONDATA", 1);

        string correctionDir_sagitta =
            m_config->getStringParam("MUONCALIB_SAG_DIR", sagdir_default);
        string correctionFile_sagitta =
            m_config->getStringParam("MUONCALIB_SAG_FILE", sagfile_default);
        m_histo_name_sagitta =
            m_config->getStringParam("MUONCALIB_SAG_HIST", saghist_default);
        m_histo_name_uncoffset = m_config->getStringParam(
            "MUONCALIB_SAGCORR_HISTONAME_UNC", saghist_err_default);
        m_CalibrationStyle_sagcorr = m_config->getStringParam(
            "MUONCALIB_SAGCORR_STYLE", sagcorr_style_default);
        if (correctionFile_sagitta != "") {
            string corrfile = correctionDir_sagitta + correctionFile_sagitta;
            // if this is a relative path, prepend the calib path
            if (corrfile[0] != '/')
                corrfile = m_calibPath + m_calibTag + correctionFile_sagitta;
            cout << endl
                 << " - correction data : " << corrfile
                 << "  read Sagitta Histogram : " << m_histo_name_sagitta
                 << "  and Unc histogram(if you dont have uncertainties just "
                    "put a dummy histogram here in the file) : "
                 << m_histo_name_uncoffset << endl;
            cout << " sagitta correction style: " << m_CalibrationStyle_sagcorr
                 << endl;
            cout << endl
                 << " - apply on data : " << ondata << endl;
            m_sagcorr->initialize(corrfile, m_histo_name_sagitta,
                                  m_histo_name_uncoffset,
                                  m_CalibrationStyle_sagcorr, ondata);
        } else {
            delete m_sagcorr;
            m_sagcorr = NULL;
        }

        // weak modes

        m_userWeakModeCorr = false;
        string weakmodecorr_file =
            m_config->getStringParam("MUONCALIB_WKM_FILE", wkmfile_default);
        bool applyOnData = m_config->getIntParam("MUONCALIB_WKM_ONDATA", 1);
        if (weakmodecorr_file != "" && (m_isMC != applyOnData)) {
            m_userWeakModeCorr = true;
            string corrfile = weakmodecorr_file;
            // if this is a relative path, prepend the calib path
            if (corrfile[0] != '/')
                corrfile = m_calibPath + m_calibTag + weakmodecorr_file;
            m_wmcorr.initialize(corrfile, trktype, m_isMC, applyOnData);
        }

        // scale and resolution corrections
        m_userMuonCalib_scale_res =
            m_config->getIntParam("MUONCALIB_USR_SCALE_RES", 0);
        if (m_userMuonCalib_scale_res) {
            cout << endl
                 << "Initializing Muon momentum corrections" << endl;
            m_momcorr = new MomentumCorrection();
            string correctionFile_calib =
                m_config->getStringParam("MUONCALIB_MOMCORR", momfile_default);
            m_CalibrationStyle = m_config->getStringParam(
                "MUONCALIB_STYLE", scaleres_style_default);
            bool dostep2 = m_config->getIntParam("MUONCALIB_DOSTEPTWO", 1);
            if (correctionFile_calib != "") {
                string corrfile = correctionFile_calib;
                // if this is a relative path, prepend the calib path
                if (corrfile[0] != '/')
                    corrfile = m_calibPath + m_calibTag + correctionFile_calib;
                // get the suffix for systematics
                string systsuffix =
                    m_config->getStringParam("MUONCALIB_SYST_SUFFIX", "");
                cout << endl
                     << " - correction file : " << corrfile << endl;
                cout << endl
                     << " - syst. suffix for histos : " << systsuffix << endl
                     << " - do step 2 of corr. : " << dostep2 << endl;
                m_momcorr->initialize(corrfile,
                                      (m_CalibrationStyle == "ErrorScaling"
                                           ? MomentumCorrection::DataRel
                                           : MomentumCorrection::MCRel),
                                      MomentumCorrection::Tracker, m_isMC,
                                      m_CalibrationStyle, systsuffix);
                m_momcorr->setDoStep2(dostep2);
                std::cout << "CALIBRATION IS GOING GOOD" << std::endl;
            }
        }

        m_muonCalibSysVar = MomentumCorrection::toEnum(m_config->getStringParam(
            "MUONCALIB_USR_SYSVAR",
            "Nominal"));  // To the the variation, nominal up or down
        m_muonCalibSysBinNb = m_config->getIntParam(
            "MUONCALIB_USR_SYSBIN",
            -1);  //************** Not sure about these lines.
    }

    // ... store soft muons?

    m_storeSoftMuons = m_config->getIntParam("STORESOFTMUONS", 0);

    // ... default muon quality cuts (updated during first call to getWeight())

    m_isReqMedium = true;
    m_isReqTight = false;
    m_isIsolated = false;
    m_isTriggerMatched = false;
    m_weightsSet = false;

    // iso settings
    iso_topoetcone = m_config->getStringParam("MUONISO_TOPOETCONE", "");
    iso_topoet_minval =
        m_config->getFloatParam("MUONISO_TOPOETCONE_MINVAL", -99999999.);
    iso_topoet_maxval =
        m_config->getFloatParam("MUONISO_TOPOETCONE_MAXVAL", 99999999.);
    iso_topoet_dontdividebypt =
        m_config->getBoolParam("MUONISO_TOPOETCONE_DONTDIVIDEBYPT", false);

    iso_ptvarcone = m_config->getStringParam("MUONISO_PTVARCONE", "");
    iso_ptvar_minval =
        m_config->getFloatParam("MUONISO_PTVARCONE_MINVAL", -99999999.);
    iso_ptvar_maxval =
        m_config->getFloatParam("MUONISO_PTVARCONE_MAXVAL", 99999999.);
    iso_ptvar_dontdividebypt =
        m_config->getBoolParam("MUONISO_PTVARCONE_DONTDIVIDEBYPT", false);
    iso_ptvar_applyptcap =
        m_config->getBoolParam("MUONISO_PTVARCONE_APPLY_PT_CAP", false);

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUGMUON", 0));

    m_ignoreRecoil = m_config->getIntParam("IGNORE_RECOIL", 0);
}

MuonSelector::~MuonSelector() {
    if (m_sagcorr)
        delete m_sagcorr;
    if (m_momcorr)
        delete m_momcorr;
}

bool MuonSelector::fillSelected() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    m_treeOut->clearMuons();

    // ... sort and fill selected muons
    vector<selObject> selObjects;
    for (vector<unsigned int>::iterator it = m_indexPass.begin();
         it != m_indexPass.end(); ++it) {

        double charge = (*m_treeIn->mu_charge)[*it];
        double offlineWeight =
            (m_isMC) ? getWeight(Selector::Offline, *it, 0) : 1.;
        double offlineMCEff =
            (m_isMC) ? getWeight(Selector::Offline, *it, 1) : 1.;
        double triggerWeight =
            (m_isMC) ? getWeight(Selector::Trigger, *it, 0) : 1.;
        double triggerMCEff =
            (m_isMC) ? getWeight(Selector::Trigger, *it, 1) : 1.;
        bool triggerMatched = (*m_treeIn->mu_trigMatch)[*it];

        double pt = (*m_treeIn->mu_pt)[*it];
        double eta = (*m_treeIn->mu_eta)[*it];
        double phi = (*m_treeIn->mu_phi)[*it];
        if (m_kinType == MS) {
            pt = (*m_treeIn->mu_mspt)[*it];
            if (m_treeIn->mu_uncalib_mseta &&
                m_treeIn->mu_uncalib_mseta->size() > 0)
                eta = (*m_treeIn->mu_uncalib_mseta)[*it];
            if (m_treeIn->mu_uncalib_msphi &&
                m_treeIn->mu_uncalib_msphi->size() > 0)
                phi = (*m_treeIn->mu_uncalib_msphi)[*it];
        } else if (m_kinType == ID) {
            pt = (*m_treeIn->mu_idpt)[*it];
            if (m_treeIn->mu_uncalib_ideta &&
                m_treeIn->mu_uncalib_ideta->size() > 0)
                eta = (*m_treeIn->mu_uncalib_ideta)[*it];
            if (m_treeIn->mu_uncalib_idphi &&
                m_treeIn->mu_uncalib_idphi->size() > 0)
                phi = (*m_treeIn->mu_uncalib_idphi)[*it];
        } else if (m_kinType == CB_uncalib) {
            pt = (*m_treeIn->mu_uncalib_pt)[*it];
        } else if (m_kinType == MS_uncalib) {
            pt = (*m_treeIn->mu_uncalib_mspt)[*it];
            if (m_treeIn->mu_uncalib_mseta &&
                m_treeIn->mu_uncalib_mseta->size() > 0)
                eta = (*m_treeIn->mu_uncalib_mseta)[*it];
            if (m_treeIn->mu_uncalib_msphi &&
                m_treeIn->mu_uncalib_msphi->size() > 0)
                phi = (*m_treeIn->mu_uncalib_msphi)[*it];
        } else if (m_kinType == ID_uncalib) {
            pt = (*m_treeIn->mu_uncalib_idpt)[*it];
            if (m_treeIn->mu_uncalib_ideta &&
                m_treeIn->mu_uncalib_ideta->size() > 0)
                eta = (*m_treeIn->mu_uncalib_ideta)[*it];
            if (m_treeIn->mu_uncalib_idphi &&
                m_treeIn->mu_uncalib_idphi->size() > 0)
                phi = (*m_treeIn->mu_uncalib_idphi)[*it];
        }
        if (m_muonPtSystCP.size() > 0)
            pt = (*m_treeIn->mu_syspt_vec)[*it][m_muonPtSystCP];
        if (m_userMuonCalib) {

            // ... sagitta bias
            // if(!m_isMC) { // apply only on MC
            // 	pt = m_sagcorr->getSagittaCorrection(pt,
            // (*m_treeIn->mu_eta)[*it], charge);
            if (print_debug)
                cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                     << m_treeIn->EvtNumber << " before sagitta: pt " << pt
                     << " eta " << eta << " phi " << phi << endl;
            if (m_sagcorr) {
                if (m_muonSagittaBiasSysVar == SagittaCorrection::Nominal) {
                    // in principle a bit useless to
                    // separate Nominal from the rest
                    pt = m_sagcorr->getSagittaCorrection(pt, eta, phi, charge,
                                                         m_isMC);

                } else if (m_muonSagittaBiasSysVar > SagittaCorrection::Nominal &&
                           m_muonSagittaBiasSysVar < SagittaCorrection::None) {
                    if (print_debug)
                        cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                             << m_treeIn->EvtNumber << " applying syst "
                             << m_muonSagittaBiasSysVar << "muon eta =  " << eta
                             << endl
                             << "Nominal correction = "
                             << m_sagcorr->getSagittaCorrection(pt, eta, phi,
                                                                charge, m_isMC)
                             << " -> pt after: " << pt << endl
                             << endl;
                    pt = m_sagcorr->getSagittaCorrection(
                        pt, eta, phi, charge, m_isMC, m_muonSagittaBiasSysVar,
                        m_muonSagittaBiasSysBinNb);
                    if (print_debug)
                        cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                             << m_treeIn->EvtNumber << " after syst: " << pt
                             << endl;
                }
                if (print_debug)
                    cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                         << m_treeIn->EvtNumber << " after sagitta: pt " << pt
                         << " eta " << eta << " phi " << phi
                         << " (charge: " << charge << ")" << endl;
            }
        }

        // weak mode
        if (m_userWeakModeCorr) {
            if (print_debug)
                cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                     << m_treeIn->EvtNumber << " before weak mode: pt " << pt
                     << " eta " << eta << " phi " << phi << endl;
            TLorentzVector mu_uncor;
            mu_uncor.SetPtEtaPhiM(pt, eta, phi, mumass);
            TLorentzVector mucor = m_wmcorr.correct(mu_uncor);
            pt = mucor.Pt();
            eta = mucor.Eta();
            phi = mucor.Phi();
            if (print_debug)
                cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                     << m_treeIn->EvtNumber << " after weak mode: pt " << pt
                     << " eta " << eta << " phi " << phi << endl;
        }

        if (m_userMuonCalib_scale_res) {
            double ptTrue = -1;  ///  value of -1 when using Error Scaling
                                 ///  will trigger fallback to gaussian smearing
            if (m_isMC) {
                auto p4_truth = TLVUtils::getMatchedTruthTLV(
                    m_treeIn->tlep_bare_pt, m_treeIn->tlep_bare_eta,
                    m_treeIn->tlep_bare_phi, m_treeIn->tlep_bare_pdgId, eta,
                    phi, charge * int(-13));
                if (p4_truth.has_value())
                    ptTrue = p4_truth.value().Pt();
            }
            // ... momentum scale
            if (print_debug)
                cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                     << m_treeIn->EvtNumber
                     << " before scale and resolution: pt " << pt << " eta "
                     << eta << " phi " << phi << endl;
            if (m_muonCalibSysVar == MomentumCorrection::Nominal) {
                pt = m_momcorr->getScaleCorrection(
                    pt, eta, phi, m_muonCalibSysVar, m_muonCalibSysBinNb);
                int seed = -1;  // CAREFULL TO USE THE SAME SEED AS MCP, HAVE TO
                pt = m_momcorr->getResolutionCorrection(
                    pt, eta, phi, m_muonCalibSysVar, m_muonCalibSysBinNb, seed,
                    ptTrue);
                if (print_debug)
                    cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                         << m_treeIn->EvtNumber << " pt after: " << pt << endl;
            } else {
                if (print_debug)
                    cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                         << m_treeIn->EvtNumber
                         << " pt before scale and resolution: " << pt << endl;
                pt = m_momcorr->getScaleCorrection(
                    pt, eta, phi, m_muonCalibSysVar, m_muonCalibSysBinNb);
                int seed = -1;  // CAREFULL TO USE THE SAME SEED AS MCP, HAVE TO
                pt = m_momcorr->getResolutionCorrection(
                    pt, eta, phi, m_muonCalibSysVar, m_muonCalibSysBinNb, seed,
                    ptTrue);
                if (print_debug)
                    std::cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                              << m_treeIn->EvtNumber << " VARIATION-->  "
                              << m_muonCalibSysVar << ", pt after: " << pt
                              << std::endl;
            }
            if (print_debug)
                cout << "MU PT CHECK " << m_treeIn->RunNumber << " "
                     << m_treeIn->EvtNumber
                     << " after scale and resolution: pt " << pt << " eta "
                     << eta << " phi " << phi << " (ptTrue = " << ptTrue << ")"
                     << endl;
        }

        bool passtopoetIso = passTopoEtConeIso(
            iso_topoetcone, iso_topoet_minval, iso_topoet_maxval,
            (*m_treeIn->mu_isolation)[*it], pt, iso_topoet_dontdividebypt);
        bool passptvarIso = passPtVarConeIso(
            iso_ptvarcone, iso_ptvar_minval, iso_ptvar_maxval,
            (*m_treeIn->mu_isolation)[*it], pt, iso_ptvar_dontdividebypt,
            iso_ptvar_applyptcap);
        bool isIsolated = passtopoetIso && passptvarIso;

        // isolation for MJ estimation 1/3
        double ptcone20 = ((*m_treeIn->mu_isolation)[*it])["ptcone20"];
        double topoetcone20 = ((*m_treeIn->mu_isolation)[*it])["topoetcone20"];
        double ptvarcone20topT =
            ((*m_treeIn->mu_isolation)[*it])["ptvarcone20"] / pt;
        // end: isolation for MJ estimation

        TLorentzVector tlv;
        tlv.SetPtEtaPhiM(pt, eta, phi, mumass);

        // isolation for MJ estimation 2/3
        // selObject sel = {(*it), charge, offlineWeight, offlineMCEff,
        // triggerWeight, triggerMCEff, triggerMatched, isIsolated, tlv };
        selObject sel = {(*it), charge, offlineWeight,
                         offlineMCEff, triggerWeight, triggerMCEff,
                         triggerMatched, isIsolated, ptcone20,
                         ptvarcone20topT, topoetcone20, tlv};
        // end: isolation for MJ estimation
        selObjects.push_back(sel);
    }
    sort(selObjects.begin(), selObjects.end());

    m_treeOut->mucut_n = selObjects.size();
    for (unsigned int i = 0; i < selObjects.size(); i++) {
        m_treeOut->mucut_index.push_back(selObjects[i].index);
        m_treeOut->mucut_charge.push_back(selObjects[i].charge);
        m_treeOut->mucut_offlineWeight.push_back(selObjects[i].offlineWeight);
        m_treeOut->mucut_offlineMCEff.push_back(selObjects[i].offlineMCEff);
        m_treeOut->mucut_triggerWeight.push_back(selObjects[i].triggerWeight);
        m_treeOut->mucut_triggerMCEff.push_back(selObjects[i].triggerMCEff);
        m_treeOut->mucut_triggerMatched.push_back(selObjects[i].triggerMatched);
        m_treeOut->mucut_isIsolated.push_back(selObjects[i].isIsolated);
        // isolation for MJ estimation 3/3
        m_treeOut->mucut_ptcone20.push_back(selObjects[i].ptcone20);
        m_treeOut->mucut_topoetcone20.push_back(selObjects[i].topoetcone20);
        m_treeOut->mucut_ptvarcone20topT.push_back(
            selObjects[i].ptvarcone20topT);
        // end: isolation for MJ estimation
        m_treeOut->mucut_tlv.push_back(selObjects[i].tlv);
    }

    // ... fill "soft" muon block : muons that were not removed/replaced in the
    // recoil calculation, AND not selected here

    if (m_storeSoftMuons) {
        TLorentzVector tlv;
        for (int i = 0; i < (int)m_treeIn->incl_mu_eta->size(); i++) {
            tlv.SetPtEtaPhiM(
                (*m_treeIn->incl_mu_pt)[i] - (*m_treeIn->incl_mu_ptloss)[i],
                (*m_treeIn->incl_mu_eta)[i], (*m_treeIn->incl_mu_phi)[i],
                mumass);
            m_treeOut->murem_tlv.push_back(tlv);
            m_treeOut->murem_n++;
        }
    }

    // store the ID of the slected muons:
    for (unsigned int i = 0; i < m_treeOut->mucut_tlv.size(); i++) {
        m_treeOut->mucut_TightID.push_back(
            (*m_treeIn->mu_isTight)[m_treeOut->mucut_index[i]]);
    }

    // ... spam

    if (print_debug) {

        WHEREAMI();

        std::cout << " - Preselected muon candidates (mu_*):" << std::endl;
        for (unsigned int i = 0; i < m_treeIn->mu_pt->size(); i++) {
            double pt = (*m_treeIn->mu_pt)[i];
            double eta = (*m_treeIn->mu_eta)[i];
            double phi = (*m_treeIn->mu_phi)[i];
            if (m_kinType == MS) {
                pt = (*m_treeIn->mu_mspt)[i];
                // eta = (*m_treeIn->mu_uncalib_mseta)[i];
                // phi = (*m_treeIn->mu_uncalib_msphi)[i];
            } else if (m_kinType == ID) {
                pt = (*m_treeIn->mu_idpt)[i];
                // eta = (*m_treeIn->mu_uncalib_ideta)[i];
                // phi = (*m_treeIn->mu_uncalib_idphi)[i];
            } else if (m_kinType == CB_uncalib) {
                pt = (*m_treeIn->mu_uncalib_pt)[i];
            } else if (m_kinType == MS_uncalib) {
                pt = (*m_treeIn->mu_uncalib_mspt)[i];
                // eta = (*m_treeIn->mu_uncalib_mseta)[i];
                // phi = (*m_treeIn->mu_uncalib_msphi)[i];
            } else if (m_kinType == ID_uncalib) {
                pt = (*m_treeIn->mu_uncalib_idpt)[i];
                // eta = (*m_treeIn->mu_uncalib_ideta)[i];
                // phi = (*m_treeIn->mu_uncalib_idphi)[i];
            }

            std::cout << "  " << i << "  pT = " << pt << "  eta = " << eta
                      << "  phi = " << phi;
            if (!m_ignoreRecoil)
                std::cout << "  removed/replaced : "
                          << (*m_treeIn->mu_inrecoil)[i];
            std::cout << "  ID : " << (*m_treeIn->mu_isTight)[i] << std::endl;
            std::cout << "     Isolation : " << std::endl;
            std::map<std::string, float>::iterator it;
            for (it = (*m_treeIn->mu_isolation)[i].begin();
                 it != (*m_treeIn->mu_isolation)[i].end(); it++)
                std::cout << "       " << it->first << " " << it->second
                          << std::endl;
        }
        std::cout << " - Selected candidates (mucut_*):" << std::endl;
        for (unsigned int i = 0; i < m_treeOut->mucut_tlv.size(); i++) {
            std::cout << "  " << i << "  pT = " << m_treeOut->mucut_tlv[i].Pt()
                      << "  eta = " << m_treeOut->mucut_tlv[i].Eta()
                      << "  index : " << m_treeOut->mucut_index[i];
            if (!m_ignoreRecoil)
                std::cout
                    << "  inRecoil : "
                    << (*m_treeIn->mu_inrecoil)[m_treeOut->mucut_index[i]];
            std::cout << std::endl;
        }
        std::cout << " - Inclusive muons (incl_mu_*):" << std::endl;
        for (unsigned int i = 0; i < m_treeIn->incl_mu_pt->size(); i++)
            std::cout << "  " << i << "  pT = " << (*m_treeIn->incl_mu_pt)[i]
                      << "  eta = " << (*m_treeIn->incl_mu_eta)[i]
                      << "  phi = " << (*m_treeIn->incl_mu_phi)[i] << std::endl;
        if (!m_ignoreRecoil) {
            std::cout
                << " - Remaining muons after OR (murem_*, to be added to the "
                   "recoil):"
                << std::endl;
            for (unsigned int i = 0; i < m_treeOut->murem_tlv.size(); i++)
                std::cout << "  " << i
                          << "  pT = " << m_treeOut->murem_tlv[i].Pt()
                          << "  eta = " << m_treeOut->murem_tlv[i].Eta()
                          << std::endl;
        }
    }

    // done
    //

    return true;
}

double MuonSelector::getWeight(Selector::WeightType wtype, unsigned int idx,
                               int mode) {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    if (!m_isMC)
        return 1.;

    if (!m_weightsSet) {

        // define here the muon quality cuts, and set scale factors accordingly
        // re-think about this sometime. Guess this analyzing the applied cuts,
        // or via a switch?

        // TODO Remove this : set required quality via a switch; load cuts and
        // read SFs accordingly.

        string cut = getCutMgr()->finalCut().GetTitle();
        if (cut.find("mu_isTight") != std::string::npos) {
            m_isReqTight = true;
            m_isReqMedium = false;
        }
        if (cut.find("mu_isolation") != std::string::npos)
            m_isIsolated = true;
        if (cut.find("mu_trigMatch") != std::string::npos)
            m_isTriggerMatched = true;

        //    //just to have the information about which selection we apply
        //    available in the treeOut
        // m_treeOut->mu_quality = m_isReqMedium ? 0 : 1;

        WHEREAMI_INFO();
        cout << "  Muon quality requirements: " << endl;
        cout << "    - Medium / Tight :  " << m_isReqMedium << " / "
             << m_isReqTight << endl;
        cout << "    - Isolation :       " << m_isIsolated << endl;
        cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
        cout << "  Applying corresponding scale factors." << endl;
        if (print_debug)
            cout << "Cut : " << cut << endl;

        m_weightsSet = true;
    }

    double weightReco = 1., weightIso = 1., weightTrig = 1.;

    if (m_isReqMedium) {

        if (!m_userMuonSFs) {

            if (mode == 0) {
                weightReco = (*m_treeIn->mu_medium_recosf)[idx];
                weightIso =
                    (*m_treeIn->mu_isosf)[idx];  // same for medium and tight?
                weightTrig =
                    (*m_treeIn->mu_trigsf)[idx];  // same for medium and tight?
            } else if (mode == 1) {
                weightReco = 1.;  // when available :
                                  // (*m_treeIn->mu_medium_recomceff)[idx];
                weightIso =
                    1.;  // when available : (*m_treeIn->mu_isomceff)[idx];
                weightTrig = (*m_treeIn->mu_trigmceff)[idx];
            }

        } else {

            TLorentzVector tlv;
            tlv.SetPtEtaPhiM((*m_treeIn->mu_pt)[idx], (*m_treeIn->mu_eta)[idx],
                             (*m_treeIn->mu_phi)[idx], mumass);
            weightReco = m_SF->GetMuonSF(&tlv, "reco");
            weightIso = m_SF->GetMuonSF(&tlv, "iso");
            weightTrig = m_SF->GetMuonSF(&tlv, "trig");
        }

    } else if (m_isReqTight) {

        if (!m_userMuonSFs) {

            if (mode == 0) {
                weightReco = (*m_treeIn->mu_tight_recosf)[idx];
                weightIso =
                    (*m_treeIn->mu_isosf)[idx];  // same for medium and tight?
                weightTrig =
                    (*m_treeIn->mu_trigsf)[idx];  // same for medium and tight?
            } else if (mode == 1) {
                weightReco = 1.;  // when available :
                                  // (*m_treeIn->mu_tight_recomceff)[idx];
                weightIso =
                    1.;  // when available : (*m_treeIn->mu_isomceff)[idx];
                weightTrig = (*m_treeIn->mu_trigmceff)[idx];
            }

        } else {

            TLorentzVector tlv;
            tlv.SetPtEtaPhiM((*m_treeIn->mu_pt)[idx], (*m_treeIn->mu_eta)[idx],
                             (*m_treeIn->mu_phi)[idx], mumass);
            weightReco = m_SF->GetMuonSF(&tlv, "reco");
            weightIso = m_SF->GetMuonSF(&tlv, "iso");
            weightTrig = m_SF->GetMuonSF(&tlv, "trig");
        }
    }

    // hack, need to remove later. default muon trig SFs from MC files are set
    // to 0, thus messing up the filling of hists
    if (!weightTrig)
        weightTrig = 1.;

    if (wtype == Selector::Reco || wtype == Selector::ID)
        return weightReco;

    if (wtype == Selector::Iso)
        return weightIso;

    if (wtype == Selector::Trigger)
        return weightTrig;

    double weight = weightReco;

    if (m_isIsolated)
        weight *= weightIso;

    if (wtype == Selector::Offline)
        return weight;

    if (m_isTriggerMatched)
        weight *= weightTrig;

    if (print_debug) {

        WHEREAMI();

        cout << "  Muon index " << idx << endl;
        cout << "  Quality requirements: " << endl;
        cout << "    - Medium / Tight :  " << m_isReqMedium << " / "
             << m_isReqTight << endl;
        cout << "    - Isolation :       " << m_isIsolated << endl;
        cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
        cout << "  Scale factors: " << endl;
        cout << "    - medium :          " << (*m_treeIn->mu_medium_recosf)[idx]
             << endl;
        cout << "    - tight :           " << (*m_treeIn->mu_tight_recosf)[idx]
             << endl;
        cout << "    - iso/medium :      " << (*m_treeIn->mu_isosf)[idx]
             << endl;
        cout << "    - iso/tight :       " << (*m_treeIn->mu_isosf)[idx]
             << endl;  // same for medium and tight?
        cout << "    - trigger/medium :  " << (*m_treeIn->mu_trigsf)[idx]
             << endl;
        cout << "    - trigger/tight :   " << (*m_treeIn->mu_trigsf)[idx]
             << endl;  // same for medium and tight?
        cout << "  Calibration Type -->  " << m_CalibrationStyle << endl;
        cout << "  Weights: " << endl;
        cout << "    - weight type :     " << wtype << endl;
        cout << "    - Reco weight :     " << weightReco << endl;
        cout << "    - Iso weight :      " << weightIso << endl;
        cout << "    - Trigger weight :  " << weightTrig << endl;
        cout << "    - final weight :    " << weight << endl;
    }

    std::cout << "MUON WEIGHT: " << weight << std::endl;
    return weight;
}

MuonSelector::KinType MuonSelector::toEnum(std::string kintype) {

    if (kintype == "CB")
        return CB;
    if (kintype == "MS")
        return MS;
    if (kintype == "ID")
        return ID;
    if (kintype == "CB_uncalib")
        return CB_uncalib;
    if (kintype == "MS_uncalib")
        return MS_uncalib;
    if (kintype == "ID_uncalib")
        return ID_uncalib;
    return Unknown;
}

#endif  // MUONSELECTOR_CXX
