#ifndef USERBASE_H
#define USERBASE_H

#include <iostream>
#include <string>
#include <vector>

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "TFile.h"
#include "TH1F.h"
#include "TH2F.h"

using namespace std;

class UserBase {

   public:
    UserBase(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
             ConfigTool* config);
    virtual ~UserBase();

    MiniTreeMakerCommon* m_treeIn;
    TransientTree* m_treeOut;
    ConfigTool* m_config;

    virtual bool ExecuteBeforeSelection() = 0;
    virtual bool ExecuteAfterSelection() = 0;
    virtual bool ExecuteAfterSelectionFail() = 0;
    virtual bool Initialize() = 0;
    virtual bool Finalize() = 0;

    string m_AlgName;
    inline string GetName() { return m_AlgName; }

    double m_normFactor = 1.;
    inline void setNormFactor(double norm) { m_normFactor = norm; }

    // for weights
    vector<double> m_weights;
    vector<string> m_weightnames;
    inline void addWeightNames(vector<string> weightNames) {
        for (auto s : weightNames)
            m_weightnames.push_back(s);
    }
    inline void addWeightVariations(vector<double> weights) {
        for (auto w : weights)
            m_weights.push_back(w);
    }
    inline void resetWeights() { m_weights.clear(); }
};

#endif
