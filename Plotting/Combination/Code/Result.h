#ifndef RESULT_H
#define RESULT_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iterator>

#include "TFile.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TLegend.h"

#include "RootHelpers.C"

class Result {
    
 public:

  Result(string channelName="", string observableName="", bool debug=false);
  ~Result();

  // Set up instance

  void setChannelName(string name) { m_channelName = name; }
  void setObservableName(string name) { m_observableName = name; }

  // Read in / write out

  // ... way errors are written out :
  // ...      values : absolute; relative; or in %. Internal storage is relative.
  // ...      brekdown : all sources, or only categories if defined.      
  enum errorType {Absolute, Relative, Percent};
  enum errorBreakdown {Full, Categories};
    
  bool readIn(string filename, string exclude="");
  bool writeText(string filename, errorBreakdown brkdn=Full, errorType type=Percent);
  bool writeLatex(string filename, errorBreakdown brkdn=Full, errorType type=Percent);
  bool writeRoot(string filename, errorBreakdown brkdn=Full, errorType type=Percent);

  // set up result and uncertainties

  void setBinning(int nbins, TVectorT<double> binning);
  void setBinLabels(vector<string> labels) { m_binLabels = labels; }
  void setCategoryList(vector<string> categories) { m_categoryList=categories; }
  void setChiSquare(double chisquare, int ndof) { m_chisquare = chisquare; m_ndof = ndof; }
  void setErrorType(errorType etype) { m_etype = etype; }

  bool setNominalResult(TVectorT<double> vec);
  bool addUncertainty(TVectorT<double> vec, string name, bool isDiagonal=false);
  bool setUncertaintyCovariance(TMatrixT<double> mat, string name);
  bool computeCategories();
  
  void checkConsistency();

  // Manipulations
  
  Result* add(Result& other, double coef=1.);
  Result* divide(Result& other);
  Result* normalize();
  Result* asymmetry(Result& other);
  Result* scale(double coef=1.);
  Result* integrate();
  
  // Getters

  string         getChannelName() { return m_channelName; }
  string         getObservableName() { return m_observableName; }
  errorType      getErrorType() { return m_etype; }
  
  int              getNbins() { return m_nbins; }
  vector<string>   getBinLabels() { return m_binLabels; }
  TVectorT<double> getBinning() { return m_binning; }
  
  vector<string> getListOfCategories() { return m_categoryList; };

  TVectorT<double>            getNominalResult() { return m_nominal; }

  vector<string>              getAllSourceNames() { return m_errorNames; }
  vector<string>              getAllSourceCategories() { return m_errorCategories; }
  vector< TVectorT<double> >  getAllSourceErrors() { return m_errorValues; };
  vector< TMatrixT<double> >  getAllSourceCovariances() { return m_errorCovariance; }
  vector< TMatrixT<double> >  getAllSourceCorrelations() { return m_errorCorrelation; }

  string                      getSourceCategory(string name);

  TVectorT<double>            getErrorBySource(string name, errorType type=Relative);
  TMatrixT<double>            getCovarianceBySource(string name, errorType type=Relative);
  TMatrixT<double>            getCorrelationBySource(string name);

  TVectorT<double>            getErrorByCategory(string name, errorType type=Relative);
  TMatrixT<double>            getCovarianceByCategory(string name, errorType type=Relative);
  TMatrixT<double>            getCorrelationByCategory(string name);

  double         getChiSquare() { return m_chisquare; }
  int            getNdof() { return m_ndof; }
  
 private:

  // data members

  string  m_channelName;  
  string  m_observableName;  

  bool m_binningSet, m_nominalSet;

  double         m_chisquare;
  double         m_ndof;

  errorType m_etype;
  
  int                         m_nbins;
  vector<string>              m_binLabels;
  TVectorT<double>            m_binning;

  // ... basic numbers
  
  TVectorT<double>            m_nominal;

  vector<string>              m_categoryList;
  vector<string>              m_errorNames;
  vector<string>              m_errorCategories;

  vector< TVectorT<double> >  m_errorValues;
  vector< TMatrixT<double> >  m_errorCovariance;
  vector< TMatrixT<double> >  m_errorCorrelation;

  // ... derived (cf. computeCategories())
  
  TVectorT<double>            m_totalError;
  TMatrixT<double>            m_totalCovariance;
  TMatrixT<double>            m_totalCorrelation;

  vector< TVectorT<double> >  m_categoryValues;
  vector< TMatrixT<double> >  m_categoryCovariance;
  vector< TMatrixT<double> >  m_categoryCorrelation;

  // ... for internal use

  void mergeSources(Result& other);
  vector<string> mergeSourceNames(Result& other);  
  
  bool m_debug;

};
#endif
