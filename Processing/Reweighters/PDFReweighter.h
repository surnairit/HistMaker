#ifndef PDFREWEIGHTER_H
#define PDFREWEIGHTER_H

#include <string>
#include <vector>

#include "Reweighter.h"
#include "ptweight.h"

class PDFReweighter : public Reweighter {

   public:
    PDFReweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                  string name, ConfigTool* config);
    ~PDFReweighter() {}

    void calculateWeights();

   private:
    std::string m_wildcard;
    std::map<std::string, float>* m_Weights;

    bool m_doUserWeight;
    TF1* m_usrwgt;

    bool m_doPtConstraint;
    ptweight* m_ptw;
    string m_ptConstraintType;
    string m_path, m_tag, m_ptConstraint1D, m_ptConstraint2D;
};

#endif
