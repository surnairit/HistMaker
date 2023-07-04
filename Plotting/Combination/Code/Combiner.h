#ifndef COMBINER_H
#define COMBINER_H

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm> 

#include "TStyle.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TVectorT.h"
#include "TMatrixT.h"
#include "TMath.h"
#include "TLine.h"
#include "TLatex.h"
#include "TDecompChol.h"
#include "TDecompLU.h"

#include "Result.h"

#include "RootHelpers.h"

class Result;

class Combiner {
    
 public:
  
  Combiner(vector<Result*> svec, bool debug=false);
  ~Combiner();

  void combine();	

  Result* getCombinedResult() { return m_combinedResult; };

  void plotNuisanceParams(int nsd);
  void plotObservable(string obsname, string plotname, string atitle, string htitle, double xmin, double xmax);
  void printLatex(int wid=15, int ibin=1, int detail=2, string filename="", string caption="");

 private:
  
  void setupChannels();
  vector<string> m_channels;
  vector<string> m_observables;

  void setupUncertainties();
  vector<string> m_errorNames;

  bool setupJointResult();
  TVectorT<double> m_jointValue;
  TMatrixT<double> m_jointCovariance;
  vector< TMatrixT<double> > m_jointCovContrib;

  void setupHMatrix();
  TMatrixT<double> m_HMatrix;
  
  int m_nobs; // nb of observables
  int m_nsys; // nb of syst uncertainties
  int m_rank; // nb of measurements
  
  vector<Result*> m_svec;
  vector<int> m_soffset;
  
  Result* m_combinedResult;

  TVectorT<double> m_lsqValue;
  TMatrixT<double> m_lsqCovariance;
  TMatrixT<double> m_lambda;
  TVectorT<double> m_lsqResiduals;
  Double_t  m_lsqChiSquare;
  
  bool m_debug;

};
#endif
