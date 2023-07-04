#ifndef MUONSELECTOR_CXX
#define MUONSELECTOR_CXX

#include "MuonSelector.h"

int MuonSelector::m_counter=0;

MuonSelector::MuonSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string cutname, string cutfile, ConfigTool* config, bool isMC, LocalSF *m_localSF):
  Selector(treeIn, treeOut, cutname, cutfile, "Muon", config, isMC) {

  stringstream ss;
  ss << "muon" << m_counter;
  string selectorName = ss.str();
  m_counter++;
 
  UpdateTTFNames(selectorName);

  // specific settings for this selector

  // ... pT systematic variations from CP tools
  
  m_muonPtSystCP = m_config->getStringParam("MUONPT_SYST_CP", "");

  // ... user muon corrections
  
  string correctionFile;

  m_userMuonSFs   = m_config->getIntParam("MUONSF_USR",0);
  if(m_userMuonSFs && m_isMC){

    cout << endl << "MuonSelector : Initializing Muon SF corrections" << endl;

    m_SF = m_localSF;
  }

  m_userMuonCalib = m_config->getIntParam("MUONCALIB_USR",0);
  if(m_userMuonCalib) {
    
    cout << endl << "Initializing Muon Sagitta corrections" << endl;
    m_sagcorr = new SagittaCorrection();
    
    correctionFile = m_config->getStringParam("MUONCALIB_SAGCORR","");
    if(correctionFile != "") {
      cout << endl << " - correction data : " << m_calibPath+m_calibTag+correctionFile << endl;
      m_sagcorr->initialize(m_calibPath+m_calibTag+correctionFile);
    }
    
  }
  //isoWP = shortenIsoWP(m_config->getStringParam("MUONSF_USR_ISO_WP", "FixedCutLoose"));

  // ... store soft muons?

  m_storeSoftMuons = m_config->getIntParam("STORESOFTMUONS",0);
  
  // ... default muon quality cuts (updated during first call to getWeight())                                                                                                         

  m_isMedium = true;
  m_isTight = false;
  m_isIsolated = false;
  m_isTriggerMatched = false;
  m_weightsSet = false;

  //iso settings 
  iso_topoetcone            = m_config->getStringParam ( "MUONISO_TOPOETCONE"                , ""       );
  iso_topoet_minval         = m_config->getFloatParam  ( "MUONISO_TOPOETCONE_MINVAL"         , -99999999. );
  iso_topoet_maxval         = m_config->getFloatParam  ( "MUONISO_TOPOETCONE_MAXVAL"         , 99999999.  );
  iso_topoet_dontdividebypt = m_config->getBoolParam   ( "MUONISO_TOPOETCONE_DONTDIVIDEBYPT" , false    );

  iso_ptvarcone             = m_config->getStringParam ( "MUONISO_PTVARCONE"                 , ""       );
  iso_ptvar_minval          = m_config->getFloatParam  ( "MUONISO_PTVARCONE_MINVAL"          , -99999999. );
  iso_ptvar_maxval          = m_config->getFloatParam  ( "MUONISO_PTVARCONE_MAXVAL"          , 99999999.  );
  iso_ptvar_dontdividebypt  = m_config->getBoolParam   ( "MUONISO_PTVARCONE_DONTDIVIDEBYPT"  , false    );

  // ... spam

  m_DEBUG = (bool) m_config->getIntParam("DEBUGMUON",0);
 
}


