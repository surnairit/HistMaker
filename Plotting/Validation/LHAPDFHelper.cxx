#ifndef LHAPDFHELPER_CXX
#define LHAPDFHELPER_CXX

#include "LHAPDFHelper.h"

using namespace std;

LHAPDFHelper::LHAPDFHelper() {

  string filepath = (string)std::getenv("WZDIR") + "/../Plotting/Validation/LHAPDF.info";
  ifstream file(filepath);
  string line;
  while (getline(file, line)) {
    //    cout << line << endl;
    if (line.empty() || line.find("#") == 0) continue;
    istringstream tokens(line);
    int id, nmem; string setname, errortype; double scale;
    tokens >> id >> nmem;
    tokens >> scale;
    tokens >> errortype >> setname;
    m_setIndex.push_back(id);
    m_setNMembers.push_back(nmem);
    m_setName.push_back(setname);
    m_setErrorType.push_back(errortype);
    m_setErrorScale.push_back(scale);
  }
  
}


LHAPDFHelper::~LHAPDFHelper() {

}


// access by set index

string LHAPDFHelper::getName(int iset) {

  int index=-1;
  for(unsigned i=0; i<m_setIndex.size(); i++)
    if(m_setIndex[i]==iset) {
      index=i;
      break;
    }
  if(index>0)
    return m_setName[index];

  return "Unknown";
  
}

int LHAPDFHelper::getNMembers(int iset) {

  int index=-1;
  for(unsigned i=0; i<m_setIndex.size(); i++)
    if(m_setIndex[i]==iset) {
      index=i;
      break;
    }
  if(index>0)
    return m_setNMembers[index];

  return -1;
  
}

string LHAPDFHelper::getErrorType(int iset) {

  int index=-1;
  for(unsigned i=0; i<m_setIndex.size(); i++)
    if(m_setIndex[i]==iset) {
      index=i;
      break;
    }
  if(index>0)
    return m_setErrorType[index];

  return "Unknown";
  
}

double LHAPDFHelper::getErrorScale(int iset) {
  
  int index=-1;
  for(unsigned i=0; i<m_setIndex.size(); i++)
    if(m_setIndex[i]==iset) {
      index=i;
      break;
    }
  if(index>0) {
    if(m_setErrorScale[index]==68.)
      return 1.;
    else if(m_setErrorScale[index]==90.)
      return 1.654;
  }
  
  return -999.;
  
}


// access by set name

int LHAPDFHelper::getIndex(string name) {

  int index=-1;
  for(unsigned i=0; i<m_setName.size(); i++)
    if(m_setName[i]==name) {
      index=i;
      break;
    }
  if(index>0)
    return m_setIndex[index];

  return -1;
  
}

int LHAPDFHelper::getNMembers(string name) {

  int index=-1;
  for(unsigned i=0; i<m_setName.size(); i++)
    if(m_setName[i]==name) {
      index=i;
      break;
    }
  if(index>0)
    return m_setNMembers[index];

  return -1;
  
}

string LHAPDFHelper::getErrorType(string name) {

  int index=-1;
  for(unsigned i=0; i<m_setName.size(); i++)
    if(m_setName[i]==name) {
      index=i;
      break;
    }
  if(index>0)
    return m_setErrorType[index];

  return "Unknown";
  
}

double LHAPDFHelper::getErrorScale(string name) {
  
  int index=-1;
  for(unsigned i=0; i<m_setName.size(); i++)
    if(m_setName[i]==name) {
      index=i;
      break;
    }
  if(index>0) {
    if(m_setErrorScale[index]==68.)
      return 1.;
    else if(m_setErrorScale[index]==90.)
      return 1.654;
  }
  
  return -999.;
  
}

#endif

