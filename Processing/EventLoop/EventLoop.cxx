#include "EventLoop.h"

EventLoop::EventLoop(string inputfile) {

    m_chain = new TChain("treeAnaWZ");
    std::string in_file_name;
    std::ifstream in(inputfile);
    m_init_sow = 0.;
    if (in.is_open())
        while (in >> in_file_name) {
            std::cout << "Chaining : " << in_file_name << std::endl;
            m_chain->Add(in_file_name.c_str());
            TFile* f = TFile::Open(in_file_name.c_str());
            if (f && f->IsOpen()) {
                TH1* h = (TH1*)f->Get("CutFlow");
                if (h) {
                    m_init_sow += h->GetBinContent(41);
                    std::cout << " + " << h->GetBinContent(41) << " -> "
                              << m_init_sow << std::endl;
                } else {
                    std::cout << "no CutFlow histogram !! initial sum of "
                                 "weights will be set to 1!! "
                              << std::endl;
                    m_init_sow = 1.;
                }
                f->Close();
            }
        }
    else {
        std::cout << "EventLoop : input file not found; exiting" << std::endl;
        exit(123);
    }

    m_treeNb = -1;

    m_treeIn = new MiniTreeMakerCommon();
    m_treeOut = new TransientTree();

    m_userAnalyses.clear();
    m_selectors.clear();
    m_reweighters.clear();
}

EventLoop::~EventLoop() {}

void EventLoop::Initialise(string configfile, string reconf, string confpath,
                           bool isMC, double sqrts, int year) {

    m_treeIn->initialise(isMC, m_chain);

    m_chain->LoadTree(0);
    m_chain->AddFriend(m_treeOut->m_tree);
    m_treeOut->m_tree->SetDirectory(0);
    m_treeOut->m_tree->SetCircular(1);

    m_confpath = confpath;
    m_config = new ConfigTool(configfile, reconf, m_confpath, true);

    m_isMC = isMC;
    m_sqrts = sqrts;
    m_isSherpaMC = m_isDYMC = m_isDYMC_NC = m_isPowheg = m_isMiNNLOPS = false;
    m_year = year;

    // this is needed because we want the names of variations from the input
    // file to be available to the reweighters, so need to load 1 event
    m_chain->GetEntry(0);

    if (m_localSF == NULL && (m_config->getIntParam("ELECSF_USR", false) ||
                              m_config->getIntParam("MUONSF_USR", false))) {
        m_localSF = new LocalSF(m_config);
        m_localSF->initialize_all();
    }

    // some reweighters are also fine on data, e.g. "bootstrap"
    setupReweighters();

    if (m_isMC) {

        m_sysNameGetter = new MiniTreeSysNameGetter(m_treeIn, m_config);

        m_applyLumiNorm = (bool)m_config->getIntParam("APPLY_LUMINORM", false);
        m_applyNormSyst = (bool)m_config->getIntParam("APPLY_NORMSYST", false);
        m_normPartialRunCorr =
            (bool)m_config->getIntParam("NORM_PARTIALRUNCORR", false);
        m_intLumi = m_config->getFloatParam(
            "DATAINTLUMI", 1000.);  // get data integrated luminosity in pb-1
                                    // for MC normalisation
        m_lumiSyst = m_config->getFloatParam("LUMISYST", 0.05);

        if (364100 <= m_treeIn->mcChannelNumber &&
            m_treeIn->mcChannelNumber <= 364183)
            m_isSherpaMC = true;
        if (364381 <= m_treeIn->mcChannelNumber &&
            m_treeIn->mcChannelNumber <= 364386)
            m_isSherpaMC = true;

        if (361100 <= m_treeIn->mcChannelNumber &&
            m_treeIn->mcChannelNumber <= 361108) {  // Powheg
            m_isPowheg = true;
            m_isDYMC = true;
            if (361106 <= m_treeIn->mcChannelNumber) {
                m_isDYMC_NC = true;
            }
        }
        if (603391 <= m_treeIn->mcChannelNumber &&
            m_treeIn->mcChannelNumber <= 603401) {  // Powheg_v2
            m_isPowheg = true;
            m_isDYMC = true;
            if (603397 <= m_treeIn->mcChannelNumber) {
                m_isDYMC_NC = true;
            }
        }
        if (604348 <= m_treeIn->mcChannelNumber &&
            m_treeIn->mcChannelNumber <= 604356) {  // MiNNLOPS
            m_isMiNNLOPS = true;
            m_isDYMC = true;
            if (604354 <= m_treeIn->mcChannelNumber) {
                m_isDYMC_NC = true;
            }
        }
    }

    setupAnalyses();
    setupSelectors();

    // ... spam

    m_DEBUG = abs(m_config->getIntParam("DEBUG", 0));
}

