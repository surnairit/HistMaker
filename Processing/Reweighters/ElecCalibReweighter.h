#ifndef ELECCALIBREWEIGHTER_H
#define ELECCALIBREWEIGHTER_H

#include <string>
#include <vector>

#include "Common/include/MomentumCorrection.h"
#include "Reweighter.h"

class ElecCalibReweighter : public Reweighter {

   public:
    ElecCalibReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                        string name, ConfigTool* config);
    ~ElecCalibReweighter() {}

    void calculateWeights();

   private:
    bool m_debug;

    MomentumCorrection* m_momcorr = 0;
    int m_nBinsAlpha, m_nBinsCCalo;
};

#endif