bool MuonSelector::fillSelected() {

  m_treeOut->clearMuons();

  // ... sort and fill selected muons

  vector<selObject> selObjects;
  for(vector<unsigned int>::iterator it = m_indexPass.begin(); it!=m_indexPass.end(); ++it) { 

    double charge         = (*m_treeIn->mu_charge)[*it];
    double offlineWeight  = (m_isMC) ? getWeight(Selector::Offline, *it, 0) : 1.;
    double offlineMCEff   = (m_isMC) ? getWeight(Selector::Offline, *it, 1) : 1.;
    double triggerWeight  = (m_isMC) ? getWeight(Selector::Trigger, *it, 0) : 1.;
    double triggerMCEff   = (m_isMC) ? getWeight(Selector::Trigger, *it, 1) : 1.;
    bool   triggerMatched = (*m_treeIn->mu_trigMatch)[*it];

    double pt = (*m_treeIn->mu_pt)[*it];

    if(m_muonPtSystCP.size()>0)
      pt = (*m_treeIn->mu_syspt_vec)[*it][m_muonPtSystCP];

    if(m_userMuonCalib) {

      // ... sagitta bias
      if(!m_isMC)
	pt = m_sagcorr->getSagittaCorrection(pt, (*m_treeIn->mu_eta)[*it], charge);

      // ... momentum scale
      // TODO. Use MomentumCorrection class
    }

    bool passtopoetIso = passTopoEtConeIso(iso_topoetcone, iso_topoet_minval, iso_topoet_maxval, (*m_treeIn->mu_isolation)[*it], pt, iso_topoet_dontdividebypt);
    bool passptvarIso  = passPtVarConeIso (iso_ptvarcone,  iso_ptvar_minval,  iso_ptvar_maxval,  (*m_treeIn->mu_isolation)[*it], pt, iso_ptvar_dontdividebypt );
    bool isIsolated = passtopoetIso && passptvarIso;
    bool ispassID =  (*m_treeIn->mu_isTight)[*it];

    TLorentzVector tlv;
    tlv.SetPtEtaPhiM(pt, (*m_treeIn->mu_eta)[*it], (*m_treeIn->mu_phi)[*it], 105.658);

    selObject sel = {(*it), charge, offlineWeight, offlineMCEff, triggerWeight, triggerMCEff, triggerMatched, isIsolated, ispassID, tlv };
    selObjects.push_back(sel);
  
  }
  sort(selObjects.begin(),selObjects.end());

  m_treeOut->mucut_n = selObjects.size();
  for(unsigned int i=0; i<selObjects.size(); i++) {
    m_treeOut->mucut_index.push_back( selObjects[i].index );
    m_treeOut->mucut_charge.push_back( selObjects[i].charge );
    m_treeOut->mucut_passID.push_back( selObjects[i].ispassID );
    m_treeOut->mucut_offlineWeight.push_back( selObjects[i].offlineWeight );
    m_treeOut->mucut_offlineMCEff.push_back( selObjects[i].offlineMCEff );
    m_treeOut->mucut_triggerWeight.push_back( selObjects[i].triggerWeight );
    m_treeOut->mucut_triggerMCEff.push_back( selObjects[i].triggerMCEff );
    m_treeOut->mucut_triggerMatched.push_back( selObjects[i].triggerMatched );
    m_treeOut->mucut_isIsolated.push_back( selObjects[i].isIsolated);
    m_treeOut->mucut_tlv.push_back( selObjects[i].tlv );
  }  

  // ... fill "soft" muon block : muons that were not removed/replaced in the recoil calculation, AND not selected here
  
  if(m_storeSoftMuons) {
    TLorentzVector tlv;
    for(int i=0; i<(int)m_treeIn->incl_mu_eta->size(); i++) {    
      tlv.SetPtEtaPhiM( (*m_treeIn->incl_mu_pt)[i]-(*m_treeIn->incl_mu_ptloss)[i], (*m_treeIn->incl_mu_eta)[i], (*m_treeIn->incl_mu_phi)[i], 105.658);
      m_treeOut->murem_tlv.push_back( tlv );
      m_treeOut->murem_n++;
    }
  }

  // ... spam
  
  if( m_DEBUG ) {
    
    WHEREAMI();

    std::cout << " - Preselected muon candidates (mu_*):" << std::endl;
    for(unsigned int i=0; i<m_treeIn->mu_pt->size(); i++) {
      std::cout << "  " << i << "  pT = " << (*m_treeIn->mu_pt)[i] << "  eta = " << (*m_treeIn->mu_eta)[i] << "  phi = " << (*m_treeIn->mu_phi)[i] 
		<< "  removed/replaced : " << (*m_treeIn->mu_inrecoil)[i] << "  ID : " << (*m_treeIn->mu_isTight)[i] << std::endl;
      std::cout << "     Isolation : " << std::endl;
      std::map<std::string, float>::iterator it;
      for (it = (*m_treeIn->mu_isolation)[i].begin(); it != (*m_treeIn->mu_isolation)[i].end(); it++)
	std::cout << "       " << it->first << " " << it->second << std::endl;
    }
    std::cout << " - Selected candidates (mucut_*):" << std::endl;
    for(unsigned int i=0; i<m_treeOut->mucut_tlv.size(); i++) 
      std::cout << "  " << i << "  pT = " << m_treeOut->mucut_tlv[i].Pt() << "  eta = " << m_treeOut->mucut_tlv[i].Eta() 
		<< "  index : " << m_treeOut->mucut_index[i] << "  inRecoil : " << (*m_treeIn->mu_inrecoil)[m_treeOut->mucut_index[i]] << std::endl;
    std::cout << " - Inclusive muons (incl_mu_*):" << std::endl;
    for(unsigned int i=0; i<m_treeIn->incl_mu_pt->size(); i++)
      std::cout << "  " << i << "  pT = " << (*m_treeIn->incl_mu_pt)[i] << "  eta = " << (*m_treeIn->incl_mu_eta)[i] << "  phi = " << (*m_treeIn->incl_mu_phi)[i] << std::endl;
    std::cout << " - Remaining muons after OR (murem_*, to be added to the recoil):" << std::endl;
    for(unsigned int i=0; i<m_treeOut->murem_tlv.size(); i++)
      std::cout << "  " << i << "  pT = " << m_treeOut->murem_tlv[i].Pt() << "  eta = " << m_treeOut->murem_tlv[i].Eta() << std::endl;

  }

  // done  
  //

  return true;
  
}

