#ifndef EVENTSELECTOR_CXX
#define EVENTSELECTOR_CXX

#include "EventSelector.h"

int EventSelector::m_counter = 0;

EventSelector::EventSelector(MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, string cutname,
                             string cutfile, ConfigTool* config, bool isMC,
                             double sqrts, LocalSF* m_localSF)
    : Selector(treeIn, treeOut, cutname, cutfile, "Event", config, isMC) {

    stringstream ss;
    ss << "event" << m_counter;
    string selectorName = ss.str();
    m_counter++;
    m_sqrts = sqrts;
    UpdateTTFNames(selectorName);

    // to determine sample type

    string filepath = getenv("WZDIR");
    filepath += "/Utils/list_data.txt";
    cout << filepath << endl;
    m_mcpar = new ParamsMC(filepath);
    m_isMCWm = m_isMCWp = m_isMCZ = false;

    // specific settings for this selector

    string correctionFile, source, target, boson;

    // ... mW reweighting

    m_mWReweight = m_config->getIntParam("MW_REWEIGHT", 0);
    if (m_mWReweight) {
        m_blindMass = m_config->getIntParam("MW_BLINDMASS", 0);
        m_blindWidth = m_config->getIntParam("MW_BLINDWIDTH", 0);
        TString bosontype = m_config->getStringParam("BOSONTYPE", "W");
        if (m_blindMass || m_blindWidth) {
            std::string fName = (std::string)getenv("WZDIR") +
                                "/ReweightingTools/donteventhinkaboutit";
            ifstream fSeeds(fName.c_str());
            if (!fSeeds) {
                cout << endl
                     << "EventSelector : mW blinding requested, but seeds not "
                        "found. Exiting"
                     << endl
                     << endl;
                throw std::exception();
            }
            int iSeed1 = 0, iSeed2 = 0;
            fSeeds >> iSeed1 >> iSeed2;
            if (m_blindMass) {
                gRandom->SetSeed(iSeed1);
                if (bosontype != "Z")
                    m_massOffset = gRandom->Uniform(-500., 500.);
                else
                    m_massOffset = gRandom->Uniform(-100., 100.);
            }
            if (m_blindWidth) {
                gRandom->SetSeed(iSeed2);
                if (bosontype != "Z")
                    m_widthOffset = gRandom->Uniform(-200, 200.);
                else
                    m_widthOffset = gRandom->Uniform(-40, 40.);
            }
        }
        m_massOffset += m_config->getDoubleParam("MW_SHIFTMASS", 0.);
        m_widthOffset += m_config->getDoubleParam("MW_SHIFTWIDTH", 0.);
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
        cout << endl
             << "EventSelector : Initializing (pT,y,m) reweighting" << endl;
        m_ptymReweightingTool =
            new PtYMReweightingTool(source, target, correctionFile, rwtmode);
        bool useabsy = m_config->getIntParam("PTYM_USEABSY", 0);
        m_ptymReweightingTool->setUseAbsY(useabsy);
        bool usenorm = m_config->getIntParam("PTYM_USENORM", 1);
        m_ptymReweightingTool->setUseNorm(usenorm);
        bool useinterpol = m_config->getIntParam("PTYM_INTERPOLATION", 0);
        m_ptymReweightingTool->setAiInterpolation(useinterpol);
        m_ptymReweight_useReco = m_config->getIntParam("PTYM_USERECO", 0);
    }

    // NEW: PTYM2 reweighter initialization
    m_ptymReweight2 = m_config->getIntParam("PTYM2_REWEIGHT", 0);
    correctionFile = m_calibPath + m_calibTag +
                     m_config->getStringParam("PTYM2_CORRFILE", "");
    source = m_config->getStringParam("PTYM2_SOURCE", "");
    target = m_config->getStringParam("PTYM2_TARGET", "");
    PtYMReweightingTool::RwtMode rwtmode2 =
        PtYMReweightingTool::toEnum(m_config->getStringParam("PTYM2_RWTMODE"));

    if (m_ptymReweight2 && m_isMC) {
        cout << "EventSelector : Initializing SECOND (pT,y,m) reweighting "
                "(PTYM2)"
             << endl;
        m_ptymReweightingTool2 =
            new PtYMReweightingTool(source, target, correctionFile, rwtmode2);
        bool useabsy = m_config->getIntParam("PTYM2_USEABSY", 0);
        m_ptymReweightingTool2->setUseAbsY(useabsy);
        bool usenorm = m_config->getIntParam("PTYM2_USENORM", 1);
        m_ptymReweightingTool2->setUseNorm(usenorm);
        bool useinterpol = m_config->getIntParam("PTYM2_INTERPOLATION", 0);
        m_ptymReweightingTool2->setAiInterpolation(useinterpol);
        m_ptymReweight_useReco2 = m_config->getIntParam("PTYM2_USERECO", 0);
    }

    // ... Ai reweighting

    m_aiReweight = m_config->getIntParam("AI_REWEIGHT", 0);
    correctionFile =
        m_calibPath + m_calibTag + m_config->getStringParam("AI_CORRFILE", "");
    source = m_config->getStringParam("AI_SOURCE", "");
    target = m_config->getStringParam("AI_TARGET", "");
    if (m_aiReweight && m_isMC) {
        cout << endl
             << "EventSelector : Initializing (A0...A7) reweighting" << endl;
        m_aiReweightingTool =
            new AiReweightingTool(source, target, correctionFile /*, aiList*/);
        bool useabsy = m_config->getIntParam("AI_USEABSY", 1);
        m_aiReweightingTool->setUseAbsY(useabsy);
    }

    // ... user efficiency SFs

    m_userElecSFs = m_config->getIntParam("ELECSF_USR", 0);
    m_userMuonSFs = m_config->getIntParam("MUONSF_USR", 0);

    if ((m_userElecSFs || m_userMuonSFs) && m_isMC)
        m_SF = m_localSF;

    // ... recoil corrections

    m_userRecoilCalib = m_config->getIntParam("RECOILCALIB_USR", 0);
    m_userRecoilCalib_onnx = m_config->getIntParam("RECOILCALIB_ONNX", 0);
    if (m_userRecoilCalib_onnx)
        m_userRecoilCalib = false;
    m_userRecoilCalibCh = m_config->getStringParam("RECOILCALIB_Channel", "z");
    m_recoilCorrectionFile =
        m_config->getStringParam("RECOILCALIBDATA", "HRcalib13TeV_Z.root");
    m_recoilCalib_AfterBurner = m_config->getBoolParam(
        "RECOILCALIB_AFTERBURNER", true);  // Raimund's afterburner
    m_recoilCalibFile_AfterBurner = m_config->getStringParam(
        "RECOILCALIBFILE_AFTERBURNER", "toto");  // Raimund's afterburner
    if (m_userRecoilCalib && correctionFile != "" && m_isMC) {
        cout << endl
             << "EventSelector : Initializing Recoil corrections" << endl;
        cout << endl
             << " - correction data : "
             << m_calibPath + m_calibTag + correctionFile << endl;
        m_recoilCalibTool = new RecoilCalibration();
        // m_recoilCalibTool->initialize(m_calibPath+m_calibTag+correctionFile,
        // m_userRecoilCalibCh);
    }
    m_recoilCalibSysVar = RecoilCalibration::toEnum(
        m_config->getStringParam("RECOILCALIB_SYSVAR", "NOMINAL"));
    m_recoilCalibSysBinNb = m_config->getIntParam("RECOILCALIB_SYSBIN", -1);
    m_RecoilCalibAltReweighting = m_config->getBoolParam(
        "RECOILCALIB_ALTREW",
        false);  // pTTruth reweighting is obtained before selection
    // Expert mode : enables the user to switch on or off each calibration step
    m_RecoilCalibExpertMode =
        m_config->getBoolParam("RECOILCALIB_EXPERT", false);
    m_RecoilCalibRew2D = m_config->getBoolParam(
        "RECOILCALIB_REW2D", true);  // 2D-reweighting in (pT, SETUE)
    m_RecoilCalibRew1D = m_config->getBoolParam(
        "RECOILCALIB_REW1D",
        true);  // 1D-reweighting in pT (has to be used jointly with 2D)
    m_RecoilCalibInSitu = m_config->getBoolParam(
        "RECOILCALIB_INSITU",
        true);  // 1D-reweighting in pT (has to be used jointly with 2D)
    m_RecoilCalibGenSys = m_config->getBoolParam(
        "RECOILCALIB_GENSYS", false);  // Sherpa to Powheg calibration
    GeneratorSysRC::Generator g =
        GeneratorSysRC::toEnum(m_config->getStringParam(
            "RECOILCALIB_GENERATOR", "Unknown"));  // Which generator
    m_recoilCalibFileGenSys = m_config->getStringParam(
        "RECOILCALIBFILE_GENSYS", "");  // Sherpa to Powheg calibration
    m_recoilCalibGenSys_AfterBurner = m_config->getBoolParam(
        "RECOILCALIB_GENSYS_AFTERBURNER", true);  // Raimund's afterburner
    m_recoilCalibFile_HighpT = m_config->getStringParam(
        "RECOILCALIBFILE_HIGHPT", "toto");  // Sumet for uT > 100 GeV
    m_recoilCalibFileGenSys_AfterBurner = m_config->getStringParam(
        "RECOILCALIBFILE_GENSYS_AFTERBURNER", "toto");  // Raimund's afterburner
    if (m_RecoilCalibGenSys) {
        m_RecoilCalibRew2D = false;
        m_RecoilCalibRew1D = false;
        m_RecoilCalibInSitu = false;
        m_GenSysCalibTool = new GeneratorSysRC(g);
    }

    // Add removed lepton cone20 energy back to recoil for Multijet
    m_isMultiJet = m_config->getIntParam("ISMULTIJET", 0);
    // m_MJIsolationScale = m_config->getDoubleParam("MULTIJETSCALE", 1.0);
    m_MJIsolationScale_maxcone = m_config->getDoubleParam(
        "MJMAXCONESCALE",
        0);  // correct the maximum of ptcone20 and topoetcone20
    m_MJIsolationScale_ptcone = m_config->getDoubleParam("MJPTCONESCALE", 1.0);
    m_MJIsolationScale_topoetcone =
        m_config->getDoubleParam("MJTOPOETCONESCALE", 1.0);

    // ... user weights or minitree weights
    m_userPUWeight = m_config->getIntParam("PUWEIGHT_USR", 0);

    m_userVtxWeight = m_config->getIntParam("VTXWEIGHT_USR", 0);
    if (m_userVtxWeight && m_isMC)
        m_VtxReweightingTool = new ZvtxWeight();

    m_userPvLepWeight = m_config->getIntParam("PVLEPWEIGHT_USR", 0);
    m_PvLepWeightFile = m_config->getStringParam("PVLEPWEIGHT_FILE", "");
    m_PvLepWeightSource = m_config->getStringParam("PVLEPWEIGHT_SOURCE", "");
    m_PvLepWeightTarget = m_config->getStringParam("PVLEPWEIGHT_TARGET", "");

    m_doGenericWeight = m_config->getIntParam("GENERICWEIGHT", 0);
    m_genWeightFile = m_config->getStringParam(
        "GENERICWEIGHT_FILE", "SETinput_datamc_Wenu_2017.root");
    m_genWeightHist =
        m_config->getStringParam("GENERICWEIGHT_HIST", "datamc_plus");
    m_genWeightVar = m_config->getStringParam("GENERICWEIGHT_VAR", "sumEtUE");

    // recoil response scale factors

    m_recoilScaleMET = m_config->getDoubleParam("RECOIL_SCALE_MET", 1.);
    m_recoilScaleSoftSumET = m_config->getDoubleParam("RECOIL_SCALE_SUMET", 1.);

    // ... recoil flavour

    m_recoilAlg = m_config->getStringParam("RECOILALG", "el_loose_pfoEM");
    m_recoilRmLooseElectrons = false;
    if (m_recoilAlg.find("el_loose") != std::string::npos)
        m_recoilRmLooseElectrons = true;

    // ... include soft muons in MET calculation?

    m_recoilAddIncMuons = m_config->getIntParam("ADDSOFTMU", 1);

    // ... "ignore" flags
    m_ignoreElectrons = (bool)m_config->getIntParam("IGNORE_ELECTRONS", 0);
    m_ignoreMuons = (bool)m_config->getIntParam("IGNORE_MUONS", 0);
    m_ignoreRecoil = (bool)m_config->getIntParam("IGNORE_RECOIL", 0);

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUGEVENT", 0));
    m_firstevt = true;
}

