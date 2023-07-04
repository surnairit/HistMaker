#ifndef TRUTHSELECTOR_H
#define TRUTHSELECTOR_H

#include "Selector.h"
#include "SmearingTool.h"
#include "ParamMC.h"            
#include "PtYMReweightingTool.h"
#include "AiReweightingTool.h"  
#include "TLVUtils.h"

#include <vector>
#include <string>

class TruthSelector : public Selector {

 public:
 
  TruthSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string cutname, string cutfile, ConfigTool* config, double sqrts);
  ~TruthSelector() {}

  void clear() { m_treeOut->clearTruth(); m_treeOut->clearTruthSmeared(); m_weightVariations.clear(); }
  bool fillAll();
  double getWeight(Selector::WeightType wtype=Selector::Total, unsigned int idx=0);
  string getProcessType() { return m_proctype; }

 private:
  
  static int m_counter;

  bool   m_unitWeight;
  int    m_kinType;
  double m_sqrts;
  bool   m_applySmearing;
  int    m_smearingMode;
  SmearingTool* m_smearing;

  // Variables for PtY reweighting
  bool m_firstevt;
  ParamsMC* m_mcpar = 0;
  bool m_isMCWm, m_isMCWp, m_isMCZ;
  string m_proctype;

  // PtY reweighting 
  bool m_ptymReweight;
  PtYMReweightingTool* m_ptymReweightingTool = 0;

  // Ai reweighting
  bool m_aiReweight;
  AiReweightingTool* m_aiReweightingTool = 0;

  bool   m_DEBUG;

};

#endif //EVENTSELECTOR_H
