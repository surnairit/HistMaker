#ifndef BOSONMASSREWEIGHTER_H
#define BOSONMASSREWEIGHTER_H

#include <string>
#include <vector>

#include "Reweighter.h"
#include "ReweightingTools/Constants.h"
#include "ReweightingTools/LineShapeTool.h"
#include "TRandom.h"

class BosonMassReweighter : public Reweighter {

   public:
    BosonMassReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                        string name, ConfigTool* config);
    ~BosonMassReweighter() {}

    void calculateWeights();

   private:
    LineShapeTool* m_lst;
    vector<float> m_massSteps;
    vector<float> m_widthSteps;
};

#endif
