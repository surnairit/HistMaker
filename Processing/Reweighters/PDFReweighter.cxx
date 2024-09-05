#ifndef PDFREWEIGHTER_CXX
#define PDFREWEIGHTER_CXX

#include "PDFReweighter.h"

PDFReweighter::PDFReweighter(MiniTreeMakerCommon* treeIn,
                             TransientTree* treeOut, string name,
                             ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    m_DEBUG = (bool)m_config->getIntParam("DEBUGPDF", 0);
    m_wildcard = m_config->getStringParam("PDFSETID", "");

    // normal evgen weights

    m_Weights = treeIn->EventWeight;
    for (auto const& var : *m_Weights) {

        // we only care about selected PDF weights
        if (var.first.find("PDF") == string::npos &&
            var.first.find("lhapdf") == string::npos)
            continue;

        std::string varname = var.first;
        // get rid of spaces..
        varname.erase(std::remove_if(varname.begin(), varname.end(), ::isspace),
                      varname.end());
        // get rid of "=" sign..
        std::string::size_type p = varname.find("=");
        if (p != std::string::npos)
            varname.erase(p, 1);
        // rename...
        if (varname.find("lhapdf") != string::npos)
            varname.replace(varname.find("lhapdf"), 6, "PDFset");

        m_weightNames.push_back(varname);
        m_weightValues.push_back(1.);
    }

    // to apply the pTZ constraints

    m_doPtConstraint = m_config->getIntParam("PTCONSTR_APPLY", 0);
    string filepath;
    TFile* fptw = NULL;

    if (m_doPtConstraint) {

        m_ptConstraintType = m_config->getStringParam("PTCONSTR_TYPE", "1D");
        m_path = m_config->getStringParam(
            "PTCONSTR_PATH",
            "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/corrections");
        m_tag = m_config->getStringParam("PTCONSTR_TAG", "2019_v02");
        m_ptConstraint1D =
            m_config->getStringParam("PTCONSTR_1D", "PDFweights_1Dpt.root");
        m_ptConstraint2D =
            m_config->getStringParam("PTCONSTR_2D", "PDFweights_2Dpty.root");
        if (m_ptConstraintType == "2D")
            filepath = m_path + "/" + m_tag + "/" + m_ptConstraint2D;
        else if (m_ptConstraintType == "1D")
            filepath = m_path + "/" + m_tag + "/" + m_ptConstraint1D;

        fptw = TFile::Open(filepath.c_str());
        if (!fptw) {
            std::cout << "PDFReweighter : pT constraints requested but file "
                      << filepath << " not found. Exiting!!" << std::endl;
            exit(10);
        }
        m_ptw = new ptweight(fptw);
    }

    // for any arbitrary user weight

    m_doUserWeight = m_config->getIntParam("USRWGT_APPLY", 0);
    if (m_doUserWeight) {

        string func = m_config->getStringParam("USRWGT_FUNC", "1.");
        m_usrwgt = new TF1("usrwgt", func.c_str(), 0., 100000.);
    }

    std::cout << std::endl << "PDFReweighter initialization" << std::endl;
    std::cout << " - list of PDF variations..." << std::endl;
    for (auto const& var : m_weightNames)
        std::cout << "   * " << var << std::endl;
    if (m_doPtConstraint) {
        std::cout << " - pT constraints from file : " << filepath << std::endl;
        fptw->ls();
    }
}

void PDFReweighter::calculateWeights() {

    // now the actual filling of weights
    int pos = 0;

    for (auto const& var : *m_Weights) {

        // we only care about PDF weights
        if (var.first.find("PDF") == string::npos &&
            var.first.find("lhapdf") == string::npos)
            continue;

        double ptweight = 1.;

        if (m_doPtConstraint && m_treeOut->truthFilled)
            ptweight *= m_ptw->getWeight(m_weightNames[pos],
                                         m_treeOut->genBoson_tlv.Pt(),
                                         m_treeOut->genBoson_tlv.Rapidity());

        if (m_doUserWeight && m_treeOut->truthFilled)
            ptweight *= m_usrwgt->Eval(m_treeOut->genBoson_tlv.Pt());

        m_weightValues[pos] = var.second / ptweight - 1.;
        pos++;
    }

    if (m_DEBUG) {
        double genw = (*m_treeIn->EventWeight)["gen"];
        std::cout << genw << " " << m_weightValues[0] << " "
                  << m_weightValues[1] << " " << m_weightValues[2] << endl;
    }
}

#endif
