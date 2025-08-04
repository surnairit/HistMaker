#ifndef ELECTRONSELECTOR_H
#define ELECTRONSELECTOR_H

#include <string>
#include <vector>

#include "Common/include/MomentumCorrection.h"
#include "Corrections/ChargeFlip.h"
#include "Corrections/LocalSF.h"
#include "Selector.h"
#include "Utils/TLVUtils.h"

class ElectronSelector : public Selector {

   public:
    ElectronSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                     string cutname, string cutfile, ConfigTool* config,
                     bool isMC, double sqrts, int year, LocalSF* m_localSF);
    ~ElectronSelector() {}

    void clear() { m_treeOut->clearElectrons(); }

    // calculate object weights
    // - idx : electron index
    // - wtype : type of weight; see Selector.h
    // - mode : 0 = scale factor; 1 = MC efficiency
    double getWeight(Selector::WeightType wtype = Selector::Total,
                     unsigned int idx = 0, int mode = 0);

    // fill transient tree with selected electrons
    bool fillSelected();

   private:
    string m_elecPtSystCP;

    bool m_userElecSFs;
    LocalSF* m_SF;
    bool m_isReqMedium, m_isReqTight, m_isIsolated, m_isTriggerMatched;
    bool m_weightsSet;

    bool m_userElecCalib;
    long m_eleccounter;
    MomentumCorrection* m_momcorr;
    MomentumCorrection::VariationType m_elecCalibSysVar;
    int m_elecCalibSysBinNb;

    static int m_counter;
    int m_DEBUG;

    bool m_chargeFlip;
    ChargeFlip m_ChargeFlipTool;
};

#endif  // ELECTRONSELECTOR_H
