#ifndef SMEARINGTOOL_CXX
#define SMEARINGTOOL_CXX

#include "SmearingTool.h"

SmearingTool::SmearingTool(unsigned seed, TString mapPath, double sqrts) {

    m_resMuon = new ResMuon();
    m_resElectron = new ResElectron();
    m_RecoilSmear = new RecoilSmear();

    m_RecoilSmear->initialize(mapPath, sqrts);
    m_resMuon->initialize(mapPath);
    m_resElectron->initialize(mapPath);

    m_leakdist = new TF1("leakage", "x*x*x*x*x*exp(-x)", 0, 15);
    m_leakdist->SetNpx(10000);

    //  m_d0smearing = new
    //  D0RecoilGenerator((mapPath+"WMassCombine_D0Map.root"));
    m_d0smearing = new D0RecoilGenerator(
        (mapPath + "CombinationDBs/WMassCombine_D0Map_1GeV.root"));

    //  m_LocalSF = new LocalSF();
    // std::string correctionFile = "MuonSF_Reco_5TeV.root";
    // m_LocalSF->initialize("RecoMedium", mapPath+correctionFile, 0);
    // correctionFile = m_config->getStringParam("MUONSF_USR_ISO", "");
    // m_LocalSF->initialize(m_config->getStringParam("MUONSF_USR_ISO_WP", ""),
    // mapPath+correctionFile, 0); correctionFile =
    // m_config->getStringParam("MUONSF_USR_TRIG", "");
    // m_LocalSF->initialize(m_config->getStringParam("MUONSF_USR_TRIG_WP", ""),
    // mapPath+correctionFile, 0);

    setRandomSeed(seed);
    m_path = mapPath;

    WHEREAMI_INFO();
    std::cout << std::endl
              << "SmearingTool initialized with seed = " << seed
              << " and map path " << mapPath << std::endl;
}

SmearingTool::~SmearingTool() {}

void SmearingTool::Print() {

    std::cout << std::endl << "SmearingTool Parameters" << std::endl;
    std::cout << " - seeds :           " << rand.GetSeed() << " , "
              << r.GetSeed() << std::endl;
    std::cout << " - path :            " << m_path << std::endl;
    std::cout << " - el resol scale :  " << m_elResolScaling << std::endl;
    std::cout << " - mu resol scale :  " << m_muResolScaling << std::endl;
    std::cout << " - uT resol scale :  " << m_utResolScaling << std::endl;
    std::cout << std::endl;
}

