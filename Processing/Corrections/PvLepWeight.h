#ifndef PVLEPWEIGHT_H
#define PVLEPWEIGHT_H

#include <TString.h>
#include <TF1.h>
#include <TFile.h>

class PvLepWeight {
 public:
 	PvLepWeight(TString correctionFile, TString source, TString target, TString proc);
  virtual ~PvLepWeight();
  virtual double  getPvLepWeight (double bosonPt); 
 private:
   double GeV = 1000.;
   TFile *m_fcalib;
   TF1 *m_funcSource_0t_frac;
   TF1 *m_funcSource_1t_frac;
   TF1 *m_funcSource_g1t_frac;

   TF1 *m_funcTarget_0t_frac;
   TF1 *m_funcTarget_1t_frac;
   TF1 *m_funcTarget_g1t_frac;

   TF1 *m_eff_0t;
   TF1 *m_eff_1t;
   TF1 *m_funcSource_eff_g1t;
   TF1 *m_funcTarget_eff_g1t;

};
#endif //> !PVLEPWEIGHT_H                                                                                                                                                                                       
