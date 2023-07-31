#ifndef RECOILCALIBRATION_H
#define RECOILCALIBRATION_H

#include <TH2.h>
#include <TVector2.h>
#include <TF1.h>
#include <TProfile2D.h>
#include <TFile.h>

#include "TLorentzVector.h"

#include <string>
#include <vector>
//#include <pair>
#include <map>

#include <onnx/include/onnxruntime_cxx_api.h>
//#include <toto.h>


/*
   //
   //
   //	This function is meant to apply the calibration to the recoil for W and Z events
   //	- getSETWeight gets the weight for SumET reweighting
   //	- getCalibratedRecoil modifies the input recoil 4-vector by applying the in-situ : ux, uy, resolution, response
      corrections
   //	- no weight for W+/W- should be applied at the moment, just the in-situ . For the Z the weight can/should be
      applied
   //	- !!!!ONLY SET-uT (= SumETUE) should be used here !!! NOT SET
   //	- !!!! use MeV input values, no GeV here !!!
   //
   //
   //	Uncertainties :
   //	  -Only resolution uncertainties are available for now. Response (and SET) will come later
   //	  -STAT0 and STAT1 are to be used when having 2D histograms (these correspond to the parameters of the smooth
      [0] + srqt([1]*SET) functions), STAT is for 1D only
   //	  -a function getBinResolution is there to return the bin number to keep track of which SET/pT bin you fall into
      (useful for statistical = uncorrelated components)
   //	  -a function getNbinsResolution allows to reserve the right number of histograms /!\ it corresponds to nPT bins
      for 2D histogram resolution correction
 */

class RecoilCalibration {
public:
  enum SysVar {
    NOMINAL,
    RESOLUTION_STAT0_UP, RESOLUTION_STAT0_DOWN, RESOLUTION_STAT1_UP, RESOLUTION_STAT1_DOWN, RESOLUTION_SYS_UP,
    RESOLUTION_SYS_DOWN, RESOLUTION_EXTSYS_UP, RESOLUTION_EXTSYS_DOWN,
    RESPONSE_STAT0_UP, RESPONSE_STAT0_DOWN, RESPONSE_STAT1_UP, RESPONSE_STAT1_DOWN, RESPONSE_SYS_UP, RESPONSE_SYS_DOWN,
    RESPONSE_EXTSYS_UP, RESPONSE_EXTSYS_DOWN,
    SET_SYS, SET_STAT_UP, SET_STAT_DOWN, HADRONISATION,
    Unknown
  };

  static SysVar toEnum(std::string mode);
  static std::string toString(RecoilCalibration::SysVar var);

  RecoilCalibration();
  virtual ~RecoilCalibration();

  virtual void initialize(TString calibFile, TString chan, bool altSET = false, TString abFile = "",
                          bool doAfterBurneri = false, TString highpTfile = "", bool debug = false);
  virtual void getCalibratedRecoil(TLorentzVector trueboson, double sumet, TLorentzVector& u,
                                   RecoilCalibration::SysVar var = RecoilCalibration::NOMINAL);
  virtual void getSETWeight(double UtCalib, double truebosonPt, double sumet, float& weight,
                            RecoilCalibration::SysVar var = RecoilCalibration::NOMINAL, bool do1D = true, int np = -1); // last
                                                                                                                        // bool
                                                                                                                        // is
                                                                                                                        // to
                                                                                                                        // switch
                                                                                                                        // on/off
                                                                                                                        // the
                                                                                                                        // additional
                                                                                                                        // 1D
                                                                                                                        // pT-reweighting
  virtual void getUtCorrWeight(double UtCalib, float& weight);
  virtual void getBinResolution(TLorentzVector trueboson, double sumet, int& bin);
  virtual void getBinResponse(TLorentzVector trueboson, double sumet, int& bin);
  virtual void getNbinsResolution(int& nbins);
  virtual void getNbinsResponse(int& nbins);
  virtual void getUparWeight(TLorentzVector u, TLorentzVector trueboson, double sumet, float& weight,
                             RecoilCalibration::SysVar var = RecoilCalibration::NOMINAL);
  virtual void getUperpWeight(TLorentzVector u, TLorentzVector trueboson, double sumet, float& weight,
                              RecoilCalibration::SysVar var = RecoilCalibration::NOMINAL);
  virtual void finalize();