void SmearingTool::getPtVSmearing(TLorentzVector trueboson,
                                  TLorentzVector truelepton,
                                  TLorentzVector& smearedboson, int mode) {

    if (mode == 0) {  // LHC, too simple; do not use

        //  double sigmaterm = 6500.;
        double sigmaterm = 0.;
        double biasterm = 0.;
        m_RecoilSmear->getRecoilCorr(trueboson, sigmaterm, biasterm);
        sigmaterm *= m_utResolScaling;
        double smeared_boson_Px =
            -((trueboson.Pt() - biasterm) * cos(trueboson.Phi()) +
              rand.Gaus(0, sigmaterm));
        double smeared_boson_Py =
            -((trueboson.Pt() - biasterm) * sin(trueboson.Phi()) +
              rand.Gaus(0, sigmaterm));
        double smeared_boson_E = sqrt(smeared_boson_Px * smeared_boson_Px +
                                      smeared_boson_Py * smeared_boson_Py);
        smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0.,
                                smeared_boson_E);

    } else if (mode == 1) {  // LHC, official

        double sigmaPar = 0.;
        double sigmaPerp = 0.;
        double biasterm = 0.;
        m_RecoilSmear->getRecoilCorr2D(trueboson, sigmaPar, sigmaPerp,
                                       biasterm);
        double scaleres = 0.88 * m_utResolScaling;
        double smeared_boson_Ppar =
            -((trueboson.Pt() - biasterm) + rand.Gaus(0, scaleres * sigmaPar));
        double smeared_boson_Pperp = -rand.Gaus(0, scaleres * sigmaPerp);
        double smeared_boson_Px =
            smeared_boson_Ppar * cos(trueboson.Phi()) +
            smeared_boson_Pperp * cos(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_Py =
            smeared_boson_Ppar * sin(trueboson.Phi()) +
            smeared_boson_Pperp * sin(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_E =
            sqrt(smeared_boson_Ppar * smeared_boson_Ppar +
                 smeared_boson_Pperp * smeared_boson_Pperp);
        smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0.,
                                smeared_boson_E);

    } else if (mode ==
               2) {  // CDF. Based on https://inspirehep.net/literature/1263361

        double a = 0.645;
        double b = 8.2;
        double c = 5.1;

        double R = a * log(c * (trueboson.Pt() / 1000.) + b) / log(c * 15 + b);

        double recoil_res = 0.82 * m_utResolScaling;  // sampling
        double sigmaU = recoil_res * sqrt((trueboson.Pt()) / 1000.);
        double smeared_gaus = r.Gaus(0, sigmaU);
        double E_T_UReco1 = (R * trueboson.Pt() / 1000.) + smeared_gaus;

        if (E_T_UReco1 < 0) {
            E_T_UReco1 = 0.001;
        }

        double E_T_U = ((trueboson.Pt()) / 1000.);
        double E_T_U_X = (-(trueboson.Px()) / 1000.);
        double E_T_U_Y = (-(trueboson.Py()) / 1000.);

        double angular_turn = 15.;
        double thetaU = 0.;
        if (E_T_U <= angular_turn) {
            thetaU =
                atan2(E_T_U_Y, E_T_U_X) + (r.Uniform() - 0.5) * sqrt(12) *
                                              (0.306 + 0.021 * (9.4 - E_T_U));
        } else if (E_T_U > angular_turn) {
            thetaU =
                atan2(E_T_U_Y, E_T_U_X) + (r.Uniform() - 0.5) * sqrt(12) *
                                              (0.144 + 0.0048 * (24.5 - E_T_U));
        }
        double E_T_U_XReco1 = E_T_UReco1 * cos(thetaU);
        double E_T_U_YReco1 = E_T_UReco1 * sin(thetaU);

        // Underlying energy
        double underlying_energy = 5.2 * m_utResolScaling;
        double E_T_U_ue = (r.Gaus(0, underlying_energy));
        double alpha = r.Uniform() * 2 * M_PI;
        double E_T_U_X_ue = E_T_U_ue * cos(alpha);
        double E_T_U_Y_ue = E_T_U_ue * sin(alpha);

        // tower removal
        double lepton_hole = 0.360;  // 0.417;
        double E_T_U_X_hole = lepton_hole * truelepton.Px() / truelepton.Pt();
        double E_T_U_Y_hole = lepton_hole * truelepton.Py() / truelepton.Pt();

        // total
        double smeared_boson_Px =
            (E_T_U_X_ue + E_T_U_XReco1 - E_T_U_X_hole) * 1000.;
        double smeared_boson_Py =
            (E_T_U_Y_ue + E_T_U_YReco1 - E_T_U_Y_hole) * 1000.;
        double smeared_boson_E = sqrt(smeared_boson_Px * smeared_boson_Px +
                                      smeared_boson_Py * smeared_boson_Py);
        smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0.,
                                smeared_boson_E);

    } else if (mode == 3) {  // D0; rough parametrization; do not use

        double fudgeRes = 1.0;
        double sigmaPar = 1000 * (3.54237 - 0.0549645 * trueboson.Pt() / 1000. +
                                  0.000717371 * trueboson.Pt() *
                                      trueboson.Pt() / 1000. / 1000.);
        double sigmaPerp =
            1000 *
            (3.61906 + 0.0125543 * trueboson.Pt() / 1000. +
             0.000104865 * trueboson.Pt() * trueboson.Pt() / 1000. / 1000.);
        double meanPar = 1000 * (0.456346 - 0.5543250 * trueboson.Pt() / 1000. -
                                 0.002057700 * trueboson.Pt() * trueboson.Pt() /
                                     1000. / 1000.);
        double smeared_boson_Ppar = meanPar + rand.Gaus(0, fudgeRes * sigmaPar);
        double smeared_boson_Pperp = rand.Gaus(0, fudgeRes * sigmaPerp);
        double smeared_boson_Px =
            smeared_boson_Ppar * cos(trueboson.Phi()) +
            smeared_boson_Pperp * cos(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_Py =
            smeared_boson_Ppar * sin(trueboson.Phi()) +
            smeared_boson_Pperp * sin(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_E =
            sqrt(smeared_boson_Ppar * smeared_boson_Ppar +
                 smeared_boson_Pperp * smeared_boson_Pperp);
        smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0.,
                                smeared_boson_E);

    } else if (mode == 4) {  // D0; rough parametrization; do not use

        double fudgeRes = 1.0;
        double sigmaPar = 1000 * (3.54237 + 0.0549645 * trueboson.Pt() / 1000. +
                                  0.000717371 * trueboson.Pt() *
                                      trueboson.Pt() / 1000. / 1000.);
        double sigmaPerp =
            1000 *
            (3.61906 + 0.0125543 * trueboson.Pt() / 1000. +
             0.000104865 * trueboson.Pt() * trueboson.Pt() / 1000. / 1000.);
        double meanPar = 1000 * (0.456346 - 0.5543250 * trueboson.Pt() / 1000. -
                                 0.002057700 * trueboson.Pt() * trueboson.Pt() /
                                     1000. / 1000.);
        double smeared_boson_Ppar = meanPar + rand.Gaus(0, fudgeRes * sigmaPar);
        double smeared_boson_Pperp = rand.Gaus(0, fudgeRes * sigmaPerp);
        double smeared_boson_Px =
            smeared_boson_Ppar * cos(trueboson.Phi()) +
            smeared_boson_Pperp * cos(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_Py =
            smeared_boson_Ppar * sin(trueboson.Phi()) +
            smeared_boson_Pperp * sin(trueboson.Phi() + TMath::Pi() / 2);
        double smeared_boson_E =
            sqrt(smeared_boson_Ppar * smeared_boson_Ppar +
                 smeared_boson_Pperp * smeared_boson_Pperp);
        smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0.,
                                smeared_boson_E);

    } else if (mode == 5) {  // D0; official. Based on
                             // https://inspirehep.net/literature/1808883

        double uT, uPhi;
        m_d0smearing->GetRecoilVector(trueboson.Pt() / 1000., trueboson.Phi(),
                                      uT, uPhi);
        uT *= 1000.;

        double uX = trueboson.Px() +
                    m_utResolScaling * (uT * cos(uPhi) - trueboson.Px());
        double uY = trueboson.Py() +
                    m_utResolScaling * (uT * sin(uPhi) - trueboson.Py());

        double deltaUpar = 150.;
        double uXcone = deltaUpar * truelepton.Px() / truelepton.Pt();
        double uYcone = deltaUpar * truelepton.Py() / truelepton.Pt();
        uX -= uXcone;
        uY -= uYcone;

        uT = sqrt(uX * uX + uY * uY);
        smearedboson.SetPxPyPzE(uX, uY, 0., uT);
    }
}

