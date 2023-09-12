#ifndef MOMENTUMCORRECTION_CXX
#define MOMENTUMCORRECTION_CXX

#include "MomentumCorrection.h"


MomentumCorrection::MomentumCorrection() {

}


MomentumCorrection::~MomentumCorrection() {

}


void MomentumCorrection::initialize(std::string file, ScaleCorrectionType stype, ResolutionCorrectionType rtype, bool isMC) {
  
  m_random = new TRandom3();
  m_scaleType = stype;
  m_resolType = rtype;
  m_isMC = isMC;

  std::cout << std::endl << "Initializing MomentumCorrection" << std::endl;

  m_file = TFile::Open(file.c_str());
  if(m_file==NULL) {
    std::cout<<"Calibration file "<< file << " not found!" << std::endl;
    exit(10); 
  }  

  m_alpha = (TH1D*) m_file->Get("alpha");
  if(m_alpha) m_alphaNbins = m_alpha->GetNbinsX();
  
  m_shift = (TH1D*) m_file->Get("shift");
  if(m_shift) m_shiftNbins = m_shift->GetNbinsX();

  m_aCalo = (TH1D*) m_file->Get("aCalo");
  if(m_aCalo) m_aCaloNbins = m_aCalo->GetNbinsX();

  m_bCalo = (TH1D*) m_file->Get("bCalo");
  if(m_bCalo) m_bCaloNbins = m_bCalo->GetNbinsX();

  m_cCalo = (TH1D*) m_file->Get("cCalo");
  if(m_cCalo) m_cCaloNbins = m_cCalo->GetNbinsX();

  m_s0Trk = (TH1D*) m_file->Get("s0Trk");
  if(m_s0Trk) m_s0TrkNbins = m_s0Trk->GetNbinsX();
 
  m_s1Trk = (TH1D*) m_file->Get("s1Trk");
  if(m_s1Trk) m_s1TrkNbins = m_s1Trk->GetNbinsX();

  m_s2Trk = (TH1D*) m_file->Get("s2Trk");
  if(m_s2Trk) m_s2TrkNbins = m_s2Trk->GetNbinsX();

  std::cout << " - from file : " << file << std::endl;
  std::cout << " - found histograms : " << std::endl;
  std::cout << "     alpha : " << m_alpha << std::endl;
  std::cout << "     shift : " << m_shift << std::endl;
  std::cout << "     aCalo : " << m_aCalo << std::endl;
  std::cout << "     bCalo : " << m_bCalo << std::endl;
  std::cout << "     cCalo : " << m_cCalo << std::endl;
  std::cout << "     s0Trk : " << m_s0Trk << std::endl;
  std::cout << "     s1Trk : " << m_s1Trk << std::endl;
  std::cout << "     s2Trk : " << m_s2Trk << std::endl;
  std::cout << " - scale type : " << m_scaleType << std::endl;
  std::cout << " - resolution type : " << m_resolType << std::endl;
  std::cout << " - MC/Data (1/0)   : " << m_isMC << std::endl;

  return;
  
}


