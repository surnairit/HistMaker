// SmearingTool includes                                                                                                                                                                             
#ifndef SMEARINGTOOL_CXX
#define SMEARINGTOOL_CXX

#include "SmearingTool.h"

SmearingTool::SmearingTool(unsigned seed, TString mapPath, double sqrts) {

  setRandomSeed(seed);

  m_resMuon = new ResMuon();  
  m_resElectron = new ResElectron(); 
  m_RecoilSmear = new RecoilSmear(); 

  m_RecoilSmear->initialize(mapPath,sqrts); 
  m_resMuon->initialize(mapPath); 
  m_resElectron->initialize(mapPath); 

  //  m_LocalSF = new LocalSF(); 
  // std::string correctionFile = "MuonSF_Reco_5TeV.root";  
  //m_LocalSF->initialize("RecoMedium", mapPath+correctionFile, 0);
  // correctionFile = m_config->getStringParam("MUONSF_USR_ISO", "");
  // m_LocalSF->initialize(m_config->getStringParam("MUONSF_USR_ISO_WP", ""), mapPath+correctionFile, 0);
  // correctionFile = m_config->getStringParam("MUONSF_USR_TRIG", "");
  // m_LocalSF->initialize(m_config->getStringParam("MUONSF_USR_TRIG_WP", ""), mapPath+correctionFile, 0);
  
  WHEREAMI_INFO();
  std::cout << "SmearingTool initialized with seed = " << seed << " and map path " << mapPath << std::endl << std::endl;
  
}


SmearingTool::~SmearingTool() {}

