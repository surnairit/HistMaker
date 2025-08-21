#ifndef SELECTOR_H
#define SELECTOR_H

#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

#include "ConfigTool.h"
#include "CutManager.h"
#include "HistManager.h"
#include "MiniTreeMakerCommon.h"
#include "Reweighters/Reweighter.h"
#include "TFile.h"
#include "TH1D.h"
#include "TH1F.h"
#include "TLorentzVector.h"
#include "TTree.h"
#include "TTreeFormula.h"
#include "TransientTree.h"
#include "Utils/DBGUtils.h"

using namespace std;

class Selector {

   protected:
    // input and output trees

    MiniTreeMakerCommon* m_treeIn;
    TransientTree* m_treeOut;

    // selector type : "Electron", "Muon", "Event", "Truth"...

    string m_selectorType;

    // analysis configuration

    ConfigTool* m_config;

    // to configure and interpret cuts

    string m_cutName;
    string m_cutFile;
    CutManager m_objectCuts;

    vector<int> nselObject;
    vector<double> nwselObject;
    vector<double> nwselObjectSW2;
    TTreeFormula* m_objectTTF;
    vector<TTreeFormula*> m_objectTTFs;

    virtual void UpdateTTFNames(string name);
    virtual bool checkNdata(int n_obj);

    // enum for the type of weights

    enum WeightType {

        // object-level weights (scale factors or efficiencies)
        Reco,
        ID,
        Iso,
        Offline,  // ... Reco * ID * Iso
        Trigger,

        // event-level weights
        PileUp,   // ... mu reweighting
        SumET,    // ... recoil calibration
        Zvtx,     // ... Vertex z distribution
        PvLep,    // ... Pv+Lep scale factor
        Gen,      // ... generator weight (typically +1/-1)
        Truth,    // ... truth-level reweightings
        Leptons,  // ... lepton-induced event weights
        Total     // ... PileUp * SumET * Zvtx * PvLep * Gen * Truth * Leptons

    };

    // HistManagers associated to this selector.
    // - 1 HistManager for each cut defined in this selector;
    //   possibly replicated for each template or theory reweighting
    // - each HistManager carries a vector of TH1's : one for each variable to
    // plot

    vector<HistManager*> m_histmgr;

    // weight variations

    vector<double> m_weightVariations;
    bool m_drawVariations;
    float m_VarWeightAbsCut;

    // index(w.r.t the miniTree) of selected/rejected objects

    vector<unsigned int> m_indexPass;
    vector<unsigned int> m_indexFail;

    // to sort object arrays according to pT (descending)

    struct selObject {
        unsigned int index;
        double charge;
        double offlineWeight;
        double offlineMCEff;
        double triggerWeight;
        double triggerMCEff;
        bool triggerMatched;
        bool isIsolated;
        double ptcone20;
        double ptvarcone20topT;
        double topoetcone20;

        TLorentzVector tlv;
        bool operator<(const selObject& rhs) const {
            return tlv.Pt() > rhs.tlv.Pt();  // this is not a bug!
        }
    };

    // other flags

    // ... type of sample : MC/Data, 2017/2018, 5/13 TeV

    bool m_isMC;
    double m_sqrts;
    int m_year;

    // ... nb of cut levels to write out

    int m_nLevels;

    // ... path to calibration data

    string m_calibPath;
    string m_calibTag;

    // iso config

    string iso_topoetcone_type;
    float iso_topoet_minval;
    float iso_topoet_maxval;
    bool iso_topoet_dividebypt;
    string iso_ptcone_type;
    float iso_pt_minval;
    float iso_pt_maxval;
    bool iso_pt_dividebypt;
    bool iso_pt_applyptcap;
    float iso_pt_cap_value;

    // ... general debugging

    int m_DEBUG;

   public:
    Selector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
             string cutname, string cutfile, string selectortype,
             ConfigTool* config, bool isMC, double sqrts, int year);
    Selector(){};
    virtual ~Selector();

    // main selector methods

    virtual double getWeight(Selector::WeightType /* wtype */,
                             unsigned int /* idx */) {
        return 1.;
    }
    virtual bool fillAll() { return true; }
    virtual bool fillSelected() { return true; }

    // book keeping

    TH1D* CutFlow;

    void setHistograms(string path, string name, string type, int nlevels);

    void addHistogramVariations(vector<string> names, vector<string> wildcards,
                                vector<string> veto);
    void addWeightVariations(vector<double> values);

    void WriteHists(string substr = "", float scale = 1., string dirsuffix = "",
                    string hsuffix = "", bool doAll = true,
                    bool doWeights = true);
    void WriteHistsVeto(string substr, float scale = 1., string dirsuffix = "");
    void Summary(float scale = 1.);

    virtual void clear() = 0;
    void UpdateFormulaLeaves();

    string getType() { return m_selectorType; }
    string getName() { return m_cutName; }
    CutManager* getCutMgr() { return &m_objectCuts; }

    virtual bool selectionLoop();
    bool passPtVarConeIso(string conetype, float minval, float maxval,
                          std::map<std::string, float> isomap, float pt,
                          float pt_cap_value, bool dividebypt, bool applyptcap);
    bool passTopoEtConeIso(string conetype, float minval, float maxval,
                           std::map<std::string, float> isomap, float pt,
                           bool dividebypt);

    int getCutSize();
    virtual TH1D* getCutFlow(float scale = 1.);
};

#endif
