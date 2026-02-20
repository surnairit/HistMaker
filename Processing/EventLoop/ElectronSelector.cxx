#ifndef ELECTRONSELECTOR_CXX
#define ELECTRONSELECTOR_CXX

#include "ElectronSelector.h"

int ElectronSelector::m_counter = 0;

ElectronSelector::ElectronSelector(MiniTreeMakerCommon* treeIn,
                                   TransientTree* treeOut, string cutname,
                                   string cutfile, ConfigTool* config,
                                   bool isMC, double sqrts, int year,
                                   LocalSF* m_localSF)
    : Selector(treeIn, treeOut, cutname, cutfile, "Electron", config, isMC,
               sqrts, year) {

    stringstream ss;
    ss << "electron" << m_counter;
    string selectorName = ss.str();
    m_counter++;

    m_eleccounter = 0;

    UpdateTTFNames(selectorName);

    // specific settings for this selector

    // ... pT systematic variations from CP tools
    m_elecPtSystCP = m_config->getStringParam("ELECPT_SYST_CP", "");

    // ... user electron SF corrections

    string correctionFile;

    m_userElecSFs = m_config->getIntParam("ELECSF_USR", 0);
    if (m_userElecSFs && m_isMC) {
        cout << endl
             << "ElectronSelector : Initializing Electron SF corrections"
             << endl;
        m_SF = m_localSF;
    }

    // ... user electron calibration corrections

    m_userElecCalib = m_config->getIntParam("ELECCALIB_USR", 0);
    if (m_userElecCalib) {
        cout << endl
             << "Initializing Local Electron momentum corrections" << endl;
        m_momcorr = new MomentumCorrection();
        correctionFile = m_config->getStringParam("ELECCALIB_MOMCORR", "");
        if (correctionFile != "") {
            cout << endl
                 << " - correction data : "
                 << m_calibPath + m_calibTag + correctionFile << endl;
            m_momcorr->initialize(m_calibPath + m_calibTag + correctionFile,
                                  MomentumCorrection::DataRel,
                                  MomentumCorrection::Calo, m_isMC);
        }
        if (m_config->getIntParam("ELECCALIB_USR_ONLYMCandNominal", 0)) {
            m_elecCalibSysVar = MomentumCorrection::toEnum("Nominal");
            m_elecCalibSysBinNb = -1;
            cout << " Electron Calibration : Forcing to use ONLY for MC "
                    "Nominal User-calibrated pT"
                 << endl;

            if (m_config->getStringParam("ELECCALIB_USR_SYSVAR", "Nominal") !=
                "Nominal") {
                cout << "Warning: ELECCALIB_USR_SYSVAR is set to "
                     << m_config->getStringParam("ELECCALIB_USR_SYSVAR",
                                                 "Nominal")
                     << ", but ELECCALIB_USR_ONLYMCandNominal is set to 1. "
                        "Forcing to use ONLY Nominal User-calibrated pT"
                     << endl;
            }
        } else {
            m_elecCalibSysVar = MomentumCorrection::toEnum(
                m_config->getStringParam("ELECCALIB_USR_SYSVAR", "Nominal"));
            m_elecCalibSysBinNb =
                m_config->getIntParam("ELECCALIB_USR_SYSBIN", -1);
        }
    }

    // ... default electron quality cuts (updated during first call to
    // getWeight())

    m_isReqMedium = true;
    m_isReqTight = false;
    m_isIsolated = false;
    m_isTriggerMatched = false;
    m_weightsSet = false;

    // ... iso settings

    iso_topoetcone = m_config->getStringParam("ELECISO_TOPOETCONE", "");
    iso_topoet_minval =
        m_config->getFloatParam("ELECISO_TOPOETCONE_MINVAL", -99999999.);
    iso_topoet_maxval =
        m_config->getFloatParam("ELECISO_TOPOETCONE_MAXVAL", 99999999.);
    iso_topoet_dontdividebypt =
        m_config->getBoolParam("ELECISO_TOPOETCONE_DONTDIVIDEBYPT", false);

    iso_ptvarcone = m_config->getStringParam("ELECISO_PTVARCONE", "");
    iso_ptvar_minval =
        m_config->getFloatParam("ELECISO_PTVARCONE_MINVAL", -99999999.);
    iso_ptvar_maxval =
        m_config->getFloatParam("ELECISO_PTVARCONE_MAXVAL", 99999999.);
    iso_ptvar_dontdividebypt =
        m_config->getBoolParam("ELECISO_PTVARCONE_DONTDIVIDEBYPT", false);
    iso_ptvar_applyptcap =
        m_config->getBoolParam("ELECISO_PTVARCONE_APPLY_PT_CAP", false);

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUGELEC", 0));

    // ... charge flip

    m_chargeFlip = m_config->getIntParam("CHARGEFLIP", 0);

    if (m_chargeFlip && m_isMC) {
        string ChargeCorrectionFile =
            m_calibPath + m_calibTag +
            m_config->getStringParam("CHARGEFLIPFILE", "");
        // m_ChargeFlipTool = new ChargeFlip();
        m_ChargeFlipTool.initialize(ChargeCorrectionFile);
    }
}

