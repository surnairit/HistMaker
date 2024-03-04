#ifndef REWEIGHTER_H
#define REWEIGHTER_H

#include <iostream>
#include <sstream>
#include <vector>

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "TF1.h"
#include "TFile.h"
#include "TH1D.h"
#include "TH1F.h"
#include "TLorentzVector.h"
#include "TTree.h"
#include "TTreeFormula.h"
#include "Utils/DBGUtils.h"

using namespace std;

class Reweighter {

   protected:
    // input and output trees

    MiniTreeMakerCommon* m_treeIn;
    TransientTree* m_treeOut;

    // name of this reweighter

    string m_name;

    // analysis configuration

    ConfigTool* m_config;

    // named weights associated to the histograms.
    // NB : the weights should be *relative deviations*, i.e. typically centered
    // around 0 and small compared to 1

    vector<string> m_weightNames;
    vector<double> m_weightValues;

    // other flags

    bool m_DEBUG;

   public:
    Reweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut, string name,
               ConfigTool* config);
    virtual ~Reweighter();

    virtual void calculateWeights() = 0;

    vector<string> getWeightNames();
    vector<double> getWeightValues();
};

#endif
