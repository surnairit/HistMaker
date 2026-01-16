#ifndef TRUTHSELECTOR_CXX
#define TRUTHSELECTOR_CXX

#include "TruthSelector.h"

int TruthSelector::m_counter = 0;

TruthSelector::TruthSelector(MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, string cutname,
                             string cutfile, ConfigTool* config, double sqrts)
    : Selector(treeIn, treeOut, cutname, cutfile, "Truth", config, true) {

    stringstream ss;
    ss << "truth" << m_counter;
    string selectorName = ss.str();
    m_counter++;

    UpdateTTFNames(selectorName);

    // specific settings for this selector

    // ... which type of kinematics : Born (1), Bare (2), Dressed (3)

    m_kinType = (int)m_config->getIntParam("KINTYPE", 1);

    // ... w -> w/|w|, to remove cross section weights in Powheg

    m_unitWeight = m_config->getIntParam("UNITWEIGHT", 0);

    // ... store smeared variables
    m_sqrts = sqrts;
    m_applySmearing = (bool)m_config->getIntParam("TRUTHSMEARING", 0);
    m_smearingMode = m_config->getIntParam(
        "SMEARINGMODE",
        0);  // 0 = uX,uY (ATLAS); 1 = uPar,uPerp (ATLAS); 2 = CDF; 5 = D0
    m_smearingType = m_config->getIntParam(
        "SMEARINGTYPE", -1);  // -1 = use truth lepton type; 11/13 = override
                              // truth and use electron/muon smearing
    if (m_applySmearing) {
        m_smearing =
            new SmearingTool(123456, m_calibPath + m_calibTag, m_sqrts);
        m_smearing->setElResolScaling(
            m_config->getDoubleParam("SMEARING_ELRESFAC", 1.));
        m_smearing->setMuResolScaling(
            m_config->getDoubleParam("SMEARING_MURESFAC", 1.));
        m_smearing->setUtResolScaling(
            m_config->getDoubleParam("SMEARING_UTRESFAC", 1.));
        m_smearing->Print();
    }

    // to determine sample type
    string filepath = getenv("WZDIR");
    filepath += "/Utils/list_data.txt";
    m_mcpar = new ParamsMC(filepath);
    m_isMCWm = m_isMCWp = m_isMCZ = false;

    // specific settings for this selector
    string correctionFile, source, target, boson;

    // ... mW reweighting
    m_mWReweight = m_config->getIntParam("MW_REWEIGHT", 0);
    if (m_mWReweight) {
        m_massOffset += m_config->getDoubleParam("MW_SHIFTMASS", 0.);
        m_widthOffset += m_config->getDoubleParam("MW_SHIFTWIDTH", 0.);
        m_massNominal =
            m_config->getDoubleParam("MW_NOMINALMASS", constants::Mw() * 1000.);
        m_widthNominal = m_config->getDoubleParam("MW_NOMINALWIDTH",
                                                  constants::Gw() * 1000.);
    }

    // ... pT,y,M reweighting

    m_ptymReweight = m_config->getIntParam("PTYM_REWEIGHT", 0);
    correctionFile = m_calibPath + m_calibTag +
                     m_config->getStringParam("PTYM_CORRFILE", "");
    source = m_config->getStringParam("PTYM_SOURCE", "");
    target = m_config->getStringParam("PTYM_TARGET", "");
    PtYMReweightingTool::RwtMode rwtmode =
        PtYMReweightingTool::toEnum(m_config->getStringParam("PTYM_RWTMODE"));
    if (m_ptymReweight && m_isMC) {
        cout
            << endl
            << "TruthSelector::TruthSelector: Initializing (pT,y,m) reweighting"
            << endl;
        m_ptymReweightingTool =
            new PtYMReweightingTool(source, target, correctionFile, rwtmode);
        bool useabsy = m_config->getIntParam("PTYM_USEABSY", 1);
        m_ptymReweightingTool->setUseAbsY(useabsy);
        m_ptymReweight_useborn = m_config->getIntParam("PTYM_USEBORN", 0);
    }

    m_ptymReweight2 = m_config->getIntParam("PTYM2_REWEIGHT", 0);
    correctionFile = m_calibPath + m_calibTag +
                     m_config->getStringParam("PTYM2_CORRFILE", "");
    source = m_config->getStringParam("PTYM2_SOURCE", "");
    target = m_config->getStringParam("PTYM2_TARGET", "");
    PtYMReweightingTool::RwtMode rwtmode2 =
        PtYMReweightingTool::toEnum(m_config->getStringParam("PTYM2_RWTMODE"));
    if (m_ptymReweight2 && m_isMC) {
        cout << endl
             << "TruthSelector::TruthSelector: Initializing (pT,y,m) Second "
                "reweighting"
             << endl;
        m_ptymReweightingTool2 =
            new PtYMReweightingTool(source, target, correctionFile, rwtmode2);
        bool useabsy = m_config->getIntParam("PTYM2_USEABSY", 1);
        m_ptymReweightingTool2->setUseAbsY(useabsy);
    }

    // ... Ai reweighting

    m_aiReweight = m_config->getIntParam("AI_REWEIGHT", 0);
    correctionFile =
        m_calibPath + m_calibTag + m_config->getStringParam("AI_CORRFILE", "");
    source = m_config->getStringParam("AI_SOURCE", "");
    target = m_config->getStringParam("AI_TARGET", "");
    if (m_aiReweight && m_isMC) {
        cout << endl
             << "TruthSelector : Initializing (A0...A7) reweighting" << endl;
        m_aiReweightingTool =
            new AiReweightingTool(source, target, correctionFile /*, aiList*/);
        bool useabsy = m_config->getIntParam("AI_USEABSY", 1);
        m_aiReweightingTool->setUseAbsY(useabsy);
    }

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUGTRUTH", 0));
    m_firstevt = true;
}

