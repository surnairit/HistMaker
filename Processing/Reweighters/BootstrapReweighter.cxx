#ifndef BOOTSTRAPREWEIGHTER_CXX
#define BOOTSTRAPREWEIGHTER_CXX

#include "BootstrapReweighter.h"

BootstrapReweighter::BootstrapReweighter(MiniTreeMakerCommon* treeIn,
                                         TransientTree* treeOut, string name,
                                         ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_counter = 0;
    m_nToys = m_config->getIntParam("BOOTSTRAP_NTOY", 100);
    m_seed = m_config->getIntParam("BOOTSTRAP_SEED", -1);

    m_random = new TRandom3();
    m_random->SetSeed(m_seed);

    for (int i = 0; i < m_nToys; i++) {
        string varname = "toy" + std::to_string(i);
        m_weightNames.push_back(varname);
        m_weightValues.push_back(1.);
    }

    std::cout << std::endl
              << "BootstrapReweighter::BootstrapReweighter" << std::endl;
    std::cout << " - Nb of toys :   " << m_nToys << std::endl;
    std::cout << " - Initial seed : " << m_seed << std::endl << std::endl;
}

void BootstrapReweighter::calculateWeights() {

    // Reseed every 1000th event.
    if (m_seed == -1 && m_counter % 1000 == 0)
        m_random->SetSeed(ULong_t(m_treeIn->EvtNumber) +
                          (ULong_t(m_treeIn->mcChannelNumber) - 300000) *
                              10000000);

    for (int i = 0; i < m_nToys; i++)
        m_weightValues[i] = m_random->Poisson(1.) - 1.;

    if (m_DEBUG) {
        std::cout << std::endl
                  << "BootstrapReweighter::calculateWeights" << std::endl;
        for (int i = 0; i < m_nToys; i++)
            std::cout << setw(10) << i << " " << m_seed << " "
                      << m_weightNames[i] << " " << m_weightValues[i]
                      << std::endl;
        std::cout << std::endl;
    }

    m_counter++;
}

#endif
