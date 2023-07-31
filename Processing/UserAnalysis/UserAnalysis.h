#ifndef USERANALYSIS_H
#define USERANALYSIS_H
#include "Example.h"
#include "RecoilCalibHistos.h"
#include "MicroTreeMaker.h"
#include "TruthAnalysis.h"

#include "UserBase.h"

class UserAnalysis {
public:
  UserAnalysis() {};
  ~UserAnalysis() {};

  static UserBase* load(string name,
                        MiniTreeMakerCommon* treeIn,
                        TransientTree* treeOut,
                        ConfigTool* config);
};

#endif