bool TruthSelector::fillAll() {

    if (m_treeOut->truthFilled)
        return true;

    // debug condition
    //   bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    // MC event weight

    m_treeOut->genWeight = (*m_treeIn->EventWeight)["gen"];

    // initialize pT Y reweighting

    if (m_firstevt) {
        if (m_isMC) {
            m_proctype =
                m_mcpar->getProcessTypeByMCID(m_treeIn->mcChannelNumber);
            if (m_proctype == "NotFound")
                m_proctype = m_config->getStringParam("PTYM_PROCTYPE", "");

            if (m_proctype.find("Wminus") != std::string::npos) {
                m_isMCWm = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("W-", m_sqrts);
                if (m_ptymReweightingTool2)
                    m_ptymReweightingTool2->initialize("W-", m_sqrts);
                m_lst =
                    new LineShapeTool(m_massNominal / 1000.,
                                      m_widthNominal / 1000., false, m_DEBUG);

            } else if (m_proctype.find("Wplus") != std::string::npos) {
                m_isMCWp = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("W+", m_sqrts);
                if (m_ptymReweightingTool2)
                    m_ptymReweightingTool2->initialize("W+", m_sqrts);
                m_lst =
                    new LineShapeTool(m_massNominal / 1000.,
                                      m_widthNominal / 1000., false, m_DEBUG);
            } else if (m_proctype == "Zee" || m_proctype == "Zmumu") {
                m_isMCZ = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("Z", m_sqrts);
                if (m_ptymReweightingTool2)
                    m_ptymReweightingTool2->initialize("Z", m_sqrts);
                m_lst = new LineShapeTool(constants::Mz(), constants::Gz(),
                                          true, m_DEBUG);
            }
        }

        m_firstevt = false;
    }

    // charged leptons

    if (m_kinType == 1)  // Born

        for (unsigned int i = 0; i < m_treeIn->tlep_born_pt->size(); i++) {
            TLorentzVector tlv;
            tlv.SetPtEtaPhiE(
                (*m_treeIn->tlep_born_pt)[i], (*m_treeIn->tlep_born_eta)[i],
                (*m_treeIn->tlep_born_phi)[i], (*m_treeIn->tlep_born_e)[i]);
            m_treeOut->genLeptons_tlv.push_back(tlv);
            m_treeOut->genLeptons_type.push_back(
                (*m_treeIn->tlep_born_pdgId)[i]);
            m_treeOut->genLeptons_n++;
        }

    else if (m_kinType == 2)  // Bare

        for (unsigned int i = 0; i < m_treeIn->tlep_dressed_pt->size(); i++) {
            TLorentzVector tlv;
            tlv.SetPtEtaPhiE((*m_treeIn->tlep_dressed_pt)[i],
                             (*m_treeIn->tlep_dressed_eta)[i],
                             (*m_treeIn->tlep_dressed_phi)[i],
                             (*m_treeIn->tlep_dressed_e)[i]);
            m_treeOut->genLeptons_tlv.push_back(tlv);
            m_treeOut->genLeptons_type.push_back(
                (*m_treeIn->tlep_dressed_pdgId)[i]);
            m_treeOut->genLeptons_n++;
        }

    else if (m_kinType == 3)  // Dressed

        for (unsigned int i = 0; i < m_treeIn->tlep_bare_pt->size(); i++) {
            TLorentzVector tlv;
            tlv.SetPtEtaPhiE(
                (*m_treeIn->tlep_bare_pt)[i], (*m_treeIn->tlep_bare_eta)[i],
                (*m_treeIn->tlep_bare_phi)[i], (*m_treeIn->tlep_bare_e)[i]);
            m_treeOut->genLeptons_tlv.push_back(tlv);
            m_treeOut->genLeptons_type.push_back(
                (*m_treeIn->tlep_bare_pdgId)[i]);
            m_treeOut->genLeptons_n++;
        }

    else {

        WHEREAMI();
        std::cout << " -> wrong value for m_kinType (should be 1, 2, 3)"
                  << std::endl;
    }

    // we want the Born kinematics no matter what
    if (((unsigned int)m_treeOut->genLeptons_n) !=
        m_treeIn->tlep_born_pt->size())
        std::cout << "ERROR TruthSelector: Size mismatch for Born leptons! "
                  << m_treeOut->genLeptons_n << " "
                  << m_treeIn->tlep_born_pt->size() << std::endl;
    else {
        for (unsigned int i = 0; i < m_treeIn->tlep_born_pt->size(); i++) {
            TLorentzVector tlv;
            tlv.SetPtEtaPhiE(
                (*m_treeIn->tlep_born_pt)[i], (*m_treeIn->tlep_born_eta)[i],
                (*m_treeIn->tlep_born_phi)[i], (*m_treeIn->tlep_born_e)[i]);
            m_treeOut->genLeptons_born_tlv.push_back(tlv);

            // checks
            if (m_treeOut->genLeptons_type[i] !=
                (*m_treeIn->tlep_born_pdgId)[i])
                std::cout
                    << "ERROR TruthSelector: Type mismatch for Born leptons! "
                    << i << ": " << m_treeOut->genLeptons_type[i] << " "
                    << (*m_treeIn->tlep_born_pdgId)[i] << std::endl;
        }
    }

    // neutral leptons

    for (unsigned int i = 0; i < m_treeIn->tbornneutrino_pt->size(); i++) {
        TLorentzVector tlv;
        tlv.SetPtEtaPhiE(
            (*m_treeIn->tbornneutrino_pt)[i], (*m_treeIn->tbornneutrino_eta)[i],
            (*m_treeIn->tbornneutrino_phi)[i], (*m_treeIn->tbornneutrino_e)[i]);
        m_treeOut->genNeutrinos_tlv.push_back(tlv);
        m_treeOut->genNeutrinos_type.push_back(
            (*m_treeIn->tbornneutrino_pdgId)[i]);
        m_treeOut->genNeutrinos_n++;
    }

    // FSR photons

    for (unsigned int i = 0; i < m_treeIn->tphoton_pt->size(); i++) {
        TLorentzVector tlv;
        tlv.SetPtEtaPhiE(
            (*m_treeIn->tphoton_pt)[i], (*m_treeIn->tphoton_eta)[i],
            (*m_treeIn->tphoton_phi)[i], (*m_treeIn->tphoton_e)[i]);
        m_treeOut->genPhotons_tlv.push_back(tlv);
        m_treeOut->genPhotons_n++;
    }

    // W/Z bosons

    m_treeOut->genBoson_type = m_treeIn->tboson_pdgId;
    //  m_treeOut->genBoson_tlv.SetPtEtaPhiE(m_treeIn->tboson_pt,
    //  m_treeIn->tboson_eta, m_treeIn->tboson_phi, m_treeIn->tboson_e);

    if (m_treeOut->genLeptons_tlv.size() > 0 &&
        m_treeOut->genNeutrinos_tlv.size() > 0) {
        m_treeOut->genBoson_tlv =
            m_treeOut->genLeptons_tlv[0] + m_treeOut->genNeutrinos_tlv[0];
        m_treeOut->genBoson_mT =
            sqrt(2 * m_treeOut->genLeptons_tlv[0].Pt() *
                 m_treeOut->genNeutrinos_tlv[0].Pt() *
                 (1 - cos(m_treeOut->genLeptons_tlv[0].Phi() -
                          m_treeOut->genNeutrinos_tlv[0].Phi())));
    } else if (m_treeOut->genLeptons_tlv.size() > 1) {
        m_treeOut->genBoson_tlv =
            m_treeOut->genLeptons_tlv[0] + m_treeOut->genLeptons_tlv[1];
        m_treeOut->genBoson_mT =
            sqrt(2 * m_treeOut->genLeptons_tlv[0].Pt() *
                 m_treeOut->genLeptons_tlv[1].Pt() *
                 (1 - cos(m_treeOut->genLeptons_tlv[0].Phi() -
                          m_treeOut->genLeptons_tlv[1].Phi())));
        m_treeOut->genPhiStar = TLVUtils::PhiStar(m_treeOut->genLeptons_tlv[0],
                                                  m_treeOut->genLeptons_tlv[1]);

        // Born kinematics
        if (m_treeOut->genLeptons_born_tlv.size() > 1)
            m_treeOut->genBoson_born_tlv = m_treeOut->genLeptons_born_tlv[0] +
                                           m_treeOut->genLeptons_born_tlv[1];
    }

    // fill smeared variables, if requested

    if (m_applySmearing) {

        int seed = m_treeIn->EvtNumber + 123456;
        m_smearing->setRandomSeed(seed);

        for (unsigned int i = 0; i < m_treeOut->genLeptons_tlv.size(); i++) {

            TLorentzVector tlv;
            float offlineWeight = 1.;
            float triggerWeight = 1.;

            if ((m_smearingType == -1 &&
                 fabs(m_treeOut->genLeptons_type[i]) == 11) ||
                m_smearingType == 11) {

                //	cout << "TruthSelection : applying electron smearing" <<
                // endl;
                m_smearing->getElectronSmearing(m_treeOut->genLeptons_tlv[i],
                                                tlv, offlineWeight,
                                                triggerWeight, m_smearingMode);

            } else if ((m_smearingType == -1 &&
                        fabs(m_treeOut->genLeptons_type[i]) == 13) ||
                       m_smearingType == 13) {

                //	cout << "TruthSelection : applying muon smearing" <<
                // endl;
                m_smearing->getMuonSmearing(m_treeOut->genLeptons_tlv[i], tlv,
                                            offlineWeight, triggerWeight,
                                            m_smearingMode);
            }

            m_treeOut->smearedLeptons_tlv.push_back(tlv);
            m_treeOut->smearedLeptons_type.push_back(
                m_treeOut->genLeptons_type[i]);
            m_treeOut->smearedLeptons_offlineWeight.push_back(offlineWeight);
            m_treeOut->smearedLeptons_triggerWeight.push_back(triggerWeight);
            m_treeOut->smearedLeptons_n++;
        }

        if (m_treeOut->smearedLeptons_n == 1) {

            // NB : here, smearedBoson_tlv is really the recoil (ie opposite in
            // phi)

            m_smearing->getPtVSmearing(
                m_treeOut->genBoson_tlv, m_treeOut->smearedLeptons_tlv[0],
                m_treeOut->smearedRecoil_tlv, m_smearingMode);

            m_treeOut->smearedBoson_tlv = m_treeOut->smearedRecoil_tlv;
            TLorentzVector tlv = -(m_treeOut->smearedBoson_tlv +
                                   m_treeOut->smearedLeptons_tlv[0]);
            m_treeOut->smearedNeutrinos_tlv.push_back(tlv);
            if (m_treeOut->genNeutrinos_n == 1)
                m_treeOut->smearedNeutrinos_type.push_back(
                    m_treeOut->genNeutrinos_type[0]);
            else
                m_treeOut->smearedNeutrinos_type.push_back(-99);
            m_treeOut->smearedNeutrinos_n++;
            m_treeOut->smearedBoson_type = m_treeOut->genBoson_type;
            m_treeOut->smearedBoson_mT =
                sqrt(2 * m_treeOut->smearedLeptons_tlv[0].Pt() *
                     m_treeOut->smearedNeutrinos_tlv[0].Pt() *
                     (1 - cos(m_treeOut->smearedLeptons_tlv[0].Phi() -
                              m_treeOut->smearedNeutrinos_tlv[0].Phi())));

            TLVUtils::getProjections(m_treeOut->smearedBoson_tlv,
                                     m_treeOut->genBoson_tlv,
                                     m_treeOut->smearedUParGenBoson,
                                     m_treeOut->smearedUPerpGenBoson);
            TLVUtils::getProjections(m_treeOut->smearedBoson_tlv,
                                     m_treeOut->smearedLeptons_tlv[0],
                                     m_treeOut->smearedUParGenLepton,
                                     m_treeOut->smearedUPerpGenLepton);

        } else if (m_treeOut->smearedLeptons_n == 2) {

            m_smearing->getPtVSmearing(
                m_treeOut->genBoson_tlv, m_treeOut->smearedLeptons_tlv[0],
                m_treeOut->smearedRecoil_tlv, m_smearingMode);

            m_treeOut->smearedBoson_tlv = m_treeOut->smearedLeptons_tlv[0] +
                                          m_treeOut->smearedLeptons_tlv[1];
            m_treeOut->smearedBoson_type = m_treeOut->genBoson_type;
            m_treeOut->smearedBoson_mT =
                sqrt(2 * m_treeOut->smearedLeptons_tlv[0].Pt() *
                     m_treeOut->smearedLeptons_tlv[1].Pt() *
                     (1 - cos(m_treeOut->smearedLeptons_tlv[0].Phi() -
                              m_treeOut->smearedLeptons_tlv[1].Phi())));

            TLVUtils::getProjections(m_treeOut->smearedRecoil_tlv,
                                     m_treeOut->genBoson_tlv,
                                     m_treeOut->smearedUParGenBoson,
                                     m_treeOut->smearedUPerpGenBoson);
            TLVUtils::getProjections(m_treeOut->smearedRecoil_tlv,
                                     m_treeOut->smearedLeptons_tlv[0],
                                     m_treeOut->smearedUParGenLepton,
                                     m_treeOut->smearedUPerpGenLepton);
        }
    }

    // Collins-Soper angles

    double ebeam = 2500;  // has no influence and should be removed from the
                          // functions below!
    if (m_treeOut->genLeptons_n == 1 && m_treeOut->genNeutrinos_n == 1)
        TLVUtils::getCSFAngles(m_treeOut->genLeptons_tlv[0],
                               ((m_treeOut->genLeptons_type[0] > 0) ? -1 : 1),
                               m_treeOut->genNeutrinos_tlv[0], ebeam,
                               m_treeOut->genCosThetaCS, m_treeOut->genPhiCS);
    else if (m_treeOut->genLeptons_n == 2)
        TLVUtils::getCSFAngles(m_treeOut->genLeptons_tlv[0],
                               ((m_treeOut->genLeptons_type[0] > 0) ? -1 : 1),
                               m_treeOut->genLeptons_tlv[1], ebeam,
                               m_treeOut->genCosThetaCS, m_treeOut->genPhiCS);

    // Spam

    if (print_debug) {

        WHEREAMI();

        std::cout << " - Final state leptons (KINTYPE = " << m_kinType
                  << "):" << std::endl;
        for (unsigned int i = 0; i < m_treeOut->genLeptons_tlv.size(); i++)
            std::cout << "  " << i
                      << "  pT = " << m_treeOut->genLeptons_tlv[i].Pt()
                      << "  eta = " << m_treeOut->genLeptons_tlv[i].Eta()
                      << "  phi = " << m_treeOut->genLeptons_tlv[i].Phi()
                      << "  Type (PDG) : " << m_treeOut->genLeptons_type[i]
                      << std::endl;
        std::cout << " - Final state neutrinos:" << std::endl;
        for (unsigned int i = 0; i < m_treeOut->genNeutrinos_tlv.size(); i++)
            std::cout << "  " << i
                      << "  pT = " << m_treeOut->genNeutrinos_tlv[i].Pt()
                      << "  eta = " << m_treeOut->genNeutrinos_tlv[i].Eta()
                      << "  phi = " << m_treeOut->genNeutrinos_tlv[i].Phi()
                      << "  Type (PDG) : " << m_treeOut->genNeutrinos_type[i]
                      << std::endl;
        std::cout << " - Final state photons:" << std::endl;
        for (unsigned int i = 0; i < m_treeOut->genPhotons_tlv.size(); i++)
            std::cout << "  " << i
                      << "  pT = " << m_treeOut->genPhotons_tlv[i].Pt()
                      << "  eta = " << m_treeOut->genPhotons_tlv[i].Eta()
                      << "  phi = " << m_treeOut->genPhotons_tlv[i].Phi()
                      << std::endl;
        std::cout << " - Boson:" << std::endl;
        std::cout << "  pT = " << m_treeOut->genBoson_tlv.Pt()
                  << "  y = " << m_treeOut->genBoson_tlv.Rapidity()
                  << "  phi = " << m_treeOut->genBoson_tlv.Phi()
                  << "  Type (PDG) : " << m_treeOut->genBoson_type << std::endl;

        if (m_kinType == 1) {
            double etot = 0.;
            for (unsigned int i = 0; i < m_treeOut->genLeptons_tlv.size(); i++)
                etot += m_treeOut->genLeptons_tlv[i].E();
            for (unsigned int i = 0; i < m_treeOut->genNeutrinos_tlv.size();
                 i++)
                etot += m_treeOut->genNeutrinos_tlv[i].E();
            std::cout << " - Momentum conservation check : " << std::endl;
            std::cout << "    Sum of lepton/neutrino energies :  " << etot
                      << std::endl;
            std::cout << "    Boson energy :            "
                      << m_treeOut->genBoson_tlv.E() << std::endl;
        }

        if (m_applySmearing) {
            std::cout << " - Smeared leptons:" << std::endl;
            for (unsigned int i = 0; i < m_treeOut->smearedLeptons_tlv.size();
                 i++)
                std::cout << "  " << i
                          << "  pT = " << m_treeOut->smearedLeptons_tlv[i].Pt()
                          << "  eta = "
                          << m_treeOut->smearedLeptons_tlv[i].Eta()
                          << "  phi = "
                          << m_treeOut->smearedLeptons_tlv[i].Phi()
                          << "  Type (PDG) : "
                          << m_treeOut->smearedLeptons_type[i] << std::endl;
            std::cout << " - Smeared neutrinos:" << std::endl;
            for (unsigned int i = 0; i < m_treeOut->smearedNeutrinos_tlv.size();
                 i++)
                std::cout << "  " << i << "  pT = "
                          << m_treeOut->smearedNeutrinos_tlv[i].Pt()
                          << "  eta = "
                          << m_treeOut->smearedNeutrinos_tlv[i].Eta()
                          << "  phi = "
                          << m_treeOut->smearedNeutrinos_tlv[i].Phi()
                          << "  Type (PDG) : "
                          << m_treeOut->smearedNeutrinos_type[i] << std::endl;
        }
    }

    // done

    m_treeOut->truthFilled = true;

    // Event weights : calculate once for every selector instance (will depend
    // on event selection)
    if (!m_weightsFilled) {

        m_treeOut->kinWeight =
            (m_isMC) ? getWeight(Selector::Gen) * getWeight(Selector::Truth)
                     : 1.;
        m_treeOut->truthWeight = (m_isMC) ? getWeight(Selector::Total) : 1.;

        m_weightsFilled = true;
    }

    return true;
}

