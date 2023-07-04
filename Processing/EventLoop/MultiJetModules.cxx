#ifndef MULTIJETMODULES_CXX
#define MULTIJETMODULES_CXX

#include"MultiJetModules.h"

MJmodules::MJmodules()
{
 }
MJmodules::~MJmodules() {}


//double ErrEffi(float cr1_data, float cr1_ew, float cr2_data, float cr2_ew);
//double Err_Div(double cen1, double err1, double cen2, double err2){
//    return  sqrt(pow(err1/cen1,2) + pow(err2/cen2,2));
//    }

void  MJmodules::initialize() {

}

void  MJmodules::execute() {

}
void  MJmodules::finalize() {

}

void MJmodules::SetMCScale(float k){
	global_MC_Scale = k;
}

void MJmodules::SetLumiError(float e){
	lumi_err = e;
}

// FR inputs

void MJmodules::InputData_FR(TH1F * hist){
	hist_data_FR = hist;
	return;
}


void MJmodules::InputMC_FR(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec){
	hist_mcmap_FR.clear();

	if(hist_vec.size() == 0  || hist_vec.size() != name_vec.size()) {
		std::cout << "WARNNING ::   FR MC hist and name mis-matching !!" << std::endl;
		return;
		}

	TH1F * _tempew = (TH1F *) (hist_vec.at(0))->Clone("hist_ew_FR");
	_tempew->Reset();
	for(unsigned int i = 0; i < hist_vec.size(); i ++){
		hist_mcmap_FR[name_vec.at(i)] = hist_vec.at(i);	
		_tempew->Add(hist_mcmap_FR[name_vec.at(i)]);
		}

	hist_ew_FR = _tempew;
	return;
}

void MJmodules::InputIsolation_FR(float iso_down, float iso_up){
	if(iso_down < iso_up){
  	val_FR[iso_down_str] = iso_down;
  	val_FR[iso_up_str] = iso_up;
		}
	else{																//case misinput
  	val_FR[iso_down_str] = iso_up;
  	val_FR[iso_up_str] = iso_down;
		}
		
  return;
}

//SR inputs
//
void MJmodules::InputData_SR(TH1F * hist){
  hist_data_SR = hist;
  return;
}

void MJmodules::InputMC_SR(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec){
  hist_mcmap_SR.clear();
  if(hist_vec.size() != name_vec.size()) 
    std::cout << "WARNNING ::   SR MC hist and name mis-matching !!" << std::endl;
	TH1F * _tempew = (TH1F *) (hist_vec.at(0))->Clone("hist_ew_FR");
	_tempew->Reset();
  for(unsigned int i = 0; i < hist_vec.size(); i ++){
    hist_mcmap_SR[name_vec.at(i)] = hist_vec.at(i);
		_tempew->Add(hist_mcmap_FR[name_vec.at(i)]);
		}
	hist_ew_SR = _tempew;
  return;
}

//CR  inputs
//
void MJmodules::MultiInputData_CR_tight(TH1F * hist){
  hist_data_CR_tight_vec.push_back(hist);
  return;
}

