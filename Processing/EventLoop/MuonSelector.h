#ifndef MUONSELECTOR_H
#define MUONSELECTOR_H

#include <map>
#include <string>
#include <vector>

#include "Common/include/MomentumCorrection.h"
#include "Common/include/SagittaCorrection.h"
#include "Common/include/WeakModeCorrection.h"
#include "Corrections/LocalSF.h"
#include "Selector.h"
#include "Utils/ValidTuple.h"

class MuonSelector : public Selector {

   public:
    MuonSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                 string cutname, string cutfile, ConfigTool* config, bool isMC,
                 LocalSF* m_localSF);
    ~MuonSelector();

    void clear() { m_treeOut->clearMuons(); }

    // calculate object weights
    // - idx : electron index
    // - wtype : type of weight; see Selector.h
    // - mode : 0 = scale factor; 1 = MC efficiency
    double getWeight(Selector::WeightType wtype = Selector::Total,
                     unsigned int idx = 0, int mode = 0);

    // fill transient tree with selected electrons
    bool fillSelected();

    LocalSF* m_SF;

    SagittaCorrection* m_sagcorr;

   private:
    bool m_isReqMedium, m_isReqTight, m_isIsolated, m_isTriggerMatched;

    bool m_weightsSet;

    enum KinType { CMB, MS, ID, CMB_uncalib, MS_uncalib, ID_uncalib, Unknown };
    KinType toEnum(std::string kintype);
    KinType m_kinType;

    string m_muonPtSystCP;
    string m_CalibrationStyle, m_CalibrationStyle_sagcorr;
    string m_histo_name_sagitta;
    string m_histo_name_uncoffset;
    bool m_userMuonSFs, m_userMuonCalib, m_userMuonCalib_scale_res,
        m_storeSoftMuons;

    MomentumCorrection* m_momcorr;
    MomentumCorrection::VariationType m_muonCalibSysVar;
    int m_muonCalibSysBinNb;

    bool m_userWeakModeCorr;
    WeakModeCorrection m_wmcorr;

    SagittaCorrection::VariationType m_muonSagittaBiasSysVar;
    int m_muonSagittaBiasSysBinNb;

    bool m_ignoreRecoil;

    static int m_counter;
    int m_DEBUG;

    // for validating the correction
    ValidTuple m_validtuple;
};

#endif  // MUONSELECTOR_H