double TruthSelector::getWeight(Selector::WeightType wtype, unsigned int idx) {

    double weight = 1.;
    if (!m_isMC)  // shouldn't happen, but ok
        return weight;

    if (idx > 0)
        cout << "TruthSelector::getWeight : idx = " << idx << ". Check!"
             << endl;

    // generator weight

    double weight_gen = m_treeOut->genWeight;
    if (m_unitWeight)
        weight_gen /= fabs(weight_gen);

    if (wtype == Selector::Gen)
        return weight_gen;

    // further truth weights (pT, y, Ai)
    double weight_truth = 1.;

    if ((m_isMCZ || m_isMCWp || m_isMCWm) && m_treeOut->truthFilled) {
        // first PTYM reweighter
        if (m_ptymReweightingTool && m_ptymReweight) {
            if (!m_ptymReweight_useborn)
                weight_truth *= m_ptymReweightingTool->GetWeight(
                    m_treeOut->genBoson_tlv.M(), m_treeOut->genBoson_tlv.Pt(),
                    m_treeOut->genBoson_tlv.Rapidity());
            else
                weight_truth *= m_ptymReweightingTool->GetWeight(
                    m_treeOut->genBoson_born_tlv.M(),
                    m_treeOut->genBoson_born_tlv.Pt(),
                    m_treeOut->genBoson_born_tlv.Rapidity());

            // cout<<"!!!!!!!!!!!!!! the truth weight is  !!!!!!!!!!!! "<<
            // weight_truth<<endl;
        }

        // second PTYM reweighter
        if (m_ptymReweightingTool2 && m_ptymReweight2) {
            weight_truth *= m_ptymReweightingTool2->GetWeight(
                m_treeOut->genBoson_tlv.M(), m_treeOut->genBoson_tlv.Pt(),
                m_treeOut->genBoson_tlv.Rapidity());
        }
    }

    // Ai weight
    if (m_aiReweightingTool && m_treeOut->truthFilled) {

        TString aiListZ = m_config->getStringParam("AI_REWLIST_Z", "");
        TString aiListW = m_config->getStringParam("AI_REWLIST_W", "");

        if (m_isMCZ && m_treeOut->genLeptons_tlv.size() > 1) {
            m_aiReweightingTool->SetAiList(aiListZ);
            weight_truth *= m_aiReweightingTool->GetPolarisationWeightZ(
                m_treeOut->genLeptons_tlv[0], m_treeOut->genLeptons_tlv[1],
                ((m_treeOut->genLeptons_type[0] > 0) ? -1 : 1),
                m_sqrts * 1e6 / 2.);
        } else if (m_isMCWp && m_treeOut->genLeptons_tlv.size() != 0 &&
                   m_treeOut->genNeutrinos_tlv.size() != 0) {
            const int cLepPlusCarge = 1;
            m_aiReweightingTool->SetAiList(aiListW);
            weight_truth *= m_aiReweightingTool->GetPolarisationWeightWplus(
                m_treeOut->genLeptons_tlv[0], m_treeOut->genNeutrinos_tlv[0],
                cLepPlusCarge, m_sqrts * 1e6 / 2.);
        } else if (m_isMCWm && m_treeOut->genLeptons_tlv.size() != 0 &&
                   m_treeOut->genNeutrinos_tlv.size() != 0) {
            const int cLepMinCarge = -1;
            m_aiReweightingTool->SetAiList(aiListW);
            weight_truth *= m_aiReweightingTool->GetPolarisationWeightWminus(
                m_treeOut->genLeptons_tlv[0], m_treeOut->genNeutrinos_tlv[0],
                cLepMinCarge, m_sqrts * 1e6 / 2.);
        }
    }

    // mW weight
    if (m_massOffset != 0 || m_widthOffset != 0) {

        double targetMass = m_lst->getLineShape()->getBoson(0)->getMass() +
                            m_massOffset / 1000.;
        double targetWidth = m_lst->getLineShape()->getBoson(0)->getWidth() +
                             m_widthOffset / 1000.;
        weight_truth *= m_lst->reweightMassWidthTo(
            m_treeIn->tparton_pdgId1, m_treeIn->tparton_pdgId2,
            m_treeOut->genBoson_tlv.M() / 1000., targetMass, targetWidth);

        // cout << endl;
        // cout << "Weights : " << weight_gen << " " <<
        // m_lst->reweightMassWidthTo(m_treeIn->tparton_pdgId1,
        // m_treeIn->tparton_pdgId2, m_treeOut->genBoson_tlv.M()/1000.,
        // targetMass, targetWidth) << endl; cout << "Mass :    " <<
        // m_treeOut->genBoson_tlv.M()/1000. << endl; cout << "Start :   " <<
        // m_lst->getLineShape()->getBoson( 0 )->getMass() << " / " <<
        // m_lst->getLineShape()->getBoson( 0 )->getWidth() << endl; cout <<
        // "End :     " << targetMass << " / " << targetWidth << endl;
    }

    if (wtype == Selector::Truth)
        return weight_truth;

    // object weight (in case smearing is applied)

    double weight_object = 1.;
    if (m_treeOut->smearedLeptons_n == 1) {
        weight_object = m_treeOut->smearedLeptons_offlineWeight[0] *
                        m_treeOut->smearedLeptons_triggerWeight[0];
    } else if (m_treeOut->smearedLeptons_n == 2) {
        weight_object = m_treeOut->smearedLeptons_offlineWeight[0] *
                        m_treeOut->smearedLeptons_offlineWeight[1];
        weight_object *=
            1. - (1. - m_treeOut->smearedLeptons_triggerWeight[0]) *
                     (1. - m_treeOut->smearedLeptons_triggerWeight[1]);
    }
    if (wtype == Selector::Leptons)
        return weight_object;

    // total

    double weight_total = weight_gen * weight_truth * weight_object;
    //  cout << "weights " << weight_gen << " " << weight_truth << " " <<
    //  weight_object << " " << weight_total << endl;
    if (wtype == Selector::Total)
        return weight_total;

    return weight;
}

#endif  // TRUTHSELECTOR_CXX