bool EventSelector::fillAll() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    if (m_firstevt) {

        // find sample type and finish initializing accordingly

        if (m_treeIn->mcChannelNumber == 0 && m_isMC) {

            WHEREAMI();
            cout << "Inconsistency : isMC=true but mcChannelNumber=0. Quitting"
                 << endl;
            // throw std::exception();

        } else if (m_isMC) {

            m_proctype =
                m_mcpar->getProcessTypeByMCID(m_treeIn->mcChannelNumber);
            m_McGen =
                m_mcpar->getGeneratorTypeByMCID(m_treeIn->mcChannelNumber);

            if (m_doGenericWeight)
                m_genericWeightTool =
                    new genericweight(m_genWeightFile, m_genWeightHist);

            if (m_proctype.find("Wminus") != std::string::npos) {
                m_isMCWm = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("W-", m_sqrts);

                if (m_ptymReweightingTool2)  // second reweighter
                    m_ptymReweightingTool2->initialize("W-", m_sqrts);

                if (m_userRecoilCalib_onnx) {
                    m_OnnxWrapperTool_setue = new ONNXWrapper(
                        m_calibPath + m_calibTag +
                        "/recoil/onnx/cvx_potential_gradient_a.onnx");
                    m_OnnxWrapperTool_ut = new ONNXWrapper(
                        m_calibPath + m_calibTag +
                        "/recoil/onnx/cvx_potential_gradient.onnx");
                }
                if (m_recoilCalibTool)
                    m_recoilCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCorrectionFile,
                        (TString)m_proctype, m_RecoilCalibAltReweighting,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFile_AfterBurner,
                        m_recoilCalib_AfterBurner,
                        m_calibPath + m_calibTag + m_recoilCalibFile_HighpT);
                if (m_GenSysCalibTool)
                    m_GenSysCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCalibFileGenSys,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFileGenSys_AfterBurner,
                        GeneratorSysRC::Proc::WMINUS,
                        m_recoilCalibGenSys_AfterBurner);
                if (m_userPvLepWeight && m_isMC &&
                    m_proctype.find("taunu") == std::string::npos)
                    m_PvLepReweightingTool = new PvLepWeight(
                        (TString)(m_calibPath + m_calibTag + m_PvLepWeightFile),
                        (TString)m_PvLepWeightSource,
                        (TString)m_PvLepWeightTarget, (TString)m_proctype);
                m_lst = new LineShapeTool(constants::Mw(), constants::Gw(),
                                          false, print_debug);

            }

            else if (m_proctype.find("Wplus") != std::string::npos) {
                m_isMCWp = true;

                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("W+", m_sqrts);

                if (m_ptymReweightingTool2)  //  second reweighter
                    m_ptymReweightingTool2->initialize("W+", m_sqrts);

                if (m_userRecoilCalib_onnx) {
                    m_OnnxWrapperTool_setue = new ONNXWrapper(
                        m_calibPath + m_calibTag +
                        "/recoil/onnx/cvx_potential_gradient_a.onnx");
                    m_OnnxWrapperTool_ut = new ONNXWrapper(
                        m_calibPath + m_calibTag +
                        "/recoil/onnx/cvx_potential_gradient.onnx");
                }
                if (m_recoilCalibTool)
                    m_recoilCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCorrectionFile,
                        (TString)m_proctype, m_RecoilCalibAltReweighting,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFile_AfterBurner,
                        m_recoilCalib_AfterBurner,
                        m_calibPath + m_calibTag + m_recoilCalibFile_HighpT);
                if (m_GenSysCalibTool)
                    m_GenSysCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCalibFileGenSys,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFileGenSys_AfterBurner,
                        GeneratorSysRC::Proc::WPLUS,
                        m_recoilCalibGenSys_AfterBurner);
                if (m_userPvLepWeight && m_isMC &&
                    m_proctype.find("taunu") == std::string::npos)
                    m_PvLepReweightingTool = new PvLepWeight(
                        (TString)(m_calibPath + m_calibTag + m_PvLepWeightFile),
                        (TString)m_PvLepWeightSource,
                        (TString)m_PvLepWeightTarget, (TString)m_proctype);
                m_lst = new LineShapeTool(constants::Mw(), constants::Gw(),
                                          false, print_debug);

                // } else if (m_proctype == "Zee" || m_proctype == "Zmumu" ||
                //            m_proctype == "Ztautau") {
            } else if (m_proctype == "Zee" || m_proctype == "Zmumu") {
                m_isMCZ = true;
                if (m_ptymReweightingTool)
                    m_ptymReweightingTool->initialize("Z", m_sqrts);

                if (m_ptymReweightingTool2)  // second reweighter
                    m_ptymReweightingTool2->initialize("Z", m_sqrts);

                if (m_userRecoilCalib_onnx) {
                    m_OnnxWrapperTool_setue = new ONNXWrapper(
                        m_calibPath + m_calibTag +
                        "/recoil/cvx_potential_gradient_a.onnx");
                    m_OnnxWrapperTool_ut =
                        new ONNXWrapper(m_calibPath + m_calibTag +
                                        "/recoil/cvx_potential_gradient.onnx");
                }
                if (m_recoilCalibTool)
                    m_recoilCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCorrectionFile,
                        (TString)m_proctype, m_RecoilCalibAltReweighting,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFile_AfterBurner,
                        m_recoilCalib_AfterBurner,
                        m_calibPath + m_calibTag + m_recoilCalibFile_HighpT);
                if (m_GenSysCalibTool)
                    m_GenSysCalibTool->initialize(
                        m_calibPath + m_calibTag + m_recoilCalibFileGenSys,
                        m_calibPath + m_calibTag +
                            m_recoilCalibFileGenSys_AfterBurner,
                        GeneratorSysRC::Proc::Z,
                        m_recoilCalibGenSys_AfterBurner);
                if (m_userPvLepWeight && m_isMC) {
                    cout << "you are using pv lep weight tool with Z MC"
                         << endl;
                    cout << "The tool will not be initialized" << endl;
                }
                // m_PvLepReweightingTool = new
                // PvLepWeight((TString)(m_calibPath+m_calibTag+m_PvLepWeightFile),
                // (TString)m_PvLepWeightSource,
                //                                          (TString)m_PvLepWeightTarget,
                //                                          (TString)m_proctype
                //                                          );
                m_lst = new LineShapeTool(constants::Mz(), constants::Gz(),
                                          true, print_debug);

            } else

                m_userRecoilCalib = false;

            // get cross-section and filter efficiency

            m_xsec = m_mcpar->getCrossSectionByMCID(m_sqrts,
                                                    m_treeIn->mcChannelNumber);
            m_xsecUp =
                m_mcpar->getUpVarByMCID(m_sqrts, m_treeIn->mcChannelNumber);
            m_xsecDn =
                m_mcpar->getDownVarByMCID(m_sqrts, m_treeIn->mcChannelNumber);
            m_feff = m_mcpar->getFiltEfficiencyByMCID(
                m_sqrts, m_treeIn->mcChannelNumber);
        }

        // spam

        if (!m_ignoreRecoil && print_debug) {
            WHEREAMI();
            cout << " Available recoil definitions:" << endl;
            std::map<std::string, float>::iterator it;
            for (it = (*m_treeIn->u_pt).begin(); it != (*m_treeIn->u_pt).end();
                 it++)
                cout << "  " << it->first << endl;
            cout << endl;
        }
        if (m_userRecoilCalib_onnx) {
            // if(print_debug && m_userRecoilCalib_onnx){
            std::map<std::string, std::vector<int64_t>> model_inputs =
                m_OnnxWrapperTool_ut->GetModelInputs();
            for (const auto& p : model_inputs) {
                std::cout << "Inputs: " << p.first << '\t' << p.second.at(0)
                          << "," << p.second.at(1) << std::endl;
            }
            std::map<std::string, std::vector<int64_t>> model_output =
                m_OnnxWrapperTool_ut->GetModelOutputs();
            for (const auto& p : model_output) {
                std::cout << "Outputs: " << p.first << '\t' << p.second.at(0)
                          << "," << p.second.at(1) << std::endl;
            }
            // std::map<std::string, std::string>meta_data =
            // m_OnnxWrapperTool->GetMETAData(); for ( const auto &p : meta_data
            // ){
            //   std::cout <<"META data: "<< p.first << '\t' << p.second.at(0)
            //   << std::endl;
            // }
        }
        m_firstevt = false;
    }

    // kinematic variables : calculate once (only in first EventSelector
    // instance)

    if (!m_treeOut->eventFilled) {
        if (!m_ignoreRecoil) {

            // ... recoil

            m_treeOut->ut_tlv.SetPtEtaPhiM((*m_treeIn->u_pt)[m_recoilAlg], 0.,
                                           (*m_treeIn->u_phi)[m_recoilAlg], 0.);

            // ... SumET

            m_treeOut->sumEt = (*m_treeIn->u_sumet)[m_recoilAlg];
            m_treeOut->sumEtUE =
                (*m_treeIn->u_sumet)[m_recoilAlg] -
                m_recoilScaleSoftSumET * m_treeOut->ut_tlv.Pt();

            // ... apply data-driven correction

            if (m_userRecoilCalib && m_isMC) {

                TLorentzVector genBos;
                genBos.SetPtEtaPhiE(m_treeIn->tboson_pt, m_treeIn->tboson_eta,
                                    m_treeIn->tboson_phi, m_treeIn->tboson_e);
                int binnb = -1;
                if (m_recoilCalibSysVar > RecoilCalibration::NOMINAL &&
                    m_recoilCalibSysVar < RecoilCalibration::RESOLUTION_SYS_UP)
                    m_recoilCalibTool->getBinResolution(
                        genBos, m_treeOut->sumEtUE, binnb);
                else if (m_recoilCalibSysVar >
                             RecoilCalibration::RESOLUTION_EXTSYS_DOWN &&
                         m_recoilCalibSysVar <
                             RecoilCalibration::RESPONSE_SYS_UP)
                    m_recoilCalibTool->getBinResponse(m_treeOut->sumEtUE,
                                                      binnb);

                if (binnb == m_recoilCalibSysBinNb &&
                    m_recoilCalibSysBinNb > 0 &&
                    m_recoilCalibSysVar < RecoilCalibration::RESPONSE_SYS_UP)
                    m_recoilCalibTool->getCalibratedRecoil(
                        genBos, m_treeOut->sumEtUE, m_treeOut->ut_tlv,
                        m_recoilCalibSysVar);
                else if (binnb == -1 &&
                         m_recoilCalibSysVar > RecoilCalibration::NOMINAL)
                    m_recoilCalibTool->getCalibratedRecoil(
                        genBos, m_treeOut->sumEtUE, m_treeOut->ut_tlv,
                        m_recoilCalibSysVar);
                else
                    m_recoilCalibTool->getCalibratedRecoil(
                        genBos, m_treeOut->sumEtUE, m_treeOut->ut_tlv,
                        RecoilCalibration::NOMINAL);
            }
            m_CalUt = m_treeOut->ut_tlv.Pt();
            if (m_RecoilCalibExpertMode && !m_RecoilCalibInSitu &&
                m_isMC)  // non-calibrated case
                m_treeOut->ut_tlv.SetPtEtaPhiM(
                    (*m_treeIn->u_pt)[m_recoilAlg], 0.,
                    (*m_treeIn->u_phi)[m_recoilAlg], 0.);

            if (m_RecoilCalibExpertMode && m_RecoilCalibGenSys && m_isMC) {
                m_GenSysCalibTool->getCalibratedRecoil(m_treeOut->genBoson_tlv,
                                                       m_treeOut->ut_tlv);
                // m_treeOut->ut_tlv.SetPtEtaPhiM((*m_treeIn->u_pt)[m_recoilAlg],
                // 0., (*m_treeIn->u_phi)[m_recoilAlg], 0.);
            }

            ///////// ONNX calibration

            if (m_userRecoilCalib_onnx && m_isMC) {
                // for (unsigned int i=0 ; i<m_OnnxWrapperTool->getNumInputs();
                // i++) std::vector<const char*> getOutputNames(); int
                // getNumOutputs();

                // get parallel an perpendicular components
                double uPar, uPerp;
                TLVUtils::getProjections(m_treeOut->ut_tlv,
                                         m_treeOut->genBoson_tlv, uPar, uPerp);

                //
                // 1. calibrate setue
                //
                map<string, vector<float>> onnx_in_setue;
                // log_squash = sign(x) * Log (|x| +1)
                vector<float> pt(
                    1, (float)log_squash(m_treeOut->genBoson_tlv.Pt(), 1000.));
                vector<float> setue(
                    1, (float)log_squash(m_treeOut->sumEtUE, 1000.));
                onnx_in_setue["pT_ll"] = pt;
                onnx_in_setue["sumEtUE"] = setue;
                auto onnx_out_setue =
                    m_OnnxWrapperTool_setue->Run(onnx_in_setue, 1);
                // cout << "sumetUE in = " <<m_treeOut->sumEtUE<< endl;
                m_treeOut->sumEtUE =
                    undo_log_squash(onnx_out_setue["sumEtUE_grad"][0], 1000.);
                // cout << "sumetUE out = " <<m_treeOut->sumEtUE<< endl;

                //
                // 2. calibrate uT
                //

                map<string, vector<float>> onnx_in_ut;
                // log_squash = sign(x) * Log (|x| +1)
                vector<float> pt_setue{
                    (float)log_squash(m_treeOut->genBoson_tlv.Pt(), 1000.),
                    (float)log_squash(m_treeOut->sumEtUE, 1000.)};
                vector<float> recoil{(float)log_squash(uPerp, 1000.),
                                     (float)log_squash(uPar, 1000.)};
                onnx_in_ut["conds"] = pt_setue;
                onnx_in_ut["u_vec"] = recoil;
                auto onnx_out_ut = m_OnnxWrapperTool_ut->Run(onnx_in_ut, 1);
                // cout << "log_squash sumetUE in = " <<onnx_in["sumEtUE"][0] <<
                // endl; cout << "log_squash sumetUE out = "
                // <<onnx_out["sumEtUE_grad"][0] << endl; undo log_squash
                float uPerp_out =
                    undo_log_squash(onnx_out_ut["u_vec_grad"][0], 1000.);
                float uPar_out =
                    undo_log_squash(onnx_out_ut["u_vec_grad"][1], 1000.);
                // cout << "uPerp in = " << uPerp << endl;
                // cout << "uPerp out = " << uPerp_out << endl;
                // cout << "uPar in = " << uPar << endl;
                // cout << "uPar out = " << uPar_out << endl;

                TVector2 bos2V(m_treeOut->genBoson_tlv.Px(),
                               m_treeOut->genBoson_tlv.Py());
                TVector2 unitPar = bos2V.Unit();
                TVector2 unitPerp = unitPar.Rotate(TMath::Pi() / 2.);
                m_treeOut->ut_tlv.SetPx(unitPar.Px() * uPar_out +
                                        unitPerp.Px() * uPerp_out);
                m_treeOut->ut_tlv.SetPy(unitPar.Py() * uPar_out +
                                        unitPerp.Py() * uPerp_out);
            }

            // ... add inclusive muons, if any

            if (m_recoilAddIncMuons)
                for (int i = 0; i < m_treeOut->murem_n; i++)
                    m_treeOut->ut_tlv += m_treeOut->murem_tlv[i];

            // ... is go multijet, add the mis-removed lepton ptcone20 energies
            // back to recoil
            if (m_isMultiJet) {
                TLorentzVector tcone20;  // ptcone20
                TLorentzVector topo20;   // topoetcone20
                for (int i = 0; i < m_treeOut->elcut_n;
                     i++)  // loop over selected electrons
                    if ((*m_treeIn->el_inrecoil)
                            [m_treeOut->elcut_index[i]]) {  //   if inRecoil,
                        tcone20 = m_treeOut->elcut_tlv[i];
                        topo20 = m_treeOut->elcut_tlv[i];
                        if (m_MJIsolationScale_maxcone) {  // use the maximum
                                                           // cone
                            double recoil_maxcone =
                                max(m_treeOut->elcut_ptcone20[i],
                                    m_treeOut->elcut_topoetcone20[i]);
                            tcone20.SetPtEtaPhiM(
                                recoil_maxcone * m_MJIsolationScale_maxcone,
                                tcone20.Eta(), tcone20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += tcone20;  //     add to uT
                        } else {
                            tcone20.SetPtEtaPhiM(
                                m_treeOut->elcut_ptcone20[i] *
                                    m_MJIsolationScale_ptcone,
                                tcone20.Eta(), tcone20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += tcone20;  //     add to uT
                            topo20.SetPtEtaPhiM(
                                m_treeOut->elcut_topoetcone20[i] *
                                    m_MJIsolationScale_topoetcone,
                                topo20.Eta(), topo20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += topo20;  //     add to uT
                        }
                    }
                for (int i = 0; i < m_treeOut->mucut_n;
                     i++)  // loop over selected Muons
                    if ((*m_treeIn->mu_inrecoil)[m_treeOut->mucut_index[i]]) {
                        tcone20 = m_treeOut->mucut_tlv[i];
                        topo20 = m_treeOut->mucut_tlv[i];
                        if (m_MJIsolationScale_maxcone) {
                            double recoil_maxcone =
                                max(m_treeOut->mucut_ptcone20[i],
                                    m_treeOut->mucut_topoetcone20[i]);
                            tcone20.SetPtEtaPhiM(
                                recoil_maxcone * m_MJIsolationScale_maxcone,
                                tcone20.Eta(), tcone20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += tcone20;  //     add to uT
                        } else {
                            tcone20.SetPtEtaPhiM(
                                m_treeOut->mucut_ptcone20[i] *
                                    m_MJIsolationScale_ptcone,
                                tcone20.Eta(), tcone20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += tcone20;  //     add to uT
                            topo20.SetPtEtaPhiM(
                                m_treeOut->mucut_topoetcone20[i] *
                                    m_MJIsolationScale_topoetcone,
                                topo20.Eta(), topo20.Phi(),
                                0.);  // recoil correction, same direction of
                                      // lepton, "0" mass->bias?
                            m_treeOut->ut_tlv += topo20;  //     add to uT
                        }
                    }
            }

            // MJ corr only applied to recoil, but impacts all following terms

            // Recalculate SumET
            m_treeOut->sumEt = m_treeOut->sumEtUE + m_treeOut->ut_tlv.Pt();
            // Determine whether to apply or not the uncertainty

            if (m_userRecoilCalib && m_isMC &&
                (m_recoilCalibSysVar == RecoilCalibration::SET_STAT_UP ||
                 m_recoilCalibSysVar == RecoilCalibration::SET_STAT_DOWN)) {
                TLorentzVector genBos;
                genBos.SetPtEtaPhiE(m_treeIn->tboson_pt, m_treeIn->tboson_eta,
                                    m_treeIn->tboson_phi, m_treeIn->tboson_e);
                std::vector<int> binnb;
                m_applySetSys = false;
                m_recoilCalibTool->getBinSumetSysStat(genBos, binnb);
                for (auto b : binnb)
                    if (b > 0 && b == m_recoilCalibSysBinNb)
                        m_applySetSys = true;
            }

            // ... MET

            if (print_debug) {
                cout << endl << "EventSelector : MET calculation" << endl;
                cout << "  initial value : " << m_treeOut->met_tlv.Pt() << endl;
            }
            m_treeOut->met_tlv = -m_treeOut->ut_tlv;
            m_treeOut->met_tlv.SetPtEtaPhiM(
                m_treeOut->met_tlv.Pt() * m_recoilScaleMET,
                m_treeOut->met_tlv.Eta(), m_treeOut->met_tlv.Phi(),
                m_treeOut->met_tlv.M());
            if (print_debug)
                cout << "  add recoil : " << m_treeOut->ut_tlv.Pt()
                     << " with scale = " << m_recoilScaleMET
                     << " ; MET = " << m_treeOut->met_tlv.Pt() << endl;

            // ... add all electrons removed/replaced by the recoil
            // reconstruction

            TLorentzVector tlv;
            vector<int> indices;

            vector<bool> elInRecoil = (*m_treeIn->el_inrecoil_medium);
            if (m_recoilRmLooseElectrons)
                elInRecoil = (*m_treeIn->el_inrecoil_loose);

            indices.clear();
            for (int i = 0; i < m_treeOut->elcut_n;
                 i++)  // loop over selected electrons
                if (elInRecoil[m_treeOut->elcut_index[i]]) {  //   if inRecoil,
                    indices.push_back(
                        m_treeOut
                            ->elcut_index[i]);  //     store its minitree index
                    m_treeOut->met_tlv -=
                        m_treeOut->elcut_tlv[i];  //     add to MET
                    if (print_debug)
                        cout << "  added selected electron : " << i << " / "
                             << m_treeOut->elcut_tlv[i].Pt()
                             << " ; MET = " << m_treeOut->met_tlv.Pt() << endl;
                }

            for (int i = 0; i < (int)m_treeIn->el_pt->size();
                 i++)                 // now loop over mintree electrons
                if (elInRecoil[i]) {  //   if inRecoil,
                    if (std::find(indices.begin(), indices.end(), i) !=
                        indices.end())  //     if already added,
                        continue;       //       skip
                    tlv.SetPtEtaPhiM((*m_treeIn->el_pt)[i],
                                     (*m_treeIn->el_eta)[i],
                                     (*m_treeIn->el_phi)[i],
                                     0.);  //     add to MET (uncalibrated! OK?)
                    m_treeOut->met_tlv -= tlv;
                    if (print_debug)
                        cout << "  added minitree electron : " << i << " / "
                             << (*m_treeIn->el_pt)[i]
                             << " ; MET = " << m_treeOut->met_tlv.Pt() << endl;
                }

            // ... add all muons removed/replaced by the recoil reconstruction

            indices.clear();
            for (int i = 0; i < m_treeOut->mucut_n;
                 i++)  // loop over selected muons
                if ((*m_treeIn->mu_inrecoil)
                        [m_treeOut->mucut_index[i]]) {  //   if inRecoil,
                    indices.push_back(
                        m_treeOut
                            ->mucut_index[i]);  //     store its minitree index
                    m_treeOut->met_tlv -=
                        m_treeOut->mucut_tlv[i];  //     add to MET
                    if (print_debug)
                        cout << "  added selected muon :     " << i << " / "
                             << m_treeOut->mucut_tlv[i].Pt()
                             << " ; MET = " << m_treeOut->met_tlv.Pt() << endl;
                }

            for (int i = 0; i < (int)m_treeIn->mu_pt->size();
                 i++)  // now loop over mintree muons
                if ((*m_treeIn->mu_inrecoil)[i]) {  //   if inRecoil,
                    if (std::find(indices.begin(), indices.end(), i) !=
                        indices.end())  //     if already added,
                        continue;       //       skip
                    tlv.SetPtEtaPhiM(
                        (*m_treeIn->mu_pt)[i], (*m_treeIn->mu_eta)[i],
                        (*m_treeIn->mu_phi)[i],
                        105.658);  //     add to MET (uncalibrated! OK?)
                    m_treeOut->met_tlv -= tlv;
                    if (print_debug)
                        cout << "  added minitree muon :     " << i << " / "
                             << (*m_treeIn->mu_pt)[i]
                             << " ; MET = " << m_treeOut->met_tlv.Pt() << endl;
                }

            if (print_debug)
                cout << "EventSelector : MET calculation done" << endl << endl;
        }  // if (!m_ignoreRecoil)

        // ... spam

        if (print_debug) {

            WHEREAMI();

            if (!m_ignoreElectrons) {
                cout << endl << "Electrons in input tree" << endl;
                for (unsigned int i = 0; i < m_treeIn->el_pt->size(); i++) {
                    cout << (*m_treeIn->el_pt)[i];
                    if (!m_ignoreRecoil)
                        cout << " Is in recoil:  "
                             << (*m_treeIn->el_inrecoil)[i];
                    cout << endl;
                }
                cout << "          in transient tree:" << endl;
                for (int i = 0; i < m_treeOut->elcut_n; i++)
                    cout << m_treeOut->elcut_tlv[i].Pt()
                         << " El index in transient: "
                         << m_treeOut->elcut_index[i] << endl;
            }

            if (!m_ignoreMuons) {
                cout << endl << "Muons in input tree" << endl;
                for (unsigned int i = 0; i < m_treeIn->mu_pt->size(); i++) {
                    cout << (*m_treeIn->mu_pt)[i];
                    if (!m_ignoreRecoil)
                        cout << " Is in recoil:  "
                             << (*m_treeIn->mu_inrecoil)[i];
                    cout << endl;
                }
                cout << "      in transient tree" << endl;
                for (int i = 0; i < m_treeOut->mucut_n; i++)
                    cout << m_treeOut->mucut_tlv[i].Pt()
                         << " Mu index in transient: "
                         << m_treeOut->mucut_index[i] << endl;
            }

            if (!m_ignoreRecoil) {
                cout << endl << "Recoil / MET : " << endl;
                cout << "  Recoil = " << m_treeOut->ut_tlv.Pt()
                     << "  :: input tree::  " << (*m_treeIn->u_pt)[m_recoilAlg]
                     << " truth pT::  " << m_treeOut->genBoson_tlv.Pt() << endl;
                cout << "  MET    = " << m_treeOut->met_tlv.Pt() << endl;
            }

            cout << endl << "Lepton selection summary : " << endl;
            if (!m_ignoreElectrons) {
                cout << "Electrons: " << m_treeOut->elcut_n << endl;
                for (int i = 0; i < m_treeOut->elcut_n; i++)
                    cout << " " << i << " " << m_treeOut->elcut_tlv[i].Pt()
                         << " " << m_treeOut->elcut_tlv[i].Eta() << " "
                         << m_treeOut->elcut_tlv[i].Phi() << endl;
            }
            if (!m_ignoreMuons) {
                cout << "Muons: " << m_treeOut->mucut_n << endl;
                for (int i = 0; i < m_treeOut->mucut_n; i++)
                    cout << " " << i << " " << m_treeOut->mucut_tlv[i].Pt()
                         << " " << m_treeOut->mucut_tlv[i].Eta() << " "
                         << m_treeOut->mucut_tlv[i].Phi() << endl;
                cout << "Soft muons: " << m_treeOut->murem_n << endl;
                for (int i = 0; i < m_treeOut->murem_n; i++)
                    cout << " " << i << " " << m_treeOut->murem_tlv[i].Pt()
                         << " " << m_treeOut->murem_tlv[i].Eta() << " "
                         << m_treeOut->murem_tlv[i].Phi() << endl;
            }
        }

        // ... uT projections on truth (if defined)

        if (!m_ignoreRecoil && m_treeOut->truthFilled)
            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->genBoson_tlv,
                                     m_treeOut->uParGenBoson,
                                     m_treeOut->uPerpGenBoson);

        // ... W variables

        if (m_treeOut->elcut_n >= 1 /*&& m_treeOut->mucut_n==0*/) {

            m_treeOut->recoW_charge = m_treeOut->elcut_charge[0];
            m_treeOut->recoW_tlv = m_treeOut->elcut_tlv[0] + m_treeOut->met_tlv;
            m_treeOut->recoW_mT = sqrt(
                2. * m_treeOut->elcut_tlv[0].Pt() * m_treeOut->met_tlv.Pt() *
                (1 -
                 cos(m_treeOut->elcut_tlv[0].DeltaPhi(m_treeOut->met_tlv))));

            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->elcut_tlv[0],
                                     m_treeOut->uParLepton,
                                     m_treeOut->uPerpLepton);
        }

        if (m_treeOut->mucut_n >= 1 /*&& m_treeOut->elcut_n==0*/) {

            m_treeOut->recoW_charge = m_treeOut->mucut_charge[0];
            m_treeOut->recoW_tlv = m_treeOut->mucut_tlv[0] + m_treeOut->met_tlv;
            m_treeOut->recoW_mT = sqrt(
                2. * m_treeOut->mucut_tlv[0].Pt() * m_treeOut->met_tlv.Pt() *
                (1 -
                 cos(m_treeOut->mucut_tlv[0].DeltaPhi(m_treeOut->met_tlv))));

            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->mucut_tlv[0],
                                     m_treeOut->uParLepton,
                                     m_treeOut->uPerpLepton);
        }

        // ... Z variables

        if (m_treeOut->elcut_n >= 2) {

            m_treeOut->recoZ_tlv =
                m_treeOut->elcut_tlv[0] + m_treeOut->elcut_tlv[1];
            m_treeOut->recoZ_mT =
                sqrt(2. * m_treeOut->elcut_tlv[0].Pt() *
                     m_treeOut->elcut_tlv[1].Pt() *
                     (1 - cos(m_treeOut->elcut_tlv[0].DeltaPhi(
                              m_treeOut->elcut_tlv[1]))));

            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->recoZ_tlv,
                                     m_treeOut->uParBoson,
                                     m_treeOut->uPerpBoson);

            m_treeOut->recoPhiStar = TLVUtils::PhiStar(m_treeOut->elcut_tlv[0],
                                                       m_treeOut->elcut_tlv[1]);

            // Collins-Soper angles

            double ebeam = 2500;  // has no influence and should be removed from
                                  // the functions below!
            TLVUtils::getCSFAngles(
                m_treeOut->elcut_tlv[0], m_treeOut->elcut_charge[0],
                m_treeOut->elcut_tlv[1], ebeam, m_treeOut->recoCosThetaCS,
                m_treeOut->recoPhiCS);
        } else if (m_treeOut->mucut_n >= 2) {

            m_treeOut->recoZ_tlv =
                m_treeOut->mucut_tlv[0] + m_treeOut->mucut_tlv[1];
            m_treeOut->recoZ_mT =
                sqrt(2. * m_treeOut->mucut_tlv[0].Pt() *
                     m_treeOut->mucut_tlv[1].Pt() *
                     (1 - cos(m_treeOut->mucut_tlv[0].DeltaPhi(
                              m_treeOut->mucut_tlv[1]))));

            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->recoZ_tlv,
                                     m_treeOut->uParBoson,
                                     m_treeOut->uPerpBoson);

            m_treeOut->recoPhiStar = TLVUtils::PhiStar(m_treeOut->mucut_tlv[0],
                                                       m_treeOut->mucut_tlv[1]);

            // Collins-Soper angles

            double ebeam = 2500;  // has no influence and should be removed from
                                  // the functions below!
            TLVUtils::getCSFAngles(
                m_treeOut->mucut_tlv[0], m_treeOut->mucut_charge[0],
                m_treeOut->mucut_tlv[1], ebeam, m_treeOut->recoCosThetaCS,
                m_treeOut->recoPhiCS);

        } else if (m_treeOut->mucut_n + m_treeOut->elcut_n >=
                   2) {  // emu selection

            m_treeOut->recoZ_tlv =
                m_treeOut->mucut_tlv[0] + m_treeOut->elcut_tlv[0];
            m_treeOut->recoZ_mT =
                sqrt(2. * m_treeOut->mucut_tlv[0].Pt() *
                     m_treeOut->elcut_tlv[0].Pt() *
                     (1 - cos(m_treeOut->mucut_tlv[0].DeltaPhi(
                              m_treeOut->elcut_tlv[0]))));

            TLVUtils::getProjections(m_treeOut->ut_tlv, m_treeOut->recoZ_tlv,
                                     m_treeOut->uParBoson,
                                     m_treeOut->uPerpBoson);

            m_treeOut->recoPhiStar = TLVUtils::PhiStar(m_treeOut->mucut_tlv[0],
                                                       m_treeOut->elcut_tlv[0]);

            // Collins-Soper angles

            double ebeam = 2500;  // has no influence and should be removed from
                                  // the functions below!
            TLVUtils::getCSFAngles(
                m_treeOut->mucut_tlv[0], m_treeOut->mucut_charge[0],
                m_treeOut->elcut_tlv[0], ebeam, m_treeOut->recoCosThetaCS,
                m_treeOut->recoPhiCS);
        }

        // ... done kinematics

        m_treeOut->eventFilled = true;
    }

    // Event weights : calculate once for every selector instance (will depend
    // on event selection)

    if (!m_weightsFilled) {

        m_treeOut->pileupWeight = (m_isMC) ? getWeight(Selector::PileUp) : 1.;
        m_treeOut->sumetWeight = (m_isMC) ? getWeight(Selector::SumET) : 1.;
        m_treeOut->vertexWeight = (m_isMC) ? getWeight(Selector::Zvtx) : 1.;
        m_treeOut->pvlepWeight = (m_isMC) ? getWeight(Selector::PvLep) : 1.;
        m_treeOut->objectWeight = (m_isMC) ? getWeight(Selector::Leptons) : 1.;
        m_treeOut->eventWeight = (m_isMC) ? getWeight(Selector::Total) : 1.;

        m_weightsFilled = true;
    }

    return true;
}