double MomentumCorrection::getScale(double eta, VariationType var, int binsyst) {
  
  // set default and exit if there nothing to do
  double scale = 1.;
  if(!m_alpha || var==None)
    return scale;  
  
  int bin = m_alpha->FindBin(eta);
  
  //  std::cout << " BIN " << eta << " " << bin <<  " / " << m_alpha->GetBinCenter(binsyst) << " " << binsyst << std::endl;

  // correction defined as Edata = (1+alpha)*Emc; applied to data; systematics on MC
  if(m_scaleType==DataRel) { 
    
    if(!m_isMC) // data
      scale = 1. + m_alpha->GetBinContent(bin);
    else { // MC
      scale = 1.;
      if(var>Nominal && binsyst>0 && bin==binsyst) {	
	//	std::cout << " BOUH!! " << std::endl;
	if(var==scaleUp)
	  scale += m_alpha->GetBinError(bin);
	else if(var==scaleDown)
	  scale -= m_alpha->GetBinError(bin);
      }
    } 
    
  // correction defined as Edata = alpha*Emc; applied to data; systematics on MC 
  } else if(m_scaleType==DataAbs) {
    
    if(!m_isMC) // data
      scale = m_alpha->GetBinContent(bin);
    else { // MC
      scale = 1.;
      if(var>Nominal && binsyst>0 && bin==binsyst) {
	if(var==scaleUp)
	  scale += m_alpha->GetBinError(bin);
	else if(var==scaleDown)
	  scale -= m_alpha->GetBinError(bin);
      }
    }
    
  // correction defined as Edata = (1+alpha)*Emc; everything applied on MC     
  } else if(m_scaleType==MCRel) {
    
    if(!m_isMC) // data
      scale = 1.;
    else { // MC
      scale = 1. + m_alpha->GetBinContent(bin);
      if(var>Nominal && binsyst>0 && bin==binsyst) {	
	if(var==scaleUp)
	  scale += m_alpha->GetBinError(bin);
	else if(var==scaleDown)
	  scale -= m_alpha->GetBinError(bin);
      }
    }
    
  // correction defined as Edata = alpha*Emc; everything applied on MC     
  } else if(m_scaleType==MCAbs) {
    
    if(!m_isMC) // data
      scale = 1.;
    else { // MC
      scale = m_alpha->GetBinContent(bin);
      if(var>Nominal && binsyst>0 && bin==binsyst) {	
	if(var==scaleUp)
	  scale += m_alpha->GetBinError(bin);
	else if(var==scaleDown)
	  scale -= m_alpha->GetBinError(bin);
      }
    }

  }

  return scale;

}
  

double MomentumCorrection::getShift(double eta, VariationType var, int binsyst) {

  // set default and exit if there nothing to do
  double shift = 0.;
  if(!m_shift || var==None)
    return shift;

  // get value
  int bin = m_shift->FindBin(eta);
  shift = m_shift->GetBinContent(bin);

  if(var==Nominal)
    return shift;
  
  // systematic variation if requested
  if(m_isMC && binsyst>0 && bin==binsyst) {
    
    if(var==shiftUp)
      shift += m_shift->GetBinError(bin);
    else if(var==shiftDown)
      shift -= m_shift->GetBinError(bin);

  }

  return shift;
  
}


// conventions : Edata = shift + scale * Emc  
// - correction on Data : E --> (E - shift) / scale
// - correction on MC   : E --> shift + scale * Emc

double MomentumCorrection::getScaleCorrection(double pt, double eta, VariationType var, int binsyst) {

  double ptcorr = pt;
  if(var==None)
    return ptcorr;

  double scale = getScale(eta, var, binsyst);
  double shift = getShift(eta, var, binsyst);

  if(m_scaleType==DataRel || DataAbs)
    ptcorr = (pt - shift) / scale;
  else if(m_scaleType==MCRel || m_scaleType==MCAbs)
    ptcorr = shift + pt * scale;
  
  return ptcorr;

}
  

// the returned resolution is always a smearing correction applied to the MC
// - Calo : sigma/E = a/sqrt(E) ++ b/E ++ c
// - Tracker : sigma/pT = s0/pT ++ s1 ++ s2*pT

