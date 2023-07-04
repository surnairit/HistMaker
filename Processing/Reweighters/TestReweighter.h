#ifndef TESTREWEIGHTER_H
#define TESTREWEIGHTER_H

#include "Reweighter.h"

#include <vector>
#include <string>

class TestReweighter : public Reweighter {

 public:
  
  TestReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, std::string name, ConfigTool* config);
  ~TestReweighter() {}

  void calculateWeights();

};

#endif











