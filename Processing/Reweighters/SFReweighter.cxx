#ifndef SFREWEIGHTER_CXX
#define SFREWEIGHTER_CXX

#include "SFReweighter.h"

SFReweighter::SFReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                           string name, ConfigTool* config, LocalSF* m_localSF)
    : Reweighter(treeIn, treeOut, name, config) {

    // decide whether it is Z or W MC... this is copypasted from EventSelector
    string wzdir = getenv("WZDIR");
    string filepath = wzdir + "/Utils/list_data.txt";
    cout << filepath << endl;
    m_mcpar = new ParamsMC(filepath);
    if (m_treeIn->mcChannelNumber == 0) {
        WHEREAMI();
        cout << "Inconsistency : mcChannelNumber=0. Quitting" << endl;
        throw std::exception();
    } else {
        string mctype =
            m_mcpar->getProcessTypeByMCID(m_treeIn->mcChannelNumber);
        if (mctype == "Zee" || mctype == "Zmumu")
            m_isZMC = true;  // handle Ztautau?!
        else
            m_isZMC = false;
    }

    m_DEBUG = (bool)m_config->getIntParam("DEBUGSF", 0);
    string calibPath = m_config->getStringParam(
        "CALIBCORRPATH",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/");
    string calibTag = m_config->getStringParam("CALIBCORRTAG", "2018_v00/");

    // below follows LocalSF setup, maybe move all of this to the class itself
    // at some point.. Muons
    m_userMuonSFs = m_config->getIntParam("MUONSF_USR", 0);
    m_userElecSFs = m_config->getIntParam("ELECSF_USR", 0);

    if (m_userMuonSFs || m_userElecSFs)
        m_SF = m_localSF;

    // retrieve from config which systs we want to do
    elecSysSources = m_config->getStringParamVec(
        "ELECSF_USR_DOSYS");  //{"reco", "id", "iso", "trig"};
    muonSysSources = m_config->getStringParamVec(
        "MUONSF_USR_DOSYS");  //{"reco", "ttva", "iso", "trig"};

    // these will be lists with all fancy variation names
    //    std::vector<std::string> elecSFsysts;
    //    std::vector<std::string> muonSFsysts;

    if (m_userElecSFs) {
        for (auto type : elecSysSources) {
            std::vector<std::string> curSys = m_SF->InitiaSysList("el", type);
            elecSFsysts.insert(elecSFsysts.end(), curSys.begin(), curSys.end());
            std::cout << "Systematic variation for ELECTRONS to be considered: "
                      << type << std::endl;
        }
    }

    if (m_userMuonSFs) {
        for (auto type : muonSysSources) {
            std::vector<std::string> curSys = m_SF->InitiaSysList("mu", type);
            muonSFsysts.insert(muonSFsysts.end(), curSys.begin(), curSys.end());
            std::cout << "Systematic variation for MUONS to be considered: "
                      << type << std::endl;
        }
    }

    el_recoWP = m_config->getStringParam("ELEC_RECO_WP", "medium");
    mu_recoWP = m_config->getStringParam("MUON_RECO_WP", "medium");

    string sysfile_str = m_config->getStringParam(
        "SF_SYS_LIST",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/"
        "2018_v00/allsysts.txt");
    // if sysfile_str is not an absolute path, prepend with
    // CALIBCORRPATH/CALIBCORRTAG
    if (sysfile_str.rfind("/", 0) != 0)
        sysfile_str = calibPath + "/" + calibTag + "/" + sysfile_str;
    readSystematicsList(sysfile_str);
    std::cout << "READING SYS LIST.-......" << std::endl;
    for (auto sauce : SystematicsList) {
        std::cout << sauce.first << " " << std::endl;
        for (auto sys : sauce.second) {
            std::cout << sys << std::endl;
            m_weightNames.push_back(sys);
        }
    }

    m_weightNames.insert(m_weightNames.end(), muonSFsysts.begin(),
                         muonSFsysts.end());
    //    m_weightNames.insert(m_weightNames.end(), elecSFsysts.begin(),
    //    elecSFsysts.end());
    for (auto sys : elecSFsysts) {
        m_weightNames.push_back(sys + "_up");
        m_weightNames.push_back(sys + "_down");
    }

    // Get whitelist of systematics patterns
    // Can be used to reduce number of systematics for tests
    // If no list given, all sytematics will be used
    std::vector<std::string> sfSystPatterns =
        m_config->getStringParamVec("SF_SYS_PATTERNS");
    if (sfSystPatterns.size() > 0) {
        std::cout << "limit SF systs to those with the following patterns: "
                  << std::endl;
        for (const auto& pat : sfSystPatterns) {
            std::cout << pat + "(_up|_down)*" << std::endl;
        }
        filterSysts(sfSystPatterns);
    }

    if (m_DEBUG) {
        std::cout << "Below is the list of SF vars..." << std::endl;
        for (auto const& var : m_weightNames)
            std::cout << var << std::endl;
    }
    if (m_config->getIntParam("DEBUGLEPSFSYS", 0)) {
        ofstream file;
        file.open("systematics_leptons_userSF.txt");
        for (auto sys : m_weightNames) {
            file << sys << "\n";
        }
        file.close();
    }
}

void SFReweighter::filterSysts(std::vector<std::string> patterns) {
    cout << "SFReweighter weight names before filtering" << m_weightNames.size()
         << endl;
    m_weightNames = filterNames(m_weightNames, patterns);
    cout << "SFReweighter weight names after filtering" << m_weightNames.size()
         << endl;
    elecSFsysts = filterNames(elecSFsysts, patterns);
    muonSFsysts = filterNames(muonSFsysts, patterns);
}

std::vector<std::string> SFReweighter::filterNames(
    const std::vector<std::string>& names,
    const std::vector<std::string>& patterns) {
    std::vector<std::regex> res;
    for (const auto& pat : patterns) {
        res.push_back(std::regex(pat + "(_up|_down)*"));
    }
    std::vector<std::string> filtered_names;
    for (auto name : names) {
        for (const auto& re : res) {
            if (std::regex_match(name, re)) {
                filtered_names.push_back(name);
                break;
            }
        }
    }
    return filtered_names;
}

void SFReweighter::calculateWeights() {

    bool isWel = m_treeOut->elcut_n == 1 && m_treeOut->mucut_n == 0;
    bool isWmu = m_treeOut->elcut_n == 0 && m_treeOut->mucut_n == 1;

    bool isZel = m_treeOut->elcut_n == 2 && m_treeOut->mucut_n == 0;
    bool isZmu = m_treeOut->elcut_n == 0 && m_treeOut->mucut_n == 2;

    double nomSFwgt;
    std::map<std::string, double> nontrivVariations;
    m_weightValues.clear();
    updateSFMaps();

    if (m_userElecSFs) {
        if (isWel) {
            nomSFwgt = m_SF->WCalculateEl(&m_treeOut->elcut_tlv[0]);
            //   for(auto sys : m_weightNames){
            for (auto sys : elecSFsysts) {
                double _shift =
                    m_SF->WCalculateElSystDiff(&m_treeOut->elcut_tlv[0], sys);
                if (_shift != 0) {
                    nontrivVariations[sys + "_up"] = _shift / nomSFwgt;
                    nontrivVariations[sys + "_down"] = -1. * _shift / nomSFwgt;
                } else {
                    nontrivVariations[sys + "_up"] = 0;
                    nontrivVariations[sys + "_down"] = 0;
                }
            }
        }
        if (isZel) {
            nomSFwgt = m_SF->ZCalculateEl(&m_treeOut->elcut_tlv[0],
                                          &m_treeOut->elcut_tlv[1]);
            for (auto sys : elecSFsysts) {
                double _shift = m_SF->ZCalculateElSystDiff(
                    &m_treeOut->elcut_tlv[0], &m_treeOut->elcut_tlv[1], sys);
                if (_shift != 0 && _shift < nomSFwgt) {
                    nontrivVariations[sys + "_up"] = _shift / nomSFwgt;
                    nontrivVariations[sys + "_down"] = -1. * _shift / nomSFwgt;
                } else {
                    nontrivVariations[sys + "_up"] = 0;
                    nontrivVariations[sys + "_down"] = 0;
                }
            }
        }
    }
    if (m_userMuonSFs) {
        if (isWmu) {
            nomSFwgt = m_SF->WCalculateMu(&m_treeOut->mucut_tlv[0]);
            for (auto sys : m_weightNames) {
                if (nomSFwgt !=
                    m_SF->WCalculateMuSyst(&m_treeOut->mucut_tlv[0], sys)) {
                    nontrivVariations[sys] =
                        (m_SF->WCalculateMuSyst(&m_treeOut->mucut_tlv[0], sys) -
                         nomSFwgt) /
                        nomSFwgt;  //
                } else {
                    nontrivVariations[sys] = 0;
                }
            }
        }
        if (isZmu) {
            nomSFwgt = m_SF->ZCalculateMu(&m_treeOut->mucut_tlv[0],
                                          &m_treeOut->mucut_tlv[1]);
            for (auto sys : m_weightNames) {
                if (nomSFwgt != m_SF->ZCalculateMuSyst(&m_treeOut->mucut_tlv[0],
                                                       &m_treeOut->mucut_tlv[1],
                                                       sys)) {
                    nontrivVariations[sys] =
                        (m_SF->ZCalculateMuSyst(&m_treeOut->mucut_tlv[0],
                                                &m_treeOut->mucut_tlv[1], sys) -
                         nomSFwgt) /
                        nomSFwgt;
                }

                else
                    nontrivVariations[sys] = 0;
            }
        }
    }

    std::map<std::string, double> all_vars;
    // below if not using user corrections but instead SFs and variations from
    // minitree
    if (!m_userElecSFs && elecSysSources.size()) {
        if (isWel) {
            int index = m_treeOut->elcut_index[0];
            for (auto const& source : elecSysSources) {
                std::map<std::string, float> curr_vars =
                    getMiniTreeVariations(index, "el", source);
                float nom = getMiniTreeNomWeight(index, "el", source);
                for (auto const& var : curr_vars)
                    curr_vars[var.first] = (var.second - nom) / nom;
                all_vars.insert(curr_vars.begin(), curr_vars.end());
            }
        }
        if (isZel) {
            int index0 = m_treeOut->elcut_index[0];
            int index1 = m_treeOut->elcut_index[1];
            for (auto const& source : elecSysSources) {
                std::map<std::string, float> curr_vars0 =
                    getMiniTreeVariations(index0, "el", source);
                std::map<std::string, float> curr_vars1 =
                    getMiniTreeVariations(index1, "el", source);
                float nom0 = getMiniTreeNomWeight(index0, "el", source);
                float nom1 = getMiniTreeNomWeight(index1, "el", source);
                for (auto const& var : curr_vars0)
                    curr_vars0[var.first] =
                        (curr_vars0[var.first] * curr_vars1[var.first] -
                         nom0 * nom1) /
                        (curr_vars0[var.first] * curr_vars1[var.first]);
                all_vars.insert(curr_vars0.begin(), curr_vars0.end());
            }
        }
        nontrivVariations = all_vars;
    }

    if (!m_userMuonSFs && muonSysSources.size()) {
        if (isWmu) {
            int index = m_treeOut->mucut_index[0];
            for (auto const& source : muonSysSources) {
                std::map<std::string, float> curr_vars =
                    getMiniTreeVariations(index, "mu", source);
                float nom = getMiniTreeNomWeight(index, "mu", source);
                for (auto const& var : curr_vars) {
                    // std::cout << "current var... " << var.first << "   nom,
                    // varSF: " << nom <<"  "<<var.second  << std::endl;
                    curr_vars[var.first] = (var.second - nom) / nom;
                }
                all_vars.insert(curr_vars.begin(), curr_vars.end());
            }
        }
        if (isZmu) {
            int index0 = m_treeOut->mucut_index[0];
            int index1 = m_treeOut->mucut_index[1];
            for (auto const& source : muonSysSources) {
                std::map<std::string, float> curr_vars0 =
                    getMiniTreeVariations(index0, "mu", source);
                std::map<std::string, float> curr_vars1 =
                    getMiniTreeVariations(index1, "mu", source);
                float nom0 = getMiniTreeNomWeight(index0, "mu", source);
                float nom1 = getMiniTreeNomWeight(index1, "mu", source);
                for (auto const& var : curr_vars0) {
                    curr_vars0[var.first] =
                        (curr_vars0[var.first] * curr_vars1[var.first] -
                         nom0 * nom1) /
                        (curr_vars0[var.first] * curr_vars1[var.first]);
                }
                all_vars.insert(curr_vars0.begin(), curr_vars0.end());
            }
        }
        nontrivVariations = all_vars;
    }

    // fill weight vector in the proper order
    for (auto name : m_weightNames) {
        if (nontrivVariations.find(name) == nontrivVariations.end())
            m_weightValues.push_back(0.);
        else
            m_weightValues.push_back(
                isnan(nontrivVariations[name]) ? 0. : nontrivVariations[name]);
    }

    // loop for writing histograms to outputfile runs over size of the vector
    // with vars, thus it must not be 0!
    if (m_weightValues.size() == 0) {
        std::vector<double> vec(m_weightNames.size(), 0);
        m_weightValues = vec;
    }
}

float SFReweighter::getMiniTreeNomWeight(int index, std::string leptype,
                                         std::string source) {
    if (leptype == "mu") {
        if (source == "reco")
            return nomSFmap["mu_" + mu_recoWP + "_recosf"][index];
        if (source == "pt")
            return nomSFmap["mu_pt"][index];
        if (source == "idpt")
            return nomSFmap["mu_idpt"][index];
        else
            return nomSFmap["mu_" + source + "sf"][index];
    }
    if (leptype == "el") {
        if (source == "reco")
            return nomSFmap["el_recosf"][index];
        if (source == "pt")
            return nomSFmap["el_pt"][index];
        else
            return nomSFmap["el_" + el_recoWP + "_" + source + "sf"][index];
    } else
        return 99999.;
}

std::map<std::string, float> SFReweighter::getMiniTreeVariations(
    int index, std::string leptype, std::string source) {
    if (leptype == "mu") {

        if (source == "reco")
            return sysvectorsmap["mu_sys_" + mu_recoWP + "_recosf_vec"][index];
        if (source == "pt")
            return sysvectorsmap["mu_syspt_vec"][index];
        if (source == "idpt")
            return sysvectorsmap["mu_sysidpt_vec"][index];
        else
            return sysvectorsmap["mu_sys" + source + "sf_vec"][index];
    }
    if (leptype == "el") {
        if (source == "reco")
            return sysvectorsmap["el_sysrecosf_vec"][index];
        if (source == "pt")
            return sysvectorsmap["el_syspt_vec"][index];
        else
            return sysvectorsmap["el_sys_" + el_recoWP + "_" + source +
                                 "sf_vec"][index];
    }
    throw std::exception();
}

std::string SFReweighter::configToSys(std::string leptype, std::string source) {
    if (leptype == "mu") {
        if (source == "reco")
            return ("mu_sys_" + mu_recoWP + "_recosf_vec");
        if (source == "pt")
            return ("mu_syspt_vec");
        if (source == "idpt")
            return ("mu_sysidpt_vec");
        else
            return ("mu_sys" + source + "sf_vec");
    }
    if (leptype == "el") {
        if (source == "reco")
            return ("el_sysrecosf_vec");
        if (source == "pt")
            return ("el_syspt_vec");
        else
            return ("el_sys_" + el_recoWP + "_" + source + "sf_vec");
    }
    throw std::exception();
}

void SFReweighter::updateSFMaps() {

    // _quality this variable do not exist any more, in the transient tree we
    // save the ID output from the treeIn
    // 0 is medium, 1 is tight
    // el_recoWP = m_treeOut->el_quality ? "tight" : "medium";
    // mu_recoWP = m_treeOut->mu_quality ? "tight" : "medium";

    sysvectorsmap["mu_sys_medium_recosf_vec"] =
        *m_treeIn->mu_sys_medium_recosf_vec;
    sysvectorsmap["mu_sys_tight_recosf_vec"] =
        *m_treeIn->mu_sys_tight_recosf_vec;
    sysvectorsmap["mu_syspt_vec"] = *m_treeIn->mu_syspt_vec;
    sysvectorsmap["mu_sysidpt_vec"] = *m_treeIn->mu_sysidpt_vec;
    sysvectorsmap["mu_sysisosf_vec"] = *m_treeIn->mu_sysisosf_vec;
    sysvectorsmap["mu_systtvasf_vec"] = *m_treeIn->mu_systtvasf_vec;
    sysvectorsmap["mu_systrigsf_vec"] = *m_treeIn->mu_systrigsf_vec;
    // sysvectorsmap["mu_sysisodataeff_vec"          ] =
    // *m_treeIn->mu_sysisodataeff_vec          ;
    // sysvectorsmap["mu_sys_medium_recodataeff_vec" ] =
    // *m_treeIn->mu_sys_medium_recodataeff_vec ;

    sysvectorsmap["el_syspt_vec"] = *m_treeIn->el_syspt_vec;
    sysvectorsmap["el_sysrecosf_vec"] = *m_treeIn->el_sysrecosf_vec;
    sysvectorsmap["el_sys_loose_idsf_vec"] = *m_treeIn->el_sys_loose_idsf_vec;
    sysvectorsmap["el_sys_loose_isosf_vec"] = *m_treeIn->el_sys_loose_isosf_vec;
    sysvectorsmap["el_sys_loose_trigsf_vec"] =
        *m_treeIn->el_sys_loose_trigsf_vec;
    sysvectorsmap["el_sys_loose_trigmceff_vec"] =
        *m_treeIn->el_sys_loose_trigmceff_vec;
    sysvectorsmap["el_sys_medium_idsf_vec"] = *m_treeIn->el_sys_medium_idsf_vec;
    sysvectorsmap["el_sys_medium_isosf_vec"] =
        *m_treeIn->el_sys_medium_isosf_vec;
    sysvectorsmap["el_sys_medium_trigsf_vec"] =
        *m_treeIn->el_sys_medium_trigsf_vec;
    sysvectorsmap["el_sys_medium_trigmceff_vec"] =
        *m_treeIn->el_sys_medium_trigmceff_vec;
    sysvectorsmap["el_sys_tight_trigsf_vec"] =
        *m_treeIn->el_sys_tight_trigsf_vec;
    sysvectorsmap["el_sys_tight_trigmceff_vec"] =
        *m_treeIn->el_sys_tight_trigmceff_vec;
    sysvectorsmap["el_sys_tight_idsf_vec"] = *m_treeIn->el_sys_tight_idsf_vec;
    sysvectorsmap["el_sys_tight_isosf_vec"] = *m_treeIn->el_sys_tight_isosf_vec;

    nomSFmap["mu_medium_recosf"] = *m_treeIn->mu_medium_recosf;
    // nomSFmap["mu_medium_recodataeff"              ] = *m_treeIn->
    // mu_medium_recodataeff     ;
    nomSFmap["mu_tight_recosf"] = *m_treeIn->mu_tight_recosf;
    nomSFmap["mu_ttvasf"] = *m_treeIn->mu_ttvasf;
    // nomSFmap["mu_isodataeff"                      ] = *m_treeIn->
    // mu_isodataeff             ;
    nomSFmap["mu_isosf"] = *m_treeIn->mu_isosf;
    nomSFmap["mu_trigsf"] = *m_treeIn->mu_trigsf;
    nomSFmap["mu_pt"] = *m_treeIn->mu_pt;
    nomSFmap["mu_idpt"] = *m_treeIn->mu_idpt;

    nomSFmap["el_recosf"] = *m_treeIn->el_recosf;
    nomSFmap["el_loose_idsf"] = *m_treeIn->el_loose_idsf;
    nomSFmap["el_medium_idsf"] = *m_treeIn->el_medium_idsf;
    nomSFmap["el_tight_idsf"] = *m_treeIn->el_tight_idsf;
    nomSFmap["el_loose_isosf"] = *m_treeIn->el_loose_isosf;
    nomSFmap["el_medium_isosf"] = *m_treeIn->el_medium_isosf;
    nomSFmap["el_tight_isosf"] = *m_treeIn->el_tight_isosf;
    nomSFmap["el_loose_trigsf"] = *m_treeIn->el_loose_trigsf;
    // nomSFmap["el_loose_trigmceff"                 ] = *m_treeIn->
    // el_loose_trigmceff        ;
    nomSFmap["el_medium_trigsf"] = *m_treeIn->el_medium_trigsf;
    // nomSFmap["el_medium_trigmceff"                ] = *m_treeIn->
    // el_medium_trigmceff       ;
    nomSFmap["el_tight_trigsf"] = *m_treeIn->el_tight_trigsf;
    // nomSFmap["el_tight_trigmceff"                 ] = *m_treeIn->
    // el_tight_trigmceff        ;
    //
    // std::cout << "updatesfmap..." << std::endl;
    // std::cout << "sysvectorsmap.size() = "<<sysvectorsmap.size()  << "
    // nomSFmap.size()  = " <<  nomSFmap.size() << std::endl;

    // m_treeOut->sysvectorsmap = sysvectorsmap;
}

void SFReweighter::readSystematicsList(string sysfile_str) {
    if (m_userMuonSFs || m_userElecSFs)
        return;

    std::string type = elecSysSources.size() ? "el" : "mu";
    std::vector<std::string> sources =
        elecSysSources.size() ? elecSysSources : muonSysSources;
    std::string line;
    ifstream sysfile(sysfile_str);
    if (sysfile.is_open()) {
        while (getline(sysfile, line)) {
            for (auto source : sources) {
                if (line.find(configToSys(type, source)) != std::string::npos) {
                    SystematicsList[configToSys(type, source)].push_back(
                        line.erase(0, configToSys(type, source).length() + 1));
                }
            }
        }
    } else {
        cout << "ERROR could not find file " << sysfile_str << endl;
    }
}

#endif
