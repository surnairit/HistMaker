#ifndef AIMOMENTS_CXX
#define AIMOMENTS_CXX

#include "AiMoments.h"

AiMoments::AiMoments(string AlgoName) {

    m_algoname = AlgoName;
}

AiMoments::~AiMoments() {}

// all kinematics Before FSR
// pt1, pt2, ebeam in GeV
// type1, type2 = PDG type of lepton

bool AiMoments::Execute(TLorentzVector lep1, int type1, TLorentzVector lep2,
                        int type2, int qtype1, int qtype2, double ebeam,
                        double weight) {

    //  cout << "AiMom Exec " << lep1.Pt() << " " << lep2.Pt() << " " << ebeam
    //  << endl;

    TLorentzVector boson = lep1 + lep2;
    if (boson.M() < 1.)
        return false;

    if (type1 > 0 && type2 < 0) {
        m_ptlp->Fill(lep1.Pt(), weight);
        m_ptlm->Fill(lep2.Pt(), weight);
        m_etap->Fill(lep1.Eta(), weight);
        m_etam->Fill(lep2.Eta(), weight);
    } else if (type1 < 0 && type2 > 0) {
        m_ptlp->Fill(lep2.Pt(), weight);
        m_ptlm->Fill(lep1.Pt(), weight);
        m_etap->Fill(lep2.Eta(), weight);
        m_etam->Fill(lep1.Eta(), weight);
    }

    // Collins Soper frame (CS)

    double costhcs, phics;
    vector<double> aimomcs;
    TLVUtils::getCSFAngles(lep1, ((type1 > 0) ? -1 : 1), lep2, ebeam, costhcs,
                           phics);
    TLVUtils::getAiPolynoms(costhcs, phics, aimomcs);

    // std::cout << std::endl << "AiMon Execute" << std::endl;
    // std::cout << " - lepton 1" << std::endl;
    // lep1.Print();
    // std::cout << " - lepton 2" << std::endl;
    // lep2.Print();
    // std::cout << " - boson     M = " << boson.M() << std::endl;
    // boson.Print();
    // std::cout << " - weight = " << weight << std::endl;

    // std::cout << " CS frame " << std::endl;
    // std::cout << " - costh = " << costhcs << std::endl;
    // std::cout << " - phi   = " << phics << std::endl;
    // for(int i=0; i<8; i++)
    //   std::cout << " - aimom " << i << " = " << aimomcs[i] << std::endl;

    // Z Direction (ZD)

    double costhzd, phizd;

    vector<double> aimomzd;
    TLVUtils::getVHFAngles(lep1, ((type1 > 0) ? -1 : 1), lep2, costhzd, phizd);
    TLVUtils::getAiPolynoms(costhzd, phizd, aimomzd);

    // std::cout << " ZD frame " << std::endl;
    // std::cout << " - costh = " << costhzd << std::endl;
    // std::cout << " - phi   = " << phizd << std::endl;
    // for(int i=0; i<8; i++)
    //   std::cout << " - aimom " << i << " = " << aimomzd[i] << std::endl;

    // fill

    m_costhcs_vs_pt->Fill(boson.Pt(), costhcs, weight);
    m_costhcs_vs_y->Fill(fabs(boson.Rapidity()), costhcs, weight);
    m_costhcs_vs_pty->Fill(boson.Pt(), fabs(boson.Rapidity()), costhcs, weight);
    m_phics_vs_pt->Fill(boson.Pt(), phics, weight);
    m_phics_vs_y->Fill(fabs(boson.Rapidity()), phics, weight);
    m_phics_vs_pty->Fill(boson.Pt(), fabs(boson.Rapidity()), phics, weight);

    for (int ii = 0; ii < 8; ii++) {

        A0shift = (ii == 0) ? 2. / 3. : 0;

        aimomTruthCS_vs_pt.at(ii)->Fill(
            boson.Pt(), m_Corr.at(ii) * aimomcs[ii] + A0shift, weight);
        aimomTruthZD_vs_pt.at(ii)->Fill(
            boson.Pt(), m_Corr.at(ii) * aimomzd[ii] + A0shift, weight);

        aimomTruthCS_vs_y.at(ii)->Fill(fabs(boson.Rapidity()),
                                       m_Corr.at(ii) * aimomcs[ii] + A0shift,
                                       weight);
        aimomTruthZD_vs_y.at(ii)->Fill(fabs(boson.Rapidity()),
                                       m_Corr.at(ii) * aimomzd[ii] + A0shift,
                                       weight);

        aimomTruthCS_vs_pty.at(ii)->Fill(fabs(boson.Rapidity()), boson.Pt(),
                                         m_Corr.at(ii) * aimomcs[ii] + A0shift,
                                         weight);
        aimomTruthZD_vs_pty.at(ii)->Fill(fabs(boson.Rapidity()), boson.Pt(),
                                         m_Corr.at(ii) * aimomzd[ii] + A0shift,
                                         weight);
    }

    m_weight->Fill(weight);
    m_mass->Fill(boson.M(), weight);
    m_pt->Fill(boson.Pt(), weight);
    m_yvspt->Fill(boson.Pt(), fabs(boson.Rapidity()), weight);
    m_yvsm->Fill(boson.M(), fabs(boson.Rapidity()), weight);
    m_yvsptvsm->Fill(boson.M(), boson.Pt(), fabs(boson.Rapidity()), weight);

    m_yint->Fill(fabs(boson.Rapidity()), weight);
    if (boson.Pt() < 100. && boson.M() > 50. && boson.M() < 1000.)
        m_ycut1->Fill(fabs(boson.Rapidity()), weight);
    if (boson.Pt() < 100. && boson.M() > 40. && boson.M() < 200.)
        m_ycut2->Fill(fabs(boson.Rapidity()), weight);
    if (boson.Pt() < 50. && boson.M() > 50. && boson.M() < 1000.)
        m_ycut3->Fill(fabs(boson.Rapidity()), weight);
    if (boson.Pt() < 50. && boson.M() > 40. && boson.M() < 200.)
        m_ycut4->Fill(fabs(boson.Rapidity()), weight);

    m_itype->Fill(qtype1);
    m_itype->Fill(qtype2);
    m_ytot->Fill(fabs(boson.Rapidity()), weight);
    m_pttot->Fill(boson.Pt(), weight);
    int qmin = min(abs(qtype1), abs(qtype2));
    int qmax = max(abs(qtype1), abs(qtype2));

    if (qmin == 1 && qmax == 2) {
        m_y12->Fill(fabs(boson.Rapidity()), weight);
        m_pt12->Fill(boson.Pt(), weight);
    } else if (qmin == 1 && qmax == 4) {
        m_y14->Fill(fabs(boson.Rapidity()), weight);
        m_pt14->Fill(boson.Pt(), weight);
    } else if (qmin == 2 && qmax == 3) {
        m_y32->Fill(fabs(boson.Rapidity()), weight);
        m_pt32->Fill(boson.Pt(), weight);
    } else if (qmin == 3 && qmax == 4) {
        m_y34->Fill(fabs(boson.Rapidity()), weight);
        m_pt34->Fill(boson.Pt(), weight);
    } else if (qmin == 1 && qmax == 1) {
        m_y11->Fill(fabs(boson.Rapidity()), weight);
        m_pt11->Fill(boson.Pt(), weight);
    } else if (qmin == 2 && qmax == 2) {
        m_y22->Fill(fabs(boson.Rapidity()), weight);
        m_pt22->Fill(boson.Pt(), weight);
    } else if (qmin == 3 && qmax == 3) {
        m_y33->Fill(fabs(boson.Rapidity()), weight);
        m_pt33->Fill(boson.Pt(), weight);
    } else if (qmin == 4 && qmax == 4) {
        m_y44->Fill(fabs(boson.Rapidity()), weight);
        m_pt44->Fill(boson.Pt(), weight);
    } else if (qmin == 5 && qmax == 5) {
        m_y55->Fill(fabs(boson.Rapidity()), weight);
        m_pt55->Fill(boson.Pt(), weight);
    }

    return true;
}

