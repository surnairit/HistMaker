#ifndef REWEIGHTER_CXX
#define REWEIGHTER_CXX

#include "Reweighter.h"

Reweighter::Reweighter(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                       string name, ConfigTool* config)
    : m_treeIn(treeIn), m_treeOut(treeOut), m_name(name), m_config(config) {

    // settings and flags

    m_DEBUG = (bool)m_config->getIntParam("DEBUGWEIGHTS");
}

Reweighter::~Reweighter() {}

vector<double> Reweighter::getWeightValues() {

    return m_weightValues;
}

vector<string> Reweighter::getWeightNames() {

    return m_weightNames;
}

#endif