double MomentumCorrection::getResolution(double pt, double eta, VariationType var, int binsyst) {

  double sigma2 = 0.;

  if(m_resolType==Calo) {
    
    double a = -9999.;
    if(m_aCalo) {
      int bin = m_aCalo->FindBin(eta);
      a = m_aCalo->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==aUp)
	  a += m_aCalo->GetBinError(bin);
	else if(var==aDown)
	  a -= m_aCalo->GetBinError(bin);
      }
    }
    
    double b = -9999.;
    if(m_bCalo) {
      int bin = m_bCalo->FindBin(eta);
      b = m_bCalo->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==bUp)
	  b += m_bCalo->GetBinError(bin);
	else if(var==bDown)
	  b -= m_bCalo->GetBinError(bin);
      }
    }

    double c = -9999.;
    if(m_cCalo) {
      int bin = m_cCalo->FindBin(eta);
      c = m_cCalo->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==cUp)
	  c += m_cCalo->GetBinError(bin);
	else if(var==cDown)
	  c -= m_cCalo->GetBinError(bin);
      }
    }

    if(a>0) sigma2 += pow(a, 2)/(pt*cosh(eta));
    if(b>0) sigma2 += pow(b/(pt*cosh(eta)), 2);
    if(c>0) sigma2 += pow(c, 2);

  } else if(m_resolType==Tracker) {

    double s0 = -9999.;
    if(m_s0Trk) {
      int bin = m_s0Trk->FindBin(eta);
      s0 = m_s0Trk->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==s0Up)
	  s0 += m_s0Trk->GetBinError(bin);
	else if(var==s0Down)
	  s0 -= m_s0Trk->GetBinError(bin);
      }
    }

    double s1 = -9999.;
    if(m_s1Trk) {
      int bin = m_s1Trk->FindBin(eta);
      s1 = m_s1Trk->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==s1Up)
	  s1 += m_s1Trk->GetBinError(bin);
	else if(var==s1Down)
	  s1 -= m_s1Trk->GetBinError(bin);
      }
    }

    double s2 = -9999.;
    if(m_s2Trk) {
      int bin = m_s2Trk->FindBin(eta);
      s2 = m_s2Trk->GetBinContent(bin);
      if(binsyst<0 || (binsyst>0 && bin==binsyst)) {     
	if(var==s2Up)
	  s2 += m_s2Trk->GetBinError(bin);
	else if(var==s2Down)
	  s2 -= m_s2Trk->GetBinError(bin);
      }
    }

    if(s0>0) sigma2 += pow(s0/pt, 2);
    if(s1>0) sigma2 += pow(s1, 2);
    if(s2>0) sigma2 += pow(s2*pt, 2);

  }
  
  return sqrt(sigma2);

}


// Convention  : Emc -> Emc + Gaus(0, sigma)
// or (equiv.) : Emc -> Emc * (1 + sigma*Gaus(0, 1))

double MomentumCorrection::getResolutionCorrection(double pt, double eta, VariationType var, int binsyst, int seed) {

  if(var==None)
    return pt;
  
  if(seed!=-1)
    m_random->SetSeed(seed);
  m_rn =  m_random->Gaus(0., 1.);
  double sigma = getResolution(pt, eta, var, binsyst);
  
  return pt * (1. + m_rn*sigma);
  
}


double MomentumCorrection::getSystVariationWeight(double pt, double eta, VariationType var, int binsyst) {
  
  double den = TMath::Gaus(m_rn, 0., 1.);
  double num = den;

  if(var>Nominal && var<aUp) { // scale weight

    double da = getScaleCorrection(pt, eta, var, binsyst)/getScaleCorrection(pt, eta) - 1.;
    num = TMath::Gaus(m_rn, da, 1.);

  } else if(var<=s2Down) { // resolution weight

    double dc = getResolution(pt, eta, var, binsyst) / getResolution(pt, eta);
    num = TMath::Gaus(m_rn, 0., dc);

  }

  return num/den;
  
}


int MomentumCorrection::getAlphaBin(double eta) {

  int bin = -1;
  if(m_alpha) bin = m_alpha->FindBin(eta);
  return bin;

}


int MomentumCorrection::getCCaloBin(double eta) {

  int bin = -1;
  if(m_cCalo) bin = m_cCalo->FindBin(eta);
  return bin;

}


