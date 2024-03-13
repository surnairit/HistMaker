
#ifndef COSTHETASTAR_CXX
#define COSTHETASTAR_CXX

#include "CosThetaStar.h"

#include "DBGUtils.h"

CosThetaStar::CosThetaStar(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                           ConfigTool* config)
    : UserBase(treeIn, treeOut, config) {

    m_AlgName = "CosThetaStar";
}

bool CosThetaStar::ExecuteBeforeSelection() {

    return true;
}

bool CosThetaStar::ExecuteAfterSelection() {
    // compute cos(theta*)
    double mll = m_treeOut->recoZ_tlv.M();
    double absyll = fabs(m_treeOut->recoZ_tlv.Rapidity());
    double ptll = m_treeOut->recoZ_tlv.Pt();
    double pzll = m_treeOut->recoZ_tlv.Pz();
    int ch0 = m_treeIn->mu_charge->at(m_treeOut->mucut_index[0]);
    int ch1 = m_treeIn->mu_charge->at(m_treeOut->mucut_index[1]);
    double p0 = m_treeOut->mucut_tlv[0].Pz();
    double p1 = m_treeOut->mucut_tlv[1].Pz();
    double e0 = m_treeOut->mucut_tlv[0].E();
    double e1 = m_treeOut->mucut_tlv[1].E();

    double p1pl, p2pl, p1mi, p2mi;
    if (ch0 < 0 && ch1 > 0) {
        p1pl = (e0 + p0) / TMath::Sqrt2();
        p1mi = (e0 - p0) / TMath::Sqrt2();
        p2pl = (e1 + p1) / TMath::Sqrt2();
        p2mi = (e1 - p1) / TMath::Sqrt2();
    } else {
        p2pl = (e0 + p0) / TMath::Sqrt2();
        p2mi = (e0 - p0) / TMath::Sqrt2();
        p1pl = (e1 + p1) / TMath::Sqrt2();
        p1mi = (e1 - p1) / TMath::Sqrt2();
    }

    double costhetastar =
        2. * (p1pl * p2mi - p1mi * p2pl) * pzll /
        (fabs(pzll) * sqrt(pow(mll, 2) * (pow(mll, 2) + pow(ptll, 2))));

    // fill histos
    for (unsigned int i = 0; i < m_rapbins.size() - 1; i++)
        if (absyll >= m_rapbins[i] && absyll < m_rapbins[i + 1]) {
            m_costhetastar[i]->Fill(costhetastar);

            if (costhetastar > 0)
                m_forward[i]->Fill(mll / 1000.);
            else
                m_backward[i]->Fill(mll / 1000.);
        }

    // weight variations
    if (m_weights.size() != m_weightnames.size()) {
        WHEREAMI();
        std::cout << "\t weights vector size doesn't match the weight names "
                     "vector size - shouldn't happen, check!"
                  << std::endl;
    }
    for (unsigned int iwt = 0; iwt < m_weights.size(); iwt++) {
        int offset = (m_rapbins.size() - 1) * (iwt + 1);
        double w = m_weights[iwt];

        for (unsigned int i = 0; i < m_rapbins.size() - 1; i++)
            if (absyll >= m_rapbins[i] && absyll < m_rapbins[i + 1]) {
                m_costhetastar[i + offset]->Fill(costhetastar, w);

                if (costhetastar > 0)
                    m_forward[i + offset]->Fill(mll / 1000., w);
                else
                    m_backward[i + offset]->Fill(mll / 1000., w);
            }
    }

    return true;
}

bool CosThetaStar::ExecuteAfterSelectionFail() {

    return true;
}

