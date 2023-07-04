#ifndef CHANNELHISTOS_H
#define CHANNELHISTOS_H

#include "TH1.h"
#include "TH1D.h"
#include "THStack.h"
#include "TH2D.h"
#include "TROOT.h"
#include "TChain.h"
#include "TCanvas.h"
#include "TFile.h"
#include "TSystem.h"
#include "TLegend.h"
#include "TMatrixT.h"
#include "TLatex.h"
#include "TVectorT.h"
#include "TLine.h"


#include <iostream>

using namespace std; 


class ChannelHistos 
{
	public: 

	ChannelHistos(string channel, int sqrts, string histoName);
	ChannelHistos(string input_channel, int input_sqrts, string input_histoName, string overridePath, string prodpath);
	//~ChannelHistos();
	void printStuff(string tag = "");
	//TH1* getDataMCRapport();
	void makeNoSysPlots(string tag = "");
	void makeSysPlots(string tag = "");
	TH1* giveMCwithBGs(bool ifNormalise);
	TH1* giveData();
	TH1* giveDataMCratio(bool ifNormalise);
	void retrieveNomHistos();


	private: 
	string getMJHistoName(std::string hName);
	string getFileName(std::string channel, int sqrts);
	string getPathToSampleDir (string channel, int sqrts);
	string getShortName(string longName);

	void readMCSignal();
	void readData();
	void readMCBackgroundsNom();
	void readMCBackgroundVars();
	void readMJBackgroundVars();
	void calcAverageSETandSigma();
	void stackErrors(TString prodpath);
	void checkSysVars();
	bool checkDiff(TH1* nominal, TH1* variation, float threshold);

	void getLeptonCalibSystVars();
	void getScaleFactorSystVars();
	void readRecoilVars();
	TH1D* scaleXaxis(TH1D * hist0);
	void makeBackgroundVarCombination(); //all backgrounds grouped

	TH1D* GetQuadSum( TH1D* Nom_hist, vector<TH1*> Var_hist, bool doabs, bool dopercent);
	TH1* getAverageVar(TH1* upVar, TH1* downVar);
	double GetMean (TH1* histo);
	void WriteOutNom (TString prodpath = "Production/");
	void WriteOutBGVars (TString prodpath = "Production/");
	void WriteOutErBands (TString prodpath = "Production/");
	void getRecoilSystematics();



	TH2D* getStatCovariance(TH1D* histo, bool errorHist = 0);  // errorHist = 1 if the supplied hist contains bin errors
	TH2D* getSystCovariance(TH1D* histo); // this function works if the hist contains variation deltas
	TH2D* getSystCovariance(TH1D* histo1, TH1D* histo2 ); // this function works if you provide nominal and varied hist
	TH2D* getTotCovariance(std::vector<TH2D*>  covMatrixSet); 

	double getChi2(TH1D* histoData, TH1D* histoMC, TH2D* covMatrix );




	void getBkgPercentage ();
	
	string getMJFileName(std::string channel, int sqrts);
	THStack* makeBackgorundStack();
	void computeBackgroundSysError();

	void computeTotalError();


	void makePlot(bool logScale, bool normalise, TString prodpath  = "Production/");

	vector <string> getListofFiles(string input_file);
	vector <string> identifyBackgrounds();
	TH1 *  addHistos(vector<TH1*> histos, TString name);
	vector<TH1*> getSysVariations(TFile* f, string dirname, string hname, string suffix);

	string channel;
	int sqrts;
	string histoName;
	string pathToSampleDir;
	string mcFileName ;
	string multiJetFileName; 
	string multiJetHistoName; 
	string plot_suffix;
	string m_prodpath = "Production/";

	double m_chi2 = 0;
	int ndfs = 0;
	
	TH1* m_MCSignal;
	TH1* m_MCBackground_Nom;	//  contains multijet BG!
	TH1* m_MC_withBG;	
 
 	TH1* m_MJBackground_Nom;	 

 	vector <TH1*> m_err_vector;

 	TH1* m_total_error;	
 	TH1* m_total_syst_error;	

	TH1* m_Data;	 
	vector <string> m_bg_filenames; 
	vector <TH1*> m_backgrounds_nominal; // Nominal variations, does not contain multijet BG! 
	vector <TH1*> m_backgrounds_vars[5]; // Nom, XSec_up, XSec_dow, Lumi_up, Lumi_down does not contain multijet BG! 
	vector <TH1*> m_MJBkg_vars; // Nom, Up, Down 

	vector <TH1*> m_backgroundVars_Up; // bgSum[0] =  BG1_Nom + BG2_Nom - ... + BGN_Nom + MultiJetBG_Nom; //bgSum[1] =  BG1_XSecUp + BG2_Nom + ... + BGN_Nom + MultiJetBG_Up; 
	//bgSum[2] =  BG1_XSecUp + BG2_Nom + ... + BGN_Nom + MultiJetBG_Nom;
	
	vector <TH1*> m_backgroundVars_Down; // 

	vector <TH1*> m_SFVars_Up; // 
	vector <TH1*> m_SFVars_Down; // 

	vector <TH1*> m_LeptonCalibVars_Up; // 
	vector <TH1*> m_LeptonCalibVars_Down; // 

	vector <TH2D*> covMatrices;


	vector <TH1*> m_RecoilVars_Up; // 
	vector <TH1*> m_RecoilVars_Down; //
	//TH1* m_RecoilVars_SysBin1;
	TH1* m_err_RecoilAverage;
	TH1* m_err_SFAverage;
	TH1* m_err_CalibAverage;

    bool debug = 1;
    bool no_multijets = false; //used for some exotic observables for which we don't have the MJ background
    bool doNorm = 0;
};
#endif