bool ElectronSelector::fillSelected() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    m_treeOut->clearElectrons();

    // ... sort and fill selected electrons

    vector<selObject> selObjects;
    for (vector<unsigned int>::iterator it = m_indexPass.begin();
         it != m_indexPass.end(); ++it) {

        double charge = (*m_treeIn->el_charge)[*it];
        double offlineWeight =
            (m_isMC) ? getWeight(Selector::Offline, *it, 0) : 1.;
        double offlineMCEff =
            (m_isMC) ? getWeight(Selector::Offline, *it, 1) : 1.;
        double triggerWeight =
            (m_isMC) ? getWeight(Selector::Trigger, *it, 0) : 1.;
        double triggerMCEff =
            (m_isMC) ? getWeight(Selector::Trigger, *it, 1) : 1.;
        bool triggerMatched = (*m_treeIn->el_trigMatch)[*it];

        double pt = 0.;
        map<string, float>::iterator it_var;

        if (!m_userElecCalib) {
            // CP-calibrated pT (nominal or syst variation)
            if (print_debug) {
                cout << "Start Debugging" << endl;
                cout << "m_userElecCalib = 0" << endl;
                cout << "m_elecPtSystCP.size() = " << m_elecPtSystCP.size()
                     << endl;
                cout << m_elecPtSystCP << endl;
            }
            pt = (*m_treeIn->el_pt)[*it];
            if (m_elecPtSystCP.size() > 0) {
                it_var = (*m_treeIn->el_syspt_vec)[*it].find(m_elecPtSystCP);
                if (it_var != (*m_treeIn->el_syspt_vec)[*it].end()) {
                    pt = (*m_treeIn->el_syspt_vec)[*it][m_elecPtSystCP];
                }
            }
            if (print_debug) {
                cout << "CP-calibrated pT:" << (*m_treeIn->el_pt)[*it] << endl;
                cout << "pT "
                     << " = " << pt << endl;
                cout << " For Reference, uncalibrated pT = " << (*m_treeIn->el_uncalib_pt)[*it]
                     << endl;
            }
        } else {
            // User-calibrated pT (nominal or syst variation)
            if (print_debug)
                cout << "User-calibrated pT:" << endl;

            if (!m_isMC && m_elecCalibSysVar == MomentumCorrection::Nominal) {
                // Data
                if (print_debug)
                    cout << "Data uncalibrated PT : " << (*m_treeIn->el_uncalib_pt)[*it] << "  "
                         << pt << " sysVar: " << m_elecCalibSysVar << " SysBin: "
                         << m_elecCalibSysBinNb << endl;

                if (m_config->getIntParam("ELECCALIB_USR_ONLYMCandNominal",
                                          0)) {
                    if (print_debug)
                        cout << "Forcing to use Nominal CP-calibrated pT Data"
                             << endl;
                    pt = (*m_treeIn->el_pt)[*it];
                    // Be careful, this is not a bug! if
                    // ELECCALIB_USR_ONLYMCandNominal is set to 1, we force
                    // the use of the CP calibrated ET for Data.
                } else {
                    pt = m_momcorr->getScaleCorrection(
                        (*m_treeIn->el_uncalib_pt)[*it],
                        (*m_treeIn->el_eta)[*it]);
                }
                if (print_debug)
                    cout << "Data Uncalibrated PT : " << (*m_treeIn->el_uncalib_pt)[*it]
                         << " -> Calibrated PT : " << pt << " sysVar: " << m_elecCalibSysVar << " SysBin: "
                         << m_elecCalibSysBinNb << endl;

            } else if (m_isMC) {

                if (print_debug)
                    cout << "MC Uncalibrated pT : " << (*m_treeIn->el_uncalib_pt)[*it] << " "
                         << pt << " CalibSYsVar: " << m_elecCalibSysVar << " CalibSysBinNb: "
                         << m_elecCalibSysBinNb << " " << selObjects.size()
                         << endl;

                // when seed=-1, seed increments normally in m_momcorr.
                // Reseed every 1000th electron.
                int seed = -1;
                if (m_eleccounter % 1000 == 0)
                    seed = ULong_t(m_treeIn->EvtNumber) +
                           (ULong_t(m_treeIn->mcChannelNumber) - 299999) *
                               10000001 +
                           ULong_t(selObjects.size()) * 123456;
                pt = m_momcorr->getResolutionCorrection(
                    (*m_treeIn->el_uncalib_pt)[*it], (*m_treeIn->el_eta)[*it],
                    m_elecCalibSysVar, m_elecCalibSysBinNb, seed);

                if (print_debug)
                    cout << "MC - after calibration correction: "
                         << (*m_treeIn->el_uncalib_pt)[*it] << " -> " << pt
                         << endl;

                if (m_elecCalibSysVar > MomentumCorrection::Nominal &&
                    m_elecCalibSysVar < MomentumCorrection::aUp) {
                    if (print_debug)
                        cout << "applying syst " << m_elecCalibSysVar << " -> "
                             << pt << endl;
                    pt = m_momcorr->getScaleCorrection(
                        pt, (*m_treeIn->el_eta)[*it], m_elecCalibSysVar,
                        m_elecCalibSysBinNb);
                }

                if (print_debug)
                    cout << "after syst " << pt << endl;
            }
        }

        if (print_debug) {
            cout << "Calibrated Electron Pt" << endl;
            cout << "Electron Pt= " << pt << endl;
        }

        bool passtopoetIso = passTopoEtConeIso(
            iso_topoetcone, iso_topoet_minval, iso_topoet_maxval,
            (*m_treeIn->el_isolation)[*it], pt, iso_topoet_dontdividebypt);
        bool passptvarIso = passPtVarConeIso(
            iso_ptvarcone, iso_ptvar_minval, iso_ptvar_maxval,
            (*m_treeIn->el_isolation)[*it], pt, iso_ptvar_dontdividebypt,
            iso_ptvar_applyptcap);
        bool isIsolated = passtopoetIso && passptvarIso;

        // isolation for MJ estimation 1/3
        double ptcone20 = ((*m_treeIn->el_isolation)[*it])["ptcone20"];
        double topoetcone20 = ((*m_treeIn->el_isolation)[*it])["topoetcone20"];
        double ptvarcone20topT =
            ((*m_treeIn->el_isolation)[*it])["ptvarcone20"] / pt;
        // end: isolation for MJ estimation

        // Charge Flips for electrons

        if (m_chargeFlip && m_isMC && m_treeIn->tlep_bare_pdgId->size() > 0) {

            // match truth and reco lepton PDGID
            int pdgID = TLVUtils::getMatchedTruthPDGID(
                m_treeIn->tlep_bare_pt, m_treeIn->tlep_bare_eta,
                m_treeIn->tlep_bare_phi, m_treeIn->tlep_bare_pdgId,
                (*m_treeIn->el_eta)[*it], (*m_treeIn->el_phi)[*it]);

            // flip charge according to the scale factors
            if (abs(pdgID) == 11) {
                bool charge_Flip_bool = m_ChargeFlipTool.GetChargeFlipBool(
                    pt, (*m_treeIn->el_eta)[*it], pdgID * charge > 0);
                if (charge_Flip_bool)
                    charge *= -1;
            }
        }

        // end: charge flips

        TLorentzVector tlv;
        tlv.SetPtEtaPhiM(pt, (*m_treeIn->el_eta)[*it], (*m_treeIn->el_phi)[*it],
                         0.511);

        // isolation for MJ estimation 2/3
        // selObject sel = { (*it), charge, offlineWeight, offlineMCEff,
        // triggerWeight, triggerMCEff, triggerMatched, isIsolated, tlv };
        selObject sel = {(*it), charge, offlineWeight,
                         offlineMCEff, triggerWeight, triggerMCEff,
                         triggerMatched, isIsolated, ptcone20,
                         ptvarcone20topT, topoetcone20, tlv};
        // end: isolation for MJ estimation
        selObjects.push_back(sel);
    }
    sort(selObjects.begin(), selObjects.end());

    m_treeOut->elcut_n = selObjects.size();
    for (unsigned int i = 0; i < selObjects.size(); i++) {

        m_treeOut->elcut_index.push_back(selObjects[i].index);
        m_treeOut->elcut_charge.push_back(selObjects[i].charge);
        m_treeOut->elcut_offlineWeight.push_back(selObjects[i].offlineWeight);
        m_treeOut->elcut_offlineMCEff.push_back(selObjects[i].offlineMCEff);
        m_treeOut->elcut_triggerWeight.push_back(selObjects[i].triggerWeight);
        m_treeOut->elcut_triggerMCEff.push_back(selObjects[i].triggerMCEff);
        m_treeOut->elcut_triggerMatched.push_back(selObjects[i].triggerMatched);
        m_treeOut->elcut_isIsolated.push_back(selObjects[i].isIsolated);
        // isolation for MJ estimation 3/3
        m_treeOut->elcut_ptcone20.push_back(selObjects[i].ptcone20);
        m_treeOut->elcut_topoetcone20.push_back(selObjects[i].topoetcone20);
        m_treeOut->elcut_ptvarcone20topT.push_back(
            selObjects[i].ptvarcone20topT);
        // end: isolation for MJ estimation
        m_treeOut->elcut_tlv.push_back(selObjects[i].tlv);
    }

    // store the ID of the slected electrons:
    for (unsigned int i = 0; i < m_treeOut->elcut_tlv.size(); i++) {
        m_treeOut->elcut_TightID.push_back(
            (*m_treeIn->el_isTight)[m_treeOut->elcut_index[i]]);
        m_treeOut->elcut_MediumID.push_back(
            (*m_treeIn->el_isMedium)[m_treeOut->elcut_index[i]]);
    }

    // ... spam

    if (print_debug) {

        WHEREAMI();

        std::cout << " - Preselected electron candidates (el_*):" << std::endl;
        for (unsigned int i = 0; i < m_treeIn->el_pt->size(); i++) {
            std::cout << "  " << i << "  pT = " << (*m_treeIn->el_pt)[i]
                      << "  eta = " << (*m_treeIn->el_eta)[i]
                      << "  phi = " << (*m_treeIn->el_phi)[i]
                      << "  removed/replaced : " << (*m_treeIn->el_inrecoil)[i]
                      << "  ID : " << (*m_treeIn->el_isTight)[i] << std::endl;
            std::cout << "     Isolation : " << std::endl;
            std::map<std::string, float>::iterator it;
            for (it = (*m_treeIn->el_isolation)[i].begin();
                 it != (*m_treeIn->el_isolation)[i].end(); it++)
                std::cout << "       " << it->first << " " << it->second
                          << std::endl;
        }
        std::cout << " - Selected candidates (elcut_*):" << std::endl;
        for (unsigned int i = 0; i < m_treeOut->elcut_tlv.size(); i++)
            std::cout << "  " << i << "  pT = " << m_treeOut->elcut_tlv[i].Pt()
                      << "  eta = " << m_treeOut->elcut_tlv[i].Eta()
                      << "  index : " << m_treeOut->elcut_index[i]
                      << "  inRecoil : "
                      << (*m_treeIn->el_inrecoil)[m_treeOut->elcut_index[i]]
                      << std::endl;
    }

    // done

    m_eleccounter++;
    return true;
}

