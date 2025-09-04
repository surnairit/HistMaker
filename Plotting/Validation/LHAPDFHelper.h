#ifndef LHAPDFHELPER_H
#define LHAPDFHELPER_H

#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iterator>

class LHAPDFHelper {
     
 public:
  
  LHAPDFHelper();
  ~LHAPDFHelper();

  string getName(int iset);
  int    getNMembers(int iset);
  string getErrorType(int iset);
  double getErrorScale(int iset);

  int    getIndex(string name);
  int    getNMembers(string name);
  string getErrorType(string name);
  double getErrorScale(string name);

private:

  vector<int>    m_setIndex;
  vector<int>    m_setNMembers;
  vector<string> m_setName;
  vector<string> m_setErrorType;
  vector<double> m_setErrorScale;
  
};
#endif
