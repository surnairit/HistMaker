#ifndef TRANSIENTTREE_H
#define TRANSIENTTREE_H

#include <iostream>
#include <vector>
#include <string>
#include <map>

#include "TLVUtils.h"
#include <TTree.h>
#include <TLorentzVector.h>    
#include <TROOT.h>

class TransientTree {

  public:

    TransientTree(string name="derived");
    ~TransientTree();

    TTree*   m_tree;

    // Electron passing cuts

    int                          elcut_n;
    vector<int>                  elcut_index;
    vector<double>               elcut_charge;
    vector<double>               elcut_LooseID;
    vector<double>               elcut_MediumID;
    vector<double>               elcut_TightID;
    vector<double>               elcut_offlineWeight;
    vector<double>               elcut_offlineMCEff;
    vector<double>               elcut_triggerWeight;
    vector<double>               elcut_triggerMCEff;
    vector<double>               elcut_triggerMatched;
    vector<double>               elcut_isIsolated;
    vector<double>               elcut_ptcone20;
    vector<double>               elcut_topoetcone20;
    vector<double>               elcut_ptvarcone20topT;
    vector<TLorentzVector>       elcut_tlv;
    vector<TLorentzVector>*      elcut_tlv_branch;

    void branchElectrons();    
    void clearElectrons();    

    // Muons passing cuts

    int                          mucut_n;
    vector<int>                  mucut_index;
    vector<double>               mucut_charge;
    vector<double>               mucut_TightID;
    vector<double>               mucut_offlineWeight;
    vector<double>               mucut_offlineMCEff;
    vector<double>               mucut_triggerWeight;
    vector<double>               mucut_triggerMCEff;
    vector<double>               mucut_triggerMatched;
    vector<double>               mucut_isIsolated;
    vector<double>               mucut_ptcone20;
    vector<double>               mucut_topoetcone20;
    vector<double>               mucut_ptvarcone20topT;
    vector<TLorentzVector>       mucut_tlv;
    vector<TLorentzVector>*      mucut_tlv_branch;
 
    int                          murem_n;
    vector<TLorentzVector>       murem_tlv;
    vector<TLorentzVector>*      murem_tlv_branch;
    
    void branchMuons();
    void clearMuons();    

    // Jets passing cuts

    int                          jetcut_n;
    int                          jetcut_nFwd;
    vector<int>                  jetcut_index;
    vector<double>               jetcut_weight;
    vector<double>               jetcut_drmu;
    vector<double>               jetcut_drel;
    vector<double>       	 jetcut_Ptraw;
    vector<int>       	         jetcut_status;
    vector<TLorentzVector>       jetcut_tlv;
    vector<TLorentzVector>*      jetcut_tlv_branch;

    void branchJets();
    void clearJets();
    
    // Event variables

    bool                         eventFilled;

    double                       eventWeight;
    double                       pileupWeight;
    double                       sumetWeight;
    double                       vertexWeight;
    double                       pvlepWeight;
    double                       objectWeight;
    double                       vxp_z0Rew;

    double                       sumEt;
    double                       sumEtUE;
    TLorentzVector               ut_tlv;
    TLorentzVector*              ut_tlv_branch;
    TLorentzVector               met_tlv;
    TLorentzVector*              met_tlv_branch;

    int                          recoW_charge;
    double                       recoW_mT;
    TLorentzVector               recoW_tlv;
    TLorentzVector*              recoW_tlv_branch;

    double                       recoZ_mT;
    double                       recoZ_mTPlus;
    double                       recoZ_mTMinus;
    double                       recoZ_metPlus;
    double                       recoZ_metMinus; 
    TLorentzVector               recoZ_tlv; 
    TLorentzVector*              recoZ_tlv_branch;

    double                       recoCosThetaCS;
    double                       recoPhiCS;
    double                       recoPhiStar;

    double                       uParBoson;
    double                       uPerpBoson;
    double                       uParGenBoson;
    double                       uPerpGenBoson;
    double                       uParLepton;
    double                       uPerpLepton;

    void branchEvent();
    void clearEvent();    

    // Truth

    bool                         truthFilled;

    double                       genWeight;
    double                       kinWeight;
    double                       truthWeight;

    int                          genBoson_type;
    double                       genBoson_mT;
    TLorentzVector               genBoson_tlv;
    TLorentzVector*              genBoson_tlv_branch;
    
    int                          genLeptons_n;
    vector<int>                  genLeptons_type;
    vector<TLorentzVector>       genLeptons_tlv;
    vector<TLorentzVector>*      genLeptons_tlv_branch;

    int                          genNeutrinos_n;
    vector<int>                  genNeutrinos_type;
    vector<TLorentzVector>       genNeutrinos_tlv;
    vector<TLorentzVector>*      genNeutrinos_tlv_branch;

    int                          genPhotons_n;
    vector<TLorentzVector>       genPhotons_tlv;
    vector<TLorentzVector>*      genPhotons_tlv_branch;

    double                       genCosThetaCS;
    double                       genPhiCS;
    double                       genPhiStar;

    void branchTruth();
    void clearTruth();

    // Smeared truth

    int                          smearedLeptons_n;
    vector<int>                  smearedLeptons_type;
    vector<float>                smearedLeptons_offlineWeight;  
    vector<float>                smearedLeptons_triggerWeight;  
    vector<TLorentzVector>       smearedLeptons_tlv;
    vector<TLorentzVector>*      smearedLeptons_tlv_branch;

    int                          smearedNeutrinos_n;
    vector<int>                  smearedNeutrinos_type;
    vector<TLorentzVector>       smearedNeutrinos_tlv;
    vector<TLorentzVector>*      smearedNeutrinos_tlv_branch;

    int                          smearedPhotons_n;
    vector<TLorentzVector>       smearedPhotons_tlv;
    vector<TLorentzVector>*      smearedPhotons_tlv_branch;

    int                          smearedBoson_type;
    double                       smearedBoson_mT;
    TLorentzVector               smearedBoson_tlv;
    TLorentzVector*              smearedBoson_tlv_branch;
    TLorentzVector               smearedRecoil_tlv;
    TLorentzVector*              smearedRecoil_tlv_branch;

    double                       smearedUParGenBoson;
    double                       smearedUPerpGenBoson;
    double                       smearedUParGenLepton;
    double                       smearedUPerpGenLepton;

    void branchTruthSmeared();
    void clearTruthSmeared();

};

#endif