void MJmodules::MultiInputMC_CR_tight(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec){
	std::map<std::string, TH1F *> * _tempmap = new std::map<std::string, TH1F *> ();
  if(hist_vec.size() != name_vec.size())
    std::cout << "WARNNING ::   CR_tight MC hist and name mis-matching !!" << std::endl;
	TH1F * _tempew = (TH1F *) (hist_vec.at(0))->Clone(Form("hist_ew_CR_tight_%d",(int)hist_ew_CR_tight_vec.size()));
	_tempew->Reset();
  for(unsigned int i = 0; i < hist_vec.size(); i ++){
    (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
		_tempew->Add(hist_vec.at(i));
		}
	hist_mcmap_CR_tight_vec.push_back(_tempmap);
	hist_ew_CR_tight_vec.push_back(_tempew);
  return;
}

void MJmodules::MultiInputData_CR_loose(TH1F * hist){
  hist_data_CR_loose_vec.push_back(hist);
  return;
}

void MJmodules::MultiInputMC_CR_loose(std::vector<TH1F *> hist_vec, std::vector<std::string> name_vec){
  std::map<std::string, TH1F *> * _tempmap = new std::map<std::string, TH1F *> ();
  if(hist_vec.size() != name_vec.size())
    std::cout << "WARNNING ::   CR_loose MC hist and name mis-matching !!" << std::endl;
	TH1F * _tempew = (TH1F *) (hist_vec.at(0))->Clone(Form("hist_ew_CR_loose_%d",(int)hist_ew_CR_loose_vec.size()));
	_tempew->Reset();
  for(unsigned int i = 0; i < hist_vec.size(); i ++){
    (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
		_tempew->Add(hist_vec.at(i));
		}
  hist_mcmap_CR_loose_vec.push_back(_tempmap);
	hist_ew_CR_loose_vec.push_back(_tempew);
  return;
}


void MJmodules::InputIsolationVec_CR(std::vector<float> iso_vec){
	if(val_CR_vec.size() < (iso_vec.size()-1) ){					//check whether CR value map initialized
		for(unsigned int i = val_CR_vec.size(); i < (iso_vec.size()-1) ; i++){
			std::map<std::string, float> * _tempmap = new std::map<std::string, float>();	
			val_CR_vec.push_back(_tempmap);
			}
		}
	for(unsigned int i = 0; i < (iso_vec.size()-1); i++){
  	(*(val_CR_vec.at(i)))[iso_down_str] = iso_vec.at(i);
  	(*(val_CR_vec.at(i)))[iso_up_str] = iso_vec.at(i+1);
		}
  return;
}


void MJmodules::InputFitBinRange(int fitbin_down, int fitbin_up){
  val_FR[fitbin_down_str] = fitbin_down;
  val_FR[fitbin_up_str] = fitbin_up;

	if(hist_data_FR) {
		val_FR[fitval_down_str] = hist_data_FR->GetBinLowEdge(fitbin_down);
		val_FR[fitval_up_str] = hist_data_FR->GetBinLowEdge(fitbin_up) + hist_data_SR->GetBinWidth(fitbin_up);
		}
  return;
}


void MJmodules::InputFitValueRange(float fitval_down, float fitval_up){		//axis value, same unit as input hist
  val_FR[fitval_down_str] = fitval_down;
  val_FR[fitval_up_str] = fitval_up;
	if(hist_data_FR) {
		val_FR[fitbin_down_str] = hist_data_FR->FindBin(fitval_down);
		val_FR[fitbin_up_str] = hist_data_FR->FindBin(fitval_up) -1;
		}
  return;
}

void MJmodules::SetRooFit(){
	isTFractionFit = false;
	isRooFit = true;
	return;
}

void MJmodules::SetTFractionFit(){
	isTFractionFit = true;
	isRooFit = false;
	return;
}

void MJmodules::Process(){
	SetRooFit();
//Get MJ in CRs from MJ fit (data - EW)
//
	MJ_extraction_CR_tight();
	MJ_extraction_CR_loose();

//Do Fit
	goFit();		// do the fit in all CRs and store result in val_fit_vec	

	goNormalization();	//normalize the MJ in FR to SR

	goUncertainty();	//Uncertainties

	goScan();
	goPlot();
	goWriteOut();

}


void MJmodules::goFit(){		//do the fit in all CRs and store result in val_fit_vec
	
	for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){
		std::map<std::string, float> * _tempfit;
		if(isRooFit) _tempfit = doRooFit(hist_data_FR, hist_ew_FR,hist_mj_CR_loose_vec.at(i) , val_FR[fitval_down_str],val_FR[fitval_up_str]);
		if(isTFractionFit) _tempfit = doTFractionFit(hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i), val_FR[fitval_down_str],val_FR[fitval_up_str]);
		val_fit_vec.push_back(_tempfit);
		}
	return;
}


void MJmodules::goNormalization(){		//do the normalizat(i)on
	for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){
		std::map<std::string, float> * _fitmap = val_fit_vec.at(i);
		(*_fitmap)[total_mj_CR_tight_str] = (hist_mj_CR_tight_vec.at(i))->Integral();
		(*_fitmap)[total_mj_CR_loose_str] = (hist_mj_CR_loose_vec.at(i))->Integral();
		(*_fitmap)[mj_extrapolation_factor_str]	= (*_fitmap)[total_mj_CR_tight_str] / (*_fitmap)[total_mj_CR_loose_str];
		(*_fitmap)[mj_normalized_str] = (*_fitmap)[mj_extrapolation_factor_str] * (*_fitmap)[fit_mj_str];

		TH1F * _normalMJ =(TH1F *) (hist_mj_CR_tight_vec.at(i))->Clone(Form("normalized_MJ_%d",i));
		_normalMJ->Scale((*_fitmap)[mj_normalized_str]/(*_fitmap)[total_mj_CR_tight_str]); 
		hist_mj_normalized_vec.push_back(_normalMJ);
		}
	return;
}


