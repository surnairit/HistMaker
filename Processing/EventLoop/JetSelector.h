#ifndef JETSELECTOR_H
#define JETSELECTOR_H

#include <string>
#include <vector>

#include "Corrections/LocalSF.h"
#include "Corrections/MomentumCorrection.h"
#include "Selector.h"

class JetSelector : public Selector {

   public:
    JetSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                string cutname, string cutfile, ConfigTool* config, bool isMC);
    ~JetSelector() {}

    void clear() { m_treeOut->clearJets(); }

    // calculate object weights
    // - idx : jet index
    // - wtype : type of weight; see Selector.h
    // - mode : 0 = scale factor; 1 = MC efficiency
    double getWeight(Selector::WeightType wtype = Selector::Total,
                     unsigned int idx = 0, int mode = 0);

    // fill transient tree with selected jets
    bool fillSelected();

   private:
    long m_jetcounter;
    static int m_counter;
    bool m_DEBUG;
};

#endif  // JETSELECTOR_H
