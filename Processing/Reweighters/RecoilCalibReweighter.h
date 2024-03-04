#ifndef RECOILCALIBREWEIGHTER_H
#define RECOILCALIBREWEIGHTER_H

#include <string>
#include <vector>

#include "Corrections/RecoilCalibration.h"
#include "Reweighter.h"

class RecoilCalibReweighter : public Reweighter {

   public:
    RecoilCalibReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                          string name, ConfigTool* config);
    ~RecoilCalibReweighter() {}

    void calculateWeights();

   private:
    bool m_debug;

    RecoilCalibration* m_recoilCalibTool = 0;
    int m_nBinsResol, m_nBinsResponse;
};

#endif