void EventLoop::Finalise(string outfile) {

    float norm = 1., norm_xsUp = 1., norm_xsDn = 1., norm_lumUp = 1.,
          norm_lumDn = 1;
    getMCInfo();
    if (m_isMC && m_isEventSel && m_applyLumiNorm) {
        norm = m_intLumi * m_mc_xsacc * 1.e3 /
               m_init_sow;  // MC cross-section is in nb
        norm_xsUp = m_intLumi * m_mc_xsaccUp * 1.e3 / m_init_sow;
        norm_xsDn = m_intLumi * m_mc_xsaccDn * 1.e3 / m_init_sow;
        norm_lumUp =
            m_intLumi * (1. + m_lumiSyst) * m_mc_xsacc * 1.e3 / m_init_sow;
        norm_lumDn =
            m_intLumi * (1. - m_lumiSyst) * m_mc_xsacc * 1.e3 / m_init_sow;
        if (m_isMiNNLOPS) {  // special treatment here : MiNNLOPS weights are
                             // proportional to the cross section and fluctuate
            norm /= m_mc_xsacc;
            norm_xsUp /= m_mc_xsacc;
            norm_xsDn /= m_mc_xsacc;
            norm_lumUp /= m_mc_xsacc;
            norm_lumDn /= m_mc_xsacc;
        }
    }

    std::cout << std::endl << "Histogram normalization : " << std::endl;
    std::cout << " - Int lumi = " << m_intLumi << " +/- "
              << m_lumiSyst * m_intLumi << std::endl;
    std::cout << " - MC cross-section = " << m_mc_xsacc << " +/- "
              << (m_mc_xsaccUp - m_mc_xsacc) << std::endl;
    std::cout << " - initial sum of weights = " << m_init_sow << std::endl;
    std::cout << " - MC normalisation factor = " << norm << std::endl;
    std::cout << std::endl;

    TFile* fOut = new TFile(outfile.c_str(), "RECREATE");

    std::cout << std::endl << "Writing out:" << std::endl;
    for (unsigned int isel = 0; isel < m_selectors.size(); isel++) {
        fOut->cd();
        m_selectors[isel]->getCutFlow(norm)->Write();
        m_selectors[isel]->WriteHists("", norm);
        if (m_isMC && m_applyNormSyst) {
            m_selectors[isel]->WriteHists("", norm, "_NormVariations", "_Nom",
                                          false, false);
            m_selectors[isel]->WriteHists("", norm_xsUp, "_NormVariations",
                                          "_Xsec_up_" + m_proctype, false,
                                          false);
            m_selectors[isel]->WriteHists("", norm_xsDn, "_NormVariations",
                                          "_Xsec_down_" + m_proctype, false,
                                          false);
            m_selectors[isel]->WriteHists("", norm_lumUp, "_NormVariations",
                                          "_Lumi_up_" + m_proctype, false,
                                          false);
            m_selectors[isel]->WriteHists("", norm_lumDn, "_NormVariations",
                                          "_Lumi_down_" + m_proctype, false,
                                          false);
        }
        m_selectors[isel]->Summary(norm);
    }

    for (unsigned int ialg = 0; ialg < m_userAnalyses.size(); ialg++) {
        m_userAnalyses[ialg]->setNormFactor(norm);
        m_userAnalyses[ialg]->Finalize();
    }

    // save configuration into output file
    m_config->saveParamTree(fOut);

    fOut->Close();
    if (m_isMC)
        m_sysNameGetter->saveSysNames();
}

