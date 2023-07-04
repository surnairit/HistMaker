#ifndef USERBASE_H
#define USERBASE_H

#include "MiniTreeMakerCommon.h"
#include "TransientTree.h"
#include "ConfigTool.h"

#include <iostream>

#include "TH1F.h"
#include "TH2F.h"
#include "TFile.h"

using namespace std;

class UserBase {
  
 public:
  UserBase(MiniTreeMakerCommon* treeIn,
	   TransientTree* treeOut,
	   ConfigTool* config);
  virtual ~UserBase();

  MiniTreeMakerCommon* m_treeIn;
  TransientTree* m_treeOut;
  ConfigTool* m_config;

  virtual bool ExecuteBeforeSelection()=0;  
  virtual bool ExecuteAfterSelection()=0;
  virtual bool ExecuteAfterSelectionFail()=0;
  virtual bool Initialize()=0; 
  virtual bool Finalize()=0;

  string m_AlgName;
  inline string GetName() { return m_AlgName; }

  double m_normFactor=1.;
  inline void setNormFactor(double norm) { m_normFactor = norm; }

};

#endif