double MuonSelector::getWeight(Selector::WeightType wtype, unsigned int idx, int mode) {
  
    
  if(!m_isMC)
    return 1.;

  if(!m_weightsSet) {

    // define here the muon quality cuts, and set scale factors accordingly
    // re-think about this sometime. Guess this analyzing the applied cuts, or via a switch?

    // TODO Remove this : set required quality via a switch; load cuts and read SFs accordingly.

    string cut = getCutMgr()->finalCut().GetTitle();
    if( cut.find("mu_isTight")!=std::string::npos ) {
      m_isTight = true;
      m_isMedium = false;
    }
    if( cut.find("mu_isolation")!=std::string::npos )
      m_isIsolated = true;
    if( cut.find("mu_trigMatch")!=std::string::npos )
      m_isTriggerMatched = true;
    
    //just to have the information about which selection we apply available in the treeOut
    m_treeOut->mu_quality = m_isMedium ? 0 : 1;
    
    WHEREAMI_INFO();
    cout << "  Muon quality requirements: " << endl;
    cout << "    - Medium / Tight :  " << m_isMedium << " / " << m_isTight << endl;
    cout << "    - Isolation :       " << m_isIsolated << endl;
    cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
    cout << "  Applying corresponding scale factors." << endl;
    if( m_DEBUG )
      cout << "Cut : " << cut << endl;

    m_weightsSet = true;
    
  }
    
  double weightReco, weightIso, weightTrig;

  if(m_isMedium) {
    
    if(!m_userMuonSFs) {
      
      if(mode==0) {
	weightReco = (*m_treeIn->mu_medium_recosf)[idx];
	weightIso  = (*m_treeIn->mu_isosf)[idx];   // same for medium and tight?
	weightTrig = (*m_treeIn->mu_trigsf)[idx];  // same for medium and tight?
      } else if(mode==1) {
	weightReco = 1.; // when available : (*m_treeIn->mu_medium_recomceff)[idx];
	weightIso  = 1.; // when available : (*m_treeIn->mu_isomceff)[idx];
	weightTrig = (*m_treeIn->mu_trigmceff)[idx];
      }

    } else {
      
      TLorentzVector tlv;
      tlv.SetPtEtaPhiM((*m_treeIn->mu_pt)[idx], (*m_treeIn->mu_eta)[idx], (*m_treeIn->mu_phi)[idx], 105.658);
      weightReco = m_SF->GetMuonSF(&tlv ,"reco");
      weightIso  = m_SF->GetMuonSF(&tlv ,"iso");
      weightTrig = m_SF->GetMuonSF(&tlv ,"trig");
      
    }
    
  } else if(m_isTight) {
    
    if(!m_userMuonSFs) {

      if(mode==0) {
	weightReco = (*m_treeIn->mu_tight_recosf)[idx];
	weightIso  = (*m_treeIn->mu_isosf)[idx];   // same for medium and tight?
        weightTrig = (*m_treeIn->mu_trigsf)[idx];  // same for medium and tight?
      } else if(mode==1) {
	weightReco = 1.; // when available : (*m_treeIn->mu_tight_recomceff)[idx];
	weightIso  = 1.; // when available : (*m_treeIn->mu_isomceff)[idx];
	weightTrig = (*m_treeIn->mu_trigmceff)[idx];
      }
      
    } else {
      
      TLorentzVector tlv;
      tlv.SetPtEtaPhiM((*m_treeIn->mu_pt)[idx], (*m_treeIn->mu_eta)[idx], (*m_treeIn->mu_phi)[idx], 105.658);
      weightReco =  m_SF->GetMuonSF(&tlv ,"reco");
      weightIso  = m_SF->GetMuonSF(&tlv ,"iso");
      weightTrig = m_SF->GetMuonSF(&tlv ,"trig");
      
    }
    
  }

  //hack, need to remove later. default muon trig SFs from MC files are set to 0, thus messing 
  //up the filling of hists
  if(!weightTrig) weightTrig = 1.;

  if(wtype==Selector::Reco || wtype==Selector::ID)
    return weightReco;
  
  if(wtype==Selector::Iso)
    return weightIso;
  
  if(wtype==Selector::Trigger)
    return weightTrig;
  
  double weight = weightReco;
  
  if(m_isIsolated)
    weight *= weightIso;
  
  if(wtype==Selector::Offline)
    return weight;
  
  if(m_isTriggerMatched)
    weight *= weightTrig;
  

  if( m_DEBUG ) {

    WHEREAMI();

    cout << "  Muon index " << idx << endl;
    cout << "  Quality requirements: " << endl;
    cout << "    - Medium / Tight :  " << m_isMedium << " / " << m_isTight << endl;
    cout << "    - Isolation :       " << m_isIsolated << endl;
    cout << "    - Trigger matched : " << m_isTriggerMatched << endl;
    cout << "  Scale factors: " << endl;
    cout << "    - medium :          " << (*m_treeIn->mu_medium_recosf)[idx] << endl;
    cout << "    - tight :           " << (*m_treeIn->mu_tight_recosf)[idx] << endl;
    cout << "    - iso/medium :      " << (*m_treeIn->mu_isosf)[idx] << endl;
    cout << "    - iso/tight :       " << (*m_treeIn->mu_isosf)[idx] << endl; // same for medium and tight?
    cout << "    - trigger/medium :  " << (*m_treeIn->mu_trigsf)[idx] << endl;
    cout << "    - trigger/tight :   " << (*m_treeIn->mu_trigsf)[idx] << endl; // same for medium and tight?     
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


#endif //MUONSELECTOR_CXX

