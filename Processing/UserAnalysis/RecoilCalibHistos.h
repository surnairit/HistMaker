
#ifndef RECOILCALIBHISTOS_H
#define RECOILCALIBHISTOS_H

#include "Common/include/MiniTreeMakerCommon.h"
#include "EventLoop/ConfigTool.h"
#include "EventLoop/TransientTree.h"
#include "TF1.h"
#include "TH3.h"
#include "TProfile2D.h"
#include "UserBase.h"
#include "Utils/ParamMC.h"

class RecoilCalibHistos : public UserBase {

   public:
    RecoilCalibHistos(MiniTreeMakerCommon* treeIn, TransientTree* treeOut,
                      ConfigTool* config);

    bool ExecuteBeforeSelection();
    bool ExecuteAfterSelection();
    bool ExecuteAfterSelectionFail();
    bool Initialize() override;
    bool Finalize();

   private:
    string m_recoilAlg;
    unsigned int whichCalib;  // 0 : no calib ; ijkl = set,resol,resp,phi
    std::string hrcalibfile, hrcalibfile_iter1, HR_calib_chan;
    int CalibActivatedInMainCode;
    int SherpaCalib;  // 0 : none ; 1 : wp ; 2: wm
    // Define your histos here
    int step;
    int m_eventCount;
    int m_eventCount_f;
    int m_sqrts = 5;

    ParamsMC* m_mcpar_rch;
    string m_McGen_rch;
    TH1F *h_mu, *h_Sumet, *h_ptvtrue, *h_ptv, *h_upar, *h_uperp, *h_upar_rec,
        *h_uperp_rec, *h_ut, *h_utphi, *h_met, *h_metphi;
    TH2F *h_uperp_pfo_vs_set, *h_upar_pfo_vs_set, *h_set_vs_ptvtrue,
        *h_set_vs_ptv, *h_bias_vs_ptvtrue, *h_bias_vs_ptv, *h_set_vs_ut;
    TH2F *h_bias_vs_set, *h_bias_scaled_vs_set;

    TH1F *h_ptvtrue_orig, *h_ptvtrue_w;

    TProfile *p_ux_phi, *p_uy_phi, *p_ux_set, *p_uy_set;
    TProfile* p_ptOverUpar_set;
    TProfile *p_ptOverUparCorr_set, *p_biasOverPt_pttruth;
    TProfile *p_DphiUtPt_pttruth, *p_CosDphiUtPt_pttruth,
        *p_UparOverPtCosDphi_pttruth;
    TProfile* p_utOverPt_pttruth;
    TH2F *h_ptOverUparCorr_set, *h_biasOverPt_pttruth;
    TH2F* h_utOverPt_pttruth;
    TH2F* h_utMinusPt_pttruth;
    TH2F* h_DphiUtPt_pttruth;
    TH2F* h_CosDphiUtPt_pttruth;
    TH2F* h_alphaUpar_set;
    TProfile2D *p_uperp_vs_set_vs_ptvtrue, *p_upar_vs_set_vs_ptvtrue,
        *p_uperp_vs_set_vs_ptv, *p_upar_vs_set_vs_ptv,
        *p_upar_vs_set_vs_ptv_highpt, *p_upar_vs_y_vs_ptv_highpt;
    // TH3 if you do not know how to handle TProfile2D like me...
    TH3F *respcorr_vs_set_vs_ptv, *resolcorr_vs_set_vs_ptv,
        *ut_vs_set_vs_ptvtrue;
    TH3F *respcorr_vs_set_vs_ptvtrue, *resolcorr_vs_set_vs_ptvtrue;
    TH3F *respcorr_vs_y_vs_ptv, *resolcorr_vs_y_vs_ptv;
    // recoil calibration : applied
    TFile* fSET;
    TH2F* hweight;
    std::vector<TH1F*> resol_corr_1d;  // alternative calibration files
    bool altresol;
    TF1 *uxcorr, *uycorr;
    TH2F *resp_corr, *resol_corr;
    TH2F* resol_corr_bias;
    TProfile2D *upar_set_pt_data, *upar_set_pt_data_sys;
    bool apply_resol = false;
    bool apply_resp = false;
    bool apply_set = false;
    bool apply_phi = false;
    bool apply_calib = false;  // useless
    std::string SYSVAR;        // recoilcalib_sysvar
    bool doZ2D = false;
    int pt1D = 0;     // 0 : no 1D-reweighting ; 1 : W+ ; 2 : W- ; 3: Z  -- muon
                      // channel. electron channel : +3
    int Sumet1D = 0;  // 0 : no 1D-reweighting ; 1 : W+ ; 2 : W- ; 3: Z  -- muon
                      // channel. electron channel : +3
    TH1F *hweight1D, *hweightSys;
    TH2F* hweight1DSumet;
    TH1D* hweight_smoothing;
    TH2F *h_ptvtrue_setue_orig, *h_ptvtrue_setue_orig_fid, *h_ptvtrue_setue_w;

    TFile* fHad_iter1;
    TH2F* resol_corr_iter1;
    TH2F* resol_corr_bias_iter1;
    TProfile2D* upar_set_pt_data_iter1;
    TH2F* resp_corr_iter1;

    bool isMC;
    bool doCalUpar, doCalPtUpar;
    TF1 *calpt_upar,
        *calpt_upar_MC;  // function to have u_par at a scale == 1s vs  pT

    TF1 *cal_upar, *cal_upar_MC,
        *cal_upar_iter;  // function to have u_par at a scale == 1s vs SET

    TH1D* hhh;  // histo for pTTruth vs pTll correction
    // Mykola's improvements
    // data
    // const double fitParamsmSET_Data[5] =  {-2.08409,
    // 0.000212971, 8.46089e-10, -3.16256e-13, 5.87866e-18}; const double
    // threshold = 33889.162; Sherpa
    const double fitParamsmSET_Data[4] = {1.07481, -2.93523e-05, 1.75021e-08,
                                          -6.61334e-13};
    const double threshold = 18991.1;
    TF1* f_mykola;
    bool doMykolaSETUE;

    // rapidity dependence
    std::vector<TH2F*> h_SumetUE_vs_pT_Yslice;
    std::vector<TH2F*> h_SumetUE_vs_pT_etaLslice;
};

#endif
