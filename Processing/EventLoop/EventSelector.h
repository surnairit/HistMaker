#ifndef EVENTSELECTOR_H
#define EVENTSELECTOR_H

#include "Selector.h"
#include "ParamMC.h"
#include "RecoilCalibration.h"
#include "GeneratorSysRC.h"
#include "PtYMReweightingTool.h"
#include "AiReweightingTool.h"
#include "LineShapeTool.h"
#include "Constants.h"
#include "LocalSF.h"
#include "ZvtxWeight.h"

#include "TString.h"

#include <cstdlib>
#include <vector>
#include <string>
#include <exception>

class EventSelector : public Selector {

 public:
 
  EventSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string cutname, string cutfile, ConfigTool* config, bool isMC, double sqrts, LocalSF *m_localSF);
  ~EventSelector() {}

  void clear() { m_treeOut->clearEvent(); m_weightVariations.clear(); m_weightsFilled = false; }
  bool fillAll();
  double getWeight(Selector::WeightType wtype=Selector::Total, unsigned int idx=0);

  float getXsec() { return m_xsec; }
  float getXsecUp() { return m_xsecUp; }
  float getXsecDn() { return m_xsecDn; }
  float getFilterEff() { return m_feff; }
  string getProcessType() { return m_proctype; }

 private:

  static int m_counter;

  bool m_firstevt;
  bool m_weightsFilled;

  bool m_userPUWeight;

  bool m_userVtxWeight;
  ZvtxWeight* m_VtxReweightingTool = 0;

  bool m_mWReweight = false, m_blindMass = false, m_blindWidth = false;
  double m_massOffset = 0., m_widthOffset = 0.;
  LineShapeTool* m_lst = 0;

  bool m_ptymReweight;
  PtYMReweightingTool* m_ptymReweightingTool = 0;

  bool m_aiReweight;
  AiReweightingTool* m_aiReweightingTool = 0;

  bool m_userMuonSFs;
  bool m_userElecSFs;
  LocalSF* m_SF = 0;

  bool                      m_userRecoilCalib;
  string                    m_userRecoilCalibCh;
  RecoilCalibration*        m_recoilCalibTool = 0;
  RecoilCalibration::SysVar m_recoilCalibSysVar;
  int                       m_recoilCalibSysBinNb;
  string                    m_recoilCorrectionFile;
  bool			    m_RecoilCalibAltReweighting;
  bool			    m_RecoilCalibExpertMode;
  bool 			    m_RecoilCalibRew2D;
  bool 			    m_RecoilCalibRew1D;
  bool 			    m_RecoilCalibInSitu;
  GeneratorSysRC*           m_SherpaCalibTool = 0;
  bool 			    m_RecoilCalibSherpa;

  string m_recoilAlg;
  bool   m_recoilRmLooseElectrons;
  bool   m_recoilAddIncMuons;
  double m_recoilScaleMET;
  double m_recoilScaleSoftSumET;
  double m_sqrts;

  double m_CalUt; //used for the weight

  bool   m_DEBUG;

  ParamsMC* m_mcpar = 0;
  bool m_isMCWm, m_isMCWp, m_isMCZ;
  float m_xsec, m_xsecUp, m_xsecDn, m_feff; // cross-section, filter effciciency;
  string m_proctype;
  string m_McGen; //Sherpa or PowhegPythia
};

#endif //EVENTSELECTOR_H
