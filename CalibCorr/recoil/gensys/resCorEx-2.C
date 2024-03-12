

//   Histograms and Function strored in File:  RecCorPowSh.root
//   Code to calulated shift in:  resCor.C
//
//

.L resCor.C+


TFile *fileCal = TFile::Open("RecCorZ13.root")
TF1 * fpar = (TF1*) fileCal->Get("fpar")
TF1 * fper = (TF1*) fileCal->Get("fper")
TF1 * fbiasX  =  (TF1*) fileCal->Get("fbias");
TH2D *HCorPer = (TH2D*) fileCal->Get("HCorPer")
TH2D *HCorPar = (TH2D*) fileCal->Get("HCorPar")
int kpar  =  HCorPar->GetNbinsY()+1
int kper  =  HCorPer->GetNbinsY()+1
TH1D * HParX = HCorPar->ProjectionX()
TH1D * HPerX = HCorPer->ProjectionX()

  upar_cor = upar + resCor(upar,pT,fpar,kpar,HCorPar,HParX,fbiasX)  // upar in MeV and pT in GeV
  uper_cor = uper + resCor(uper,pT,fper,kper,HCorPer,HPerX)  // upar in MeV and pT in GeV

  double uT = 10e3;
double pT=3.3;