bool AiMoments::Initialize() {

    //  fOut = new TFile((m_algoname+".root").c_str(),"recreate");

    // Ai moment coefficients

    float corr[] = {20. / 3., 5., 10., 4., 4., 5., 5., 4.};
    for (unsigned int ii = 0; ii < 8; ii++)
        m_Corr.push_back(corr[ii]);

    int nqtbins = 66;
    vector<double> qtbins;
    qtbins.push_back(0.);
    for (int i = 0; i < nqtbins; i++)
        qtbins.push_back(2.5 + i * 97.5 / (nqtbins - 1));

    int nqtfine = 200;
    vector<double> qtfine;
    for (int i = 0; i <= nqtfine; i++)
        qtfine.push_back(i * 100. / nqtfine);

    int nmbins = 5;
    double mbins[6] = {1., 70., 80.4, 90., 160., 260.};

    int nybins = 28;
    vector<double> ybins;
    for (int i = 0; i <= nybins; i++)
        ybins.push_back(i * 5.6 / nybins);

    int ncosbins = 50;
    vector<double> cosbins;
    for (int i = 0; i <= ncosbins; i++)
        cosbins.push_back(-1 + i * 2. / ncosbins);

    int nphibins = 50;
    vector<double> phibins;
    for (int i = 0; i <= nphibins; i++)
        phibins.push_back(-TMath::Pi() + i * 2 * TMath::Pi() / nphibins);

    // Initializing truth plots
    stringstream sstr, tit;

    m_costhcs_vs_pt = new TH2D("m_costhcs_vs_pt", "m_costhcs_vs_pt", nqtbins,
                               &qtbins[0], 100, -1., 1.);
    m_phics_vs_pt = new TH2D("m_phics_vs_pt", "m_phics_vs_pt", nqtbins,
                             &qtbins[0], 100, -TMath::Pi(), TMath::Pi());

    m_costhcs_vs_y = new TH2D("m_costhcs_vs_y", "m_costhcs_vs_y", nybins,
                              &ybins[0], 100, -1., 1.);
    m_phics_vs_y = new TH2D("m_phics_vs_y", "m_phics_vs_y", nybins, &ybins[0],
                            100, -TMath::Pi(), TMath::Pi());

    m_costhcs_vs_pty =
        new TH3D("m_costhcs_vs_pty", "m_costhcs_vs_pty", nqtbins, &qtbins[0],
                 nybins, &ybins[0], ncosbins, &cosbins[0]);
    m_phics_vs_pty =
        new TH3D("m_phics_vs_pty", "m_phics_vs_pty", nqtbins, &qtbins[0],
                 nybins, &ybins[0], nphibins, &phibins[0]);

    for (unsigned int ii = 0; ii < 8; ii++) {

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_pt";
        tit << "; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthCS_vs_pt.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 100, 0, 100));
        aimomTruthCS_vs_pt.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_y";
        tit << "; y_{W,Z}; A_{" << ii << "}";
        aimomTruthCS_vs_y.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 56, 0., 5.6));
        aimomTruthCS_vs_y.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_pty";
        tit << "; y_{W,Z}; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthCS_vs_pty.push_back(
            new TProfile2D(sstr.str().c_str(), tit.str().c_str(), nybins,
                           &ybins[0], nqtbins, &qtbins[0]));
        aimomTruthCS_vs_pty.back()->Sumw2();
        aimomTruthCS_vs_pty.back()->SetOption("colZ");

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_pt";
        tit << "; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthZD_vs_pt.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 100, 0, 100));
        aimomTruthZD_vs_pt.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_y";
        tit << "; y_{W,Z}; A_{" << ii << "}";
        aimomTruthZD_vs_y.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 56, 0., 5.6));
        aimomTruthZD_vs_y.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_pty";
        tit << "; y_{W,Z}; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthZD_vs_pty.push_back(
            new TProfile2D(sstr.str().c_str(), tit.str().c_str(), nybins,
                           &ybins[0], nqtbins, &qtbins[0]));
        aimomTruthZD_vs_pty.back()->Sumw2();
        aimomTruthZD_vs_pty.back()->SetOption("colZ");
    }

    m_itype = new TH1D("itype", "itype; PDG code", 41, -20.5, 20.5);

    m_weight = new TH1D("weight", "weight ; weight", 40, -2., 2.);
    m_weight->Sumw2();

    m_yint = new TH1D("yint", "yint;  y_{W,Z}", 28, 0, 5.6);
    m_yint->Sumw2();
    m_ycut1 = new TH1D("ycut1", "ycut1;  y_{W,Z}", 56, 0, 5.6);
    m_ycut1->Sumw2();
    m_ycut2 = new TH1D("ycut2", "ycut2;  y_{W,Z}", 56, 0, 5.6);
    m_ycut2->Sumw2();
    m_ycut3 = new TH1D("ycut3", "ycut3;  y_{W,Z}", 56, 0, 5.6);
    m_ycut3->Sumw2();
    m_ycut4 = new TH1D("ycut4", "ycut4;  y_{W,Z}", 56, 0, 5.6);
    m_ycut4->Sumw2();
    m_mass = new TH1D("mass", "mass; m_{W,Z} [GeV]", 1000, 50, 150);
    m_mass->Sumw2();
    m_pt = new TH1D("pt", "pt; p_{T}^{W,Z} [GeV]", 200, 0, 100);
    m_pt->Sumw2();
    m_yvspt = new TH2D("yvspt", "yvspt; p_{T}^{W,Z} [GeV]; y_{W,Z}", nqtfine,
                       &qtfine[0], nybins, &ybins[0]);
    m_yvspt->SetOption("colZ");
    m_yvspt->Sumw2();
    m_yvsm = new TH2D("yvsm", "yvsm; m_{W,Z} [GeV]; y_{W,Z}", 200, 0, 200, 28,
                      0, 5.6);
    m_yvsm->SetOption("colZ");
    m_yvsm->Sumw2();
    m_yvsptvsm = new TH3D(
        "yvsptvsm", "yvsptvsm; m_{W,Z} [GeV]; p_{T}^{W,Z} [GeV]; y_{W,Z}",
        nmbins, &mbins[0], nqtfine, &qtfine[0], nybins, &ybins[0]);
    m_yvsptvsm->Sumw2();

    // m_ptfid_inc    = new TH1D("ptfid_inc", "ptfid_inc; p_{T}^{Z} [GeV]", 26,
    // PtFid);                                        m_ptfid_inc->Sumw2();
    // m_ptfid_yb1    = new TH1D("ptfid_yb1", "ptfid_yb1; p_{T}^{Z} [GeV]", 26,
    // PtFid);                                        m_ptfid_yb1->Sumw2();
    // m_ptfid_yb2    = new TH1D("ptfid_yb2", "ptfid_yb2; p_{T}^{Z} [GeV]", 26,
    // PtFid);                                        m_ptfid_yb2->Sumw2();
    // m_ptfid_yb3    = new TH1D("ptfid_yb3", "ptfid_yb3; p_{T}^{Z} [GeV]", 26,
    // PtFid);                                        m_ptfid_yb3->Sumw2();

    m_ptlp = new TH1D("ptlp", "ptlp", 200, 0., 100.);
    m_ptlp->Sumw2();
    m_ptlm = new TH1D("ptlm", "ptlm", 200, 0., 100.);
    m_ptlm->Sumw2();
    m_etap = new TH1D("etap", "etap", 100, -5., 5.);
    m_etap->Sumw2();
    m_etam = new TH1D("etam", "etam", 100, -5., 5.);
    m_etam->Sumw2();

    m_ytot = new TH1D("ytot", "ytot", 100, 0., 5.);
    m_ytot->Sumw2();
    m_y12 = new TH1D("y12", "y12", 100, 0., 5.);
    m_y12->Sumw2();
    m_y14 = new TH1D("y14", "y14", 100, 0., 5.);
    m_y14->Sumw2();
    m_y32 = new TH1D("y32", "y32", 100, 0., 5.);
    m_y32->Sumw2();
    m_y34 = new TH1D("y34", "y34", 100, 0., 5.);
    m_y34->Sumw2();
    m_y11 = new TH1D("y11", "y11", 100, 0., 5.);
    m_y11->Sumw2();
    m_y22 = new TH1D("y22", "y22", 100, 0., 5.);
    m_y22->Sumw2();
    m_y33 = new TH1D("y33", "y33", 100, 0., 5.);
    m_y33->Sumw2();
    m_y44 = new TH1D("y44", "y44", 100, 0., 5.);
    m_y44->Sumw2();
    m_y55 = new TH1D("y55", "y55", 100, 0., 5.);
    m_y55->Sumw2();

    m_pttot = new TH1D("pttot", "pttot", 100, 0., 50.);
    m_pttot->Sumw2();
    m_pt12 = new TH1D("pt12", "pt12", 100, 0., 50.);
    m_pt12->Sumw2();
    m_pt14 = new TH1D("pt14", "pt14", 100, 0., 50.);
    m_pt14->Sumw2();
    m_pt32 = new TH1D("pt32", "pt32", 100, 0., 50.);
    m_pt32->Sumw2();
    m_pt34 = new TH1D("pt34", "pt34", 100, 0., 50.);
    m_pt34->Sumw2();
    m_pt11 = new TH1D("pt11", "pt11", 100, 0., 50.);
    m_pt11->Sumw2();
    m_pt22 = new TH1D("pt22", "pt22", 100, 0., 50.);
    m_pt22->Sumw2();
    m_pt33 = new TH1D("pt33", "pt33", 100, 0., 50.);
    m_pt33->Sumw2();
    m_pt44 = new TH1D("pt44", "pt44", 100, 0., 50.);
    m_pt44->Sumw2();
    m_pt55 = new TH1D("pt55", "pt55", 100, 0., 50.);
    m_pt55->Sumw2();

    return true;
}

