#ifndef TESTREWEIGHTER_H
#define TESTREWEIGHTER_H

#include <string>
#include <vector>

#include "Reweighter.h"

class TestReweighter : public Reweighter {

   public:
    TestReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                   std::string name, ConfigTool* config);
    ~TestReweighter() {}

    void calculateWeights();
};

#endif