void MJmodules::goUncertainty(){		//do the uncertainty calculation
	
	//Uncertainty includes:  
	//	 CR_tight and CR_loose stat and MC eff, lumi, HR
	//	 Fit fraction error
	//	 Scan Uncertainty in the end

	for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){
		std::map<std::string, float> * _fitmap = val_fit_vec.at(i);

		float total_data_CR_loose = (hist_data_CR_loose_vec.at(i))->Integral();
		float total_ew_CR_loose = (hist_ew_CR_loose_vec.at(i))->Integral();
		float total_mj_CR_loose = (hist_mj_CR_loose_vec.at(i))->Integral();
		float total_data_CR_tight = (hist_data_CR_tight_vec.at(i))->Integral();
		float total_ew_CR_tight = (hist_ew_CR_tight_vec.at(i))->Integral();
		float total_mj_CR_tight = (hist_mj_CR_tight_vec.at(i))->Integral();

		float data_stat_err_CR_loose = sqrt( total_data_CR_loose );
		float ew_stat_err_CR_loose = sqrt( total_ew_CR_loose );		//first approch, not correct, to be updated!
		float mj_stat_err_CR_loose = sqrt( total_data_CR_loose + total_ew_CR_loose );
		float mj_lumi_err_CR_loose = total_ew_CR_loose* lumi_err;
		float mj_eff_err_CR_loose = total_ew_CR_loose * eff_err;		// I would suggest eff_err to calculate outside this tool?

		float data_stat_err_CR_tight = sqrt( total_data_CR_tight );
		float ew_stat_err_CR_tight = sqrt( total_ew_CR_tight );		//first approch, not correct, to be updated!
		float mj_stat_err_CR_tight = sqrt( total_data_CR_tight + total_ew_CR_tight );
		float mj_lumi_err_CR_tight = total_ew_CR_tight * lumi_err;
		float mj_eff_err_CR_tight = total_ew_CR_tight * eff_err;

		float extrapolation_factor = total_mj_CR_tight / total_mj_CR_loose;	 
		float extrapolation_factor_stat_err =  DivideUnc_Calculator( total_mj_CR_tight, mj_stat_err_CR_tight,    total_mj_CR_loose, mj_stat_err_CR_loose  )	;
		float extrapolation_factor_eff_err =  DivideUnc_Calculator( total_mj_CR_tight, mj_eff_err_CR_tight,    total_mj_CR_loose, mj_eff_err_CR_loose  )	;
		float extrapolation_factor_lumi_err =  DivideUnc_Calculator( total_mj_CR_tight, mj_lumi_err_CR_tight,    total_mj_CR_loose, mj_lumi_err_CR_loose  )	;
		float extrapolation_factor_total_err	 = sqrt(  pow(extrapolation_factor_stat_err, 2) + pow(extrapolation_factor_eff_err, 2)+  pow(extrapolation_factor_lumi_err, 2) );

		float fit_mj = (*_fitmap)[fit_mj_str];  	//MJ numbers after fit but before normalization
		float mj_normalized = extrapolation_factor * fit_mj;
		float mj_normalized_fit_err = mj_normalized * (*_fitmap)[mj_frac_err_str]/(*_fitmap)[mj_frac_str];
		float mj_normalized_stat_err = fit_mj * extrapolation_factor_stat_err;
		float mj_normalized_eff_err = fit_mj * extrapolation_factor_eff_err;
		float mj_normalized_lumi_err = fit_mj * extrapolation_factor_lumi_err;
		float mj_normalized_total_err = sqrt( pow(mj_normalized_fit_err, 2) + pow(fit_mj * extrapolation_factor_total_err,2) );
		
		
		(*_fitmap)[mj_stat_err_CR_loose_str] = mj_stat_err_CR_loose;
		(*_fitmap)[mj_eff_err_CR_loose_str] = mj_eff_err_CR_loose;
		(*_fitmap)[mj_lumi_err_CR_loose_str] = mj_lumi_err_CR_loose;
		(*_fitmap)[mj_stat_err_CR_tight_str] = mj_stat_err_CR_tight;
		(*_fitmap)[mj_eff_err_CR_tight_str] = mj_eff_err_CR_tight;
		(*_fitmap)[mj_lumi_err_CR_tight_str] = mj_lumi_err_CR_tight;
		(*_fitmap)[extrapolation_factor_stat_err_str] = extrapolation_factor_stat_err;
		(*_fitmap)[extrapolation_factor_eff_err_str] = extrapolation_factor_eff_err;
		(*_fitmap)[extrapolation_factor_lumi_err_str] = extrapolation_factor_lumi_err;
		(*_fitmap)[extrapolation_factor_total_err_str] = extrapolation_factor_total_err;
		(*_fitmap)[mj_normalized_fit_err_str] = mj_normalized_fit_err;
		(*_fitmap)[mj_normalized_stat_err_str] = mj_normalized_stat_err;
		(*_fitmap)[mj_normalized_eff_err_str] = mj_normalized_eff_err;
		(*_fitmap)[mj_normalized_lumi_err_str] = mj_normalized_lumi_err;
		(*_fitmap)[mj_normalized_total_err_str] = mj_normalized_total_err;
	
		}
	return;
}


float MJmodules::DivideUnc_Calculator(float ctr1, float err1, float ctr2, float err2 ){
	return fabs(ctr1/ctr2*sqrt(pow(err1/ctr1,2) + pow(err2/ctr2,2)));	
	}

void MJmodules::goScan(){		//do the Scan

	int n = val_fit_vec.size();
	Float_t *_x = new Float_t[n];
	Float_t *_y = new Float_t[n];
	Float_t *_e = new Float_t[n];
	for(unsigned int i = 0; i < n; i++){
		_x[i] = ((*(val_CR_vec.at(i)))[iso_down_str] + (*(val_CR_vec.at(i)))[iso_up_str])/2.;
		_y[i] = (*(val_fit_vec.at(i)))[mj_normalized_str];
		_e[i] = (*(val_fit_vec.at(i)))[mj_normalized_total_err_str];		//can be switched to stat/lumi/fit/eff, or do multi scan?
		}    

	TGraphErrors * _p = new TGraphErrors(n, _x, _y, 0, _e);
 	TF1 *_fl = new TF1("FitFunction", "x ++ 1", 0, 1.);
    _p->Fit(_fl);
//    _p->SetMarkerStyle(4);
//    _p->SetMarkerColor(Color[i])  ;
    _fl = _p->GetFunction("FitFunction");
//    _fl->SetLineColor(Color[i]);
//    _fl->SetLineWidth(1);
//    _fl->SetRange(0.,1.);
//    p->push_back(_p);
//    fl->push_back(_fl);
//    mg->Add(_p);
//    oftxt<<var[i]<< "_p0: "<< _fl->GetParameter(0) << "  +/- " << _fl->GetParError(0)<<std::endl;
//    oftxt<<var[i]<< "_p1: "<< _fl->GetParameter(1) << "  +/- " << _fl->GetParError(1)<<std::endl;
//    oftxt<<std::endl;
	
//plot part: 
//
	TCanvas *SCan = new TCanvas("SCan",      "Fitting TGraphErrors with linear functions");
	SCan->SetGrid();
	_p->Draw("");
	SCan->SaveAs((outpath+"/Scan.pdf").c_str());

	val_Scan[p0_str] =  _fl->GetParameter(0) ;
	val_Scan[p0_err_str] =  _fl->GetParError(0) ;
	val_Scan[p1_str] =  _fl->GetParameter(1) ;
	val_Scan[p1_err_str] =  _fl->GetParError(1) ;
}

