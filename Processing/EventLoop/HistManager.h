#ifndef HISTMANAGER_h
#define HISTMANAGER_h

#include <assert.h>
#include <getopt.h>
#include <stdlib.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <utility>
#include <vector>

#include "TDirectory.h"
#include "TFile.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TLorentzVector.h"
#include "TProfile.h"
#include "TSelectorList.h"
#include "TString.h"
#include "TTree.h"
#include "TTreeFormula.h"
#include "Utils/DBGUtils.h"

using namespace std;

class HistManager {
   public:
    // CONSTRUCTORS
    ///////////////

    // default constructor
    HistManager();

    // default constructor with ntuple pointer
    HistManager(TTree* ptr);

    // default constructor with ntuple pointer and file name; booking done
    HistManager(TTree* ptr, TString filename, bool DEBUG = false);

    // default constructor with ntuple pointer, file name, type name
    HistManager(TTree* ptr, TString path, TString filename, TString type,
                string suffix, bool DEBUG = false);

    // destructor - nothing special
    ~HistManager();

    // PROPERTIES
    /////////////

    // set ntuple pointer
    void setNtuplePointer(TTree* ptr);
    inline TTree* getNtuplePointer() { return m_ntuplePointer; };

    // set file name
    void setFileName(string name);

    // set node name
    void setNodeName(string name);

    // set weight flags
    void setReweightFlags(vector<string> wildcards, vector<string> veto);

    // print contents
    void print();

    // TOOLS
    ////////

    // book histograms, read from file
    bool Book(string suffix, bool DEBUG = false);

    // replicate histograms (weight variations)
    bool BookReplicas(vector<string> suffixes, bool DEBUG = false);

    // Plot weights and variation weights
    bool BookWeightHists(vector<string> suffixes, bool DEBUG = false);

    // fill histograms
    void Fill(double weight = 1, bool DEBUG = false);
    void Fill(int ivar, double weight = 1, bool DEBUG = false);
    void FillReplicas(double weight, vector<double> reweights, float wCut,
                      bool DEBUG = false);
    void FillReplicas(int ivar, double weight, vector<double> reweights,
                      bool DEBUG = false);
    void FillWeightHists(double weight, vector<double> reweights,
                         bool DEBUG = false);

    // write histograms to file
    void Write(string dirname = "", string substr = "", float scale = 1.,
               string suffix = "");
    void WriteReplicas(string dirname = "", string substr = "",
                       float scale = 1.);
    void WriteWeightHists(string dirname = "", string substr = "",
                          float scale = 1.);
    void WriteVeto(string dirname = "", string substr = "", float scale = 1.);
    void WriteReplicasVeto(string dirname = "", string substr = "",
                           float scale = 1.);

    // update formulas
    void UpdateFormulaLeaves();
    void StringSplit(string str, string delim, vector<double>& res);

   protected:
    static int counter;
    int m_instanceCounter;

   private:
    int m_ncounts;
    TTree* m_ntuplePointer;
    string m_path;
    string m_fileName;
    string m_nodeName;

    unsigned int m_nTH1, m_nTH2, m_nProf;

    int m_nReweight1D;
    vector<bool> m_reweightFlag1D;
    vector<TH1D*> m_histArray1D;
    vector<TH1D*> m_histWeightArray1D;
    vector<TTreeFormula*> m_varArray1D;
    vector<TTreeFormula*> m_cutArray1D;

    int m_nReweight2D;
    vector<bool> m_reweightFlagProf;
    vector<TProfile*> m_profArray;
    vector<TTreeFormula*> m_varArrayProfX;
    vector<TTreeFormula*> m_varArrayProfY;
    vector<TTreeFormula*> m_cutArrayProf;

    int m_nReweightProf;
    vector<bool> m_reweightFlag2D;
    vector<TH2D*> m_histArray2D;
    vector<TTreeFormula*> m_varArray2DX;
    vector<TTreeFormula*> m_varArray2DY;
    vector<TTreeFormula*> m_cutArray2D;
};

#endif
