#ifndef BOSONMASSREWEIGHTER_H
#define BOSONMASSREWEIGHTER_H

#include "TRandom.h"

#include "Reweighter.h"
#include "LineShapeTool.h"
#include "Constants.h"

#include <vector>
#include <string>

class BosonMassReweighter : public Reweighter {

 public:
  
  BosonMassReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string name, ConfigTool* config);
  ~BosonMassReweighter() {}

  void calculateWeights();

 private:

  LineShapeTool* m_lst;
  vector<float> m_massSteps;
  vector<float> m_widthSteps;

};

#endif











