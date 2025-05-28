//	Modules to do MJ calculation scan with input hists
//	SR: signal regions, unique for each object
//	FR: fit regions, unique for each object, loosen SR
//	CR_tight: Control Region1,  SR with sets of isolation cuts, vector
//	CR_loose: Control Region2,  FR with sets of isolation cuts, vector
//	CR_loose: MJshape,         FR and CR_tight: MJ yeilding
// SR: just for control plots, can be empty

#ifndef MULTIJETMODULES_H
#define MULTIJETMODULES_H

#include <RooAddPdf.h>
#include <RooConstVar.h>
#include <RooDataHist.h>
#include <RooFitResult.h>
#include <RooGaussian.h>
#include <RooHistPdf.h>
#include <RooPlot.h>
#include <RooRealSumFunc.h>
#include <RooRealSumPdf.h>
#include <RooRealVar.h>
#include <TArrow.h>
#include <TCanvas.h>
#include <TF1.h>
#include <TFile.h>
#include <TFitResult.h>
#include <TFractionFitter.h>
#include <TGraphErrors.h>
#include <TH1.h>
#include <THStack.h>
#include <TLatex.h>
#include <TLegend.h>
#include <TLine.h>
#include <TObjArray.h>
#include <TStyle.h>

#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "TGraphPainter.h"
#include "TLorentzVector.h"
#include "TMultiGraph.h"

class MJmodules {
   public:
    MJmodules();
    virtual ~MJmodules();

    virtual void initialize();
    virtual void execute();
    virtual void finalize();
    //	void InputScanVar(TString var, int bin1, int bin2);

    void InputData_FR(TH1D *hist);
    void InputMC_FR(std::vector<TH1D *> hist_vec,
                    std::vector<std::string> name_vec);
    void InputIsolation_FR(float iso_down, float iso_up);

    void InputData_SR(TH1D *hist);
    void InputMC_SR(std::vector<TH1D *> hist_vec,
                    std::vector<std::string> name_vec);

    void MultiInputData_CR_tight(TH1D *hist);
    void MultiInputMC_CR_tight(std::vector<TH1D *> hist_vec,
                               std::vector<std::string> name_vec);
    void MultiInputData_CR_loose(TH1D *hist);
    void MultiInputMC_CR_loose(std::vector<TH1D *> hist_vec,
                               std::vector<std::string> name_vec);
    void InputIsolationVec_CR(std::vector<float> iso_vec,
                              std::vector<float> center_vec);

    void InputFitBinRange(int fitbin_down, int fitbin_up);
    void InputFitValueRange(float fitval_down, float fitval_up);

    void SetRooFit();
    void SetTFractionFit();
    void Process(TString Tvar, TString TSqrtS, TString Tch);
    void goFit();
    void goNormalization();
    void goUncertainty();
    void goScan();
    void goPlot(TString Tvar, TString TSqrtS, TString Tch);
    void goWriteOut();
    void ObtainMJ(double Nmj, double err_Extrap, double err_Slice,
                  std::string outpath,
                  std::map<std::string, std::vector<TH1D *>> hist_mc_antiiso,
                  std::map<std::string, std::vector<TH1D *>>
                      hist_data_antiiso);  //, bool doSmooth);
    void ObtainMJ_Wmass(
        std::map<std::string, float> Nmj, std::vector<float> err_Extrap,
        std::vector<float> err_Stat, std::string outpath,
        std::map<std::string, std::vector<TH1D *>> hist_mc_antiiso,
        std::map<std::string, std::vector<TH1D *>>
            hist_data_antiiso);  //, bool doSmooth);
    // void SmoothHist(TH1D * hist);
    TH1D *SmoothHist(TH1D *hist, std::vector<TH1D *> hist_ParVar,
                     double input_yield);
    void CleanNegative(TH1D *hist);
    void ConvertHistogramMeVtoGeV(TH1D *&h_mev);

    void fitLinear(std::string pt, int nbin, std::vector<std::string> var,
                   std::vector<Double_t *> *x, std::vector<Double_t *> *y,
                   std::vector<Double_t *> *e);
    void fitLinearND(std::string pt, int n,
                     std::map<std::string, std::vector<Double_t *>> *x,
                     std::map<std::string, std::vector<Double_t *>> *y,
                     std::map<std::string, std::vector<Double_t *>> *e);
    void fitLinearNew(std::string pt, int nbin, std::vector<std::string> var,
                      std::vector<Double_t *> *x, std::vector<Double_t *> *y,
                      std::vector<Double_t *> *e);

    std::map<std::string, float> *doRooFit(TH1D *hdata, TH1D *hew, TH1D *hmj,
                                           float fitval_down, float fitval_up);
    std::map<std::string, float> *doTFractionFit(TH1D *hdata, TH1D *hew,
                                                 TH1D *hmj, float fitval_down,
                                                 float fitval_up);

    void MJ_extraction_CR_tight();
    void MJ_extraction_CR_loose();

    float DivideUnc_Calculator(float ctr1, float err1, float ctr2, float err2);
    double ApproMCStatErr(TH1D *h_input);

    void InputIsoHist(TH1D *hist);

    void SetMCScale(float k = 1.0);  // Apply global MC Scale
    void SetLumiError(float e = 0.);
    void SetMCEffError(float e = 0.);
    void SetMCXsError(float e = 0.);
    void SetStatOff();
    /*
    void scan
    void plot
    void output
    float Stat
    float Syst
    float Lumi
    float total	//not equal stat(+)Syst

    */
    std::vector<TFile *> sffiles;

