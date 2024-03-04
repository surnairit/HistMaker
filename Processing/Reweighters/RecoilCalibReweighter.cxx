#ifndef RECOILCALIBREWEIGHTER_CXX
#define RECOILCALIBREWEIGHTER_CXX

#include "RecoilCalibReweighter.h"

RecoilCalibReweighter::RecoilCalibReweighter(MiniTreeMakerCommon* treeIn,
                                             TransientTree* treeOut,
                                             string name, ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = (bool)m_config->getIntParam("DEBUGRECOIL", 0);

    // THIS INITIALISATION SHOULD BE MOVED TO EVENTLOOP AND FACTORED OUT -
    // SIMILARLY FOR LOCALSF, ...

    string calibPath = m_config->getStringParam(
        "CALIBCORRPATH",
        "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections/");
    string calibTag = m_config->getStringParam("CALIBCORRTAG", "2018_v00/");
    string correctionFile =
        m_config->getStringParam("RECOILCALIBDATA", "HRcalib13TeV_Z.root");
    string userRecoilCalibCh =
        m_config->getStringParam("RECOILCALIB_Channel", "z");

    cout << endl
         << "RecoilCalibReweighter : Initializing Recoil corrections" << endl;
    cout << " - correction data : " << calibPath + calibTag + correctionFile
         << endl;
    m_recoilCalibTool = new RecoilCalibration();
    m_recoilCalibTool->initialize(calibPath + calibTag + correctionFile,
                                  userRecoilCalibCh, m_DEBUG);

    // construct weight names

    m_recoilCalibTool->getNbinsResolution(m_nBinsResol);
    m_recoilCalibTool->getNbinsResponse(m_nBinsResponse);

    for (int ivar = RecoilCalibration::NOMINAL;
         ivar < RecoilCalibration::Unknown; ivar++) {
        RecoilCalibration::SysVar var = (RecoilCalibration::SysVar)ivar;
        if (var == RecoilCalibration::NOMINAL)
            m_weightNames.push_back(RecoilCalibration::toString(var));
        else if (var < RecoilCalibration::RESPONSE_STAT0_UP) {
            for (int i = 1; i <= m_nBinsResol; i++) {
                stringstream sstr;
                sstr << RecoilCalibration::toString(var) << "_bin" << i;
                m_weightNames.push_back(sstr.str());
            }
        } else if (var < RecoilCalibration::SET_SYS) {
            for (int i = 1; i <= m_nBinsResponse; i++) {
                stringstream sstr;
                sstr << RecoilCalibration::toString(var) << "_bin" << i;
                m_weightNames.push_back(sstr.str());
            }
        } else {
            stringstream sstr;
            sstr << RecoilCalibration::toString(var);
            m_weightNames.push_back(sstr.str());
        }
    }

    m_weightValues.resize(m_weightNames.size());

    std::cout << std::endl << "List of RecoilCalib variations:" << std::endl;
    for (auto const& var : m_weightNames)
        std::cout << var << std::endl;
}

void RecoilCalibReweighter::calculateWeights() {

    for (unsigned int i = 0; i < m_weightValues.size(); i++)
        m_weightValues[i] = 0.;

    int binresol;
    m_recoilCalibTool->getBinResolution(m_treeOut->genBoson_tlv,
                                        m_treeOut->sumEtUE, binresol);
    int binscale;
    m_recoilCalibTool->getBinResponse(m_treeOut->genBoson_tlv,
                                      m_treeOut->sumEtUE, binscale);

    for (int ivar = RecoilCalibration::NOMINAL;
         ivar < RecoilCalibration::Unknown; ivar++) {

        RecoilCalibration::SysVar var = (RecoilCalibration::SysVar)ivar;

        float wUpar, wUperp;
        m_recoilCalibTool->getUparWeight(m_treeOut->ut_tlv,
                                         m_treeOut->genBoson_tlv,
                                         m_treeOut->sumEtUE, wUpar, var);
        m_recoilCalibTool->getUperpWeight(m_treeOut->ut_tlv,
                                          m_treeOut->genBoson_tlv,
                                          m_treeOut->sumEtUE, wUperp, var);

        //    cout << ivar << " " << RecoilCalibration::toString(var) << " " <<
        //    wUpar << " " << wUperp << endl;

        if (var == RecoilCalibration::NOMINAL)
            m_weightValues[0] = wUpar * wUperp - 1.;
        else if (var > RecoilCalibration::NOMINAL &&
                 var < RecoilCalibration::RESPONSE_STAT0_UP)
            m_weightValues[(ivar - 1) * m_nBinsResol + binresol] =
                wUpar * wUperp - 1.;
        else if (var > RecoilCalibration::RESOLUTION_EXTSYS_DOWN &&
                 var < RecoilCalibration::SET_SYS)
            m_weightValues[8 * m_nBinsResol + (ivar - 9) * m_nBinsResponse +
                           binscale] = wUpar * wUperp - 1.;
    }

    // add debug printout

    if (m_DEBUG) {
        std::cout << std::endl << "Recoil calibration weights" << std::endl;
        std::cout << " - SumET / pT : " << m_treeOut->sumEtUE << " / "
                  << m_treeOut->genBoson_tlv.Pt() << std::endl;
        std::cout << " - resolution bin : " << binresol << " / " << m_nBinsResol
                  << std::endl;
        std::cout << " - response bin :   " << binscale << " / "
                  << m_nBinsResponse << std::endl;
        std::cout << " - weights : " << std::endl;
        for (unsigned int i = 0; i < m_weightNames.size(); i++)
            std::cout << "    " << m_weightNames[i] << " = "
                      << m_weightValues[i] << std::endl;
        std::cout << std::endl;
    }
}

#endif
