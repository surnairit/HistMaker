
#ifndef ZBALANCE_H
#define ZBALANCE_H

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"
#include "ConfigTool.h"
#include "UserBase.h"

class Zbalance : public UserBase {

 public:
  Zbalance(MiniTreeMakerCommon* treeIn,
                  TransientTree* treeOut,
                  ConfigTool* config);

  bool ExecuteBeforeSelection();  
  bool ExecuteAfterSelection();
  bool ExecuteAfterSelectionFail();
  bool Initialize(); 
  bool Finalize();

 private:
  //Define your histos here
  TH1D *h_Rdb ;
  TH2D *h_Rdb_v_ptref;

  float deltaPhi(float phi1, float phi2) {
    return TVector2::Phi_mpi_pi(phi1-phi2);
  }

  float deltaR(float eta1, float phi1, float eta2, float phi2) {
    float deta = eta1-eta2;
    float dphi = Zbalance::deltaPhi(phi1,phi2);
    return sqrt(deta*deta+dphi*dphi);
  }

};

#endif
