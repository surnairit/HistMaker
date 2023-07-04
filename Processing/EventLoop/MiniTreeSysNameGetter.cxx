#ifndef MINITREESYSNAMEGETTER_CXX
#define MINITREESYSNAMEGETTER_CXX

#include "MiniTreeSysNameGetter.h"

MiniTreeSysNameGetter::MiniTreeSysNameGetter( MiniTreeMakerCommon* treeIn, ConfigTool *m_config  ){
    m_treeIn = treeIn;
    writeSysNameFiles = m_config->getIntParam("WRITESYSNAMESFILES", 0);
    filepath = m_config->getStringParam("SYSNAMESFILE_PATH", "minitreesysnames.txt");
}


void MiniTreeSysNameGetter::updateSysNames(){
    if(!writeSysNameFiles) return;

    std::map< std::string, std::vector< std::map<std::string,float> > > sysvectorsmap;

    sysvectorsmap["mu_syspt_vec"]                  = *m_treeIn->mu_syspt_vec;
    sysvectorsmap["mu_sysidpt_vec"]                = *m_treeIn->mu_sysidpt_vec;
    sysvectorsmap["mu_systtvasf_vec"]              = *m_treeIn->mu_systtvasf_vec;
    sysvectorsmap["mu_sys_medium_recosf_vec"]      = *m_treeIn->mu_sys_medium_recosf_vec;
    sysvectorsmap["mu_sys_medium_recodataeff_vec"] = *m_treeIn->mu_sys_medium_recodataeff_vec;
    sysvectorsmap["mu_sys_tight_recosf_vec"]       = *m_treeIn->mu_sys_tight_recosf_vec;
    sysvectorsmap["mu_sysisosf_vec"]               = *m_treeIn->mu_sysisosf_vec;
    sysvectorsmap["mu_sysisodataeff_vec"]          = *m_treeIn->mu_sysisodataeff_vec;
    sysvectorsmap["mu_systrigsf_vec"]              = *m_treeIn->mu_systrigsf_vec;
    sysvectorsmap["el_syspt_vec"]                  = *m_treeIn->el_syspt_vec;
    sysvectorsmap["el_sysrecosf_vec"]              = *m_treeIn->el_sysrecosf_vec;
    sysvectorsmap["el_sys_loose_idsf_vec"]         = *m_treeIn->el_sys_loose_idsf_vec;
    sysvectorsmap["el_sys_loose_isosf_vec"]        = *m_treeIn->el_sys_loose_isosf_vec;
    sysvectorsmap["el_sys_loose_trigsf_vec"]       = *m_treeIn->el_sys_loose_trigsf_vec;
    sysvectorsmap["el_sys_loose_trigmceff_vec"]    = *m_treeIn->el_sys_loose_trigmceff_vec;
    sysvectorsmap["el_sys_medium_idsf_vec"]        = *m_treeIn->el_sys_medium_idsf_vec;
    sysvectorsmap["el_sys_medium_isosf_vec"]       = *m_treeIn->el_sys_medium_isosf_vec;
    sysvectorsmap["el_sys_medium_trigsf_vec"]      = *m_treeIn->el_sys_medium_trigsf_vec;
    sysvectorsmap["el_sys_medium_trigmceff_vec"]   = *m_treeIn->el_sys_medium_trigmceff_vec;
    sysvectorsmap["el_sys_tight_trigsf_vec"]       = *m_treeIn->el_sys_tight_trigsf_vec;
    sysvectorsmap["el_sys_tight_trigmceff_vec"]    = *m_treeIn->el_sys_tight_trigmceff_vec;
    sysvectorsmap["el_sys_tight_idsf_vec"]         = *m_treeIn->el_sys_tight_idsf_vec;
    sysvectorsmap["el_sys_tight_isosf_vec"]        = *m_treeIn->el_sys_tight_isosf_vec;
    
    //these are the vectors
    for(auto const& sysvec : sysvectorsmap ){
        //these are the particles in the vector
        for(unsigned int i=0; i<sysvec.second.size(); i++){
            //these are the systs for the particle
            for(auto const& sys : sysvec.second[i]){
                //keep updating the set with keys
                allSyst[sysvec.first].insert(sys.first);
            }
        }
    }
}

void MiniTreeSysNameGetter::saveSysNames(){
    if(!writeSysNameFiles) return;

    ofstream file;
    file.open(filepath);

    for(auto const& sysvec : allSyst){
        //std::cout << "below come variations for:              " << sysvec.first << std::endl;
        //file <<"#" << sysvec.first << "\n";
        for(auto const& sys : sysvec.second){
            //std::cout << sys<< std::endl;
            file << sysvec.first << "#" << sys<< "\n";
        }
    }
    file.close();
}


#endif