void MJmodules::goPlot(){   // draw some plot
	
	system(("mkdir -p "+outpath).c_str());
	//FitRegion : data, MC and QCD Control plot and rat(i)o

  for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){
		std::string _tempdir = outpath+"/"+Form("%1.2f_%1.2f",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
		system(("mkdir -p "+_tempdir).c_str());
		TCanvas * FRCan = new TCanvas(Form("FRCan_%d", i),"Data MC Compare",10,10,700,700);
		gStyle->SetOptStat(kFALSE);
		TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
		TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
		pad1->SetBottomMargin(0);
		pad1->Draw();
		pad1->cd();

		THStack * stack = new THStack("stack FRCan","");
		TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
		TLatex l;
		l.SetNDC();
		leg->SetBorderSize(0);

		hist_data_FR->SetLineColor(kBlack);
		hist_data_FR->SetFillColor(kWhite);
		TH1F * hist_mj_FR = (TH1F *) (hist_mj_CR_loose_vec.at(i))->Clone(Form("hist_mj_FR_%d", i));
		hist_mj_FR->Scale((*(val_fit_vec.at(i)))[fit_mj_str] / hist_mj_FR->Integral());
		hist_mj_FR->SetLineColor(kBlack);
		hist_mj_FR->SetFillColor(kRed);

		leg->AddEntry(hist_data_FR,"data","P");
		leg->AddEntry(hist_mj_FR, "MultiJet", "f");

		stack->Add( hist_mj_FR );
	
		int color[] = {kYellow+1, kCyan+1, kOrange, kGreen, kBlue, kPink}	; //backup colors
		int ncolor = 0;
		for(std::map<std::string,TH1F *>::iterator hist_iter = hist_mcmap_FR.begin(); hist_iter != hist_mcmap_FR.end(); hist_iter++){
			hist_iter->second ->SetLineColor(kBlack);
			hist_iter->second ->SetFillColor(color[ncolor]);
			ncolor++;	
			stack->Add(hist_iter->second);
			leg->AddEntry(hist_iter->second, hist_iter->first.c_str(), "f");
			}
   	stack->Draw("HIST");
		FRCan->Update();
		stack->GetYaxis()->SetTitle(kineUnion);
		stack->GetXaxis()->SetLabelSize(0.0) ;
		stack->GetYaxis()->SetLabelSize(0.04) ;
    hist_data_FR->Draw("E,same");
 		leg->Draw();
		l.SetTextFont(43); l.SetTextSize(20);
		l.SetTextColor(kBlack);
		l.DrawLatex(0.22,0.85,"#font[72]{ATLAS Internal}");
		l.DrawLatex(0.22,0.78,"Fit Region QCD Evaluation");
		l.DrawLatex(0.22,0.71,Form("Isolation: [%f, %f];  FitRange: [%f, %f]",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str], val_FR[fitval_down_str], val_FR[fitval_up_str] ));

		FRCan->cd();
    pad2->SetBottomMargin(0.4);
    pad2->SetTopMargin(0);
    pad2->SetGridx();
    pad2->SetGridy();
		pad2->Draw();
		pad2->cd();

    TAxis *xaxis = stack->GetXaxis();
    float xmin = xaxis->GetXmin();
    float xmax = xaxis->GetXmax();
		TLine * line2 = new TLine(xmin,1,xmax,1);
		line2->SetLineColor(kBlue);

		TH1F * hratio = (TH1F *)hist_ew_FR->Clone(Form("FRratio_%d", i));
		hratio->Add(hist_mj_FR);

		hratio->Divide(hist_data_FR,hratio);
		hratio->SetTitle("");
		hratio->SetXTitle(kineName) ;
		hratio->SetAxisRange(0.75,1.25,"Y") ;
		hratio->GetXaxis()->SetLabelSize(0.12) ;
		hratio->GetXaxis()->SetTitleOffset(4.);;
		hratio->GetXaxis()->SetTitleFont(43);;
		hratio->GetXaxis()->SetTitleSize(25);;
		hratio->GetYaxis()->SetLabelSize(25) ;
		hratio->GetYaxis()->SetLabelFont(43) ;
		hratio->GetYaxis()->SetTitle("Data/(EW+QCD)");
		hratio->GetYaxis()->SetNdivisions(505);
		hratio->GetYaxis()->SetTitleSize(15);
		hratio->GetYaxis()->SetTitleFont(43);
		hratio->GetYaxis()->SetTitleOffset(1.55);
    hratio->SetMarkerSize(0.7);
    hratio->Draw("E");
    line2->Draw("same") ;
		FRCan->SaveAs((_tempdir+"/FR.pdf").c_str());
		}


