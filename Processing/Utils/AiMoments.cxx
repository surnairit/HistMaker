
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

    TLorentzVector boson = lep1 + lep2;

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

    // Z Direction (ZD)

    double costhzd, phizd;
    ;
    vector<double> aimomzd;
    TLVUtils::getVHFAngles(lep1, ((type1 > 0) ? -1 : 1), lep2, costhzd, phizd);
    TLVUtils::getAiPolynoms(costhzd, phizd, aimomzd);

    // fill

    m_costhcs_vs_pt->Fill(boson.Pt(), costhcs, weight);
    m_costhcs_vs_y->Fill(boson.Rapidity(), costhcs, weight);
    m_costhcs_vs_pty->Fill(boson.Pt(), boson.Rapidity(), costhcs, weight);
    m_phics_vs_pt->Fill(boson.Pt(), phics, weight);
    m_phics_vs_y->Fill(boson.Rapidity(), phics, weight);
    m_phics_vs_pty->Fill(boson.Pt(), boson.Rapidity(), phics, weight);

    for (int ii = 0; ii < 8; ii++) {

        A0shift = (ii == 0) ? 2. / 3. : 0;

        aimomTruthCS_vs_pt.at(ii)->Fill(
            boson.Pt(), m_Corr.at(ii) * aimomcs[ii] + A0shift, weight);
        aimomTruthZD_vs_pt.at(ii)->Fill(
            boson.Pt(), m_Corr.at(ii) * aimomzd[ii] + A0shift, weight);

        aimomTruthCS_vs_y.at(ii)->Fill(
            boson.Rapidity(), m_Corr.at(ii) * aimomcs[ii] + A0shift, weight);
        aimomTruthZD_vs_y.at(ii)->Fill(
            boson.Rapidity(), m_Corr.at(ii) * aimomzd[ii] + A0shift, weight);

        aimomTruthCS_vs_pty.at(ii)->Fill(boson.Rapidity(), boson.Pt(),
                                         m_Corr.at(ii) * aimomcs[ii] + A0shift,
                                         weight);
        aimomTruthZD_vs_pty.at(ii)->Fill(boson.Rapidity(), boson.Pt(),
                                         m_Corr.at(ii) * aimomzd[ii] + A0shift,
                                         weight);
    }

    m_weight->Fill(weight);
    m_mass->Fill(boson.M(), weight);
    m_pt->Fill(boson.Pt(), weight);
    m_yvspt->Fill(boson.Pt(), boson.Rapidity(), weight);
    m_yvsm->Fill(boson.M(), boson.Rapidity(), weight);
    m_yint->Fill(boson.Rapidity(), weight);
    if (boson.Pt() < 100. && boson.M() > 50. && boson.M() < 1000.)
        m_ycut1->Fill(boson.Rapidity(), weight);
    if (boson.Pt() < 100. && boson.M() > 40. && boson.M() < 200.)
        m_ycut2->Fill(boson.Rapidity(), weight);
    if (boson.Pt() < 50. && boson.M() > 50. && boson.M() < 1000.)
        m_ycut3->Fill(boson.Rapidity(), weight);
    if (boson.Pt() < 50. && boson.M() > 40. && boson.M() < 200.)
        m_ycut4->Fill(boson.Rapidity(), weight);

    m_itype->Fill(qtype1);
    m_itype->Fill(qtype2);
    m_ytot->Fill(boson.Rapidity(), weight);
    m_pttot->Fill(boson.Pt(), weight);
    int qmin = min(abs(qtype1), abs(qtype2));
    int qmax = max(abs(qtype1), abs(qtype2));

    if (qmin == 1 && qmax == 2) {
        m_y12->Fill(boson.Rapidity(), weight);
        m_pt12->Fill(boson.Pt(), weight);
    } else if (qmin == 1 && qmax == 4) {
        m_y14->Fill(boson.Rapidity(), weight);
        m_pt14->Fill(boson.Pt(), weight);
    } else if (qmin == 2 && qmax == 3) {
        m_y32->Fill(boson.Rapidity(), weight);
        m_pt32->Fill(boson.Pt(), weight);
    } else if (qmin == 3 && qmax == 4) {
        m_y34->Fill(boson.Rapidity(), weight);
        m_pt34->Fill(boson.Pt(), weight);
    } else if (qmin == 1 && qmax == 1) {
        m_y11->Fill(boson.Rapidity(), weight);
        m_pt11->Fill(boson.Pt(), weight);
    } else if (qmin == 2 && qmax == 2) {
        m_y22->Fill(boson.Rapidity(), weight);
        m_pt22->Fill(boson.Pt(), weight);
    } else if (qmin == 3 && qmax == 3) {
        m_y33->Fill(boson.Rapidity(), weight);
        m_pt33->Fill(boson.Pt(), weight);
    } else if (qmin == 4 && qmax == 4) {
        m_y44->Fill(boson.Rapidity(), weight);
        m_pt44->Fill(boson.Pt(), weight);
    } else if (qmin == 5 && qmax == 5) {
        m_y55->Fill(boson.Rapidity(), weight);
        m_pt55->Fill(boson.Pt(), weight);
    }

    // if( type1+type2==0 && lep1.Pt()>20. && lep2.Pt()>20. &&
    // fabs(lep1.Eta())<2.4 && fabs(lep2.Eta())<2.4 && boson.M()>66. &&
    // boson.M()<116. ) {

    //   if(fabs(boson.Rapidity())<2.4)
    //     m_ptfid_inc->Fill(boson.Pt(), weight);

    //   if(fabs(boson.Rapidity())<1.0)
    //     m_ptfid_yb1->Fill(boson.Pt(), weight);
    //   else if(fabs(boson.Rapidity())<2.0)
    //     m_ptfid_yb2->Fill(boson.Pt(), weight);
    //   else if(fabs(boson.Rapidity())<2.4)
    //     m_ptfid_yb3->Fill(boson.Pt(), weight);

    // }

    return true;
}

