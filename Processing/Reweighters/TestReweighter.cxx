#ifndef TESTREWEIGHTER_CXX
#define TESTREWEIGHTER_CXX

#include "TestReweighter.h"

TestReweighter::TestReweighter(MiniTreeMakerCommon* treeIn,
                               TransientTree* treeOut, std::string name,
                               ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = (bool)m_config->getIntParam("DEBUGTEST", 0);

    m_weightNames.push_back("nom");
    m_weightNames.push_back("x4");
    m_weightNames.push_back("x2");
    m_weightNames.push_back("d2");
    m_weightNames.push_back("d4");

    m_weightValues.push_back(1.);
    m_weightValues.push_back(1.);
    m_weightValues.push_back(1.);
    m_weightValues.push_back(1.);
    m_weightValues.push_back(1.);
}

void TestReweighter::calculateWeights() {

    // NB : the weights should be *relative deviations*, i.e. typically centered
    // around 0 and small compared to 1
    m_weightValues[0] = 0.4;
    m_weightValues[1] = 0.2;
    m_weightValues[2] = 0.0;
    m_weightValues[3] = -0.2;
    m_weightValues[4] = -0.4;
}

#endif
