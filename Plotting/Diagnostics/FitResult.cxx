#ifndef FITRESULT_CXX
#define FITRESULT_CXX

#include "FitResult.h"

using namespace std;

FitResult::FitResult() {

}



FitResult::~FitResult() {

}


void FitResult::addResult(string var, string obs, double xmin, double xmax, double value, double error) {

  m_variations.push_back(var);
  m_observables.push_back(obs);
  m_xmin.push_back(xmin);
  m_xmax.push_back(xmax);
  m_value.push_back(value);
  m_error.push_back(error);
  
}


void FitResult::Print() {

  cout << endl;
  for(unsigned i=0; i<m_variations.size(); i++)
    cout << setw(45) << m_variations[i] << setw(25) << m_observables[i] << setw(15) << m_value[i] << setw(15) << m_error[i] << endl;
  cout << endl;
  
}

double FitResult::getValue(string var, string obs) {

  int index = -1;
  for(unsigned i=0; i<m_variations.size(); i++) {
    if(m_variations[i]==var && m_observables[i].substr(0,m_observables[i].size()-1)==obs.substr(0,obs.size()-1)) {
      index = i;
      break;
    }
  }
  
  if(index>=0)
    return m_value[index];

  return -9999.;
  
}

double FitResult::getError(string var, string obs) {

  int index = -1;
  for(unsigned i=0; i<m_variations.size(); i++)
    if(m_variations[i]==var && m_observables[i].substr(0,m_observables[i].size()-1)==obs.substr(0,obs.size()-1)) {
      index = i;
      break;
    }
  
  if(index>0)
    return m_error[index];

  return -9999.;
  
}

void FitResult::setReference(string var) {

  vector<double> valini;
  for(unsigned i=0; i<m_variations.size(); i++)
    valini.push_back(getValue(var, m_observables[i]));

  for(unsigned i=0; i<m_variations.size(); i++) {
    cout << m_variations[i] << " " << m_observables[i] << " " << m_value[i] << " " << valini[i] << endl;
    m_value[i] = m_value[i] - valini[i];
  }

}

void FitResult::average(FitResult other) {

  for(unsigned i=0; i<m_variations.size(); i++) {
    double valOther = other.getValue(m_variations[i],m_observables[i]);
    if(valOther>-9998)
      m_value[i] = .5*(m_value[i]+valOther);
  }

}

#endif