bool AiMoments::Finalize() {

    //  fOut->cd();
    TDirectory* dir = gFile->mkdir(m_algoname.c_str());
    dir->cd();
    gDirectory->pwd();

    m_itype->Write("itype");

    m_ptlp->Write("ptlp");
    m_ptlm->Write("ptlm");
    m_etap->Write("etap");
    m_etam->Write("etam");

    m_ytot->Write("ytot");
    m_y12->Write("y12");
    m_y14->Write("y14");
    m_y32->Write("y32");
    m_y34->Write("y34");
    m_y11->Write("y11");
    m_y22->Write("y22");
    m_y33->Write("y33");
    m_y44->Write("y44");
    m_y55->Write("y55");

    m_pttot->Write("pttot");
    m_pt12->Write("pt12");
    m_pt14->Write("pt14");
    m_pt32->Write("pt32");
    m_pt34->Write("pt34");
    m_pt11->Write("pt11");
    m_pt22->Write("pt22");
    m_pt33->Write("pt33");
    m_pt44->Write("pt44");
    m_pt55->Write("pt55");

    m_weight->Write();
    m_yint->Write();
    m_ycut1->Write();
    m_ycut2->Write();
    m_ycut3->Write();
    m_ycut4->Write();
    m_mass->Write();
    m_pt->Write();
    m_yvspt->Write();
    m_yvsm->Write();
    m_yvsptvsm->Write();

    // m_ptfid_inc->Write();
    // m_ptfid_yb1->Write();
    // m_ptfid_yb2->Write();
    // m_ptfid_yb3->Write();

    m_costhcs_vs_pt->Write();
    m_costhcs_vs_y->Write();
    m_costhcs_vs_pty->Write();
    m_phics_vs_pt->Write();
    m_phics_vs_y->Write();
    m_phics_vs_pty->Write();

    for (int ii = 0; ii < 8; ii++) {

        aimomTruthCS_vs_pt.at(ii)->Write();
        aimomTruthCS_vs_y.at(ii)->Write();
        aimomTruthCS_vs_pty.at(ii)->Write();

        aimomTruthZD_vs_pt.at(ii)->Write();
        aimomTruthZD_vs_y.at(ii)->Write();
        aimomTruthZD_vs_pty.at(ii)->Write();
    }

    //  fOut->Close();

    return true;
}

#endif
