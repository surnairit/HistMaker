#ifndef JETSELECTOR_CXX
#define JETSELECTOR_CXX

#include "JetSelector.h"

int JetSelector::m_counter=0;

JetSelector::JetSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string cutname, string cutfile, ConfigTool* config, bool isMC):
  Selector(treeIn, treeOut, cutname, cutfile, "Jet", config, isMC) {

  stringstream ss;
  ss << "jet" << m_counter;
  string selectorName = ss.str();
  m_counter++;

  m_jetcounter = 0;

  UpdateTTFNames(selectorName);

  // specific settings for this selector

  // ... None
  m_jetPtSystCP = m_config->getStringParam("JETPT_SYST_CP", "");
  
  // spam
  
  m_DEBUG = (bool) m_config->getIntParam("DEBUGJET",0);
  
}


bool JetSelector::fillSelected() {
  
  m_treeOut->clearJets();
  
  // ... sort and fill selected jets

  vector<selObject> selObjects;
  for(vector<unsigned int>::iterator it = m_indexPass.begin(); it!=m_indexPass.end(); ++it) { 

    double charge          = 1.;   // dummy here
    double offlineWeight   = 1.;   // dummy here
    double offlineMCEff    = 1.;   // dummy here
    double triggerWeight   = 1.;   // dummy here
    double triggerMCEff    = 1.;   // dummy here
    bool   triggerMatched  = true; // dummy here
    bool   isIsolated      = true; // dummy here
    double ptcone20        = 0.;   // dummy here
    double topoetcone20        = 0.;   // dummy here
    double ptvarcone20topT = 0.;   // dummy here
    
    TLorentzVector tlv;
    double pt = (*m_treeIn->jet_pt)[*it];
    if(m_jetPtSystCP.size()>0)
      pt = (*m_treeIn->jet_syspt_vec)[*it][m_jetPtSystCP];
    
    tlv.SetPtEtaPhiM(pt, (*m_treeIn->jet_eta)[*it], (*m_treeIn->jet_phi)[*it], 0.);
    
    selObject sel = { (*it), charge, offlineWeight, offlineMCEff, triggerWeight, triggerMCEff, triggerMatched, isIsolated, ptcone20, ptvarcone20topT, topoetcone20, tlv };
    selObjects.push_back(sel);
    
  }    
  sort(selObjects.begin(),selObjects.end());
  
  // ... fill transient tree

  m_treeOut->jetcut_n = selObjects.size();
  m_treeOut->jetcut_nFwd = 0 ;
  for(unsigned int i=0; i<selObjects.size(); i++) {    

    double drel=999., drmu=999.;
    for(int j=0; j<m_treeOut->elcut_n; j++)
      drel = min(drel,selObjects[i].tlv.DeltaR(m_treeOut->elcut_tlv[j]));
    for(int j=0; j<m_treeOut->mucut_n; j++)
      drmu = min(drmu,selObjects[i].tlv.DeltaR(m_treeOut->mucut_tlv[j]));
    m_treeOut->jetcut_index.push_back( selObjects[i].index );
    m_treeOut->jetcut_weight.push_back( selObjects[i].offlineWeight );
    m_treeOut->jetcut_drel.push_back( drel );
    m_treeOut->jetcut_drmu.push_back( drmu );
    TBranch* br = (TBranch*)m_treeIn->getTree()->GetListOfBranches()->FindObject("jet_pt_raw");
    if(br)
      m_treeOut->jetcut_Ptraw.push_back(  (*m_treeIn->jet_pt_raw)[selObjects[i].index]  );
    br = (TBranch*)m_treeIn->getTree()->GetListOfBranches()->FindObject("jet_status");
    if(br)
      m_treeOut->jetcut_status.push_back(  (int)((*m_treeIn->jet_status)[selObjects[i].index]) );
    m_treeOut->jetcut_tlv.push_back( selObjects[i].tlv );
    if( fabs(selObjects[i].tlv.Eta() > 2.5 ) )
      m_treeOut->jetcut_nFwd ++ ;

  }  
  // ... spam
  
  if( m_DEBUG ) {
    
    WHEREAMI();
    
    std::cout << " - Preselected jet candidates (el_*):" << std::endl;
    for(unsigned int i=0; i<m_treeIn->jet_pt->size(); i++)
      std::cout << "  " << i << "  pT = " << (*m_treeIn->jet_pt)[i] << "  eta = " << (*m_treeIn->jet_eta)[i] << "  phi = " << (*m_treeIn->jet_phi)[i] << std::endl;
    std::cout << " - Selected candidates (jetcut_*):" << std::endl;
    for(unsigned int i=0; i<m_treeOut->jetcut_tlv.size(); i++) 
      std::cout << "  " << i << "  pT = " << m_treeOut->jetcut_tlv[i].Pt() << "  eta = " << m_treeOut->jetcut_tlv[i].Eta() << "  index : " << m_treeOut->jetcut_index[i] << std::endl;
    
  }

  // done  
  
  m_jetcounter++;
  return true;
  
}


double JetSelector::getWeight(Selector::WeightType wtype, unsigned int idx, int mode) {

  return 1.;

}

#endif //JETSELECTOR_CXX
