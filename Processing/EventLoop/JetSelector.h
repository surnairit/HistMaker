#ifndef JETSELECTOR_H
#define JETSELECTOR_H

#include <vector>
#include <string>

#include "Selector.h"
#include "LocalSF.h"
#include "MomentumCorrection.h"

class JetSelector : public Selector {

 public:
 
  JetSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string cutname, string cutfile, ConfigTool* config, bool isMC);
  ~JetSelector() {}

  void clear() { m_treeOut->clearJets(); }

  // calculate object weights
  // - idx : jet index
  // - wtype : type of weight; see Selector.h
  // - mode : 0 = scale factor; 1 = MC efficiency
  double getWeight(Selector::WeightType wtype=Selector::Total, unsigned int idx=0, int mode=0);

  // fill transient tree with selected jets
  bool fillSelected();

 private:

  long m_jetcounter;
  static int m_counter;
  bool m_DEBUG;
  string m_jetPtSystCP;

};

#endif //JETSELECTOR_H