double EventSelector::getWeight(Selector::WeightType wtype, unsigned int idx) {

    double weight = 1.;
    if (!m_isMC)
        return weight;

    if (idx > 0)
        cout << "EventSelector::getWeight : idx = " << idx << ". Check!"
             << endl;

    // pile-up (eg. mu reweighting)

    double weight_pileup = (*m_treeIn->EventWeight)["pu"];
    if (m_userPUWeight)  // TO BE IMPLEMENTED IF NEEDED
        weight_pileup = 1.;
    if (wtype == Selector::PileUp)
        return weight_pileup;

    // SumET
    // together with an additional small correction on uT
    float weight_sumet = 1., weight_utcorr = 1.;
    if (m_applySetSys == true) {
        m_recoilCalibTool->getSETWeight(
            m_CalUt, m_treeOut->genBoson_tlv.Pt(), m_treeOut->sumEtUE,
            weight_sumet, m_recoilCalibSysVar,
            (m_RecoilCalibExpertMode && !m_RecoilCalibRew1D) ? false : true);
        m_recoilCalibTool->getUtCorrWeight(m_CalUt, weight_utcorr);
    } else if (m_userRecoilCalib) {
        m_recoilCalibTool->getSETWeight(
            m_CalUt, m_treeOut->genBoson_tlv.Pt(), m_treeOut->sumEtUE,
            weight_sumet, RecoilCalibration::NOMINAL,
            (m_RecoilCalibExpertMode && !m_RecoilCalibRew1D) ? false : true);
        m_recoilCalibTool->getUtCorrWeight(m_CalUt, weight_utcorr);
    } else if (m_RecoilCalibExpertMode && m_RecoilCalibGenSys && m_isMC) {
        m_GenSysCalibTool->getWeight(
            m_treeOut->sumEtUE, m_treeOut->genBoson_tlv.Pt(), weight_sumet);
    }
    weight_sumet *= weight_utcorr;
    if (wtype == Selector::SumET)
        return weight_sumet;

    // vertex Z distribution

    double weight_vertex = 1.;
    if (m_userVtxWeight)
        weight_vertex =
            m_VtxReweightingTool->getZvtxWeight(m_sqrts, m_treeIn->vxp_z0);
    else if (m_treeIn->EventWeight->find("bs") != m_treeIn->EventWeight->end())
        weight_vertex = (*m_treeIn->EventWeight)["bs"];
    if (wtype == Selector::Zvtx)
        return weight_vertex;

    // PvLep scale factor

    double weight_pvlep = 1.;
    if (m_userPvLepWeight && m_isMC && m_PvLepReweightingTool)
        weight_pvlep = m_PvLepReweightingTool->getPvLepWeight(
            m_treeOut->genBoson_tlv.Pt());
    if (wtype == Selector::PvLep)
        return weight_pvlep;

    // Generic weight, if any
    double weight_generic = 1.;
    if (m_doGenericWeight && m_isMC && m_genericWeightTool)
        weight_generic = m_genericWeightTool->getWeight(m_treeOut->sumEtUE);

    // generator weight

    double weight_gen = (*m_treeIn->EventWeight)["gen"];
    if (wtype == Selector::Gen)
        return weight_gen;

    // further truth weights

    double weight_truth = 1.;

    if ((m_isMCZ || m_isMCWp || m_isMCWm) && m_treeOut->truthFilled) {

        if (m_ptymReweightingTool && m_ptymReweight) {
            if (m_ptymReweight_useReco) {
                if (m_isMCZ)
                    weight_truth *= m_ptymReweightingTool->GetWeight(
                        m_treeOut->recoZ_tlv.M(), m_treeOut->recoZ_tlv.Pt(),
                        m_treeOut->recoZ_tlv.Rapidity());
                else
                    weight_truth *= m_ptymReweightingTool->GetWeight(
                        m_treeOut->recoW_tlv.M(), m_treeOut->recoW_tlv.Pt(),
                        m_treeOut->recoW_tlv.Rapidity());
            } else {
                weight_truth *= m_ptymReweightingTool->GetWeight(
                    m_treeOut->genBoson_tlv.M(), m_treeOut->genBoson_tlv.Pt(),
                    m_treeOut->genBoson_tlv.Rapidity());
            }

            // cout<<"reco weight is  " << weight_truth<<endl;
        }

        if (m_ptymReweightingTool2 && m_ptymReweight2) {
            if (m_ptymReweight_useReco2) {
                if (m_isMCZ)
                    weight_truth *= m_ptymReweightingTool2->GetWeight(
                        m_treeOut->recoZ_tlv.M(), m_treeOut->recoZ_tlv.Pt(),
                        m_treeOut->recoZ_tlv.Rapidity());
                else
                    weight_truth *= m_ptymReweightingTool2->GetWeight(
                        m_treeOut->recoW_tlv.M(), m_treeOut->recoW_tlv.Pt(),
                        m_treeOut->recoW_tlv.Rapidity());
            } else {
                weight_truth *= m_ptymReweightingTool2->GetWeight(
                    m_treeOut->genBoson_tlv.M(), m_treeOut->genBoson_tlv.Pt(),
                    m_treeOut->genBoson_tlv.Rapidity());
            }
        }

        if (m_aiReweightingTool) {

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
                    m_treeOut->genLeptons_tlv[0],
                    m_treeOut->genNeutrinos_tlv[0], cLepPlusCarge,
                    m_sqrts * 1e6 / 2.);
            } else if (m_isMCWm && m_treeOut->genLeptons_tlv.size() != 0 &&
                       m_treeOut->genNeutrinos_tlv.size() != 0) {
                const int cLepMinCarge = -1;
                m_aiReweightingTool->SetAiList(aiListW);
                weight_truth *=
                    m_aiReweightingTool->GetPolarisationWeightWminus(
                        m_treeOut->genLeptons_tlv[0],
                        m_treeOut->genNeutrinos_tlv[0], cLepMinCarge,
                        m_sqrts * 1e6 / 2.);
            }
        }

        if (m_massOffset != 0 || m_widthOffset != 0) {

            double targetMass = m_lst->getLineShape()->getBoson(0)->getMass() +
                                m_massOffset / 1000.;
            double targetWidth =
                m_lst->getLineShape()->getBoson(0)->getWidth() +
                m_widthOffset / 1000.;
            weight_truth *= m_lst->reweightMassWidthTo(
                m_treeIn->tparton_pdgId1, m_treeIn->tparton_pdgId2,
                m_treeOut->genBoson_tlv.M() / 1000., targetMass, targetWidth);
        }
    }

    if (wtype == Selector::Truth)
        return weight_truth;

    // object weight

    double weight_object = 1.;

    // ... W selection

    if (m_treeOut->elcut_n >= 1 /*&& m_treeOut->mucut_n==0*/) {

        if (m_userElecSFs)
            weight_object = m_SF->WCalculateEl(&m_treeOut->elcut_tlv[0]);
        else
            weight_object = m_treeOut->elcut_offlineWeight[0] *
                            m_treeOut->elcut_triggerWeight[0];

        if (m_isMCZ) {
            if (m_userElecSFs)
                weight_object *= m_SF->MatchAndGetZVetoSF(
                    m_treeOut->elcut_tlv, m_treeOut->genLeptons_tlv, 1);
            // add ZvetoSF if no userSFs ?
        }
    }

    if (m_treeOut->mucut_n >= 1 /*&& m_treeOut->elcut_n==0*/) {

        if (m_userMuonSFs)
            weight_object = m_SF->WCalculateMu(&m_treeOut->mucut_tlv[0]);
        else
            weight_object = m_treeOut->mucut_offlineWeight[0] *
                            m_treeOut->mucut_triggerWeight[0];

        if (m_isMCZ) {
            if (m_userMuonSFs)
                weight_object *= m_SF->MatchAndGetZVetoSF(
                    m_treeOut->mucut_tlv, m_treeOut->genLeptons_tlv, 0);
            // add ZvetoSF if no userSFs ?
        }
    }

    // ... Z selection

    if (m_treeOut->elcut_n >= 2) {

        if (m_userElecSFs)

            weight_object = m_SF->ZCalculateEl(&m_treeOut->elcut_tlv[0],
                                               &m_treeOut->elcut_tlv[1]);

        else {

            weight_object = m_treeOut->elcut_offlineWeight[0] *
                            m_treeOut->elcut_offlineWeight[1];
            double el0_trigeff_data = m_treeOut->elcut_triggerWeight[0] *
                                      m_treeOut->elcut_triggerMCEff[0];
            double el1_trigeff_data = m_treeOut->elcut_triggerWeight[1] *
                                      m_treeOut->elcut_triggerMCEff[1];
            double el0_trigeff_mc = m_treeOut->elcut_triggerMCEff[0];
            double el1_trigeff_mc = m_treeOut->elcut_triggerMCEff[1];
            weight_object *=
                (1. - (1. - el0_trigeff_data) * (1. - el1_trigeff_data)) /
                (1. - (1. - el0_trigeff_mc) * (1. - el1_trigeff_mc));
        }
    }

    if (m_treeOut->mucut_n >= 2) {

        if (m_userMuonSFs)

            weight_object = m_SF->ZCalculateMu(&m_treeOut->mucut_tlv[0],
                                               &m_treeOut->mucut_tlv[1]);

        else {

            weight_object = m_treeOut->mucut_offlineWeight[0] *
                            m_treeOut->mucut_offlineWeight[1];
            double mu0_trigeff_data = m_treeOut->mucut_triggerWeight[0] *
                                      m_treeOut->mucut_triggerMCEff[0];
            double mu1_trigeff_data = m_treeOut->mucut_triggerWeight[1] *
                                      m_treeOut->mucut_triggerMCEff[1];
            double mu0_trigeff_mc = m_treeOut->mucut_triggerMCEff[0];
            double mu1_trigeff_mc = m_treeOut->mucut_triggerMCEff[1];
            weight_object *=
                (1. - (1. - mu0_trigeff_data) * (1. - mu1_trigeff_data)) /
                (1. - (1. - mu0_trigeff_mc) * (1. - mu1_trigeff_mc));
        }
    }

    if (wtype == Selector::Leptons)
        return weight_object;

    // total event weight

    double weight_total = weight_pileup * weight_sumet * weight_vertex *
                          weight_pvlep * weight_gen * weight_truth *
                          weight_object * weight_generic;
    if (wtype == Selector::Total)
        return weight_total;

    return weight;
}

double EventSelector::log_squash(double v, double scale) {
    return (v / fabs(v)) * TMath::Log(fabs(v / scale) + 1);
}

double EventSelector::undo_log_squash(double v, double scale) {
    return (v / fabs(v)) * scale * (TMath::Exp(fabs(v)) - 1);
}

#endif  // EVENTSELECTOR_CXX