    TString Var_name = "var";
    void InputVarName(std::string s) { Var_name = s; };

    double extrap_target = 0.025;  // set extrapolation larget, baseline = 0.025

    float lumi_err = 0.02;
    float eff_err = 0.01;
    float Xs_err = 0.05;
    float stat_on =
        true;  // calculate statistical uncertainty (for a rough break down)
    float global_MC_Scale = 1.0;
    std::string outpath = "./output";
    TString kineUnion = "pl", kineName = "test";
    bool isTFractionFit = true;
    bool isRooFit = false;

    TH1D *hist_data_FR, *hist_data_SR, *hist_ew_FR, *hist_ew_SR;
    std::map<std::string, TH1D *> hist_mcmap_FR;

    std::vector<double>
        vec_loose_IsoCenter;  // get the center of isolation in CR1+FR
    std::vector<double>
        vec_tight_IsoCenter;  // get the center of isolation in CR2+SR
    std::vector<double> vec_dataloose_finebin;
    std::vector<double> vec_datatight_finebin;
    std::vector<double> vec_MCloose_finebin;
    std::vector<double> vec_MCtight_finebin;  // 10 bins

    std::map<std::string, float> val_FR, val_Scan;
    std::vector<std::map<std::string, float> *> val_fit_vec;
    std::map<std::string, TH1D *> hist_mcmap_SR;
    std::vector<TH1D *> hist_data_CR_tight_vec, hist_data_CR_loose_vec,
        hist_ew_CR_tight_vec, hist_ew_CR_loose_vec, hist_mj_CR_loose_vec,
        hist_mj_CR_tight_vec;
    std::vector<TH1D *> hist_mj_normalized_vec;
    std::vector<std::map<std::string, float> *> val_CR_vec;
    std::vector<std::map<std::string, TH1D *> *> hist_mcmap_CR_tight_vec,
        hist_mcmap_CR_loose_vec;

    std::string iso_up_str = "iso_up", iso_down_str = "iso_down",
                iso_mid_str = "iso_mean", fitbin_down_str = "fitbin_down",
                fitbin_up_str = "fitbin_up";
    std::string fitval_down_str = "fitval_down", fitval_up_str = "fitval_up",
                total_mj_str = "total_mj";
    std::string total_mj_CR_tight_str = "total_mj_CR_tight",
                total_mj_CR_loose_str = "total_mj_CR_loose",
                mj_normalized_str = "mj_normalized",
                mj_normalized_err_str = "mj_normalized_err";
    std::string mj_extrapolation_factor_str = "mj_extrapolation_factor",
                fit_mj_str = "fit_mj";
    std::string ew_frac_str = "ew_frac", ew_err_str = "ew_err",
                mj_frac_chi2_str = "mj_frac_chi", mj_frac_str = "mj_frac",
                mj_frac_err_str = "mj_frac_err",
                total_data_FR_str = "total_data_FR",
                total_ew_FR_str = "total_ew_FR";
    std::string debug_mj_FR_str = "debug_mj_FR",
                debug_ew_free = "debug_ew_free",
                debug_mj_free = "debug_mj_free";
    std::string total_mj_FR_str = "total_mj_FR",
                fitrange_data_str = "fitrange_data",
                fitrange_mj_str = "fitrange_mj",
                fitrange_ew_str = "fitrange_ew",
                fit_mj_scale_str = "fit_mj_scale";
    std::string fit_mj_err_str = "fit_mj_err",
                fit_ew_scale_str = "fit_ew_scale",
                total_data_str = "total_data", total_ew_str = "total_ew";
    std::string mj_stat_err_CR_loose_str = "mj_stat_err_CR_loose",
                mj_eff_err_CR_loose_str = "mj_eff_err_CR_loose",
                mj_lumi_err_CR_loose_str = "mj_lumi_err_CR_loose",
                mj_stat_err_CR_tight_str = "mj_stat_err_CR_tight",
                mj_eff_err_CR_tight_str = "mj_eff_err_CR_tight",
                mj_lumi_err_CR_tight_str = "mj_lumi_err_CR_tight",
                mj_Xs_err_CR_tight_str = "mj_Xs_err_CR_tight";
    std::string extrapolation_factor_stat_err_str =
                    "extrapolation_factor_stat_err",
                extrapolation_factor_eff_err_str =
                    "extrapolation_factor_eff_err",
                extrapolation_factor_lumi_err_str =
                    "extrapolation_factor_lumi_err",
                extrapolation_factor_total_err_str =
                    "extrapolation_factor_total_err",
                extrapolation_factor_Xs_err_str = "extrapolation_factor_Xs_err";
    std::string mj_normalized_fit_err_str = "mj_normalized_fit_err",
                mj_normalized_stat_err_str = "mj_normalized_stat_err",
                mj_normalized_eff_err_str = "mj_normalized_eff_err",
                mj_normalized_lumi_err_str = "mj_normalized_lumi_err",
                mj_normalized_total_err_str = "mj_normalized_total_err",
                mj_normalized_Xs_err_str = "mj_normalized_Xs_err";
    std::string p0_str = "p0", p0_err_str = "p0_err", p1_str = "p1",
                p1_err_str = "p1_err";

   private:
};

#endif  //> !MULTIJETMODULES_H
