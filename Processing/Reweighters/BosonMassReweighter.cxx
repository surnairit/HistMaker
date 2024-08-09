#ifndef BOSONMASSREWEIGHTER_CXX
#define BOSONMASSREWEIGHTER_CXX

#include "BosonMassReweighter.h"

BosonMassReweighter::BosonMassReweighter(MiniTreeMakerCommon* treeIn,
                                         TransientTree* treeOut, string name,
                                         ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = (bool)m_config->getIntParam("DEBUGMASS", 0);

    // blinding, as in EventSelector

    bool blindMass = m_config->getIntParam("MW_BLINDMASS", 0);
    bool blindWidth = m_config->getIntParam("MW_BLINDWIDTH", 0);
    TString bosontype = m_config->getStringParam("BOSONTYPE", "W");
    double massOffset = 0.;
    double widthOffset = 0.;
    if (blindMass || blindWidth) {
        std::string fName = (std::string)getenv("WZDIR") +
                            "/ReweightingTools/donteventhinkaboutit";
        ifstream fSeeds(fName.c_str());
        if (!fSeeds) {
            cout << endl
                 << "BosonMassReweighter : mW blinding requested, but seeds "
                    "not found. Exiting"
                 << endl
                 << endl;
            throw std::exception();
        }
        int iSeed1 = 0, iSeed2 = 0;
        fSeeds >> iSeed1 >> iSeed2;
        if (blindMass) {
            gRandom->SetSeed(iSeed1);
            if (bosontype != "Z")
                massOffset = gRandom->Uniform(-500., 500.) / 1000.;
            else
                massOffset = gRandom->Uniform(-100., 100.) / 1000.;
        }
        if (blindWidth) {
            gRandom->SetSeed(iSeed2);
            if (bosontype != "Z")
                widthOffset = gRandom->Uniform(-200, 200.) / 1000.;
            else
                widthOffset = gRandom->Uniform(-40, 40.) / 1000.;
        }
    }

    // boson resonance reweighting

    string bosonType = m_config->getStringParam("BOSONTYPE", "W");
    double mass_nom =
        m_config->getDoubleParam("MW_NOMINALMASS", constants::Mw() * 1000.) /
        1000.;
    double width_nom =
        m_config->getDoubleParam("MW_NOMINALWIDTH", constants::Gw() * 1000.) /
        1000.;

    cout << "DEBUG -- BOSONMASSREW INIT " << mass_nom << " " << width_nom
         << endl;

    if (bosonType == "W")
        m_lst = new LineShapeTool(mass_nom + massOffset,
                                  width_nom + widthOffset, false, m_DEBUG);
    else if (bosonType == "Z")
        m_lst = new LineShapeTool(constants::Mz() + massOffset,
                                  constants::Gz() + widthOffset, true, m_DEBUG);

    // templates (steps given in MeV)

    m_widthSteps = m_config->getFloatParamVec("WIDTHSTEPS");
    m_massSteps = m_config->getFloatParamVec("MASSSTEPS");

    // setup weight names

    char wname[99];
    for (unsigned int i = 0; i < m_massSteps.size(); i++)
        for (unsigned int j = 0; j < m_widthSteps.size(); j++) {
            sprintf(wname, "dM%03.0f_dG%03.0f", m_massSteps[i],
                    m_widthSteps[j]);
            m_weightNames.push_back(wname);
            m_weightValues.push_back(1.);
        }
}

void BosonMassReweighter::calculateWeights() {

    int iwt = 0;
    for (vector<float>::iterator imass = m_massSteps.begin();
         imass != m_massSteps.end(); imass++)
        for (vector<float>::iterator iwidth = m_widthSteps.begin();
             iwidth != m_widthSteps.end(); iwidth++) {

            double targetMass = m_lst->getLineShape()->getBoson(0)->getMass() +
                                (*imass) / 1000.;
            double targetWidth =
                m_lst->getLineShape()->getBoson(0)->getWidth() +
                (*iwidth) / 1000.;

            int parton1 = m_treeIn->tparton_pdgId1;
            int parton2 = m_treeIn->tparton_pdgId2;

            m_weightValues[iwt] =
                m_lst->reweightMassWidthTo(parton1, parton2,
                                           m_treeOut->genBoson_tlv.M() / 1000.,
                                           targetMass, targetWidth) -
                1.;

            if (m_DEBUG) {
                cout << "BosonMassReweighter::calculateWeights" << endl;
                cout << iwt << " " << m_weightNames[iwt] << " "
                     << m_weightValues[iwt] << endl;
                cout << parton1 << " " << parton2 << " "
                     << m_treeOut->genBoson_tlv.M() << endl;
                cout << m_lst->getLineShape()->getBoson(0)->getMass() << " -> "
                     << targetMass << endl;
                cout << m_lst->getLineShape()->getBoson(0)->getWidth() << " -> "
                     << targetWidth << endl;
            }

            iwt++;
        }
}
#endif
