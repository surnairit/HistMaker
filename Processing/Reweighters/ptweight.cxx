#ifndef PTWEIGHT_CXX
#define PTWEIGHT_CXX

#include "ptweight.h"

ptweight::ptweight(TFile* f, bool debug) {

    m_debug = debug;

    m_Weights.clear();
    TIter nextkey(f->GetListOfKeys());
    while (TKey* key = (TKey*)nextkey()) {
        TH1* hvar = (TH1*)key->ReadObj();
        cout << key->GetName() << " " << hvar << endl;
        hvar->SetDirectory(0);
        string name = hvar->GetName();
        cout << "a " << name << endl;
        m_Weights[name] = hvar;
    }

    // map<string, TH1*>::iterator it;
    // for (it = m_Weights.begin(); it != m_Weights.end(); it++ )
    //   cout << it->first << " " << it->second << endl;
}

double ptweight::getWeight(string setname, double pt, double y) {

    if (m_debug) {
        map<string, TH1*>::iterator it;
        for (it = m_Weights.begin(); it != m_Weights.end(); it++)
            cout << it->first << " " << it->second << endl;
    }

    if (m_Weights.count(setname) == 0)
        return 1.;

    //  cout << "passed " << setname << endl;

    double apt = 0, ay = 0;
    apt = TMath::Min(pt, m_Weights[setname]->GetXaxis()->GetXmax() - 0.001);
    if (m_Weights[setname]->GetYaxis() && y != 0.)
        ay = TMath::Min(fabs(y),
                        m_Weights[setname]->GetYaxis()->GetXmax() - 0.001);

    //  cout << "pt " << pt << " " << apt << endl;
    //  cout << "y  " << y << " " << ay << endl;

    int ibin = m_Weights[setname]->FindBin(apt, ay);

    double weight = m_Weights[setname]->GetBinContent(ibin);
    if (weight < 0.05)
        weight = 0.05;
    if (weight > 20.)
        weight = 20.;
    //  if(pt>40000.)
    //    weight = 1.;

    return weight;
}

#endif
