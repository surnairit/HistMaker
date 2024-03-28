#ifndef __VECTORTLVLINKDEF__
#define __VECTORTLVLINKDEF__

#ifdef __CINT__

#include <vector>
#include <string>
#include <map>

#include "TLorentzVector.h"
#include "TCut.h"

#pragma link off all globals;
#pragma link off all classes;
#pragma link off all functions;
#pragma link C++ nestedclasses;

// #pragma link C++ class map<string,double>+;
// #pragma link C++ class map<string,int>+;
#pragma link C++ class map<string,float>+;
#pragma link C++ class vector<map<string,float>>+;
#pragma link C++ class vector<TLorentzVector>+;
#pragma link C++ class vector<int>+;
#pragma link C++ class vector<vector<int> >+;
#pragma link C++ class vector<vector<float> >+;
#pragma link C++ class vector<TCut>+;

#endif

#endif
