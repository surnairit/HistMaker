#ifndef LHAPDFREWEIGHTER_H
#define LHAPDFREWEIGHTER_H

#include <string>
#include <vector>

#include "LHAPDF/LHAPDF.h"
#include "Reweighter.h"

class LHAPDFReweighter : public Reweighter {

   public:
    LHAPDFReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                     string name, ConfigTool* config);
    ~LHAPDFReweighter() {}

    void calculateWeights();

   private:
    std::map<std::string, float>* m_Weights;
    LHAPDF::PDF* m_pdf_source;
    std::vector<LHAPDF::PDF*> m_pdf_targets;

    int m_DEBUG;
};

#endif
