#ifndef TRUTHSELECTOR_H
#define TRUTHSELECTOR_H

#include <string>
#include <vector>

#include "ReweightingTools/AiReweightingTool.h"
#include "ReweightingTools/Constants.h"
#include "ReweightingTools/LineShapeTool.h"
#include "ReweightingTools/PtYMReweightingTool.h"
#include "Selector.h"
#include "SmearingTool.h"
#include "Utils/ParamMC.h"
#include "Utils/TLVUtils.h"

class TruthSelector : public Selector {

   public:
    TruthSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                  string cutname, string cutfile, ConfigTool* config,
                  double sqrts);
    ~TruthSelector() {}

    void clear() {
        m_treeOut->clearTruth();
        m_treeOut->clearTruthSmeared();
        m_weightVariations.clear();
        m_weightsFilled = false;
    }
    bool fillAll();
    double getWeight(Selector::WeightType wtype = Selector::Total,
                     unsigned int idx = 0);
    string getProcessType() { return m_proctype; }

   private:
    static int m_counter;

    bool m_unitWeight;
    int m_kinType;
    double m_sqrts;
    bool m_applySmearing;
    int m_smearingMode, m_smearingType;
    SmearingTool* m_smearing;

    bool m_firstevt;
    bool m_weightsFilled;

    // Variables for PtY reweighting
    ParamsMC* m_mcpar = 0;
    bool m_isMCWm, m_isMCWp, m_isMCZ;
    string m_proctype;

    bool m_mWReweight = false;
    double m_massOffset = 0., m_widthOffset = 0.;
    double m_massNominal = constants::Mw() * 1000.,
           m_widthNominal = constants::Gw() * 1000.;
    LineShapeTool* m_lst = 0;

    // PtY reweighting
    bool m_ptymReweight;
    PtYMReweightingTool* m_ptymReweightingTool = 0;
    bool m_ptymReweight_useborn = false;

    bool m_ptymReweight2;
    PtYMReweightingTool* m_ptymReweightingTool2 = 0;

    // Ai reweighting
    bool m_aiReweight;
    AiReweightingTool* m_aiReweightingTool = 0;

    int m_DEBUG;
};

#endif  // EVENTSELECTOR_H