void EventLoop::Process(long long int firstEvt, long long int lastEvt) {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    int ifirst = 0;
    if (firstEvt > 0)
        ifirst = firstEvt;
    Long64_t nentries = m_chain->GetEntries();
    if (lastEvt > 0)
        nentries = lastEvt + 1;

    if (m_normPartialRunCorr &&
        (firstEvt > 0 || lastEvt > 0))  // scale sum of weights
        m_init_sow *= (float)(nentries - ifirst) / m_chain->GetEntries();

    for (Long64_t jentry = ifirst; jentry < nentries; jentry++) {

        Long64_t ientry = m_chain->LoadTree(jentry);
        if (ientry < 0)
            break;

        if (m_chain->GetTreeNumber() != m_treeNb) {
            m_treeNb = m_chain->GetTreeNumber();
            WHEREAMI_INFO();
            std::cout << "Processing Tree   " << m_treeNb << " / "
                      << m_chain->GetNtrees() - 1 << "  from file "
                      << m_chain->GetCurrentFile()->GetName() << std::endl;
            for (unsigned int isel = 0; isel < m_selectors.size(); isel++)
                m_selectors[isel]->UpdateFormulaLeaves();
        }

        m_chain->GetEntry(jentry);
        if (jentry % 10000 == 0)
            std::cout << "Event  " << jentry << " / " << nentries << std::endl;

        if (m_isSherpaMC && fabs((*m_treeIn->EventWeight)["gen"]) > 100.) {
            std::cout << "Rejecting large-weight Sherpa event "
                      << ((*m_treeIn->EventWeight)["gen"]) << std::endl;
            continue;
        }

        if ((m_isDYMC && m_treeIn->tlep_born_pt->size() < 1) ||
            (m_isDYMC_NC && m_treeIn->tlep_born_pt->size() < 2)) {
            std::cout << "DYMC : " << m_isDYMC << " ; NC : " << m_isDYMC_NC
                      << std::endl;
            std::cout << "Check nb. of Born charged leptons : "
                      << m_treeIn->tlep_born_pt->size()
                      << " ; neutrinos : " << m_treeIn->tneutrino_pt->size()
                      << std::endl;
            std::cout << "--> Rejecting DY event without Born-level truth info"
                      << std::endl;
            continue;
        }

        if (print_debug) {
            WHEREAMI();
            std::cout << std::endl
                      << std::endl
                      << "Start processing ientry/jentry = " << ientry << "/"
                      << jentry << std::endl;
            std::cout << "Run: " << m_treeIn->RunNumber
                      << " Event: " << m_treeIn->EvtNumber << std::endl;
        }

        if (m_isMC) {
            m_sysNameGetter->updateSysNames();
            if (m_localSF)
                m_localSF->pickSFperiod();
        }

        // Selector loop

        bool execAfter = false;

        for (unsigned int isel = 0; isel < m_selectors.size(); isel++)
            m_selectors[isel]->clear();

        // ... event selection and reweightings

        for (unsigned int isel = 0; isel < m_selectors.size(); isel++) {

            if (std::find(m_reweightSelTypes.begin(), m_reweightSelTypes.end(),
                          m_selectors[isel]->getType()) !=
                m_reweightSelTypes.end()) {
                m_selectors[isel]->fillAll();
                for (unsigned int irwt = 0; irwt < m_reweighters.size();
                     irwt++) {
                    m_reweighters[irwt]->calculateWeights();
                    m_selectors[isel]->addWeightVariations(
                        m_reweighters[irwt]->getWeightValues());
                }
            }

            bool result = m_selectors[isel]->selectionLoop();
            if (m_selectors[isel]->getName() == m_userAnaSelector) {
                execAfter = result;
                for (unsigned int irwt = 0; irwt < m_reweighters.size();
                     irwt++) {
                    for (unsigned int ialg = 0; ialg < m_userAnalyses.size();
                         ialg++) {
                        if (irwt == 0)
                            m_userAnalyses[ialg]->resetWeights();
                        m_userAnalyses[ialg]->addWeightVariations(
                            m_reweighters[irwt]->getWeightValues());
                    }
                }
            }
        }

        // ... user analyses running for all events

        for (unsigned int ialg = 0; ialg < m_userAnalyses.size(); ialg++)
            m_userAnalyses[ialg]->ExecuteBeforeSelection();

        // ... user analyses running for selected events only

        for (unsigned int ialg = 0; ialg < m_userAnalyses.size(); ialg++)
            if (execAfter)
                m_userAnalyses[ialg]->ExecuteAfterSelection();
            else
                m_userAnalyses[ialg]->ExecuteAfterSelectionFail();

        if (print_debug) {
            WHEREAMI();
            std::cout << "  Done processing ientry/jentry = " << ientry << "/"
                      << jentry << std::endl;
        }
    }
}

