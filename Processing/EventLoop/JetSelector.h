#ifndef JETSELECTOR_H
#define JETSELECTOR_H

#include <string>
#include <vector>

#include "Common/include/MomentumCorrection.h"
#include "Corrections/LocalSF.h"
#include "Selector.h"

class JetSelector : public Selector {

   public:
    JetSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                string cutname, string cutfile, ConfigTool* config, bool isMC,
                double sqrts, int year);
    ~JetSelector() {}

    void clear() { m_treeOut->clearJets(); }

    // calculate object weights (UNIMPLEMENTED)
    // - idx : jet index
    // - wtype : type of weight; see Selector.h
    // - mode : 0 = scale factor; 1 = MC efficiency
    double getWeight();

    // fill transient tree with selected jets
    bool fillSelected();

   private:
    long m_jetcounter;
    static int m_counter;
    int m_DEBUG;
};

#endif  // JETSELECTOR_H
