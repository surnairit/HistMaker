#ifndef ELECCALIBREWEIGHTER_CXX
#define ELECCALIBREWEIGHTER_CXX

#include "ElecCalibReweighter.h"

ElecCalibReweighter::ElecCalibReweighter(MiniTreeMakerCommon* treeIn,
                                         TransientTree* treeOut, string name,
                                         ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = (bool)m_config->getIntParam("DEBUGELEC", 0);

    // THIS INITIALISATION SHOULD BE MOVED TO EVENTLOOP AND FACTORED OUT -
    // SIMILARLY FOR LOCALSF, ...

    string calibPath = m_config->getStringParam(
        "CALIBCORRPATH",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/");
    string calibTag = m_config->getStringParam("CALIBCORRTAG", "2018_v00/");

    cout << endl << "Initializing Electron momentum corrections" << endl;
    m_momcorr = new MomentumCorrection();
    string correctionFile = m_config->getStringParam("ELECCALIB_MOMCORR", "");
    if (correctionFile != "") {
        cout << endl
             << " - correction data : " << calibPath + calibTag + correctionFile
             << endl;
        bool isMC = true;  // always, for syst variations
        m_momcorr->initialize(calibPath + calibTag + correctionFile,
                              MomentumCorrection::DataRel,
                              MomentumCorrection::Calo, isMC);
    }

    // construct weight names

    m_nBinsAlpha = m_momcorr->getAlphaNbins();
    m_nBinsCCalo = m_momcorr->getCCaloNbins();

    for (int ivar = MomentumCorrection::Nominal;
         ivar < MomentumCorrection::None; ivar++) {

        MomentumCorrection::VariationType var =
            (MomentumCorrection::VariationType)ivar;

        if (var == MomentumCorrection::Nominal)

            m_weightNames.push_back(MomentumCorrection::toString(var));

        else if (var == MomentumCorrection::scaleDown ||
                 var == MomentumCorrection::scaleUp) {

            for (int i = 1; i <= m_nBinsAlpha; i++) {
                stringstream sstr;
                sstr << MomentumCorrection::toString(var) << "_bin" << i;
                m_weightNames.push_back(sstr.str());
            }

        } else if (var == MomentumCorrection::cDown ||
                   var == MomentumCorrection::cUp) {

            for (int i = 1; i <= m_nBinsCCalo; i++) {
                stringstream sstr;
                sstr << MomentumCorrection::toString(var) << "_bin" << i;
                m_weightNames.push_back(sstr.str());
            }
        }
    }

    m_weightValues.resize(m_weightNames.size());

    std::cout << std::endl << "List of ElecCalib variations:" << std::endl;
    for (auto const& var : m_weightNames)
        std::cout << var << std::endl;
}

void ElecCalibReweighter::calculateWeights() {

    for (unsigned int i = 0; i < m_weightValues.size(); i++)
        m_weightValues[i] = 1.;

    vector<int> binalpha, binccalo;

    for (int i = 0; i < m_treeOut->elcut_n; i++) {

        binalpha.push_back(m_momcorr->getAlphaBin(
            m_treeOut->elcut_tlv[i].Eta(), m_treeOut->elcut_tlv[i].Phi()));
        binccalo.push_back(m_momcorr->getCCaloBin(
            m_treeOut->elcut_tlv[i].Eta(), m_treeOut->elcut_tlv[i].Phi()));

        for (int ivar = MomentumCorrection::Nominal;
             ivar < MomentumCorrection::None; ivar++) {

            MomentumCorrection::VariationType var =
                (MomentumCorrection::VariationType)ivar;

            if (var == MomentumCorrection::Nominal)
                m_weightValues[0] = 0.;
            else if (var == MomentumCorrection::scaleUp)
                m_weightValues[binalpha[i]] *=
                    m_momcorr->getSystVariationWeight(
                        m_treeOut->elcut_tlv[i].Pt(),
                        m_treeOut->elcut_tlv[i].Eta(),
                        m_treeOut->elcut_tlv[i].Phi(), var, binalpha[i]) -
                    1.;
            else if (var == MomentumCorrection::scaleDown)
                m_weightValues[m_nBinsAlpha + binalpha[i]] *=
                    m_momcorr->getSystVariationWeight(
                        m_treeOut->elcut_tlv[i].Pt(),
                        m_treeOut->elcut_tlv[i].Eta(),
                        m_treeOut->elcut_tlv[i].Phi(), var, binalpha[i]) -
                    1.;
            else if (var == MomentumCorrection::cUp)
                m_weightValues[2 * m_nBinsAlpha + binccalo[i]] *=
                    m_momcorr->getSystVariationWeight(
                        m_treeOut->elcut_tlv[i].Pt(),
                        m_treeOut->elcut_tlv[i].Eta(),
                        m_treeOut->elcut_tlv[i].Phi(), var, binccalo[i]) -
                    1.;
            else if (var == MomentumCorrection::cDown)
                m_weightValues[2 * m_nBinsAlpha + m_nBinsCCalo + binccalo[i]] *=
                    m_momcorr->getSystVariationWeight(
                        m_treeOut->elcut_tlv[i].Pt(),
                        m_treeOut->elcut_tlv[i].Eta(),
                        m_treeOut->elcut_tlv[i].Phi(), var, binccalo[i]) -
                    1.;
        }
    }

    // add debug printout

    if (m_DEBUG) {
        std::cout << std::endl << "Electron calibration weights" << std::endl;
        for (int i = 0; i < m_treeOut->elcut_n; i++) {
            std::cout << " - pT / eta : " << m_treeOut->elcut_tlv[i].Pt() << " "
                      << m_treeOut->elcut_tlv[i].Eta() << std::endl;
            std::cout << " - resolution bin : " << binccalo[i] << " / "
                      << m_nBinsCCalo << std::endl;
            std::cout << " - response bin :   " << binalpha[i] << " / "
                      << m_nBinsAlpha << std::endl;
            std::cout << " - weights : " << std::endl;
            for (unsigned int i = 0; i < m_weightNames.size(); i++)
                std::cout << "    " << m_weightNames[i] << " = "
                          << m_weightValues[i] << std::endl;
            std::cout << std::endl;
        }
    }
}

#endif