bool AiMoments::Initialize() {

    //  fOut = new TFile((m_algoname+".root").c_str(),"recreate");

    // Ai moment coefficients

    float corr[] = {20. / 3., 5., 10., 4., 4., 5., 5., 4.};
    for (unsigned int ii = 0; ii < 8; ii++)
        m_Corr.push_back(corr[ii]);

    double qt_bins[] = {0,    2.5,  5.0,  8.0,  11.4, 14.9, 18.5,
                        22.0, 25.5, 29.0, 32.6, 36.4, 40.4, 44.9,
                        50.2, 56.4, 63.9, 73.4, 85.4, 100.0};

    // Initializing truth plots
    stringstream sstr, tit;

    m_costhcs_vs_pt = new TH2D("m_costhcs_vs_pt", "m_costhcs_vs_pt", 100, 0.,
                               100., 100, -1., 1.);
    m_costhcs_vs_y = new TH2D("m_costhcs_vs_y", "m_costhcs_vs_y", 100, -5., 5.,
                              100, -1., 1.);
    m_costhcs_vs_pty = new TH3D("m_costhcs_vs_pty", "m_costhcs_vs_pty", 50, 0.,
                                100., 50, -5., 5., 50, -1., 1.);
    m_phics_vs_pt = new TH2D("m_phics_vs_pt", "m_phics_vs_pt", 100, 0., 100.,
                             100, -TMath::Pi(), TMath::Pi());
    m_phics_vs_y = new TH2D("m_phics_vs_y", "m_phics_vs_y", 100, -5., 5., 100,
                            -TMath::Pi(), TMath::Pi());
    m_phics_vs_pty = new TH3D("m_phics_vs_pty", "m_phics_vs_pty", 50, 0., 100.,
                              50, -5., 5., 50, -TMath::Pi(), TMath::Pi());

    for (unsigned int ii = 0; ii < 8; ii++) {

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_pt";
        tit << "; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthCS_vs_pt.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 100, 0., 100.));
        aimomTruthCS_vs_pt.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_y";
        tit << "; y_{W,Z}; A_{" << ii << "}";
        aimomTruthCS_vs_y.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 50, -5., 5.));
        aimomTruthCS_vs_y.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthCS_vs_pty";
        tit << "; y_{W,Z}; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthCS_vs_pty.push_back(new TProfile2D(
            sstr.str().c_str(), tit.str().c_str(), 50, -5., 5., 19, qt_bins));
        aimomTruthCS_vs_pty.back()->Sumw2();
        aimomTruthCS_vs_pty.back()->SetOption("colZ");

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_pt";
        tit << "; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthZD_vs_pt.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 100, 0., 100.));
        aimomTruthZD_vs_pt.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_y";
        tit << "; y_{W,Z}; A_{" << ii << "}";
        aimomTruthZD_vs_y.push_back(
            new TProfile(sstr.str().c_str(), tit.str().c_str(), 50, -5., 5.));
        aimomTruthZD_vs_y.back()->Sumw2();

        sstr.str("");
        tit.str("");
        sstr << "a" << ii << "TruthZD_vs_pty";
        tit << "; y_{W,Z}; p_{T}^{W,Z} [GeV]; A_{" << ii << "}";
        aimomTruthZD_vs_pty.push_back(new TProfile2D(
            sstr.str().c_str(), tit.str().c_str(), 50, -5., 5., 19, qt_bins));
        aimomTruthZD_vs_pty.back()->Sumw2();
        aimomTruthZD_vs_pty.back()->SetOption("colZ");
    }

    // double Mass[9] = {0.,40.,60.,75.,85.,100.,120.,160.,1000.};

    // double Pt[92] =
    // {0.0,0.5,1.0,1.5,2.0,2.5,3.0,3.5,4.0,4.5,5.0,5.5,6.0,6.5,7.0,7.5,8.0,8.5,9.0,9.5,10.0,10.5,11.0,11.5,12.0,12.5,13.0,13.5,14.0,14.5,15.0,15.5,16.0,
    // 		   16.5,17.0,17.5,18.0,18.5,19.0,19.5,20.0,20.5,21.0,21.5,22.0,22.5,23.0,23.5,24.0,24.5,25.0,25.5,26.0,26.5,27.0,27.5,28.0,28.5,29.0,29.5,30.0,31.,32.,
    // 		   33.,34.,35.,36.,37.,38.,39.,40.,41.,42.,43.,44.,45.,47.,49.,51.,53.,55.,58.,61.,64.,67.,70.,75.,80.,85.,90.,95.,100.};

    // double Yv[20] =
    // {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.2,2.4,2.7,3.0,3.3,3.6,4.0,4.5,5.0};

    // //  double PtFid[27] =
    // {0., 2., 4., 6., 8., 10., 12., 14., 16., 18., 22., 26., 30., 34., 38., 42.,
    // 46., 50., 54., 60., 70., 80., 100., 150., 200., 300., 800.};

    m_itype = new TH1D("itype", "itype; PDG code", 41, -20.5, 20.5);

    m_weight = new TH1D("weight", "weight ; weight", 40, -2., 2.);
    m_weight->Sumw2();

    m_yint = new TH1D("yint", "yint;  y_{W,Z}", 50, -5, 5);
    m_yint->Sumw2();
    m_ycut1 = new TH1D("ycut1", "ycut1;  y_{W,Z}", 50, -5, 5);
    m_ycut1->Sumw2();
    m_ycut2 = new TH1D("ycut2", "ycut2;  y_{W,Z}", 50, -5, 5);
    m_ycut2->Sumw2();
    m_ycut3 = new TH1D("ycut3", "ycut3;  y_{W,Z}", 50, -5, 5);
    m_ycut3->Sumw2();
    m_ycut4 = new TH1D("ycut4", "ycut4;  y_{W,Z}", 50, -5, 5);
    m_ycut4->Sumw2();
    m_mass = new TH1D("mass", "mass; m_{W,Z} [GeV]", 1000, 50, 150);
    m_mass->Sumw2();
    m_pt = new TH1D("pt", "pt; p_{T}^{W,Z} [GeV]", 200, 0, 100);
    m_pt->Sumw2();
    m_yvspt = new TH2D("yvspt", "yvspt; p_{T}^{W,Z} [GeV]; y_{W,Z}", 200, 0,
                       100, 50, -5, 5);
    m_yvspt->SetOption("colZ");
    m_yvspt->Sumw2();
    m_yvsm = new TH2D("yvsm", "yvsm; m_{W,Z} [GeV]; y_{W,Z}", 200, 0, 200, 50,
                      -5, 5);
    m_yvsm->SetOption("colZ");
    m_yvsm->Sumw2();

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

    m_ytot = new TH1D("ytot", "ytot", 100, -5., 5.);
    m_ytot->Sumw2();
    m_y12 = new TH1D("y12", "y12", 100, -5., 5.);
    m_y12->Sumw2();
    m_y14 = new TH1D("y14", "y14", 100, -5., 5.);
    m_y14->Sumw2();
    m_y32 = new TH1D("y32", "y32", 100, -5., 5.);
    m_y32->Sumw2();
    m_y34 = new TH1D("y34", "y34", 100, -5., 5.);
    m_y34->Sumw2();
    m_y11 = new TH1D("y11", "y11", 100, -5., 5.);
    m_y11->Sumw2();
    m_y22 = new TH1D("y22", "y22", 100, -5., 5.);
    m_y22->Sumw2();
    m_y33 = new TH1D("y33", "y33", 100, -5., 5.);
    m_y33->Sumw2();
    m_y44 = new TH1D("y44", "y44", 100, -5., 5.);
    m_y44->Sumw2();
    m_y55 = new TH1D("y55", "y55", 100, -5., 5.);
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