double MomentumCorrection::MuonCor(std::string file,double pt, double eta, double phi, VariationType var, int binsyst){ //*****************
 int bin_alpha=-1;
 int bin_shift=-1;
 int bin_s0Trk=-1;
 int bin_s1Trk=-1;
 int bin_s2Trk=-1;

  m_file2 = TFile::Open(file.c_str());
  double pt_cor=0;
  if(m_file2==NULL) {
    std::cout<<"Calibration file "<< file << " not found!" << std::endl;
    exit(10);
  }


  if( m_resolType==Tracker){
     TH2F* m_alpha2 = (TH2F*)  m_file2->Get("alpha");
     TH2F* m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk");
     TH2F* m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk");

     if(m_alpha2){ m_alphaNbins = m_alpha2->GetNbinsX() * m_alpha2->GetNbinsY(); }//************
     if(m_s1Trk2){m_s1TrkNbins = m_s1Trk2->GetNbinsX() * m_s1Trk2->GetNbinsY();}
     if(m_s2Trk2){m_s2TrkNbins = m_s2Trk2->GetNbinsX() * m_s2Trk2->GetNbinsY();}

     if(m_alpha2)   { bin_alpha = m_alpha2->FindBin(eta, phi); }
     if(m_s1Trk2)    { bin_s1Trk = m_s1Trk2->FindBin(eta, phi); }
     if(m_s2Trk2) {  bin_s2Trk = m_s2Trk2->FindBin(eta, phi);  }

    if(binsyst>0 && bin_alpha==binsyst && var==scaleUp)  {m_alpha2 = (TH2F*)  m_file2->Get("alpha_up");} if(binsyst>0 && bin_alpha==binsyst && var==scaleDown) { m_alpha2 = (TH2F*)  m_file2->Get("alpha_down"); std::cout<<"THIS IS THE DOWN VARIATION OF ALPHA"<<std::endl; }
    if((binsyst<0 || (binsyst>0 && bin_s1Trk==binsyst)) && var==s1Up) { m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk_up"); }if((binsyst<0 || (binsyst>0 && bin_s1Trk==binsyst)) && var==s1Down)  {m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk_down");}
    if((binsyst<0 || (binsyst>0 && bin_s2Trk==binsyst)) && var==s2Up)  {m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk_up");} if((binsyst<0 || (binsyst>0 && bin_s2Trk==binsyst)) && var==s2Down) { m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk_down");  }
     if(m_alpha2 && m_s1Trk2 && m_s2Trk2 && std::abs(eta)<2.0)  pt_cor=(pt + pt* m_alpha2->GetBinContent(bin_alpha)/1000 )/(1 + m_random->Gaus(0., 1.)  *   std::hypot(m_s1Trk2->GetBinContent(bin_s1Trk)/1000 , m_s2Trk2->GetBinContent(bin_s2Trk)* pt/10000 ));

 if(m_alpha2 && m_s1Trk2 && m_s2Trk2 && std::abs(eta)>2.0)  pt_cor=(pt + pt* m_alpha2->GetBinContent(bin_alpha)/1000 )/(1 + m_random->Gaus(0., 1.)  *   std::hypot(m_s1Trk2->GetBinContent(bin_s1Trk)/1000 , m_s2Trk2->GetBinContent(bin_s2Trk)* pt/(10000*std::tan(2*std::atan(std::exp(-eta)))* std::tan(2*std::atan(std::exp(-eta)))) ));



   }
  if( m_resolType==Calo){
    TH2F* m_alpha2 = (TH2F*)  m_file2->Get("alpha");
    TH2F* m_shift2 = (TH2F*)  m_file2->Get("shift");
    TH2F* m_s0Trk2 = (TH2F*)  m_file2->Get("s0Trk");
  TH2F* m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk");
  TH2F* m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk");
     if(m_alpha2){ m_alphaNbins = m_alpha2->GetNbinsX() * m_alpha2->GetNbinsY(); }//************
     if(m_s1Trk2){m_s1TrkNbins = m_s1Trk2->GetNbinsX() * m_s1Trk2->GetNbinsY();}
     if(m_s2Trk2){m_s2TrkNbins = m_s2Trk2->GetNbinsX() * m_s2Trk2->GetNbinsY();}

  if(m_alpha2)     bin_alpha = m_alpha2->FindBin(eta, phi);//*********
  if(m_shift2)    bin_shift = m_shift2->FindBin(eta, phi);//*********
  if(m_s0Trk2)   bin_s0Trk = m_s0Trk2->FindBin(eta, phi);//*********
  if(m_s1Trk2)  bin_s1Trk = m_s1Trk2->FindBin(eta, phi);//*********
  if(m_s2Trk2)    bin_s2Trk = m_s2Trk2->FindBin(eta, phi);//*********

      if(binsyst>0 && bin_alpha==binsyst &&var==scaleUp) { m_alpha2 = (TH2F*)  m_file2->Get("alpha_up");} if(binsyst>0 && bin_alpha==binsyst && var==scaleDown){  m_alpha2 = (TH2F*)  m_file2->Get("alpha_down");}
      if(binsyst>0 && bin_shift==binsyst &&var==scaleUp) { m_shift2 = (TH2F*)  m_file2->Get("shift_up");} if(binsyst>0 && bin_shift==binsyst && var==scaleDown) { m_shift2 = (TH2F*)  m_file2->Get("shift_down");}
      if((binsyst<0 || (binsyst>0 && bin_s0Trk==binsyst)) && var==s1Up)  {m_s1Trk2 = (TH2F*)  m_file2->Get("s0Trk_up"); }if((binsyst<0 || (binsyst>0 && bin_s0Trk==binsyst)) && var==s1Down) { m_s1Trk2 = (TH2F*)  m_file2->Get("s0Trk_down"); }
      if((binsyst<0 || (binsyst>0 && bin_s1Trk==binsyst)) && var==s1Up)  {m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk_up"); }if((binsyst<0 || (binsyst>0 && bin_s1Trk==binsyst)) && var==s1Down) { m_s1Trk2 = (TH2F*)  m_file2->Get("s1Trk_down");}
      if((binsyst<0 || (binsyst>0 && bin_s2Trk==binsyst)) && var==s2Up)  {m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk_up"); }if((binsyst<0 || (binsyst>0 && bin_s2Trk==binsyst)) && var==s2Down)  {m_s2Trk2 = (TH2F*)  m_file2->Get("s2Trk_down");}


  if(m_alpha2 && m_shift2 && m_s0Trk2 && m_s1Trk2 && m_s2Trk2)  pt_cor=(pt + m_shift2->GetBinContent(bin_shift)/100 + pt* m_alpha2->GetBinContent(bin_alpha)/1000 )/(1 + /*m_random->Gaus(0., 1.)* */std::hypot(m_s0Trk2->GetBinContent(bin_s0Trk)/(100*pt),m_s1Trk2->GetBinContent(bin_s1Trk)/1000 , m_s2Trk2->GetBinContent(bin_s2Trk)* pt/10000 ));
  }
   double scale=0;
 double content=0;


  m_file2->Close();
  return pt_cor;
}



void MomentumCorrection::finalize() {

  m_file->Close();
  m_file2->Close();
  return;

}




MomentumCorrection::VariationType MomentumCorrection::toEnum(std::string mode) {
  
  if(mode=="Nominal")                 return Nominal;
  if(mode=="scaleUp")                 return scaleUp;
  if(mode=="scaleDown")               return scaleDown;
  if(mode=="shiftUp")                 return shiftUp;
  if(mode=="shiftDown")               return shiftDown;
  if(mode=="aUp")                     return aUp;
  if(mode=="aDown")                   return aDown;
  if(mode=="bUp")                     return bUp;
  if(mode=="bDown")                   return bDown;
  if(mode=="cUp")                     return cUp;
  if(mode=="cDown")                   return cDown;
  if(mode=="s0Up")                    return s0Up;
  if(mode=="s0Down")                  return s0Down;
  if(mode=="s1Up")                    return s1Up;
  if(mode=="s1Down")                  return s1Down;
  if(mode=="s2Up")                    return s2Up;
  if(mode=="s2Down")                  return s2Down;
  return None;

}


std::string MomentumCorrection::toString(MomentumCorrection::VariationType var) {
  
  if(var==Nominal)                    return "Nominal";
  if(var==scaleUp)                    return "scaleUp";
  if(var==scaleDown)                  return "scaleDown";
  if(var==shiftUp)                    return "shiftUp";
  if(var==shiftDown)                  return "shiftDown";
  if(var==aUp)                        return "aUp";
  if(var==aDown)                      return "aDown";
  if(var==bUp)                        return "bUp";
  if(var==bDown)                      return "bDown";
  if(var==cUp)                        return "cUp";
  if(var==cDown)                      return "cDown";
  if(var==s0Up)                       return "s0Up";
  if(var==s0Down)                     return "s0Down";
  if(var==s1Up)                       return "s1Up";
  if(var==s1Down)                     return "s1Down";
  if(var==s2Up)                       return "s2Up";
  if(var==s2Down)                     return "s2Down";
  return "None";

}


#endif
