#ifndef LINESHAPEREWEIGHTER_H
#define LINESHAPEREWEIGHTER_H

#include "Reweighter.h"

#include "TH1.h"

#include <vector>
#include <string>

class LineShapeReweighter : public Reweighter {

 public:
  
  LineShapeReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string name, ConfigTool* config);
  ~LineShapeReweighter() {}

  void calculateWeights();

 private:

  TH1D *m_massratio;

};

#endif