// tlep_dressed ou born
void SmearingTool::getElectronSmearing(TLorentzVector trueelectron,
                                       TLorentzVector& smearedelectron,
                                       float& offlineWeight,
                                       float& triggerWeight, int mode) {

    if (mode <= 1) {  // LHC

        double resEterm = 0;
        m_resElectron->getElectronResolution(trueelectron, resEterm);
        resEterm *= m_elResolScaling;
        double smeared_electron_energy =
            (trueelectron.E()) * rand.Gaus(1, resEterm);
        double smeared_electron_Pt =
            smeared_electron_energy / cosh(trueelectron.Eta());
        smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(),
                                     trueelectron.Phi(), trueelectron.M());

        offlineWeight = 1.;
        triggerWeight = 1.;

    } else if (mode ==
               2) {  // CDF. Based on https://inspirehep.net/literature/1263361

        double leakage = pow(10, (m_leakdist->GetRandom() * 0.07 - 1.8));
        double lscale = 1.0386496;  // 1.0384;
        double smeared_electron_energy =
            trueelectron.E() * (1. - leakage) * lscale;

        double etrans =
            smeared_electron_energy / 1000. / cosh(trueelectron.Eta());
        double SEM = 0.126;
        double CEM = 0.02;
        double resEterm =
            sqrt(CEM * CEM + SEM * SEM / etrans) * m_elResolScaling;

        smeared_electron_energy =
            smeared_electron_energy * rand.Gaus(1, resEterm);
        double smeared_electron_Pt =
            smeared_electron_energy / cosh(trueelectron.Eta());
        smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(),
                                     trueelectron.Phi(), trueelectron.M());

        offlineWeight = 1.;
        triggerWeight = 1.;

    } else if (mode >=
               3) {  // D0. Based on https://inspirehep.net/literature/1262803

        double S0 = 0.153;
        double S1 = 1.543;
        double S2 = -0.025;
        double S3 = 0.172;
        double theta = 2 * atan(exp(-trueelectron.Eta()));
        double energy = trueelectron.E() / 1000.;

        double SEM = S0 * exp(S1 * (1. / sin(theta) - 1)) +
                     (S2 * fabs(trueelectron.Eta()) + S3) / sqrt(energy);
        double CEM = 0.01997;

        double resEterm =
            sqrt(CEM * CEM + SEM * SEM / energy) * m_elResolScaling;
        double eScale = 1.0164 - 0.5172 / energy;  // 1.003; // 1.;
        //    cout << trueelectron.Eta() << " " << theta << " " << energy << " "
        //    << SEM << " " << CEM << " " << resEterm << endl;

        double smeared_electron_energy =
            (trueelectron.E()) * rand.Gaus(1., resEterm) * eScale;
        double smeared_electron_Pt =
            smeared_electron_energy / cosh(trueelectron.Eta());
        smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(),
                                     trueelectron.Phi(), trueelectron.M());

        TF1 f1("eff", ".95*(1-exp(-[0]*x))", 25000, 60000);
        f1.SetParameter(0, .000074);
        offlineWeight = f1.Eval(trueelectron.Pt());
        triggerWeight = 1.;
    }
}

