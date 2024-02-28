#ifndef GENERICWEIGHT_CXX
#define GENERICWEIGHT_CXX

#include "genericweight.h"

genericweight::genericweight(string file, string hist, string var) {

    // var : interpret via TTreeFormula, at some point. For now usage is
    // hardcoded

    TFile f(file.c_str());
    h_weight = (TH1*)f.Get(hist.c_str());

    cout << endl << "GenericWeight setup : " << endl;
    f.Print();
    h_weight->Print();
    cout << endl;

    if (h_weight) {
        h_weight->SetDirectory(0);
        m_initialized = true;
    }
}

double genericweight::getWeight(double x) {

    double weight = 1;
    if (!m_initialized)
        return weight;
    weight = h_weight->GetBinContent(h_weight->FindBin(x));
    return weight;
}

#endif