void EventLoop::setupSelectors() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    m_selectors.clear();

    try {

        const YAML::Node& node = m_config->getNode("Selections");

        for (unsigned int i = 0; i < node.size(); i++) {

            string selname, seltype, cutfile, histfile;
            node[i]["name"] >> selname;
            node[i]["type"] >> seltype;
            node[i]["cuts"] >> cutfile;
            if (!node[i].FindValue("hist"))
                histfile = "";
            else
                node[i]["hist"] >> histfile;

            int nlevels = 0;
            if (!node[i].FindValue("levels"))
                nlevels = 999;
            else
                nlevels = node[i]["levels"];

            if (seltype == "Electron") {
                m_treeOut->branchElectrons();
                m_selectors.push_back(new ElectronSelector(
                    m_treeIn, m_treeOut, selname, m_confpath + cutfile,
                    m_config, m_isMC, m_sqrts, m_year, m_localSF));
                if (histfile.length() >= 1)
                    m_selectors[m_selectors.size() - 1]->setHistograms(
                        m_confpath, histfile, seltype, nlevels);

            } else if (seltype == "Muon") {

                m_treeOut->branchMuons();
                m_selectors.push_back(new MuonSelector(
                    m_treeIn, m_treeOut, selname, m_confpath + cutfile,
                    m_config, m_isMC, m_sqrts, m_year, m_localSF));
                if (histfile.length() >= 1)
                    m_selectors[m_selectors.size() - 1]->setHistograms(
                        m_confpath, histfile, seltype, nlevels);

            } else if (seltype == "Jet") {

                m_treeOut->branchJets();
                m_selectors.push_back(new JetSelector(
                    m_treeIn, m_treeOut, selname, m_confpath + cutfile,
                    m_config, m_isMC, m_sqrts, m_year));
                if (histfile.length() >= 1)
                    m_selectors[m_selectors.size() - 1]->setHistograms(
                        m_confpath, histfile, seltype, nlevels);

            } else if (seltype == "Truth" && m_isMC) {

                m_treeOut->branchTruth();
                m_treeOut->branchTruthSmeared();
                m_selectors.push_back(new TruthSelector(
                    m_treeIn, m_treeOut, selname, m_confpath + cutfile,
                    m_config, m_isMC, m_sqrts, m_year));
                if (histfile.length() >= 1) {
                    m_selectors[m_selectors.size() - 1]->setHistograms(
                        m_confpath, histfile, seltype, nlevels);
                    if (std::find(m_reweightSelTypes.begin(),
                                  m_reweightSelTypes.end(),
                                  seltype) != m_reweightSelTypes.end())
                        for (unsigned int j = 0; j < m_reweighters.size(); j++)
                            m_selectors[m_selectors.size() - 1]
                                ->addHistogramVariations(
                                    m_reweighters[j]->getWeightNames(),
                                    m_reweightStore, m_reweightVeto);
                }

            } else if (seltype == "Event") {

                m_treeOut->branchEvent();
                m_selectors.push_back(new EventSelector(
                    m_treeIn, m_treeOut, selname, m_confpath + cutfile,
                    m_config, m_isMC, m_sqrts, m_year, m_localSF));
                if (histfile.length() >= 1) {
                    m_selectors[m_selectors.size() - 1]->setHistograms(
                        m_confpath, histfile, seltype, nlevels);
                    if (std::find(m_reweightSelTypes.begin(),
                                  m_reweightSelTypes.end(),
                                  seltype) != m_reweightSelTypes.end())
                        for (unsigned int j = 0; j < m_reweighters.size(); j++)
                            m_selectors[m_selectors.size() - 1]
                                ->addHistogramVariations(
                                    m_reweighters[j]->getWeightNames(),
                                    m_reweightStore, m_reweightVeto);
                }

            } else

                std::cout
                    << seltype
                    << "[31m  is an unrecognised selector type. Skipping[0m"
                    << std::endl;

            if (print_debug) {
                WHEREAMI();
                std::cout << "Creating selector " << selname
                          << " of type: " << seltype << std::endl
                          << "   Cuts defined in "
                          << ConfigTool::substEnvironmentVariables(m_confpath +
                                                                   cutfile)
                          << std::endl;
                if (histfile.length() >= 1)
                    std::cout << "   Histograms defined in "
                              << ConfigTool::substEnvironmentVariables(
                                     m_confpath + histfile)
                              << std::endl;
                else
                    std::cout << "   No histograms defined." << std::endl;
            }
        }

    } catch (YAML::ParserException& e) {

        std::cout << e.what() << std::endl;
    }
}

