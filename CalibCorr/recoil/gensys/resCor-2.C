#include <TF1.h>
#include <TH2.h>
#include <TH1.h>
#include <iostream>


double  resCor(double u,double pT,TF1 * func,int kmax,TH2D * hpar,TH1D * hparX,TF1 * fbias =0){
  int j = hparX->FindBin(pT);
  if (j<1) j=1;
  if (j >   hparX->GetNbinsX()) j= hparX->GetNbinsX();
  for (int k=0;k<kmax;k++) {
    func->SetParameter(k, hpar->GetBinContent(j,k));
   }
  double bias = -900*pT;
  if (fbias != 0) bias = fbias->Eval(pT);
  if (fabs(hpar->GetBinContent(0,0) -1.) < 0.1) return func->Eval(u-bias);
  return func->Eval(u);
}