void SmearingTool::getPtVSmearing (TLorentzVector trueboson, TLorentzVector& smearedboson, int mode) {

  if(mode==0) { // LHC, too simple

    //  double sigmaterm = 6500.;
    double sigmaterm = 0.; 
    double biasterm =0.; 
    m_RecoilSmear->getRecoilCorr(trueboson,sigmaterm,biasterm); 
    double smeared_boson_Px = - ((trueboson.Pt() -biasterm)*cos(trueboson.Phi()) + rand.Gaus(0, sigmaterm));
    double smeared_boson_Py = - ((trueboson.Pt() -biasterm)*sin(trueboson.Phi()) + rand.Gaus(0, sigmaterm));
    double smeared_boson_E = sqrt ( smeared_boson_Px*smeared_boson_Px + smeared_boson_Py*smeared_boson_Py ) ;
    smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0., smeared_boson_E);
    
  } else if(mode==1) { // LHC, better
    
    double sigmaPar = 0.; 
    double sigmaPerp = 0.; 
    double biasterm =0.; 
    m_RecoilSmear->getRecoilCorr2D(trueboson,sigmaPar,sigmaPerp,biasterm);
    double smeared_boson_Ppar  = - ((trueboson.Pt() -biasterm) + rand.Gaus(0, sigmaPar));
    double smeared_boson_Pperp = - rand.Gaus(0, sigmaPerp);
    double smeared_boson_Px = smeared_boson_Ppar*cos(trueboson.Phi()) + smeared_boson_Pperp*cos(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_Py = smeared_boson_Ppar*sin(trueboson.Phi()) + smeared_boson_Pperp*sin(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_E = sqrt ( smeared_boson_Ppar*smeared_boson_Ppar + smeared_boson_Pperp*smeared_boson_Pperp ) ;
    smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0., smeared_boson_E);

  } else if (mode==2) { // CDF

    double a = 0.645;
    double b = 8.2;
    double c = 5.1;
    
    double R = a*log(c*(trueboson.Pt()/1000.) + b)/log(c*15 + b);

    double recoil_res = 0.82; // sampling                                                                                                       
    double sigmaU = recoil_res*sqrt((trueboson.Pt())/1000.);
    double smeared_gaus = r.Gaus(0,sigmaU);
    double E_T_UReco1 = (R*trueboson.Pt()/1000.)+smeared_gaus;
    
    if (E_T_UReco1 < 0) {E_T_UReco1 = 0.001;}

    double E_T_U=((trueboson.Pt())/1000.);
    double E_T_U_X = (-(trueboson.Px())/1000.);
    double E_T_U_Y = (-(trueboson.Py())/1000.);
    // forget about lepton hole                                                                                                                 

    double angular_turn = 15.;
    /*
    double angular_start = 0.44;
    double angular_decrease = 0.30;
    
    double phiU = atan2(E_T_U_Y,E_T_U_X);
    
    double thetaU;
    if (E_T_U <= angular_turn)
      {
	thetaU = atan2(E_T_U_Y,E_T_U_X) + (r.Uniform()-0.5)*(sqrt(12)*(angular_start-((E_T_U/angular_turn)*angular_decrease)));
      }
    else if (E_T_U > angular_turn)
      {
	thetaU = atan2(E_T_U_Y,E_T_U_X) + (r.Uniform()-0.5)*(sqrt(12)*(angular_start-angular_decrease));
      }
    */
    
    double thetaU; 
    if (E_T_U <= angular_turn)                                                                                                                            
      {                                                                                                                                                   
	thetaU = atan2(E_T_U_Y,E_T_U_X) + (r.Uniform()-0.5)*sqrt(12)*(0.306+0.021*(9.4-E_T_U));                          
      }                                                                                                                                                       
    else if (E_T_U > angular_turn)                                                                                                                          
      {                                                                                                                                                
	thetaU = atan2(E_T_U_Y,E_T_U_X) + (r.Uniform()-0.5)*sqrt(12)*(0.144+0.0048*(24.5-E_T_U));                                                
      }                                                                                                                                                  
    double E_T_U_XReco1 = E_T_UReco1*cos(thetaU);                                                                                                        
    double E_T_U_YReco1 = E_T_UReco1*sin(thetaU);   
    
    // Underlying energy                                                                                                                        
    double underlying_energy = 5.2;
    double E_T_U_ue = (r.Gaus(0, underlying_energy));
    double alpha = r.Uniform()*2*M_PI;
    double E_T_U_X_ue = E_T_U_ue*cos(alpha);
    double E_T_U_Y_ue = E_T_U_ue*sin(alpha);

    double smeared_boson_Px = (E_T_U_X_ue + E_T_U_XReco1)*1000.;
    double smeared_boson_Py = (E_T_U_Y_ue + E_T_U_YReco1)*1000.;
    double smeared_boson_E = sqrt ( smeared_boson_Px*smeared_boson_Px + smeared_boson_Py*smeared_boson_Py ) ;
    smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0., smeared_boson_E);

  } else if (mode==3) { // D0
    
    double fudgeRes = 1.0;
    double sigmaPar  = 1000*(3.54237  - 0.0549645*trueboson.Pt()/1000. + 0.000717371*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double sigmaPerp = 1000*(3.61906  + 0.0125543*trueboson.Pt()/1000. + 0.000104865*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double meanPar   = 1000*(0.456346 - 0.5543250*trueboson.Pt()/1000. - 0.002057700*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double smeared_boson_Ppar  = meanPar + rand.Gaus(0, fudgeRes*sigmaPar);
    double smeared_boson_Pperp = rand.Gaus(0, fudgeRes*sigmaPerp);
    double smeared_boson_Px = smeared_boson_Ppar*cos(trueboson.Phi()) + smeared_boson_Pperp*cos(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_Py = smeared_boson_Ppar*sin(trueboson.Phi()) + smeared_boson_Pperp*sin(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_E = sqrt ( smeared_boson_Ppar*smeared_boson_Ppar + smeared_boson_Pperp*smeared_boson_Pperp ) ;
    smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0., smeared_boson_E);

  } else if (mode==4) { // D0, fudged
    
    double fudgeRes = 1.0;
    double sigmaPar  = 1000*(3.54237  + 0.0549645*trueboson.Pt()/1000. + 0.000717371*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double sigmaPerp = 1000*(3.61906  + 0.0125543*trueboson.Pt()/1000. + 0.000104865*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double meanPar   = 1000*(0.456346 - 0.5543250*trueboson.Pt()/1000. - 0.002057700*trueboson.Pt()*trueboson.Pt()/1000./1000.);
    double smeared_boson_Ppar  = meanPar + rand.Gaus(0, fudgeRes*sigmaPar);
    double smeared_boson_Pperp = rand.Gaus(0, fudgeRes*sigmaPerp);
    double smeared_boson_Px = smeared_boson_Ppar*cos(trueboson.Phi()) + smeared_boson_Pperp*cos(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_Py = smeared_boson_Ppar*sin(trueboson.Phi()) + smeared_boson_Pperp*sin(trueboson.Phi()+TMath::Pi()/2);
    double smeared_boson_E = sqrt ( smeared_boson_Ppar*smeared_boson_Ppar + smeared_boson_Pperp*smeared_boson_Pperp ) ;
    smearedboson.SetPxPyPzE(smeared_boson_Px, smeared_boson_Py, 0., smeared_boson_E);

  }


}


// tlep_dressed ou born
void SmearingTool::getElectronSmearing(TLorentzVector trueelectron, TLorentzVector& smearedelectron, int mode) {
 
  if(mode<=1) { // LHC

    double resEterm=0; 
    m_resElectron->getElectronResolution(trueelectron, resEterm); 
    double smeared_electron_energy = (trueelectron.E()) * rand.Gaus(1, resEterm);
    double smeared_electron_Pt = smeared_electron_energy / cosh(trueelectron.Eta());
    smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(), trueelectron.Phi(), trueelectron.M());
  
  } else if(mode==2) { // CDF : sigma(E)/E ~ 12.6% / sqrt(E)

    double resEterm = 0.126/sqrt(trueelectron.E());
    double smeared_electron_energy = (trueelectron.E()) * rand.Gaus(1, resEterm);
    double smeared_electron_Pt = smeared_electron_energy / cosh(trueelectron.Eta());
    smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(), trueelectron.Phi(), trueelectron.M());

  } else if(mode==3) { // D0 -- TODO

    double resEterm = 0.126/sqrt(trueelectron.E());
    double smeared_electron_energy = (trueelectron.E()) * rand.Gaus(1, resEterm);
    double smeared_electron_Pt = smeared_electron_energy / cosh(trueelectron.Eta());
    smearedelectron.SetPtEtaPhiM(smeared_electron_Pt, trueelectron.Eta(), trueelectron.Phi(), trueelectron.M());

  }

}


// tlep_bare ou born
void SmearingTool::getMuonSmearing(TLorentzVector truemuon, TLorentzVector& smearedmuon, float& offlineWeight, float& triggerWeight, int mode) {

  if(mode<=1) { // LHC
    
    double resterm=0.;
    m_resMuon->getMuonResolution(truemuon, resterm); 
    double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
    smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(), truemuon.Phi(), truemuon.M());
    
  } else if(mode==2) { // CDF : sigma(pT)/pT ~ 2%
    
    double resterm = 0.02;
    double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
    smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(), truemuon.Phi(), truemuon.M());
    
  } else if(mode==3) { // D0 -- TODO
    
    double resterm = 0.02;
    double smeared_muon_Pt = (truemuon.Pt()) * rand.Gaus(1, resterm);
    smearedmuon.SetPtEtaPhiM(smeared_muon_Pt, truemuon.Eta(), truemuon.Phi(), truemuon.M());
    
  }

  /*
  float MuonEff_reco = m_LocalSF->GetMuonMCEff(&smearedmuon,"reco"); 
  float MuonEff_iso = m_LocalSF->GetMuonMCEff(&smearedmuon,"iso");

  offlineWeight = MuonEff_reco * MuonEff_iso; 
  triggerWeight = m_LocalSF->GetMuonMCEff(&smearedmuon,"trig");
  */
  
  offlineWeight =1; 
  triggerWeight =1;
}

#endif