  virtual void getBinSumetSysStat(TLorentzVector trueboson, double sumet, std::vector< int>& bin);
private:
  TString m_chan;
  bool m_DEBUG;
  bool m_altSET = true;
  bool m_doAfterBurner;
  void applySumetReweighting(double ut_calib, double ptv, double sumet, float& weight, RecoilCalibration::SysVar var,
                             bool do1D = true, int np = -1); // last bool is to switch on/off the additional 1D
                                                             // pT-reweighting
  void applyUX(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var);
  void applyUY(double sumet, TLorentzVector& u, RecoilCalibration::SysVar var);
  void applyResponseAndResolCorr(TLorentzVector trueboson, double sumet, TLorentzVector& u,
                                 RecoilCalibration::SysVar var);
  void applyResponseAndResolCorr1D(TLorentzVector trueboson, double sumet, TLorentzVector& u,
                                   RecoilCalibration::SysVar var);
  void apply_ptTruth_corr(double ut_calib, float& weight);
  void applyResponseAndResolRapidity(TLorentzVector trueboson, TLorentzVector& u, RecoilCalibration::SysVar var);
  void applyTailAfterburner(TLorentzVector trueboson, TLorentzVector& u);

  void getbinc(float valx, float valy, TH2* h, float& c);
  double GeV = 1000.;
  TFile* calibfile;
  TFile* calibfile_alt;
  TFile* f_afterBurner;

  TProfile* hux, * huy;
  TH2F* h, * hsys, * hNo1D, * hSetUt, * hSetUt_highUt;
  std::vector< TH2F* > hSetUt_highUt_uncUp, hSetUt_highUt_uncDn; //histo for SET reweighting and related systematic
  TH2D* h2_resol, * h2_resol_stat0_up, * h2_resol_stat0_down, * h2_resol_stat1_up, * h2_resol_stat1_down,
      * h2_resol_sys, * h2_resol_binned; //histo for resolution correction
  TH2D* h2_resol_bias, * h2_resol_bias_stat0_up, * h2_resol_bias_stat0_down, * h2_resol_bias_stat1_up,
      * h2_resol_bias_stat1_down; //histo for resolution correction
  TF1* fux, * fuy; //uX, uY corrections
  TF1* fpar, * fper; //afterburner functions
  int kpar0, kper0;
  TH2D* HCorPer, * HCorPar;

  TF1* f_extSysResolBias, * f_extSysResol, * f_extSysResp; //extrapolation systematic
  TH2D* h2_resp;
  TProfile2D* p2_resp, * p2_upar_data, * p2_upar_data_sys, * p2_upar_data_stat0_up, * p2_upar_data_stat0_down,
            * p2_upar_data_stat1_up, * p2_upar_data_stat1_down; //histo for response correction
  float m_pi;
  bool altresol = false;
  std::vector<TH1F*> resol_corr_1d, resol_var_1d; //alternative calibration files
  int binSize; //SET bin size is 20 (10)  GeV for 1 d hisros at 13 (5) TeV
  //TH1D for additional correction (pT_ll vs pT_truth)
  TH1D* hCorrUt, * hSmooth;



  //histograms
  //for sys weight method
  TH2D* h2_resol_data;
  TH2D* h2_resol_data_var0up, * h2_resol_data_var0down, * h2_resol_data_var1up, * h2_resol_data_var1down;
  TH2D* h2_bias_data;

  //Sherpa calibration
  TH2F* hSherpa;
  TF1* fuxSherpa, * fuySherpa;
  TProfile2D* p2_upar_dataSherpa;
  TH2D* h2_resol_biasSherpa, * h2_resolSherpa, * h2_respSherpa;


  //alternative SET reweighting
  TH1F* h_pt_1d;
  void getbinc(float valx, TH1* h, float& c, bool freeze = true);

  //Rapidity dependent residual term
  TH2D* h_bias_corr_vs_y, * h_resol_corr_vs_y, * h_upar_corr_vs_y;

  //Systematice unc on SET (stat term)

  std::map< int, std::vector< int > > sysBinMap;
};






#endif //> !RECOILCALIBRATION_H
