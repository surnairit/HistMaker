#ifndef ROOTHELPERS_H
#define ROOTHELPERS_H

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iterator>

#include "TFile.h"
#include "TF1.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TH3D.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TVectorT.h"
#include "TMatrixT.h"

namespace RootHelpers {

  // Vector from TH1, Matrix from TH2
  TVectorT<double>* getVector(TH1* h);
  TMatrixT<double>* getMatrix(TH2* h);

  // returns a TH2 such that h2(i,j) = h1(i)*h1(j)
  TH2D* getOuterProduct(TH1D* h, bool diagonal=false, string name="");

  // builds correlation from covariance
  TH2D* getCorrelationMatrix(TH2D* cov, double tolerance=1e-9);
  TMatrixT<double>* getCorrelationMatrix(TMatrixT<double>* cov);

  // returns diagonal part of a matrix
  TMatrixT<double>* getDiagonalMatrix(TMatrixT<double>* cov);
  TH2D* getDiagonalMatrix(TH2D* cov, string name="");
  TH1D* getDiagonalHisto(TH2D* cov, string name="");

  // builds covariance from diag. errors
  TH2D* getCovarianceFromHistErrors(TH1D* h);
  TH1D* getErrorHistFromBinErrors(TH1D* h);
  TH1D* getErrorHistFromCovariance(TH2D* h);

  // turns a histogram into a graph, and vice versa
  TGraphErrors* getGraphFromTH1(TH1D* h, TH2D* cov=0, double shiftx=0., bool isLog=false);
  TH1D* getTH1FromGraph(TGraphErrors* g, TH1D* hmodel);

  // returns existing histogram with redefined axis (eg change of units, ...)
  TH1* redefineHistAxis(TH1* h, int nbins, double* binning);

  // returns a the weighted average of two input histograms (bin by bin)
  TH1* getCombinedHist(TH1* h1, TH1* h2, bool withChi2Penalty=false);
  TH1D* getCombinedHist(TH1D* h1, TH1D* h2, double xmin, double xmax, bool withChi2Penalty=false);

  // quadratic sum
  void getQuadraticSum(TH1D* hUpdated, TH1D* hOther);

  // returns histogram with bin contents or errors replaced by a constant average, in some range.
  // original errors are preserved. 
  void getAveragedHist(TH1* h1, double xmin, double xmax, bool averageErrors=false, bool fromFit=false);

  // Symmetrization etc (eg eta -> |eta|, etc)
  void getSymmetrizedHist(TH1* h, int iaxis=1);

  // print out histogram contents
  bool printContents(string fname, TH1* h1, TH1* h2=0, TH1* h3=0, TH1* h4=0, bool latex=false, int precision=3);
  bool printContents(string fname, TH2* h, bool labels=false, bool latex=false, int precision=3);

  // Matrix testing and manipulations
  void getHighestAsym(TMatrixT<double>* m);
  TMatrixT<double>* invertElements(TMatrixT<double>* cov);

  TH1D* Abs(TH1D* h);
  void FitAndReplace(TH1D* h, TF1* f, bool plot=false);
  void RebinAndDivide(TH1* h, int n=2);
  void AddConstant(TH1* h, double a=0);

  // TH1 from file. Format for each bin : xmin xmax value errplus errminus...
  TH1D* getHistFromTextfile(string fname, string hname, bool relErrors=false, int nSources=1);

  void shiftPoints(TGraph* g, double shift);
  void scalePoints(TGraph* g, double cale);
  void scalePoints(TGraphErrors* g, double cale);

}

#endif
