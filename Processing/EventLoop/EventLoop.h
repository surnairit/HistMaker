#ifndef EVENTLOOP_H
#define EVENTLOOP_H

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"

#include "ConfigTool.h"

#include "Selector.h"
#include "MuonSelector.h"
#include "ElectronSelector.h"
#include "JetSelector.h"
#include "EventSelector.h"
#include "TruthSelector.h"

#include "Reweighters/Reweighter.h"
#include "Reweighters/TestReweighter.h"
#include "Reweighters/BosonMassReweighter.h"
#include "Reweighters/PDFReweighter.h"
#include "Reweighters/BootstrapReweighter.h"
#include "Reweighters/SFReweighter.h"
#include "Reweighters/ElecCalibReweighter.h"
#include "Reweighters/RecoilCalibReweighter.h"
#include "MiniTreeSysNameGetter.h"
#include "Corrections/LocalSF.h"

#include "UserAnalysis/UserBase.h"
#include "UserAnalysis/UserAnalysis.h"

#include <sys/stat.h>
#include <map>
#include <string>
#include <iostream>
#include <fstream> 
#include <sstream> 

#include "TChain.h"
#include "TFile.h"
#include "TSystem.h"

class EventLoop {

 private:
  
  TChain* m_chain;
  int m_treeNb;
  MiniTreeMakerCommon* m_treeIn;
  TransientTree* m_treeOut;

  ConfigTool* m_config;
  string m_confpath;

  string m_userAnaSelector;
  vector<UserBase*> m_userAnalyses; 
  void setupAnalyses();

  vector<Selector*> m_selectors; 
  void setupSelectors();

  bool m_isEventSel=false, m_applyLumiNorm=false, m_applyNormSyst=false, m_normPartialRunCorr=false;
  float m_mc_xsacc, m_mc_xsaccUp, m_mc_xsaccDn; // xsec * filterEff
  float m_intLumi, m_lumiSyst ; //DataLumi
  float m_init_sow; //initial sum of generator weights
  string m_proctype;
  void getMCInfo();

  vector<Reweighter*> m_reweighters;
  vector<string> m_reweightSelTypes;
  void setupReweighters();
  vector<string> m_reweightStore;
  vector<string> m_reweightVeto;

  MiniTreeSysNameGetter *m_sysNameGetter;

  // data type, energy, ...
  bool    m_isMC;
  bool    m_isSherpaMC;
  double  m_sqrts;

  

  bool m_DEBUG;

 public:
  
  EventLoop(string inputfile);
  ~EventLoop();

  void Initialise(string configfile, string reconf, string confpath, bool isMC, double sqrts);
  void Process(long long int firstEvt=0, long long int lastEvt=-1);
  void Finalise(string outfile);

  LocalSF* m_localSF=NULL;

};

#endif
