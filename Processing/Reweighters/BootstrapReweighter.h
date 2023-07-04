#ifndef BOOTSTRAPREWEIGHTER_H
#define BOOTSTRAPREWEIGHTER_H

#include "Reweighter.h"

#include "TRandom3.h"

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

class BootstrapReweighter : public Reweighter {

 public:
  
  BootstrapReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string name, ConfigTool* config);
  ~BootstrapReweighter() {}

  void calculateWeights();

 private:
  long m_counter;
  int m_nToys;
  int m_seed;
  TRandom3* m_random;

};

#endif











