#ifndef USERANALYSIS_H
#define USERANALYSIS_H
#include "Example.h"
#include "IsolationEfficiencyAnalysis.h"
#include "MicroTreeMaker.h"
#include "RecoilCalibHistos.h"
#include "TruthAnalysis.h"
#include "UserBase.h"
#include "IsolationEfficiencyAnalysis.h"
#include "TestUserAnalysis.h"

class UserAnalysis {

   public:
    UserAnalysis(){};
    ~UserAnalysis(){};

    static UserBase* load(string name, MiniTreeMakerCommon* treeIn,
                          TransientTree* treeOut, ConfigTool* config);
};

#endif
