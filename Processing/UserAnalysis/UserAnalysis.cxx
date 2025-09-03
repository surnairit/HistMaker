#define USERANALYSIS_CXX

#include "UserAnalysis.h"

UserBase* UserAnalysis::load(string name, MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, ConfigTool* config) {

    if (name == "Example")
        return (UserBase*)new Example(treeIn, treeOut, config);
    else if (name == "IsolationEfficiencyAnalysis")
        return (UserBase*)new IsolationEfficiencyAnalysis(treeIn, treeOut, config);
    else if (name == "TestUserAnalysis")
        return (UserBase*)new TestUserAnalysis(treeIn, treeOut, config);
    else if (name == "MicroTreeMaker")
        return (UserBase*)new MicroTreeMaker(treeIn, treeOut, config);
    else if (name == "TruthAnalysis")
        return (UserBase*)new TruthAnalysis(treeIn, treeOut, config);
    else if (name == "RecoilCalibHistos")
        return (UserBase*)new RecoilCalibHistos(treeIn, treeOut, config);
    else
        return 0;
}
