#ifndef FITRESULT_H
#define FITRESULT_H

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iterator>

class FitResult {
    
 public:

  FitResult();
  ~FitResult();

  void addResult(string var, string obs, double xmin, double xmax, double value, double error);
  void Print();
  double getValue(string var, string obs);
  double getError(string var, string obs);
  void setReference(string var);
  void average(FitResult other);
  
 private:

  vector<string>  m_variations;
  vector<string>  m_observables;
  vector<double>  m_xmin;
  vector<double>  m_xmax;
  vector<double>  m_value;
  vector<double>  m_error;

};
#endif