// tlep_bare ou born
void SmearingTool::getMuonSmearing(TLorentzVector truemuon,
                                   TLorentzVector& smearedmuon,
                                   float& offlineWeight, float& triggerWeight,
                                   int mode) {

    if (mode <= 1) {  // LHC

        double resterm = 0.;
        m_resMuon->getMuonResolution(truemuon, resterm);
        resterm *= m_muResolScaling;
        double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
        smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(),
                                 truemuon.Phi(), truemuon.M());

        offlineWeight = 1.;
        triggerWeight = 1.;

    } else if (mode == 2) {  // CDF : sigma(pT)/pT ~ 2%

        double resterm = 0.02 * m_muResolScaling;
        double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
        smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(),
                                 truemuon.Phi(), truemuon.M());

        offlineWeight = 1.;
        triggerWeight = 1;

    } else if (mode >= 3) {  // D0 -- TODO. Well, does not exist actually.

        double resterm = 0.02;
        double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
        smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(),
                                 truemuon.Phi(), truemuon.M());

        offlineWeight = 1.;
        triggerWeight = 1.;
    }

    /*
    float MuonEff_reco = m_LocalSF->GetMuonMCEff(&smearedmuon,"reco");
    float MuonEff_iso = m_LocalSF->GetMuonMCEff(&smearedmuon,"iso");

    offlineWeight = MuonEff_reco * MuonEff_iso;
    triggerWeight = m_LocalSF->GetMuonMCEff(&smearedmuon,"trig");
    */
}

#endif