bool CosThetaStar::Initialize() {
    // read settings from config file
    double rapbins[7] = {0, 0.4, 0.8, 1.2, 1.6, 2, 2.4};
    double massbins[13] = {60, 70, 78, 84,  87,  89, 91,
                           93, 95, 98, 104, 112, 120};
    m_rapbins =
        vector<double>(rapbins, rapbins + sizeof(rapbins) / sizeof(double));
    m_massbins =
        vector<double>(massbins, massbins + sizeof(massbins) / sizeof(double));

    // Initialize your own histos.
    for (unsigned int i = 0; i < m_rapbins.size() - 1; i++) {
        TH1F* hc = new TH1F(
            Form("costhetastar_%d", i),
            Form("cos(#theta^{*}) (%.2f<|y_{ll}|<%.2f);cos(#theta^{*});Entries",
                 m_rapbins[i], m_rapbins[i + 1]),
            40, -1, 1);
        TH1F* hf = new TH1F(Form("forward_%d", i),
                            Form("m_{ll} (%.2f<|y_{ll}|<%.2f, "
                                 "cos(#theta^{*})>0);m_{ll} [GeV];Entries",
                                 m_rapbins[i], m_rapbins[i + 1]),
                            m_massbins.size() - 1, m_massbins.data());
        TH1F* hb = new TH1F(Form("backward_%d", i),
                            Form("m_{ll} (%.2f<|y_{ll}|<%.2f, "
                                 "cos(#theta^{*})<0);m_{ll} [GeV];Entries",
                                 m_rapbins[i], m_rapbins[i + 1]),
                            m_massbins.size() - 1, m_massbins.data());

        m_costhetastar.push_back(hc);
        m_forward.push_back(hf);
        m_backward.push_back(hb);
    }

    // If there are reweighters... let's compute variations
    for (auto s : m_weightnames) {
        for (unsigned int i = 0; i < m_rapbins.size() - 1; i++) {
            TH1F* hc_var = (TH1F*)m_costhetastar[i]->Clone(
                Form("%s_%s", m_costhetastar[i]->GetName(), s.c_str()));
            TH1F* hf_var = (TH1F*)m_forward[i]->Clone(
                Form("%s_%s", m_forward[i]->GetName(), s.c_str()));
            TH1F* hb_var = (TH1F*)m_backward[i]->Clone(
                Form("%s_%s", m_backward[i]->GetName(), s.c_str()));

            m_costhetastar.push_back(hc_var);
            m_forward.push_back(hf_var);
            m_backward.push_back(hb_var);
        }
    }

    return true;
}

bool CosThetaStar::Finalize() {

    // Uncomment to create the folder that correspondto your algo and then wrtie
    // your own histos.
    TDirectory* dir = gFile->mkdir("CosThetaStar");
    dir->cd();
    gDirectory->pwd();

    TDirectory* dir_var = NULL;
    if (m_weightnames.size() > 0) {
        dir_var = gFile->mkdir("CosThetaStar_WeightVariations");
    }

    for (unsigned int i = 0; i < m_costhetastar.size(); i++) {
        if (i == m_rapbins.size() - 1) {
            dir_var->cd();
            gDirectory->pwd();
        }

        // do not store the difference... but directly the varied histo
        m_costhetastar[i]->Add(m_costhetastar[i % (m_rapbins.size() - 1)]);
        m_forward[i]->Add(m_forward[i % (m_rapbins.size() - 1)]);
        m_backward[i]->Add(m_backward[i % (m_rapbins.size() - 1)]);

        // save histos
        m_costhetastar[i]->Write();

        // compute AFB in rap bins
        TGraphErrors* gafb = compute_afb(m_forward[i], m_backward[i]);
        gafb->SetName(TString(m_costhetastar[i]->GetName())
                          .ReplaceAll("costhetastar", "afb"));
        gafb->SetTitle(Form("A_{FB} (%.2f<|y_{ll}|<%.2f);cos(#theta^{*})",
                            m_rapbins[i], m_rapbins[i + 1]));
        gafb->Write();
    }

    return true;
}

TGraphErrors* CosThetaStar::compute_afb(TH1F* h_forward, TH1F* h_backward) {
    const int n = h_forward->GetXaxis()->GetNbins();
    TGraphErrors* g_afb = new TGraphErrors(h_forward->GetXaxis()->GetNbins());

    for (int i = 0; i < n; i++) {
        double f = h_forward->GetBinContent(i + 1);
        double b = h_backward->GetBinContent(i + 1);
        double df = h_forward->GetBinError(i + 1);
        double db = h_backward->GetBinError(i + 1);

        double afb = (f - b) / (f + b);
        double dafb =
            (2. / pow(f + b, 2)) * sqrt(pow(df * b, 2) + pow(db * f, 2));
        // cout << i << ": " << f << " " << df << ",  "  << b << " "  << db << "
        // -> " << afb << "  "  << dafb << endl;
        double x = h_forward->GetBinCenter(i);
        double dx = h_forward->GetBinWidth(i) / 2.;
        g_afb->SetPoint(i, x, afb);
        g_afb->SetPointError(i, dx, dafb);
    }

    return g_afb;
}

#endif