void EventLoop::getMCInfo() {

    m_isEventSel = false;
    for (unsigned int isel = 0; isel < m_selectors.size(); isel++) {
        if (m_selectors[isel]->getType() == "Event") {
            m_isEventSel = true;
            EventSelector* tempES = (EventSelector*)m_selectors[isel];
            float Feff = tempES->getFilterEff();
            m_mc_xsacc = tempES->getXsec() * Feff;
            m_mc_xsaccUp = tempES->getXsecUp() * Feff;
            m_mc_xsaccDn = tempES->getXsecDn() * Feff;
            m_proctype = tempES->getProcessType();
            break;
        }
    }

    if (!m_isEventSel)
        std::cout << "no Event Selector is provided, cannot normalise MC"
                  << std::endl;
}

void EventLoop::setupAnalyses() {

    m_userAnalyses.clear();

    // Read user analyses to be run

    vector<string> names = m_config->getStringParamVec("USERANA_LIST");
    if (names.size() == 0) {
        WHEREAMI();
        cout << "  -> no UserAnalysis found" << endl << endl;
        return;
    }

    m_userAnaSelector = m_config->getStringParam("USERANA_SEL");

    // Initialise them

    for (vector<string>::iterator iname = names.begin(); iname != names.end();
         iname++)
        m_userAnalyses.push_back(
            UserAnalysis::load(*iname, m_treeIn, m_treeOut, m_config));

    cout << endl << "Initializing algos:" << endl;
    for (unsigned int ialg = 0; ialg < m_userAnalyses.size(); ialg++) {
        cout << " - " << m_userAnalyses[ialg]->GetName() << endl;

        // weight variations
        for (unsigned int j = 0; j < m_reweighters.size(); j++)
            m_userAnalyses[ialg]->addWeightNames(
                m_reweighters[j]->getWeightNames());

        m_userAnalyses[ialg]->Initialize();
    }
    cout << endl;
}

void EventLoop::setupReweighters() {

    // debug condition
    bool print_debug = (m_DEBUG > 0 && m_treeIn->EvtNumber % m_DEBUG == 0);

    m_reweighters.clear();

    // Read reweighters to be applied

    vector<string> seltypes = m_config->getStringParamVec("REWEIGHTERS_SEL");
    if (find(seltypes.begin(), seltypes.end(), "Event") != seltypes.end() ||
        find(seltypes.begin(), seltypes.end(), "Truth") != seltypes.end())
        m_reweightSelTypes = seltypes;
    else if (seltypes.size() == 0)
        m_reweightSelTypes = {"Event"};
    else {
        WHEREAMI();
        cout << "  -> no valid Reweighting selectors found" << endl << endl;
        return;
    }
    cout << "  -> Reweighting selectors: " << endl;
    for (unsigned int i = 0; i < m_reweightSelTypes.size(); i++)
        cout << "       " << m_reweightSelTypes[i] << endl;
    cout << endl;

    vector<string> names = m_config->getStringParamVec("REWEIGHTERS");
    if (names.size() == 0) {
        WHEREAMI();
        cout << "  -> no Reweightings found" << endl << endl;
        return;
    }

    m_reweightStore = m_config->getStringParamVec("REWEIGHTERS_STORE");
    m_reweightVeto = m_config->getStringParamVec("REWEIGHTERS_VETO");

    // Initialise them

    for (vector<string>::iterator iname = names.begin(); iname != names.end();
         iname++) {

        if (*iname == "Test")
            m_reweighters.push_back(
                new TestReweighter(m_treeIn, m_treeOut, *iname, m_config));
        else if (*iname == "BosonMass")
            m_reweighters.push_back(
                new BosonMassReweighter(m_treeIn, m_treeOut, *iname, m_config));
        else if (*iname == "PDF")
            m_reweighters.push_back(
                new PDFReweighter(m_treeIn, m_treeOut, *iname, m_config));
        else if (*iname == "Bootstrap")
            m_reweighters.push_back(
                new BootstrapReweighter(m_treeIn, m_treeOut, *iname, m_config));
        else if (*iname == "SF")
            m_reweighters.push_back(new SFReweighter(
                m_treeIn, m_treeOut, *iname, m_config, m_localSF));
        else if (*iname == "RecoilCalib")
            m_reweighters.push_back(new RecoilCalibReweighter(
                m_treeIn, m_treeOut, *iname, m_config));
        else if (*iname == "ElecCalib")
            m_reweighters.push_back(
                new ElecCalibReweighter(m_treeIn, m_treeOut, *iname, m_config));
        else
            std::cout
                << *iname
                << "[31m  is an unrecognised Reweighter type. Skipping[0m"
                << std::endl;

        if (print_debug)
            WHEREAMI();
        std::cout << "Creating reweighter of type: " << *iname << std::endl;
    }
}
