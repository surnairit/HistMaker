#ifndef CutManager_h
#define CutManager_h

#include <assert.h>
#include <getopt.h>
#include <stdlib.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>

#include "TCut.h"
#include "TString.h"

using namespace std;

class CutManager {
   public:
    // Constructors, destructors
    CutManager();
    CutManager(TString cutname, TString filename, string type);
    ~CutManager();

    // set some properties
    void setCutName(TString name);
    void setFileName(TString name);
    void switchOn(int icut);
    void switchOff(int icut);
    void Print();

    TString getDescription(int icut);
    TString getTLatexDescription(int icut);

    // access
    vector<TCut> cutList(int idx = -1);
    vector<TCut> cutSequence(int idx = -1);
    TCut cut(unsigned int icut, int idx = -1);
    TCut getSingleCut(unsigned int icut);
    TCut finalCut(int idx = -1);

   private:
    TString m_cutName;
    TString m_fileName;
    vector<bool> m_isActive;
    vector<TString> m_cutDescription;
    vector<TCut> m_cutList;
    vector<TCut> m_cutSequence;
    vector<TCut> m_cutListForIdx;
    vector<TCut> m_cutSequenceForIdx;
};

#endif