double ElectronSelector::getWeight(Selector::WeightType wtype, unsigned int idx,
                                   int mode) {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    if (!m_isMC)
        return 1.;

    if (!m_weightsSet) {

        // define here the electron quality cuts, and set scale factors
        // accordingly re-think about this sometime. Guess this analyzing the
        // applied cuts, or via a switch?

        // TODO Remove this : set required quality via a switch; load cuts and
        // read SFs accordingly.

        string cut = getCutMgr()->finalCut().GetTitle();
        if (cut.find("el_isTight") != std::string::npos) {
            m_isReqTight = true;
            m_isReqMedium = false;
        }
        if (cut.find("el_isolation") != std::string::npos)
            m_isIsolated = true;
        if (cut.find("el_trigMatch") != std::string::npos)
            m_isTriggerMatched = true;

        // just to have the information about which selection we apply available
        // in the treeOut
        //     m_treeOut->el_quality = m_isReqMedium ? 0 : 1;

        WHEREAMI_INFO();
        cout << "  Electron quality requirements: " << endl;
        cout << "    - Medium / Tight :  " << m_isReqMedium << " / "
             << m_isReqTight << endl;
        cout << "    - Isolation :       " << m_isIsolated << endl;
        cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
        cout << "  Applying corresponding scale factors." << endl;
        if (print_debug)
            cout << "Cut : " << cut << endl;

        m_weightsSet = true;
    }

    double weightReco = (*m_treeIn->el_recosf)[idx];
    double weightID = 1., weightIso = 1., weightTrig = 1.;

    if (m_isReqMedium) {

        if (!m_userElecSFs) {

            if (mode == 0) {
                weightID = (*m_treeIn->el_medium_idsf)[idx];
                weightIso = (*m_treeIn->el_medium_isosf)[idx];
                weightTrig = (*m_treeIn->el_medium_trigsf)[idx];
            } else if (mode == 1) {
                weightID = 1.;   // when available :
                                 // (*m_treeIn->el_medium_idmceff)[idx];
                weightIso = 1.;  // when available :
                                 // (*m_treeIn->el_medium_isomceff)[idx];
                weightTrig = (*m_treeIn->el_medium_trigmceff)[idx];
            }

        } else {

            TLorentzVector tlv;
            tlv.SetPtEtaPhiM((*m_treeIn->el_pt)[idx], (*m_treeIn->el_eta)[idx],
                             (*m_treeIn->el_phi)[idx], 0.511);
            weightReco = m_SF->GetElecSF(&tlv, "reco");
            weightIso = m_SF->GetElecSF(&tlv, "iso");
            weightID = m_SF->GetElecSF(&tlv, "id");
            weightTrig = m_SF->GetElecSF(&tlv, "trig");
        }

    } else if (m_isReqTight) {

        if (!m_userElecSFs) {

            if (mode == 0) {
                weightID = (*m_treeIn->el_tight_idsf)[idx];
                weightIso = (*m_treeIn->el_tight_isosf)[idx];
                weightTrig = (*m_treeIn->el_tight_trigsf)[idx];
            } else if (mode == 1) {
                weightID = 1.;   // when available :
                                 // (*m_treeIn->el_medium_idmceff)[idx];
                weightIso = 1.;  // when available :
                                 // (*m_treeIn->el_medium_isomceff)[idx];
                weightTrig = (*m_treeIn->el_tight_trigmceff)[idx];
            }

        } else {

            TLorentzVector tlv;
            tlv.SetPtEtaPhiM((*m_treeIn->el_pt)[idx], (*m_treeIn->el_eta)[idx],
                             (*m_treeIn->el_phi)[idx], 0.511);
            weightReco = m_SF->GetElecSF(&tlv, "reco");
            weightIso = m_SF->GetElecSF(&tlv, "iso");
            weightID = m_SF->GetElecSF(&tlv, "id");
            weightTrig = m_SF->GetElecSF(&tlv, "trig");
        }
    }

    if (wtype == Selector::Reco)
        return weightReco;

    if (wtype == Selector::ID)
        return weightID;

    if (wtype == Selector::Iso)
        return weightIso;

    if (wtype == Selector::Trigger)
        return weightTrig;

    double weight = weightReco * weightID;

    if (m_isIsolated)
        weight *= weightIso;

    if (wtype == Selector::Offline)
        return weight;

    if (m_isTriggerMatched)
        weight *= weightTrig;

    if (print_debug) {

        WHEREAMI();

        cout << "  Electron index " << idx << endl;
        cout << "  Quality requirements: " << endl;
        cout << "    - Medium / Tight :  " << m_isReqMedium << " / "
             << m_isReqTight << endl;
        cout << "    - Isolation :       " << m_isIsolated << endl;
        cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
        cout << "  Scale factors: " << endl;
        cout << "    - reco :           " << (*m_treeIn->el_recosf)[idx]
             << endl;
        cout << "    - medium :         " << (*m_treeIn->el_medium_idsf)[idx]
             << endl;
        cout << "    - tight :          " << (*m_treeIn->el_tight_idsf)[idx]
             << endl;
        cout << "    - iso/medium :     " << (*m_treeIn->el_medium_isosf)[idx]
             << endl;
        cout << "    - iso/tight :      " << (*m_treeIn->el_tight_isosf)[idx]
             << endl;
        cout << "    - trigger/medium : " << (*m_treeIn->el_medium_trigsf)[idx]
             << endl;
        cout << "    - trigger/tight :  " << (*m_treeIn->el_tight_trigsf)[idx]
             << endl;
        cout << "  Weights: " << endl;
        cout << "    - weight type :     " << wtype << endl;
        cout << "    - Reco weight :     " << weightReco << endl;
        cout << "    - ID weight :       " << weightID << endl;
        cout << "    - Iso weight :      " << weightIso << endl;
        cout << "    - Trigger weight :  " << weightTrig << endl;
        cout << "    - final weight :    " << weight << endl;
    }

    return weight;
}

#endif  // ELECTRONSELECTOR_CXX
