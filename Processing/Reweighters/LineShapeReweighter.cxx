#ifndef LINESHAPEREWEIGHTER_CXX
#define LINESHAPEREWEIGHTER_CXX

#include "LineShapeReweighter.h"

#include "TFile.h"

LineShapeReweighter::LineShapeReweighter(MiniTreeMakerCommon* treeIn,
                                         TransientTree* treeOut, string name,
                                         ConfigTool* config)
    : Reweighter(treeIn, treeOut, name, config) {

    string reweightfile =
        m_config->getStringParam("LINESHAPE_REWEIGHT_FILE", "");
    TFile* f = TFile::Open(reweightfile.c_str());
    m_massratio = (TH1D*)f->Get("hratio");
    m_massratio = (TH1D*)m_massratio->Clone("ratio_clone");
    f->Close();

    m_weightNames.push_back("lineshape");
    m_weightValues.push_back(1.);
}

void LineShapeReweighter::calculateWeights() {

    int iwt = 0;
    int ibin = m_massratio->FindBin(m_treeOut->genBoson_tlv.M() / 1000.);
    // std::cout << m_treeOut->genBoson_tlv.M()/1000. << std::endl;
    double wt = 1.;
    if (ibin > 0 && ibin <= m_massratio->GetNbinsX())
        wt = m_massratio->GetBinContent(ibin);
    m_weightValues[iwt] = wt;
}
#endif