// Signal Region control plots with rat(i)o

  for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){

		TCanvas * SRCan = new TCanvas(Form("SRCan_%d", i),"Data MC Compare",10,10,700,700);
		std::string _tempdir = outpath+"/"+Form("%1.2f_%1.2f",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
		system(("mkdir -p "+_tempdir).c_str());
		gStyle->SetOptStat(kFALSE);
		TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
		TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
		pad1->SetBottomMargin(0);
		pad1->Draw();
		pad1->cd();

		THStack * stack = new THStack(Form("stack SRCan_%d", i ),"");
		TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
		TLatex l;
		l.SetNDC();
		leg->SetBorderSize(0);

		hist_data_SR->SetLineColor(kBlack);
		hist_data_SR->SetFillColor(kWhite);
		TH1F * hist_mj_SR = (TH1F *) (hist_mj_normalized_vec.at(i))->Clone(Form("hist_mj_SR_%d", i));
		hist_mj_SR->SetLineColor(kBlack);
		hist_mj_SR->SetFillColor(kRed);

		leg->AddEntry(hist_data_SR,"data","P");
		leg->AddEntry(hist_mj_SR, "MultiJet", "f");

		stack->Add( hist_mj_SR );
	
		int color[] = {kYellow+1, kCyan+1, kOrange, kGreen, kBlue, kPink}	; //backup colors
		int ncolor = 0;
		for(std::map<std::string,TH1F *>::iterator hist_iter = hist_mcmap_SR.begin(); hist_iter != hist_mcmap_SR.end(); hist_iter++){
			hist_iter->second ->SetLineColor(kBlack);
			hist_iter->second ->SetFillColor(color[ncolor]);
			ncolor++;	
			stack->Add(hist_iter->second);
			leg->AddEntry(hist_iter->second, hist_iter->first.c_str(), "f");
			}
   	stack->Draw("HIST");
		SRCan->Update();
		stack->GetYaxis()->SetTitle(kineUnion);
		stack->GetXaxis()->SetLabelSize(0.0) ;
		stack->GetYaxis()->SetLabelSize(0.04) ;
    hist_data_SR->Draw("E,same");
 		leg->Draw();
		l.SetTextFont(43); l.SetTextSize(20);
		l.SetTextColor(kBlack);
		l.DrawLatex(0.22,0.85,"#font[72]{ATLAS Internal}");
		l.DrawLatex(0.22,0.78,"Signal Region");
		l.DrawLatex(0.22,0.71,Form("Isolation: [%1.2f, %1.2f];  FitRange: [%2.0f, %2.0f]",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str], val_FR[fitval_down_str], val_FR[fitval_up_str] ));

		SRCan->cd();
    pad2->SetBottomMargin(0.4);
    pad2->SetTopMargin(0);
    pad2->SetGridx();
    pad2->SetGridy();
		pad2->Draw();
		pad2->cd();

    TAxis *xaxis = stack->GetXaxis();
    float xmin = xaxis->GetXmin();
    float xmax = xaxis->GetXmax();
		TLine * line2 = new TLine(xmin,1,xmax,1);
		line2->SetLineColor(kBlue);

		TH1F * hratio = (TH1F *)hist_ew_SR->Clone(Form("FRratio_%d", i));
		hratio->Add(hist_mj_SR);

		hratio->Divide(hist_data_SR,hratio);
		hratio->SetTitle("");
		hratio->SetXTitle(kineName) ;
		hratio->SetAxisRange(0.75,1.25,"Y") ;
		hratio->GetXaxis()->SetLabelSize(0.12) ;
		hratio->GetXaxis()->SetTitleOffset(4.);;
		hratio->GetXaxis()->SetTitleFont(43);;
		hratio->GetXaxis()->SetTitleSize(25);;
		hratio->GetYaxis()->SetLabelSize(25) ;
		hratio->GetYaxis()->SetLabelFont(43) ;
		hratio->GetYaxis()->SetTitle("Data/(EW+QCD)");
		hratio->GetYaxis()->SetNdivisions(505);
		hratio->GetYaxis()->SetTitleSize(15);
		hratio->GetYaxis()->SetTitleFont(43);
		hratio->GetYaxis()->SetTitleOffset(1.55);
    hratio->SetMarkerSize(0.7);
    hratio->Draw("E");
    line2->Draw("same") ;
		SRCan->SaveAs((_tempdir+"/SR.pdf").c_str());
		}


	//CR tight, MJ = data -EW
  for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++ ){

		TCanvas * CRTightCan = new TCanvas(Form("CRTightCan_%d", i),"Data MC Compare",10,10,700,700);
		std::string _tempdir = outpath+"/"+Form("%1.2f_%1.2f",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
		system(("mkdir -p "+_tempdir).c_str());
		gStyle->SetOptStat(kFALSE);
		THStack * stack = new THStack("stack CRTightCan","");
		TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
		TLatex l;
		l.SetNDC();
		leg->SetBorderSize(0);

		l.DrawLatex(0.22,0.85,"#font[72]{ATLAS Internal}");
		l.DrawLatex(0.22,0.78,"ControlRegion Tight");
		l.DrawLatex(0.22,0.71,Form("Isolation: [%f, %f];  FitRange: [%f, %f]",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str], val_FR[fitval_down_str], val_FR[fitval_up_str] ));


		(hist_data_CR_tight_vec.at(i))->SetLineColor(kBlack);
		(hist_data_CR_tight_vec.at(i))->SetFillColor(kWhite);
		(hist_ew_CR_tight_vec.at(i))->SetLineColor(kBlack);
		(hist_ew_CR_tight_vec.at(i))->SetFillColor(kWhite);
		
		TH1F * hist_mj_CR_tight = (TH1F *) (hist_mj_CR_tight_vec.at(i))->Clone(Form("hist_mj_CR_tight_%d", i));
		hist_mj_CR_tight->SetLineColor(kBlack);
		hist_mj_CR_tight->SetFillColor(kRed);

		stack->Add(hist_mj_CR_tight);
		stack->Add(hist_ew_CR_tight_vec.at(i));

		leg->AddEntry((hist_data_CR_tight_vec.at(i)),"data","P");
		leg->AddEntry(hist_mj_CR_tight, "MultiJet", "f");
		leg->AddEntry(hist_ew_CR_tight_vec.at(i), "EW", "f");
std::cout << hist_mj_CR_tight_vec.at(i)->Integral() << " "<< hist_ew_CR_tight_vec.at(i)->Integral() << std::endl;
		(hist_data_CR_tight_vec.at(i))->SetTitle("");
    (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitle(kineName) ;
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetRange(0.75,1.25) ;
    (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetLabelSize(0.12) ;
    (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleOffset(4.);;
    (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleFont(43);;
    (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleSize(25);;
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetLabelSize(25) ;
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetLabelFont(43) ;
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitle(kineUnion);
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetNdivisions(505);
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleSize(25);
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleFont(43);
    (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleOffset(1.55);

		stack->Draw("HIST");
		(hist_data_CR_tight_vec.at(i))->Draw("Esame");
		leg->Draw("same");
		CRTightCan->SaveAs((_tempdir+"/CRtight.pdf").c_str());
		}


  for(unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i ++ ){

		TCanvas * CRLooseCan = new TCanvas(Form("CRLooseCan_%d", i),"Data MC Compare",10,10,700,700);
		std::string _tempdir = outpath+"/"+Form("%1.2f_%1.2f",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
		system(("mkdir -p "+_tempdir).c_str());
		gStyle->SetOptStat(kFALSE);
		THStack * stack = new THStack("stack CRLooseCan","");
		TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
		TLatex l;
		l.SetNDC();
		leg->SetBorderSize(0);

		l.DrawLatex(0.22,0.85,"#font[72]{ATLAS Internal}");
		l.DrawLatex(0.22,0.78,"ControlRegion Loose");
		l.DrawLatex(0.22,0.71,Form("Isolation: [%f, %f];  FitRange: [%f, %f]",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str], val_FR[fitval_down_str], val_FR[fitval_up_str] ));


		(hist_data_CR_loose_vec.at(i))->SetLineColor(kBlack);
		(hist_data_CR_loose_vec.at(i))->SetFillColor(kWhite);
		(hist_ew_CR_loose_vec.at(i))->SetLineColor(kBlack);
		(hist_ew_CR_loose_vec.at(i))->SetFillColor(kWhite);
		
		TH1F * hist_mj_CR_loose = (TH1F *) (hist_mj_CR_loose_vec.at(i))->Clone(Form("hist_mj_CR_loose_%d", i));
		hist_mj_CR_loose->SetLineColor(kBlack);
		hist_mj_CR_loose->SetFillColor(kRed);

		stack->Add(hist_mj_CR_loose);
		stack->Add(hist_ew_CR_loose_vec.at(i));

		leg->AddEntry((hist_data_CR_loose_vec.at(i)),"data","P");
		leg->AddEntry(hist_mj_CR_loose, "MultiJet", "f");
		leg->AddEntry(hist_ew_CR_loose_vec.at(i), "EW", "f");

		(hist_data_CR_loose_vec.at(i))->SetTitle("");
    (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitle(kineName) ;
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetRange(0.75,1.25) ;
    (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetLabelSize(0.12) ;
    (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleOffset(4.);;
    (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleFont(43);;
    (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleSize(25);;
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetLabelSize(25) ;
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetLabelFont(43) ;
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitle(kineUnion);
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetNdivisions(505);
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleSize(25);
    (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleFont(43);
   	(hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleOffset(1.55);

		stack->Draw("HIST");
		(hist_data_CR_loose_vec.at(i))->Draw("Esame");
		leg->Draw("same");
		CRLooseCan->SaveAs((_tempdir+"/CRloose.pdf").c_str());
		}

}

void MJmodules::goWriteOut(){
	for(unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i ++ ){
		std::string _tempdir = outpath+"/"+Form("%1.2f_%1.2f",(*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
		system(("mkdir -p "+_tempdir).c_str());	
		std::ofstream oftxt;
		oftxt.open(_tempdir+"/MJoutput.txt",std::ofstream::trunc);
		oftxt<< "CR_Loose_data: "<< (hist_data_CR_loose_vec.at(i))->Integral()<<std::endl;
		oftxt<< "CR_Loose_ew: "<< (hist_ew_CR_loose_vec.at(i))->Integral()<<std::endl;
		oftxt<< "CR_Loose_MJ: "<< ((hist_mj_CR_loose_vec.at(i))->Integral())<<std::endl;
		oftxt<< "CR_Loose_MJ_stat_err: "<< (*val_fit_vec.at(i))[mj_stat_err_CR_loose_str]<<std::endl;
		oftxt<< "CR_Loose_MJ_eff_err: "<< (*val_fit_vec.at(i))[mj_eff_err_CR_loose_str]<<std::endl;
		oftxt<< "CR_Loose_MJ_lumi_err: "<< (*val_fit_vec.at(i))[mj_lumi_err_CR_loose_str]<<std::endl;

		oftxt<< "MJ_fraction: "<< (*val_fit_vec.at(i))[mj_frac_str] <<std::endl;
		oftxt<< "MJ_fraction_err: "<< (*val_fit_vec.at(i))[mj_frac_err_str] <<std::endl;
		oftxt<< "MJ_FR: "<< (*val_fit_vec.at(i))[fit_mj_str] <<std::endl;
		oftxt<< "MJ_FR_err: "<< (*val_fit_vec.at(i))[fit_mj_err_str] <<std::endl;

		oftxt<< "CR_Tight_data: "<< (hist_data_CR_tight_vec.at(i))->Integral()<<std::endl;
		oftxt<< "CR_Tight_ew: "<< (hist_ew_CR_tight_vec.at(i))->Integral()<<std::endl;
		oftxt<< "CR_Tight_MJ: "<< (hist_mj_CR_tight_vec.at(i))->Integral()<<std::endl;
		oftxt<< "CR_Tight_MJ_stat_err: "<< (*val_fit_vec.at(i))[mj_stat_err_CR_tight_str]<<std::endl;
		oftxt<< "CR_Tight_MJ_eff_err: "<< (*val_fit_vec.at(i))[mj_eff_err_CR_tight_str]<<std::endl;
		oftxt<< "CR_Tight_MJ_lumi_err: "<< (*val_fit_vec.at(i))[mj_lumi_err_CR_tight_str]<<std::endl;

		oftxt<< "Extrapolation_factor: " << (*val_fit_vec.at(i))[mj_extrapolation_factor_str] << std::endl;
		oftxt<< "Extrapolation_factor_stat_err: " << (*val_fit_vec.at(i))[extrapolation_factor_stat_err_str] << std::endl;
		oftxt<< "Extrapolation_factor_lumi_err: " << (*val_fit_vec.at(i))[extrapolation_factor_lumi_err_str] << std::endl;
		oftxt<< "Extrapolation_factor_eff_err: " << (*val_fit_vec.at(i))[extrapolation_factor_eff_err_str] << std::endl;
		oftxt<< "Extrapolation_factor_total_err: " << (*val_fit_vec.at(i))[extrapolation_factor_total_err_str] << std::endl;

		oftxt<< "MJ_normalized: " << (*val_fit_vec.at(i))[mj_normalized_str] << std::endl;
		oftxt<< "MJ_normalized_fit_err: " << (*val_fit_vec.at(i))[mj_normalized_fit_err_str] << std::endl;
		oftxt<< "MJ_normalized_stat_err: " << (*val_fit_vec.at(i))[mj_normalized_stat_err_str] << std::endl;
		oftxt<< "MJ_normalized_eff_err: " << (*val_fit_vec.at(i))[mj_normalized_eff_err_str] << std::endl;
		oftxt<< "MJ_normalized_lumi_err: " << (*val_fit_vec.at(i))[mj_normalized_lumi_err_str] << std::endl;
		oftxt<< "MJ_normalized_total_err: " << (*val_fit_vec.at(i))[mj_normalized_total_err_str] << std::endl;

		oftxt.close();
		}

	std::ofstream scantxt;
	scantxt.open(outpath+"/Scan.txt",std::ofstream::trunc);
	scantxt<< "p0: " << val_Scan[p0_str] << std::endl;
	scantxt<< "p0_err: " << val_Scan[p0_err_str] << std::endl;
	scantxt<< "p1: " << val_Scan[p1_str] << std::endl;
	scantxt<< "p1_err: " << val_Scan[p1_err_str] << std::endl;
	scantxt.close();
}



std::map<std::string, float> * MJmodules::doRooFit(TH1F * hdata, TH1F * hew, TH1F * hmj, float fitval_down, float fitval_up){

	std::map<std::string, float> * fitresult = new std::map<std::string, float>() ;
	int fitbin_down = hdata->FindBin(fitval_down);
	int fitbin_up = hdata->FindBin(fitval_up) - 1;

	RooRealVar roofit("roofit","rooft", fitval_down, fitval_up);
	RooDataHist rdhData("data","Data",roofit, hdata);
	RooDataHist rdhEW("EW","EW",roofit, hew);
 	RooDataHist rdhQCD("QCD","QCD",roofit, hmj);
 	RooRealVar EW_yield("EW_yield","EW fraction",0.97,0,1);

	RooHistPdf modelData("modelData","modelData",roofit, rdhData);
	RooHistPdf modelEW("modelEW","modelEW",roofit, rdhEW);
	RooHistPdf modelQCD("modelQCD","modelQCD",roofit, rdhQCD);
	RooAddPdf model("model","model",RooArgList(modelEW,modelQCD),EW_yield);
	
	RooFitResult *RFresult;
	RFresult=model.fitTo(rdhData,RooFit::Range("TheRange"),RooFit::SumCoefRange("TheRange"));

	(*fitresult)[ew_frac_str] = EW_yield.getVal();
	(*fitresult)[ew_err_str] = EW_yield.getError();
	(*fitresult)[mj_frac_str] = 1-EW_yield.getVal();
	(*fitresult)[mj_frac_err_str] = EW_yield.getError();
	(*fitresult)[total_data_FR_str] = hdata->Integral();
	(*fitresult)[total_ew_FR_str] = hew->Integral();
	(*fitresult)[total_mj_FR_str] = hmj->Integral();
	(*fitresult)[fitrange_data_str] = hdata->Integral(fitbin_down, fitbin_up);
	(*fitresult)[fitrange_ew_str] = hew->Integral(fitbin_down, fitbin_up);
	(*fitresult)[fitrange_mj_str] = hmj->Integral(fitbin_down, fitbin_up);
	(*fitresult)[fit_mj_scale_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_str] / (*fitresult)[fitrange_mj_str];
	(*fitresult)[fit_mj_str] = (*fitresult)[fit_mj_scale_str] * (*fitresult)[total_mj_FR_str];
	(*fitresult)[fit_mj_err_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_err_str];
	(*fitresult)[fit_ew_scale_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[ew_frac_str]/(*fitresult)[fitrange_ew_str];

	return fitresult;
	} 

std::map<std::string, float> * MJmodules::doTFractionFit(TH1F * hdata, TH1F * hew, TH1F * hmj, float fitval_down, float fitval_up){

	std::map<std::string, float> * fitresult = new std::map<std::string, float> ();

	int fitbin_down = hdata->FindBin(fitval_down);
	int fitbin_up = hdata->FindBin(fitval_up) - 1;

	std::cout << hdata->Integral() << " "<<hew->Integral() << " "<<hmj->Integral() << " "<<std::endl;
	std::cout << fitval_down <<  " "<<fitval_up <<std::endl;
	std::cout << fitbin_down <<  " "<<fitbin_up <<std::endl;

	TObjArray * fit_array = new TObjArray(2);
	fit_array->Add(hew);
	fit_array->Add(hmj);
	TFractionFitter * fit = new TFractionFitter(hdata, fit_array);
	fit->Constrain(0,0.,2.);

	fit->SetRangeX(fitbin_down, fitbin_up);

	double ew_frac = 0., ew_err = 0. , mj_frac = 0. , mj_err =0.;
	int status = fit->Fit();
	if (status == 0) {		
		fit->GetResult(0, ew_frac, ew_err);
		fit->GetResult(1, mj_frac, mj_err);
		}
	else{
		std::cout << "WARNNING::  TFractionFit Failed!" <<std::endl;
		return fitresult;
		}
	(*fitresult)[ew_frac_str] = ew_frac;
	(*fitresult)[ew_err_str] = ew_err;
	(*fitresult)[mj_frac_str] = mj_frac;
	(*fitresult)[mj_frac_err_str] = mj_err;
  (*fitresult)[total_data_str] = hdata->Integral();
  (*fitresult)[total_ew_str] = hew->Integral();
  (*fitresult)[total_mj_FR_str] = hmj->Integral();
  (*fitresult)[fitrange_data_str] = hdata->Integral(fitbin_down, fitbin_up);
  (*fitresult)[fitrange_ew_str] = hew->Integral(fitbin_down, fitbin_up);
  (*fitresult)[fitrange_mj_str] = hmj->Integral(fitbin_down, fitbin_up);
	(*fitresult)[fit_mj_scale_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_str] / (*fitresult)[fitrange_mj_str];
	(*fitresult)[fit_mj_str] = (*fitresult)[fit_mj_scale_str] * (*fitresult)[total_mj_FR_str];
  (*fitresult)[fit_mj_err_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_err_str];
  (*fitresult)[fit_ew_scale_str] = (*fitresult)[fitrange_data_str] * (*fitresult)[ew_frac_str]/(*fitresult)[fitrange_ew_str];

	return fitresult;
	} 



void MJmodules::MJ_extraction_CR_tight(){
//	MJ = data-MC in CRs
//
	if(!(hist_data_CR_tight_vec.size() != 0 &&  hist_data_CR_tight_vec.size() == hist_mcmap_CR_tight_vec.size())){
		std::cout<< "WARNNING:: CR_tight not well input!!!" <<std::endl;
		return;
		}
	
	for(unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i ++){
		TH1F * _tempmj = (TH1F *) (hist_data_CR_tight_vec.at(i))->Clone( Form("MJ_extraction_CR_tight_%d", i));
		_tempmj->Add((hist_ew_CR_tight_vec.at(i)), -1.);
		hist_mj_CR_tight_vec.push_back(_tempmj);
		}
	return;
}


void MJmodules::MJ_extraction_CR_loose(){
//	MJ = data-MC in CRs
//
	if(!(hist_data_CR_loose_vec.size() != 0 &&  hist_data_CR_loose_vec.size() == hist_mcmap_CR_loose_vec.size())){
		std::cout<< "WARNNING:: CR_loose not well input!!!" <<std::endl;
		return;
		}
	
	for(unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i ++){
		TH1F * _tempmj = (TH1F *) (hist_data_CR_loose_vec.at(i))->Clone( Form("MJ_extraction_CR_loose_%d", i));
		_tempmj->Add((hist_ew_CR_loose_vec.at(i)), -1.);
		hist_mj_CR_loose_vec.push_back(_tempmj);
		}
	return;
}


#endif
