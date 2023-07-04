//	Modules to do MJ calculation scan with input hists
//	SR: signal regions, unique for each object
//	FR: fit regions, unique for each object, loosen SR
//	CR_tight: Control Region1,  SR with sets of isolation cuts, vector
//	CR_loose: Control Region2,  FR with sets of isolation cuts, vector
//	CR_loose: MJshape,         FR and CR_tight: MJ yeilding				SR: just for control plots, can be empty


#ifndef MULTIJETMODULES_H
#define MULTIJETMODULES_H

#include <TFile.h>
#include<TLatex.h>
#include "TLorentzVector.h"

#include <string>
#include <vector>

#include <RooRealVar.h>
#include<TFile.h>
#include<TH1.h>
#include<TFractionFitter.h>
#include<map>
#include<string>
#include<vector>
#include<TObjArray.h>
#include<TCanvas.h>
#include<iostream>
#include <fstream>
#include<TLine.h>
#include<THStack.h>
#include<TLegend.h>
#include<TStyle.h>
#include<TF1.h>
#include<TGraphErrors.h>
#include<RooDataHist.h>
#include<RooHistPdf.h>
#include<RooAddPdf.h>
class MJmodules { 
 public: 
  MJmodules();
  virtual ~MJmodules();

  virtual void  initialize();
  virtual void  execute();
  virtual void  finalize();
//	void InputScanVar(TString var, int bin1, int bin2);



	void InputData_FR(TH1F * hist);
	void InputMC_FR(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec);
	void InputIsolation_FR(float iso_down, float iso_up);

	void InputData_SR(TH1F * hist);
	void InputMC_SR(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec);

	void MultiInputData_CR_tight(TH1F * hist);
	void MultiInputMC_CR_tight(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec);
	void MultiInputData_CR_loose(TH1F * hist);
	void MultiInputMC_CR_loose(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec);
	void InputIsolationVec_CR(std::vector<float> iso_vec);

	void InputFitBinRange(int fitbin_down, int fitbin_up);
	void InputFitValueRange(float fitval_down, float fitval_up);

	void SetRooFit();
	void SetTFractionFit();
	void Process();
	void goFit();
	void goNormalization();
	void goUncertainty();
	void goScan();
	void goPlot();
	void goWriteOut();

	std::map<std::string, float> * doRooFit(TH1F * hdata, TH1F * hew, TH1F * hmj, float fitval_down, float fitval_up);
	std::map<std::string, float> * doTFractionFit(TH1F * hdata, TH1F * hew, TH1F * hmj, float fitval_down, float fitval_up);
	
	void MJ_extraction_CR_tight();
	void MJ_extraction_CR_loose();

	float DivideUnc_Calculator(float ctr1, float err1, float ctr2, float err2 );

	void InputIsoHist(TH1F * hist );

	void SetMCScale(float k = 1.0);						//Apply global MC Scale
	void SetLumiError(float e = 0.);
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

	float lumi_err = 0.05;
	float eff_err = 0.01;
	float global_MC_Scale = 1.0;
	std::string outpath = "./output" ;
	TString kineUnion = "pl", kineName = "test";
	bool isTFractionFit = true;
	bool isRooFit = false;

	TH1F * hist_data_FR, * hist_data_SR, *hist_ew_FR, *hist_ew_SR;
	std::map<std::string, TH1F *> hist_mcmap_FR;

  TH2F  *elreco_sf=NULL, *elreco_mceff=NULL, *elid_sf=NULL,*elid_mceff=NULL, *eliso_sf=NULL, *eliso_mceff=NULL,*eltrig_sf=NULL, *eltrig_mceff=NULL; //histo for truth sfs
  TH2F  *elreco_sfsys=NULL, *elid_sfsys=NULL, *eliso_sfsys=NULL, *eltrig_sfsys=NULL; //histo for truth sfs
  TH2F  *muiso_mceff = NULL, *muiso_sf = NULL, *mureco_mceff=NULL, *mureco_sf=NULL;   //histo for truth sfs
  TH2F  *mureco_sfsys=NULL, *muiso_sfsys=NULL, *mutrig_sfsys=NULL; //histo for truth sfs
  TH2F  *mutrig_sf=NULL, *mutrig_mceff=NULL;
	
	std::map<std::string, float> val_FR, val_Scan;
	std::vector<std::map<std::string, float> *> val_fit_vec;
	std::map<std::string, TH1F *>	hist_mcmap_SR;
	std::vector<TH1F *> hist_data_CR_tight_vec, hist_data_CR_loose_vec, hist_ew_CR_tight_vec, hist_ew_CR_loose_vec, hist_mj_CR_loose_vec, hist_mj_CR_tight_vec;
	std::vector<TH1F *> hist_mj_normalized_vec;
	std::vector<std::map<std::string, float> *> val_CR_vec;	
	std::vector<std::map<std::string, TH1F *> *> hist_mcmap_CR_tight_vec, hist_mcmap_CR_loose_vec;

	std::string iso_up_str = "iso_up", iso_down_str = "iso_down", fitbin_down_str = "fitbin_down", fitbin_up_str= "fitbin_up";	 
	std::string fitval_down_str = "fitval_down", fitval_up_str= "fitval_up", total_mj_str = "total_mj";
	std::string total_mj_CR_tight_str="total_mj_CR_tight", total_mj_CR_loose_str="total_mj_CR_loose", mj_normalized_str = "mj_normalized", mj_normalized_err_str= "mj_normalized_err";
	std::string mj_extrapolation_factor_str = "mj_extrapolation_factor", fit_mj_str = "fit_mj"; 
	std::string ew_frac_str = "ew_frac",  ew_err_str = "ew_err", mj_frac_str = "mj_frac", mj_frac_err_str = "mj_frac_err", total_data_FR_str = "total_data_FR", total_ew_FR_str = "total_ew_FR";
	std::string total_mj_FR_str = "total_mj_FR", fitrange_data_str = "fitrange_data", fitrange_mj_str = "fitrange_mj", fitrange_ew_str = "fitrange_ew", fit_mj_scale_str = "fit_mj_scale";
	std::string fit_mj_err_str = "fit_mj_err", fit_ew_scale_str = "fit_ew_scale", total_data_str = "total_data", total_ew_str = "total_ew";
	std::string mj_stat_err_CR_loose_str = "mj_stat_err_CR_loose", mj_eff_err_CR_loose_str= "mj_eff_err_CR_loose", mj_lumi_err_CR_loose_str = "mj_lumi_err_CR_loose", mj_stat_err_CR_tight_str = "mj_stat_err_CR_tight", mj_eff_err_CR_tight_str = "mj_eff_err_CR_tight", mj_lumi_err_CR_tight_str = "mj_lumi_err_CR_tight";
	std::string extrapolation_factor_stat_err_str = "extrapolation_factor_stat_err", extrapolation_factor_eff_err_str= "extrapolation_factor_eff_err", extrapolation_factor_lumi_err_str = "extrapolation_factor_lumi_err", extrapolation_factor_total_err_str = "extrapolation_factor_total_err";
	std::string mj_normalized_fit_err_str = "mj_normalized_fit_err", mj_normalized_stat_err_str = "mj_normalized_stat_err", mj_normalized_eff_err_str = "mj_normalized_eff_err", mj_normalized_lumi_err_str = "mj_normalized_lumi_err", mj_normalized_total_err_str = "mj_normalized_total_err";
	std::string p0_str = "p0", p0_err_str = "p0_err", p1_str = "p1", p1_err_str = "p1_err"; 
 private: 
	
}; 

#endif //> !MULTIJETMODULES_H
