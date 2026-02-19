#ifndef TRUTHSELECTOR_CXX
#define TRUTHSELECTOR_CXX

#include "TruthSelector.h"

int TruthSelector::m_counter = 0;

int getBinIndex(double value, const std::vector<int>& binEdges) {
    int binIndex = -1;
    for (size_t i = 0; i < binEdges.size(); i++) {
        if (value >= binEdges[binEdges.size()-1]){//binIndex=binEdges.size()-1;
            continue;}
        if (value >= binEdges[i] && value < binEdges[i + 1]) {
            binIndex = i;
            continue;
        }
    }
    return binIndex;
}

int TruthSelector::Map_truth(bool ismu,int islpt){
    std::vector<double> wpt={0,5,10,15,20,25};
    std::vector<double> eta;
    if(ismu)
      eta={0,0.8,1.4,2.0,2.4};
    else
        eta={0,0.6,1.2,1.8,2.47};
    
    double truth_wpt=m_treeOut->genBoson_tlv.Pt()/1000.;
    double truth_leta=fabs(m_treeOut->genLeptons_tlv[0].Eta());
    //cout<<"ETA = "<<truth_leta<<endl;
    int wptIndex = -1;
    for (int i = 0; i < 5; i++) {
        if(truth_wpt >=25) {wptIndex=5;continue;}//overflow
        else if (truth_wpt >= wpt[i] && truth_wpt < wpt[i+1]) {
            wptIndex = i;
            continue;
        }
    }
    int letaIndex = -1;
    for (int i = 0; i < 4; i++) {
        if(truth_leta >=eta[4]) {letaIndex=4;continue;}//overflow
        if (truth_leta >= eta[i] && truth_leta < eta[i+1]) {
            letaIndex = i;
            continue;
        }
    }
    //BIN
    double mt_truth=m_treeOut->genBoson_mT/1000.;
    double lpt_truth=m_treeOut->genLeptons_tlv[0].Pt()/1000.;
    double nvpt_truth=m_treeOut->genNeutrinos_tlv[0].Pt()/1000.; 
    //bin settings
    std::vector<int> mtbin={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,105,110,115,120,125,130,135,140,145,150,155,160,165,170,175,180,185,190,195,200,210,220,230,240,250,260,270,280,290,300};
    std::vector<int> lptbin={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100};
    //lptbin={0,50,100};
    std::vector<int> nvptbin={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100};

    int mtBinIndex = getBinIndex(mt_truth, mtbin);
    int lptBinIndex = getBinIndex(lpt_truth, lptbin);
    int nvptBinIndex = getBinIndex(nvpt_truth, nvptbin);

    int map=-999;
    if(islpt==1)map=(5*wptIndex+letaIndex)*(lptbin.size()-1)+lptBinIndex;
    else if (islpt==0) map=(5*wptIndex+letaIndex)*(mtbin.size()-1)+mtBinIndex;
    else if (islpt==2) map=(5*wptIndex+letaIndex)*(nvptbin.size()-1)+nvptBinIndex; //neutrino

   /* int bin_index=-9999999;
    if(islpt)bin_index=lptBinIndex;
    else bin_index=mtBinIndex;

    if(bin_index<0) map=-999;
    */
    return map;
    /*if(5*wptIndex+letaIndex>29){
        cout<<"tr INDEX: "<<5*wptIndex+letaIndex<<endl;
        cout<<"wpt INDEX: "<<wptIndex<<endl;
        cout<<"leta INDEX: "<<letaIndex<<endl;
        cout<<"wpt : "<<truth_wpt<<endl;
        cout<<"leta : "<<truth_leta<<endl;
    }
   // return (5*wptIndex+letaIndex);*/
}

TruthSelector::TruthSelector(MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, string cutname,
                             string cutfile, ConfigTool* config, bool isMC,
                             double sqrts, int year)
    : Selector(treeIn, treeOut, cutname, cutfile, "Truth", config, isMC, sqrts,
               year) {

    stringstream ss;
    ss << "truth" << m_counter;
    string selectorName = ss.str();
    m_counter++;

    UpdateTTFNames(selectorName);

    // specific settings for this selector

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUGTRUTH", 0));
    m_firstevt = true;

    // ... which type of kinematics : Born (1), Bare (2), Dressed (3)

    m_kinType = (int)m_config->getIntParam("KINTYPE", 1);

    // ... w -> w/|w|, to remove cross section weights in Powheg

    m_unitWeight = m_config->getIntParam("UNITWEIGHT", 0);

    // ... store smeared variables
    //    m_sqrts = sqrts;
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
        m_ptymReweightingTool = new PtYMReweightingTool(
            source, target, correctionFile, rwtmode, m_DEBUG);
        bool useabsy = m_config->getIntParam("PTYM_USEABSY", 1);
        m_ptymReweightingTool->setUseAbsY(useabsy);
        bool usenorm = m_config->getIntParam("PTYM_USENORM", 1);
        m_ptymReweightingTool->setUseNorm(usenorm);
        bool interpolate = m_config->getIntParam("PTYM_INTERPOLATE", 0);
        m_ptymReweightingTool->setInterpolation(interpolate);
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
        m_aiReweightingTool = new AiReweightingTool(
            source, target, correctionFile, m_DEBUG /*, aiList*/);
        bool useabsy = m_config->getIntParam("AI_USEABSY", 1);
        m_aiReweightingTool->setUseAbsY(useabsy);
        bool interpolate = m_config->getIntParam("AI_INTERPOLATE", 0);
        m_aiReweightingTool->setInterpolation(interpolate);
    }
}

bool TruthSelector::fillAll() {

    if (m_treeOut->truthFilled)
        return true;

    // debug condition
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
                m_lst =
                    new LineShapeTool(m_massNominal / 1000.,
                                      m_widthNominal / 1000., false, m_DEBUG);
            } else if (m_proctype.find("Wplus") != std::string::npos) {
                m_isMCWp = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("W+", m_sqrts);
                m_lst =
                    new LineShapeTool(m_massNominal / 1000.,
                                      m_widthNominal / 1000., false, m_DEBUG);
            } else if (m_proctype == "Zee" || m_proctype == "Zmumu") {
                m_isMCZ = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("Z", m_sqrts);
                m_lst = new LineShapeTool(constants::Mz(), constants::Gz(),
                                          true, m_DEBUG);
            }
        }

        m_firstevt = false;
    }

    // charged leptons

    if (m_kinType == 1)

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

    else if (m_kinType == 2)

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

    else if (m_kinType == 3)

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
    }
    
    //unrolled mig
    m_treeOut->lpt_truth_map=Map_truth(fabs(m_treeOut->genLeptons_type[0])==13,1);
    m_treeOut->mt_truth_map=Map_truth(fabs(m_treeOut->genLeptons_type[0])==13,0);
    m_treeOut->nvpt_truth_map=Map_truth(fabs(m_treeOut->genLeptons_type[0])==13,2);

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

    // PtY weight
    if ((m_isMCZ || m_isMCWp || m_isMCWm) && m_ptymReweightingTool &&
        m_treeOut->truthFilled) {
        weight_truth = m_ptymReweightingTool->GetWeight(
            m_treeOut->genBoson_tlv.M(), m_treeOut->genBoson_tlv.Pt(),
            m_treeOut->genBoson_tlv.Rapidity());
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
