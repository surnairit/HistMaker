
#ifndef ZBALANCE_CXX
#define ZBALANCE_CXX

#include "Zbalance.h"

Zbalance::Zbalance(MiniTreeMakerCommon* treeIn,
                                 TransientTree* treeOut,
                                 ConfigTool* config): UserBase(treeIn, treeOut, config) {

  m_AlgName = "Zbalance";

}


bool Zbalance::ExecuteBeforeSelection() {

  return true;

}


bool Zbalance::ExecuteAfterSelection() {
  
  
  double w = m_treeOut->eventWeight;
  
  std::vector<TLorentzVector> recoLeptons = (m_treeOut->mucut_tlv);
  TLorentzVector boson = recoLeptons.at(0) + recoLeptons.at(1);

  //Start making a Z+1jet selection

  // DR (Z, lepton) < 0.35 -- not used here
  // pT_jet > 10GeV, |eta| <0.8
  // pT_sub < max(0.3 x pT_ref, 12)
  // Dphi (jet, Z) > 2.9
  //
  float maxpt = -1.;
  float maxpt_sub = -1.;
  int jetI = -1 ;
  for( auto i = 0; i < m_treeOut->jetcut_tlv.size() ; i++){ //select leading jet pT
    if(m_treeOut->jetcut_tlv[i].Pt() > maxpt){ //leading
      maxpt = m_treeOut->jetcut_tlv[i].Pt();
      jetI = i ;
    }
    if(m_treeOut->jetcut_tlv[i].Pt() > maxpt_sub && m_treeOut->jetcut_tlv[i].Pt() < maxpt){ //subleading
      maxpt_sub = m_treeOut->jetcut_tlv[i].Pt();
    }
  }
  if(maxpt < 10000 || abs(m_treeOut->jetcut_tlv[jetI].Eta() ) > 0.8 )
    return true;
  if( maxpt_sub > max(0.3 * boson.Pt(), 12000.) )
    return true;
  if( deltaPhi( m_treeOut->jetcut_tlv[jetI].Phi(), boson.Phi() ) < 2.9)
    return true;
  
  double Rdb = boson.Pt() / maxpt ; 
  
  h_Rdb -> Fill(Rdb, w);
  h_Rdb_v_ptref -> Fill(Rdb, boson.Pt()/1000.,  w);

  return true;

}


bool Zbalance::ExecuteAfterSelectionFail() {

  return true;

}


bool Zbalance::Initialize() {

  //Initialize your own histos.
  h_Rdb = new TH1D("h_Rdb", "R_db", 100, 0, 5) ;
  h_Rdb_v_ptref = new TH2D("h_Rdb_v_ptref", "R_db_v_ptref", 100, 0, 5, 100, 0, 100) ;
  return true;

}


bool Zbalance::Finalize() {

  //Uncomment to create the folder that correspondto your algo and then wrtie your own histos.
  TDirectory* dir = gFile->mkdir( "Zbalance" );
  dir->cd();
  gDirectory->pwd();
  
  h_Rdb->Write();
  h_Rdb_v_ptref ->Write();
  
  return true;

}


#endif
