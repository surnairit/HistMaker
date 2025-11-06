#ifndef EVENTSELECTOR_H
#define EVENTSELECTOR_H

#include <cstdlib>
#include <exception>
#include <string>
#include <vector>

#include "Corrections/LocalSF.h"
#include "Corrections/RecoilCalibration.h"
#include "GeneratorSysRC.h"
#include "ONNXWrapper.h"
#include "PvLepWeight.h"
#include "ReweightingTools/AiReweightingTool.h"
#include "ReweightingTools/Constants.h"
#include "ReweightingTools/LineShapeTool.h"
#include "ReweightingTools/PtYMReweightingTool.h"
#include "ReweightingTools/genericweight.h"
#include "Selector.h"
#include "TString.h"
#include "Utils/ParamMC.h"
#include "ZvtxWeight.h"

// #include <../../onnxruntime-linux-x64-1.15.0/include/onnxruntime_cxx_api.h>

class EventSelector : public Selector {

   public:
    EventSelector(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                  string cutname, string cutfile, ConfigTool* config, bool isMC,
                  double sqrts, LocalSF* m_localSF);
    ~EventSelector() {}

    void clear() {
        m_treeOut->clearEvent();
        m_weightVariations.clear();
        m_weightsFilled = false;
    }
    bool fillAll();
    double getWeight(Selector::WeightType wtype = Selector::Total,
                     unsigned int idx = 0);

    float getXsec() { return m_xsec; }
    float getXsecUp() { return m_xsecUp; }
    float getXsecDn() { return m_xsecDn; }
    float getFilterEff() { return m_feff; }
    string getProcessType() { return m_proctype; }

   private:
    static int m_counter;

    bool m_isMultiJet;  // this flag changs the defini of uT, as uT+lepcone20
    // float m_MJIsolationScale = 1.0;  // Only work when m_isMultiJet=1; scale
    // the "lepcone20"
    float m_MJIsolationScale_maxcone =
        0;  // Only work when m_isMultiJet=1; scale the "lepcone20"
    float m_MJIsolationScale_ptcone =
        1.0;  // Only work when m_isMultiJet=1; scale the "lepcone20"
    float m_MJIsolationScale_topoetcone =
        1.0;  // Only work when m_isMultiJet=1; scale the "lepcone20"

    bool m_firstevt;
    bool m_weightsFilled;

    bool m_userPUWeight;

    bool m_userVtxWeight;
    ZvtxWeight* m_VtxReweightingTool = 0;

    bool m_userPvLepWeight;
    string m_PvLepWeightFile;
    string m_PvLepWeightSource;
    string m_PvLepWeightTarget;
    PvLepWeight* m_PvLepReweightingTool = 0;

    bool m_doGenericWeight;
    string m_genWeightFile, m_genWeightHist, m_genWeightVar;
    genericweight* m_genericWeightTool = 0;

    bool m_mWReweight = false, m_blindMass = false, m_blindWidth = false;
    double m_massOffset = 0., m_widthOffset = 0.;
    LineShapeTool* m_lst = 0;

    /*  bool m_ptymReweight;
      PtYMReweightingTool* m_ptymReweightingTool = 0;
      bool m_ptymReweight_useReco;

      bool m_event_ptymReweight;
      PtYMReweightingTool* m_event_ptymReweightingTool = 0;  // Event-specific
      bool m_event_ptymReweight_useReco;
     */

    // what was asked :
    bool m_ptymReweight;
    PtYMReweightingTool* m_ptymReweightingTool = 0;
    bool m_ptymReweight_useReco;

    bool m_ptymReweight2;
    PtYMReweightingTool* m_ptymReweightingTool2 = 0;
    bool m_ptymReweight_useReco2;

    bool m_aiReweight;
    AiReweightingTool* m_aiReweightingTool = 0;

    bool m_userMuonSFs;
    bool m_userElecSFs;
    LocalSF* m_SF = 0;

    bool m_userRecoilCalib;
    bool m_userRecoilCalib_onnx;
    string m_userRecoilCalibCh;
    RecoilCalibration* m_recoilCalibTool = 0;
    RecoilCalibration::SysVar m_recoilCalibSysVar;
    int m_recoilCalibSysBinNb;
    string m_recoilCorrectionFile;
    string m_recoilCalibFile_AfterBurner;
    string m_recoilCalibFile_HighpT;
    bool m_recoilCalib_AfterBurner;
    bool m_RecoilCalibAltReweighting;
    bool m_RecoilCalibExpertMode;
    bool m_RecoilCalibRew2D;
    bool m_RecoilCalibRew1D;
    bool m_RecoilCalibInSitu;
    bool m_applySetSys;
    GeneratorSysRC* m_GenSysCalibTool = 0;
    bool m_RecoilCalibGenSys;
    string m_recoilCalibFileGenSys;
    string m_recoilCalibFileGenSys_AfterBurner;
    bool m_recoilCalibGenSys_AfterBurner;
    ONNXWrapper* m_OnnxWrapperTool_ut;
    ONNXWrapper* m_OnnxWrapperTool_setue;

    string m_recoilAlg;
    bool m_recoilRmLooseElectrons;
    bool m_recoilAddIncMuons;
    double m_recoilScaleMET;
    double m_recoilScaleSoftSumET;
    double m_sqrts;

    double m_CalUt;  // used for the weight

    // flags for ignoring some branches if we don't care about them
    bool m_ignoreElectrons;
    bool m_ignoreMuons;
    bool m_ignoreRecoil;

    int m_DEBUG;

    ParamsMC* m_mcpar = 0;
    bool m_isMCWm, m_isMCWp, m_isMCZ;
    float m_xsec, m_xsecUp, m_xsecDn,
        m_feff;  // cross-section, filter effciciency;
    string m_proctype;
    string m_McGen;  // Sherpa or PowhegPythia
    double log_squash(double v,
                      double scale = 1.);  // needed for ONNX calibration
    double undo_log_squash(double v,
                           double scale = 1.);  // needed for ONNX calibration
};

#endif  // EVENTSELECTOR_H
