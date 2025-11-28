#ifndef MULTIJETMODULES_CXX
#define MULTIJETMODULES_CXX

#define FixMCScale 0
#define ShapeCorrection 1
#define InternalLabel 0

#include "MultiJetModules.h"

#include "Math/MinimizerOptions.h"
using namespace std;
MJmodules::MJmodules() {}
MJmodules::~MJmodules() {}

// #####################################################################################################################################
// Inputs
// #####################################################################################################################################


void MJmodules::initialize() {}
void MJmodules::execute() {}
void MJmodules::finalize() {}

void MJmodules::SetMCScale(float k) {
    global_MC_Scale = k;
}

void MJmodules::SetLumiError(float e) {
    lumi_err = e;
}
void MJmodules::SetMCXsError(float e) {
    Xs_err = e;
}
void MJmodules::SetStatOff() {
    stat_on = false;
}
void MJmodules::SetMCEffError(float e) {
    eff_err = e;
}

//---------------------------------------------------------------------------------------------------
// FR inputs

void MJmodules::InputData_FR(TH1D *hist) {
    hist_data_FR = hist;
    return;
}

void MJmodules::InputMC_FR(std::vector<TH1D *> hist_vec,
                           std::vector<std::string> name_vec) {
    hist_mcmap_FR.clear();

    if (hist_vec.size() == 0 || hist_vec.size() != name_vec.size()) {
        std::cout << "WARNING ::   FR MC hist and name mis-matching !!" << std::endl;
        return;
    }

    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone("hist_ew_FR");
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        hist_mcmap_FR[name_vec.at(i)] = hist_vec.at(i);
        _tempew->Add(hist_mcmap_FR[name_vec.at(i)], global_MC_Scale);
    }

    hist_ew_FR = _tempew;
    return;
}

void MJmodules::InputIsolation_FR(float iso_down, float iso_up) {
    if (iso_down < iso_up) {
        val_FR[iso_down_str] = iso_down;
        val_FR[iso_up_str] = iso_up;
    } else {  // case misinput
        val_FR[iso_down_str] = iso_up;
        val_FR[iso_up_str] = iso_down;
    }

    return;
}

//---------------------------------------------------------------------------------------------------
// SR inputs

void MJmodules::InputData_SR(TH1D *hist) {
    hist_data_SR = hist;
    return;
}

void MJmodules::InputMC_SR(std::vector<TH1D *> hist_vec,
                           std::vector<std::string> name_vec) {
    hist_mcmap_SR.clear();
    if (hist_vec.size() != name_vec.size())
        std::cout << "WARNING ::   SR MC hist and name mis-matching !!" << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone("hist_ew_FR");
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        hist_mcmap_SR[name_vec.at(i)] = hist_vec.at(i);
        _tempew->Add(hist_mcmap_SR[name_vec.at(i)], global_MC_Scale);
    }
    hist_ew_SR = _tempew;
    return;
}

//---------------------------------------------------------------------------------------------------
// CR  inputs

void MJmodules::MultiInputData_CR_tight(TH1D *hist) {
    hist_data_CR_tight_vec.push_back(hist);
    return;
}

void MJmodules::MultiInputMC_CR_tight(std::vector<TH1D *> hist_vec,
                                      std::vector<std::string> name_vec) {
    std::map<std::string, TH1D *> *_tempmap =
        new std::map<std::string, TH1D *>();
    if (hist_vec.size() != name_vec.size())
        std::cout << "WARNING ::   CR_tight MC hist and name mis-matching !!" << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone(Form("hist_ew_CR_tight_%d",
                                     (int)hist_ew_CR_tight_vec.size()));
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
        _tempew->Add(hist_vec.at(i), global_MC_Scale);
    }
    hist_ew_CR_tight_vec.push_back(_tempew);
    return;
}

void MJmodules::MultiInputData_CR_loose(TH1D *hist) {
    hist_data_CR_loose_vec.push_back(hist);
    return;
}

void MJmodules::MultiInputMC_CR_loose(std::vector<TH1D *> hist_vec,
                                      std::vector<std::string> name_vec) {
    std::map<std::string, TH1D *> *_tempmap =
        new std::map<std::string, TH1D *>();
    if (hist_vec.size() != name_vec.size())
        std::cout << "WARNING ::   CR_loose MC hist and name mis-matching !!" << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone(Form("hist_ew_CR_loose_%d",
                                     (int)hist_ew_CR_loose_vec.size()));
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
        _tempew->Add(hist_vec.at(i), global_MC_Scale);
    }
    hist_ew_CR_loose_vec.push_back(_tempew);
    return;
}


void MJmodules::InputIsolationVec_CR(std::vector<float> iso_vec,
                                     std::vector<float> center_vec) {
    if (val_CR_vec.size() <
        (iso_vec.size() - 1)) {  // check whether CR value map initialized
        for (unsigned int i = val_CR_vec.size(); i < (iso_vec.size() - 1);
             i++) {
            std::map<std::string, float> *_tempmap =
                new std::map<std::string, float>();
            val_CR_vec.push_back(_tempmap);
        }
    }
    for (unsigned int i = 0; i < (iso_vec.size() - 1); i++) {
        (*(val_CR_vec.at(i)))[iso_down_str] = iso_vec.at(i);
        (*(val_CR_vec.at(i)))[iso_up_str] = iso_vec.at(i + 1);
    }
    for (unsigned int i = 0; i < (center_vec.size()); i++)
        (*(val_CR_vec.at(i)))[iso_mid_str] = center_vec.at(i);
    return;
}

//---------------------------------------------------------------------------------------------------
// Fit settings

void MJmodules::InputFitValueRange(
    float fitval_down,
    float fitval_up) {  // axis value, same unit as input hist
    val_FR[fitval_down_str] = fitval_down;
    val_FR[fitval_up_str] = fitval_up;
    if (hist_data_FR) {
        val_FR[fitbin_down_str] = hist_data_FR->FindBin(fitval_down);
        val_FR[fitbin_up_str] = hist_data_FR->FindBin(fitval_up) - 1;
    }
    return;
}

void MJmodules::SetRooFit() {
    isTFractionFit = false;
    isRooFit = true;
    return;
}

void MJmodules::SetTFractionFit() {
    isTFractionFit = true;
    isRooFit = false;
    return;
}


// #####################################################################################################################################
// Fit Function
// #####################################################################################################################################


void MJmodules::Process(TString Tvar, TString TSqrtS, TString Tch) {
    //	SetRooFit();
    //	SetTFractionFit();
    // Get MJ in CRs from MJ fit (data - EW)
    //
    MJ_extraction_CR_tight(Tvar);
    MJ_extraction_CR_loose();

    goFit();  // do the fit in all CRs and store result in val_fit_vec

    goNormalization();  // normalize the MJ in FR to SR

    goUncertainty();  // Uncertainties

    goScan();
    goPlot(Tvar, TSqrtS, Tch);
    goWriteOut();
}

//---------------------------------------------------------------------------------------------------
// Perform Fit
void MJmodules::goFit() {  // do the fit in all CRs and store result in
                           // val_fit_vec

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::map<std::string, float> *_tempfit = nullptr;
        if (isRooFit)
            _tempfit =doRooFit(hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i),
                         val_FR[fitval_down_str], val_FR[fitval_up_str]);
        if (isTFractionFit)
            _tempfit = doTFractionFit(hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i),
                val_FR[fitval_down_str], val_FR[fitval_up_str]);
        val_fit_vec.push_back(_tempfit);
    }

    // "do the fit in all CRs" is misleading.
    // Because of the doshapecorrection-function the entries of
    // hist_mj_CR_loose_vec are all the same shape-wise. Basically four times
    // the same fit is carried out.
    return;
}

//---------------------------------------------------------------------------------------------------
// Reobtain Normalisation
void MJmodules::goNormalization() {  // do the normalizat(i)on
    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::map<std::string, float> *_fitmap = val_fit_vec.at(i);
        (*_fitmap)[total_mj_CR_tight_str] =
            (hist_mj_CR_tight_vec.at(i))->Integral(0, -1);
        (*_fitmap)[total_mj_CR_loose_str] =
            (hist_mj_CR_loose_vec.at(i))->Integral(0, -1);
        (*_fitmap)[mj_extrapolation_factor_str] =
            (*_fitmap)[total_mj_CR_tight_str] /
            (*_fitmap)[total_mj_CR_loose_str];
        (*_fitmap)[mj_normalized_str] =
            (*_fitmap)[mj_extrapolation_factor_str] * (*_fitmap)[fit_mj_str];

        TH1D *_normalMJ = (TH1D *)(hist_mj_CR_tight_vec.at(i))
                              ->Clone(Form("normalized_MJ_%d", i));
        _normalMJ->Scale((*_fitmap)[mj_normalized_str] /
                         (*_fitmap)[total_mj_CR_tight_str]);
        hist_mj_normalized_vec.push_back(_normalMJ);
    }
    return;
}

//---------------------------------------------------------------------------------------------------
// Uncertainty estimation
double MJmodules::ApproMCStatErr(
    TH1D *h_input) {  // error(MC stat)=\frac{\Sigma
                      // content}{Sqrt(\Sigma\frac{content^2}{error^2})} is an
                      // approximate estimation
    double staterr_numerator = 0.;
    double staterr_denominator = 0.;
    // h_input->Sumw2();//redundant
    for (int ibin = 0; ibin <= (h_input->GetNbinsX() + 1);
         ibin++) {  // underflow and overflow bins included
        if (h_input->GetBinError(ibin)) {
            staterr_numerator += h_input->GetBinContent(ibin);
            staterr_denominator += pow(h_input->GetBinContent(ibin), 2) /
                                   pow(h_input->GetBinError(ibin), 2);
        }
    }
    if (staterr_denominator > 0) {
        staterr_denominator = sqrt(staterr_denominator);
        // cout << "ApproMCStatErr: " << staterr_numerator << " "
        //      << staterr_denominator << " " << sqrt(h_input->Integral(0, -1))
        //      << endl;
        return staterr_numerator / staterr_denominator;
    } else
        return 0.;
}

void MJmodules::goUncertainty() {  // do the uncertainty calculation

    // Uncertainty includes:
    //	 CR_tight and CR_loose stat and MC eff, lumi, HR
    //	 Fit fraction error
    //	 Scan Uncertainty in the end

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::map<std::string, float> *_fitmap = val_fit_vec.at(i);

        float total_data_CR_loose =
            (hist_data_CR_loose_vec.at(i))->Integral(0, -1);
        float total_ew_CR_loose = (hist_ew_CR_loose_vec.at(i))->Integral(0, -1);
        float total_mj_CR_loose = (hist_mj_CR_loose_vec.at(i))->Integral(0, -1);
        float total_data_CR_tight =
            (hist_data_CR_tight_vec.at(i))->Integral(0, -1);
        float total_ew_CR_tight = (hist_ew_CR_tight_vec.at(i))->Integral(0, -1);
        float total_mj_CR_tight = (hist_mj_CR_tight_vec.at(i))->Integral(0, -1);

        // float data_stat_err_CR_loose = sqrt( total_data_CR_loose );
        // float ew_stat_err_CR_loose = sqrt( total_ew_CR_loose );
        // //error(MC stat)=\frac{\Sigma
        // content}{Sqrt(\Sigma\frac{content^2}{error^2})} is an approximate
        // estimation
        double ew_stat_err_CR_loose = ApproMCStatErr(hist_ew_CR_loose_vec.at(
            i));  // error(MC stat)=\frac{\Sigma
                  // content}{Sqrt(\Sigma\frac{content^2}{error^2})}
                  // is an approximate estimation
        // float mj_stat_err_CR_loose = sqrt( total_data_CR_loose +
        // total_ew_CR_loose );//error propagation
        float mj_stat_err_CR_loose =
            sqrt(total_data_CR_loose +
                 pow(ew_stat_err_CR_loose, 2));  // error propagation
        float mj_lumi_err_CR_loose = total_ew_CR_loose * lumi_err;
        float mj_Xs_err_CR_loose =
            total_ew_CR_loose *
            Xs_err;  // I would suggest eff_err to calculate outside this tool?
        float mj_eff_err_CR_loose =
            total_ew_CR_loose *
            eff_err;  // I would suggest eff_err to calculate outside this tool?

        // float data_stat_err_CR_tight = sqrt( total_data_CR_tight );
        // float ew_stat_err_CR_tight = sqrt( total_ew_CR_tight );
        // //error(MC stat)=\frac{\Sigma
        // content}{Sqrt(\Sigma\frac{content^2}{error^2})} is an approximate
        // estimation
        double ew_stat_err_CR_tight = ApproMCStatErr(hist_ew_CR_tight_vec.at(
            i));  // error(MC stat)=\frac{\Sigma
                  // content}{Sqrt(\Sigma\frac{content^2}{error^2})}
                  // is an approximate estimation
        // float mj_stat_err_CR_tight = sqrt( total_data_CR_tight +
        // total_ew_CR_tight );
        float mj_stat_err_CR_tight =
            sqrt(total_data_CR_tight + pow(ew_stat_err_CR_tight, 2));
        float mj_lumi_err_CR_tight = total_ew_CR_tight * lumi_err;
        float mj_Xs_err_CR_tight = total_ew_CR_tight * Xs_err;
        float mj_eff_err_CR_tight = total_ew_CR_tight * eff_err;

        float extrapolation_factor = total_mj_CR_tight / total_mj_CR_loose;
        float extrapolation_factor_stat_err =
            DivideUnc_Calculator(total_mj_CR_tight, mj_stat_err_CR_tight,
                                 total_mj_CR_loose, mj_stat_err_CR_loose);
        float extrapolation_factor_eff_err =
            DivideUnc_Calculator(total_mj_CR_tight, mj_eff_err_CR_tight,
                                 total_mj_CR_loose, mj_eff_err_CR_loose);
        float extrapolation_factor_lumi_err =
            DivideUnc_Calculator(total_mj_CR_tight, mj_lumi_err_CR_tight,
                                 total_mj_CR_loose, mj_lumi_err_CR_loose);
        float extrapolation_factor_Xs_err =
            DivideUnc_Calculator(total_mj_CR_tight, mj_Xs_err_CR_tight,
                                 total_mj_CR_loose, mj_Xs_err_CR_loose);
        float extrapolation_factor_total_err =
            sqrt(pow(extrapolation_factor_stat_err, 2) +
                 pow(extrapolation_factor_eff_err, 2) +
                 pow(extrapolation_factor_lumi_err, 2));

        float fit_mj =
            (*_fitmap)[fit_mj_str];  // MJ numbers after fit but before
                                     // normalization (MJ yield in FR)
        float mj_normalized = extrapolation_factor * fit_mj;
        float mj_normalized_fit_err = mj_normalized *
                                      (*_fitmap)[mj_frac_err_str] /
                                      (*_fitmap)[mj_frac_str];
        float mj_normalized_stat_err = fit_mj * extrapolation_factor_stat_err;
        float mj_normalized_eff_err = fit_mj * extrapolation_factor_eff_err;
        float mj_normalized_lumi_err = fit_mj * extrapolation_factor_lumi_err;
        float mj_normalized_Xs_err = fit_mj * extrapolation_factor_Xs_err;
        // float mj_normalized_total_err = sqrt( pow(mj_normalized_fit_err, 2) +
        // pow(fit_mj * extrapolation_factor_total_err,2) );
        float mj_normalized_total_err =
            sqrt(pow(mj_normalized_fit_err, 2) +
                 pow(fit_mj * extrapolation_factor_stat_err,
                     2));  // only consider stat error of the templates as well
                           // as the uncertainty of the fit parameter

        (*_fitmap)[mj_stat_err_CR_loose_str] = mj_stat_err_CR_loose;
        (*_fitmap)[mj_eff_err_CR_loose_str] = mj_eff_err_CR_loose;
        (*_fitmap)[mj_lumi_err_CR_loose_str] = mj_lumi_err_CR_loose;
        (*_fitmap)[mj_stat_err_CR_tight_str] = mj_stat_err_CR_tight;
        (*_fitmap)[mj_eff_err_CR_tight_str] = mj_eff_err_CR_tight;
        (*_fitmap)[mj_lumi_err_CR_tight_str] = mj_lumi_err_CR_tight;
        (*_fitmap)[mj_Xs_err_CR_tight_str] = mj_Xs_err_CR_tight;
        (*_fitmap)[extrapolation_factor_stat_err_str] =
            extrapolation_factor_stat_err;
        (*_fitmap)[extrapolation_factor_eff_err_str] =
            extrapolation_factor_eff_err;
        (*_fitmap)[extrapolation_factor_lumi_err_str] =
            extrapolation_factor_lumi_err;
        (*_fitmap)[extrapolation_factor_Xs_err_str] =
            extrapolation_factor_Xs_err;
        (*_fitmap)[extrapolation_factor_total_err_str] =
            extrapolation_factor_total_err;
        (*_fitmap)[mj_normalized_fit_err_str] = mj_normalized_fit_err;
        (*_fitmap)[mj_normalized_stat_err_str] = mj_normalized_stat_err;
        (*_fitmap)[mj_normalized_eff_err_str] = mj_normalized_eff_err;
        (*_fitmap)[mj_normalized_lumi_err_str] = mj_normalized_lumi_err;
        (*_fitmap)[mj_normalized_Xs_err_str] = mj_normalized_Xs_err;
        (*_fitmap)[mj_normalized_total_err_str] =
            mj_normalized_total_err;  // only consider stat error of the
                                      // templates as well as the uncertainty of
                                      // the fit parameter
    }
    return;
}

float MJmodules::DivideUnc_Calculator(float ctr1, float err1, float ctr2,
                                      float err2) {
    return fabs(ctr1 / ctr2 * sqrt(pow(err1 / ctr1, 2) + pow(err2 / ctr2, 2)));
}


//---------------------------------------------------------------------------------------------------
// Scanning

void MJmodules::goScan() {  // do the Scan

    int n = val_fit_vec.size();
    Float_t *_x = new Float_t[n];
    Float_t *_y = new Float_t[n];
    Float_t *_e = new Float_t[n];
    for (int i = 0; i < n; i++) {
        _x[i] = (*(val_CR_vec.at(i)))[iso_mid_str];
        _y[i] = (*(val_fit_vec.at(i)))[mj_normalized_str] /
                (*(val_fit_vec.at(i)))[fit_mj_str];
        _e[i] = (*(val_fit_vec.at(i)))[mj_normalized_total_err_str] /
                (*(val_fit_vec.at(
                    i)))[fit_mj_str];  // only consider stat error of the
                                       // templates as well as the uncertainty
                                       // of the fit parameter
    }

    TGraphErrors *_p = new TGraphErrors(n, _x, _y, 0, _e);
    _p->SetTitle("");
    _p->GetXaxis()->SetLimits(0, 0.5);  // test20230419
    //_p->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    _p->GetXaxis()->SetTitle("Isolation variable");
    _p->GetYaxis()->SetTitle("#varepsilon");
    _p->SetMinimum(0);
    TF1 *_fl = new TF1("FitFunction", "x ++ 1", 0, 1.);
    _p->Fit(_fl);
    _p->SetMarkerStyle(4);
    _p->SetMarkerColor(kBlack);
    _p->SetLineColor(kBlack);
    _p->SetLineWidth(2);
    _fl = _p->GetFunction("FitFunction");
    _fl->SetLineColor(kBlue);
    _fl->SetLineWidth(2);
    //    _fl->SetLineWidth(1);
    //    _fl->SetRange(0.,1.);
    //    p->push_back(_p);
    //    fl->push_back(_fl);
    //    mg->Add(_p);
    //    oftxt<<var[i]<< "_p0: "<< _fl->GetParameter(0) << "  +/- " <<
    //    _fl->GetParError(0)<<std::endl; oftxt<<var[i]<< "_p1: "<<
    //    _fl->GetParameter(1) << "  +/- " << _fl->GetParError(1)<<std::endl;
    //    oftxt<<std::endl;

    // plot part:
    //
    TCanvas *SCan =
        new TCanvas("SCan", "Fitting TGraphErrors with linear functions");
    SCan->SetGrid();
    _p->Draw("apl, error");
    system(("mkdir -p " + outpath).c_str());

    TLine *verticalLine = new TLine(0.025, 0, 0.025, _p->GetYaxis()->GetXmax());
    verticalLine->SetLineColor(kRed);
    verticalLine->SetLineStyle(2);
    verticalLine->SetLineWidth(2);
    verticalLine->Draw("same");

    TLatex l;
    l.SetNDC();
    l.SetTextFont(43);
    l.SetTextSize(25);
    l.SetTextColor(kBlack);
    l.DrawLatex(0.2, 0.82, "#font[72]{ATLAS}");
    // l.DrawLatex(0.26,0.82,"#font[42]{Internal}");
    //  process_string="#scale[0.8]{"+process_string+"}";
    //  l.DrawLatex(0.2,0.8, process_string);
    //  if(TSqrtS == "13"){
    l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
    SCan->SaveAs((outpath + "/Scan.png").c_str());
    SCan->SaveAs((outpath + "/Scan.pdf").c_str());

    val_Scan[p0_str] = _fl->GetParameter(0);
    val_Scan[p0_err_str] = _fl->GetParError(0);
    val_Scan[p1_str] = _fl->GetParameter(1);
    val_Scan[p1_err_str] = _fl->GetParError(1);
}




// #####################################################################################################################################
// Plotting
// #####################################################################################################################################

void MJmodules::goPlot(TString Tvar, TString TSqrtS,
                       TString Tch) {  // draw some plot

    system(("mkdir -p " + outpath).c_str());

    //---------------------------------------------------------------------------------------------------
    // Fit Region plot

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        if (i>0){continue;}
        TCanvas *FRCan =
            new TCanvas(Form("FRCan_%d", i), "Data MC Compare", 850, 650);
        gStyle->SetOptStat(kFALSE);
        TPad *pad1 = new TPad("pad1", "pad1", 0, 0.36, 1, 1.0);
        TPad *pad2 = new TPad("pad2", "pad2", 0, 0, 1, 0.36);
        pad1->SetTopMargin(0.05);
        pad1->SetBottomMargin(0.02);
        pad1->SetLeftMargin(0.15);
        pad2->SetTopMargin(0.00);
        pad2->SetBottomMargin(0.28);
        pad2->SetLeftMargin(0.15);
        pad1->Draw("9");
        pad1->cd();
        pad1->SetTicks(1, 1);
        pad2->SetTicks(1, 1);

        THStack *stack = new THStack("stack FRCan", "");

        TLegend *leg = new TLegend(0.63, 0.55, 0.88, 0.90);
        leg->SetFillStyle(0);
        TLatex l;
        l.SetNDC();
        leg->SetBorderSize(0);

        hist_data_FR->SetName("hist_data_FR");
        hist_data_FR->SetLineColor(kBlack);
        hist_data_FR->SetFillColor(kWhite);
        hist_data_FR->SetLineStyle(1);
        hist_data_FR->SetMarkerStyle(8);
        hist_data_FR->SetMarkerSize(0.5);
        TH1D *hist_mj_FR = (TH1D *)(hist_mj_CR_loose_vec.at(i))
                               ->Clone(Form("hist_mj_FR_%d", i));
        hist_mj_FR->Scale((*(val_fit_vec.at(i)))[fit_mj_str] /
                          hist_mj_FR->Integral());

        hist_mj_FR->SetLineColor(kBlack);
        hist_mj_FR->SetFillColor(kViolet + 4);

        leg->AddEntry(hist_data_FR, "Data, low #mu");

        TH1D *hist_postfit = (TH1D *)hist_mj_FR->Clone(
            "hist_postfit");  // get the total postfit distribution for chi2

        int color[] = {13,     kCyan + 1, kOrange,
                       kGreen, kBlue,     kPink + 10};  // backup colors
        int ncolor = 0;
        vector<TString> vec_TString;
        vector<TH1D *> vec_TH1D;
        TString process_string = "";

        for (std::map<std::string, TH1D *>::iterator hist_iter =
                 hist_mcmap_FR.begin();
             hist_iter != hist_mcmap_FR.end(); hist_iter++) {
            hist_iter->second->SetLineColor(kBlack);
            hist_iter->second->SetFillColor(color[ncolor]);
            ncolor++;

            TString leg_name = hist_iter->first.c_str();
            if (leg_name == "Z") {
                leg_name = "Z #rightarrow l^{+} l ^{-}";
                hist_iter->second->SetFillColor(kGreen + 3);
            } else if (leg_name == "Signal") {
                if (Tch == "Wminusenu")
                    leg_name = "W^{-} #rightarrow e^{-} #nu";
                else if (Tch == "Wplusenu")
                    leg_name = "W^{+} #rightarrow e^{+} #nu";
                else if (Tch == "Wminusmunu")
                    leg_name = "W^{-} #rightarrow #mu^{-} #nu";
                else
                    leg_name = "W^{+} #rightarrow #mu^{+} #nu";
                process_string = leg_name;
                hist_iter->second->SetFillColor(0);
            } else if (leg_name == "W#to#tau#nu") {
                leg_name = "W #rightarrow l #nu BG";
                hist_iter->second->SetFillColor(kRed);
            } else if (leg_name == "Di-Boson") {
                leg_name = "Diboson";
                hist_iter->second->SetFillColor(kBlue);
            } else if (leg_name == "Top") {
                hist_iter->second->SetFillColor(kOrange);
            }
            // scale MC in FR control plots? 1/2
            TH1D *hist_temp = (TH1D *)hist_iter->second->Clone();
            hist_temp->SetDirectory(0);
            hist_temp->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
            hist_postfit->Add(
                hist_temp);  // get the total postfit distribution for chi2

            // stack->Add(hist_temp);
            vec_TString.push_back(leg_name);
            vec_TH1D.push_back(hist_temp);
        }
        // add W->lnu
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "ChargeFlip") {
                for (int jj = 0; jj < int(vec_TString.size()); jj++) {
                    if (vec_TString[jj] == "W #rightarrow l #nu BG") {
                        vec_TH1D[jj]->Add(vec_TH1D[ii]);
                    }
                }
            }
        }
        // Fill stack and legend
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W^{-} #rightarrow e^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow e^{+} #nu" ||
                vec_TString[ii] == "W^{-} #rightarrow #mu^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow #mu^{+} #nu") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Z #rightarrow l^{+} l ^{-}") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W #rightarrow l #nu BG") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        leg->AddEntry(hist_mj_FR, "Multijet", "f");
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Top") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Diboson") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }

        double stack_minimum = 1;
        int index_diboson = -1;
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Diboson") {
                stack->Add(vec_TH1D[ii]);
                stack_minimum = vec_TH1D[ii]->GetMinimum();
                index_diboson = ii;
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Top") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        stack->Add(hist_mj_FR);
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W #rightarrow l #nu BG") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Z #rightarrow l^{+} l ^{-}") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W^{-} #rightarrow e^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow e^{+} #nu" ||
                vec_TString[ii] == "W^{-} #rightarrow #mu^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow #mu^{+} #nu") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        // show MJ fraction
        stack->SetTitle(Form("MJ fraction=%.3f, MJ scale=%.3f, MC scale=%.3f",
                            (*val_fit_vec.at(i))[mj_frac_str],
                            (*val_fit_vec.at(i))[fit_mj_scale_str],
                            (*val_fit_vec.at(i))[fit_ew_scale_str]));
        
        #if InternalLabel == 0
            stack->SetTitle("");
        #endif
        stack->Draw("HIST");
        FRCan->Update();

        if (Tvar.Contains("mT")) {
            stack->GetYaxis()->SetTitle("Events / 2 GeV");
        } else if (Tvar.Contains("Pt") || Tvar.Contains("ptl")) {
            stack->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else if (Tvar.Contains("ptn")) {
            stack->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else if (Tvar.Contains("uT")) {
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else {
            stack->GetYaxis()->SetTitle("Events");
        }

        stack_minimum = vec_TH1D[index_diboson]->GetMinimum();

        // stack->SetMaximum(hist_data_FR->GetMaximum()* 200);
        stack->SetMaximum(hist_data_FR->GetMaximum() * 1.5);

        if (stack_minimum > 1e-4) {
            stack->SetMinimum(stack_minimum - 1e-4);
        } else {
            stack->SetMinimum(0.5);
        }

        stack->GetXaxis()->SetLabelOffset(2);
        // stack->GetXaxis()->SetLabelSize(0.0) ;
        stack->GetYaxis()->SetLabelSize(0.05);
        stack->GetYaxis()->SetLabelOffset(0.005);
        stack->GetYaxis()->SetTitleSize(0.065);
        stack->GetYaxis()->SetTitleOffset(0.95);
        hist_data_FR->SetMarkerSize(1);
        hist_data_FR->SetMarkerStyle(20);
        hist_data_FR->SetLineWidth(2);
        hist_data_FR->Draw("E,same");
        double show_chi2 = hist_data_FR->Chi2Test(
            hist_postfit, "CHI2,UW");  // get the chi2 value
        int show_ndf =
            show_chi2 / (hist_data_FR->Chi2Test(hist_postfit, "CHI2/NDF,UW")) +
            0.5;
        // cout << "testchi2 " << show_chi2 << " " << show_ndf << " "
        //      << hist_data_FR->GetBinContent(40) << " "
        //      << hist_postfit->GetBinContent(40) << endl;

        TH1D *aux_chi = new TH1D("aux_chi2" + TString::Itoa(i, 10) + "_" +
                                     process_string + Tvar + TSqrtS,
                                 "aux_chi2", 100, 0, 100);
        aux_chi->SetFillColor(0);
        aux_chi->SetLineColor(0);
        aux_chi->SetMarkerColor(0);
        leg->AddEntry(aux_chi, Form("#chi^{2}/dof = %i/%i",
                                    int(show_chi2 + 0.5), show_ndf));

        leg->Draw();
        l.SetTextFont(43);
        l.SetTextSize(25);
        l.SetTextColor(kBlack);
        l.DrawLatex(0.2, 0.86, "#font[72]{ATLAS}");
        // l.DrawLatex(0.26,0.82,"#font[42]{Internal}");
        process_string = "#scale[0.8]{" + process_string + "}";
        l.DrawLatex(0.2, 0.8, process_string);
        if (TSqrtS == "13") {
            l.DrawLatex(0.2, 0.74,
                        "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
        } else {
            l.DrawLatex(0.2, 0.74,
                        "#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
        }
    #if InternalLabel == 1
        l.DrawLatex(0.6, 0.38, "Fit Region QCD Evaluation");
        l.DrawLatex(0.6, 0.31,
                    Form("Isolation: [%1.2f, %1.2f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str]));
        l.DrawLatex(0.6, 0.24,
                    Form("FitRange: [%2.0f, %2.0f]", val_FR[fitval_down_str],
                         val_FR[fitval_up_str]));
    #endif

        // l.DrawLatex(0.63,0.48, Form("#scale[0.8]{#chi^{2} / ndf = %d/%d}",
        // int(show_chi2+0.5), show_ndf));

        // pad1->SetLogy(); //TODO:

        //////l.DrawLatex(0.6,0.17, Form("chi^{2} / ndf = %1.2f",
        /// pow((*val_fit_vec.at(i))[mj_frac_chi2_str], 2)));

        FRCan->cd();
        // pad2->SetBottomMargin(0.4);
        // pad2->SetTopMargin(0);
        // pad2->SetGridx();
        // pad2->SetGridy();
        pad2->Draw("9");
        pad2->cd();

        TAxis *xaxis = stack->GetXaxis();

        TH1D *hratio = (TH1D *)hist_ew_FR->Clone(Form("FRratio_%d", i));

        // scale MC in FR control plots? 1/2
        hratio->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
        //
        hratio->Add(hist_mj_FR);

        hratio->SetMarkerSize(1);
        hratio->SetMarkerStyle(20);
        hratio->SetLineWidth(2);

        hratio->Divide(hist_data_FR, hratio);
        hratio->SetTitle("");
        hratio->SetXTitle(Var_name);
        hratio->SetAxisRange(0.75, 1.25, "Y");
        hratio->GetXaxis()->SetLabelSize(0.09);
        hratio->GetXaxis()->SetLabelOffset(0.02);
        hratio->GetXaxis()->SetTitleOffset(1.2);
        // hratio->GetXaxis()->SetTitleFont(43);
        hratio->GetXaxis()->SetTitleSize(0.11);

        hratio->GetYaxis()->SetLabelSize(0.09);
        hratio->GetYaxis()->SetLabelOffset(0.01);
        hratio->GetYaxis()->SetTitleSize(0.11);
        hratio->GetYaxis()->SetTitleOffset(0.6);
        // hratio->GetYaxis()->SetLabelFont(43) ;
        hratio->GetYaxis()->SetTitle("Data/Fit");
        hratio->GetYaxis()->CenterTitle(true);

        if (Tvar.Contains("mT")) {
            hratio->GetXaxis()->SetTitle("m_{T} [GeV]");
        } else if (Tvar.Contains("elPt")) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("Electron p_{T} [GeV]");
        } else if (Tvar.Contains("muPt")) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("Muon p_{T} [GeV]");
        } else if (Tvar.Contains("ptn")) {
            hratio->GetXaxis()->SetTitle("E_{T}^{miss} [GeV]");
        } else if (Tvar.Contains("ptl") && !(Tvar.Contains("ptn")) ) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("p_{T} [GeV]");
        } else if (Tvar.Contains("uT")) {
            hratio->GetXaxis()->SetTitle("u_{T} [GeV]");
        } else if ( Tvar.Contains("Eta_") || Tvar.Contains("EtaSF")) {
            hratio->GetXaxis()->SetTitle("#eta");
        } else if (Tvar.Contains("Phi")) {
            hratio->GetXaxis()->SetTitle("#phi");
        }  else if (Tvar.Contains("SETUE")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T}-u_{T} [GeV]");
        } else if (Tvar.Contains("SET")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T} [GeV]");
        } else if (Tvar.Contains("WpT")){
            hratio->GetXaxis()->SetTitle("W p_{T} [GeV]");
        } else if (Tvar.Contains("uPar")){
            hratio->GetXaxis()->SetTitle("u_{#parallel}[GeV]");
        } else if (Tvar.Contains("uPerp")){
            hratio->GetXaxis()->SetTitle("u_{#perp} [GeV]");
        }

        if (Tvar.Contains("mT") || Tvar.Contains("Pt") ||
            Tvar.Contains("ptn") || Tvar.Contains("ptl") || Tvar.Contains("uT") ||
            Tvar.Contains("SET") || Tvar.Contains("uPar") || Tvar.Contains("uPerp")){
            hratio->GetXaxis()->Set(hratio->GetXaxis()->GetNbins(),
                                    hratio->GetXaxis()->GetXmin() / 1000.,
                                    hratio->GetXaxis()->GetXmax() / 1000.);
        }

        float xmin = xaxis->GetXmin();
        float xmax = xaxis->GetXmax();
        if (Tvar.Contains("mT")) {
            xmin = 0;
            xmax = 200;
        } else if ((Tvar.Contains("Pt") || Tvar.Contains("ptl")) && !(Tvar.Contains("ptn"))) {
            xmin = 25;
            xmax = 100;
        } else if (Tvar.Contains("ptn")) {
            xmin = 0;
            xmax = 100;
        } else if (Tvar.Contains("uT")) {
            xmin = 0;
            xmax = 100;
        } else if (Tvar.Contains("SET")) {
            xmin = 0;
            xmax = 1000;
        } else if (Tvar.Contains("uPerp") || Tvar.Contains("uPar")) {
            xmin = -100;
            xmax = 100;
        }

        vector<TArrow *> vec_ArrowUp;
        vector<TArrow *> vec_ArrowDown;

        for (int ibin = 0; ibin < hratio->GetNbinsX(); ibin++) {
            if (hratio->GetBinContent(ibin + 1) > 1.25 &&
                hratio->GetBinCenter(ibin + 1) > xmin &&
                hratio->GetBinCenter(ibin + 1) < xmax) {
                TArrow *arr_up = new TArrow(
                    hratio->GetBinCenter(ibin + 1), 1.21,
                    hratio->GetBinCenter(ibin + 1), 1.25, 0.01, "|>");
                arr_up->SetLineColor(kRed);
                arr_up->SetFillColor(kRed);
                vec_ArrowUp.push_back(arr_up);
            }
            if (hratio->GetBinContent(ibin + 1) < 0.75 &&
                hratio->GetBinCenter(ibin + 1) > xmin &&
                hratio->GetBinCenter(ibin + 1) < xmax &&
                hratio->GetBinContent(ibin + 1)) {
                TArrow *arr_down = new TArrow(
                    hratio->GetBinCenter(ibin + 1), 0.79,
                    hratio->GetBinCenter(ibin + 1), 0.75, 0.01, "|>");
                arr_down->SetLineColor(kRed);
                arr_down->SetFillColor(kRed);
                vec_ArrowDown.push_back(arr_down);
            }
        }

        TLine *line1 = new TLine(xmin, 1.1, xmax, 1.1);
        TLine *line2 = new TLine(xmin, 1, xmax, 1);
        TLine *line3 = new TLine(xmin, 0.9, xmax, 0.9);
        line1->SetLineStyle(2);
        line1->SetLineWidth(2);
        line2->SetLineStyle(2);
        line2->SetLineWidth(2);
        line3->SetLineStyle(2);
        line3->SetLineWidth(2);
        // line2->SetLineColor(kBlue);

        hratio->GetYaxis()->SetNdivisions(505);
        // hratio->GetYaxis()->SetTitleSize(22);
        // hratio->GetYaxis()->SetTitleFont(43);
        // hratio->GetYaxis()->SetTitleOffset(1.5);

        // hratio->SetMarkerSize(0.5);
        // hratio->SetMarkerStyle(8);
        hratio->SetMarkerColor(kBlack);
        hratio->SetLineColor(kBlack);
        hratio->Draw("E");
        line1->Draw("same");
        line2->Draw("same");
        line3->Draw("same");
        for (int iarrow = 0; iarrow < int(vec_ArrowUp.size()); iarrow++) {
            vec_ArrowUp[iarrow]->Draw();
        }
        for (int iarrow = 0; iarrow < int(vec_ArrowDown.size()); iarrow++) {
            vec_ArrowDown[iarrow]->Draw();
        }

        FRCan->Update();
        FRCan->SaveAs((outpath + "/FR.pdf").c_str());
        FRCan->SaveAs((outpath + "/FR.C").c_str());
    }

    //---------------------------------------------------------------------------------------------------
    // Signal Region plot

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        if (i>0){continue;}
        TCanvas *SRCan =
            new TCanvas(Form("SRCan_%d", i), "Data MC Compare SR", 850, 650);
        gStyle->SetOptStat(kFALSE);
        TPad *pad1 = new TPad("pad1", "pad1", 0, 0.36, 1, 1.0);
        TPad *pad2 = new TPad("pad2", "pad2", 0, 0, 1, 0.36);
        pad1->SetTopMargin(0.05);
        pad1->SetBottomMargin(0.02);
        pad1->SetLeftMargin(0.15);
        pad2->SetTopMargin(0.00);
        pad2->SetBottomMargin(0.28);
        pad2->SetLeftMargin(0.15);
        pad1->Draw("9");
        pad1->cd();
        pad1->SetTicks(1, 1);
        pad2->SetTicks(1, 1);

        THStack *stack = new THStack("stack SRCan", "");

        TLegend *leg = new TLegend(0.63, 0.55, 0.88, 0.90);
        leg->SetFillStyle(0);
        TLatex l;
        l.SetNDC();
        leg->SetBorderSize(0);

        hist_data_SR->SetName("hist_data_SR");
        hist_data_SR->SetLineColor(kBlack);
        hist_data_SR->SetFillColor(kWhite);
        hist_data_SR->SetLineStyle(1);
        hist_data_SR->SetMarkerStyle(8);
        hist_data_SR->SetMarkerSize(0.5);

        TH1D *hist_mj_SR = (TH1D *)(hist_mj_normalized_vec.at(i))
                               ->Clone(Form("hist_mj_SR_%d", i));
        // TH1D * hist_mj_SR = (TH1D *)
        // (hist_mj_CR_tight_vec.at(i))->Clone(Form("hist_mj_SR_%d", i));
        // hist_mj_SR->Scale((*(val_fit_vec.at(i)))[fit_mj_str] /
        // hist_mj_SR->Integral()); 				//TODO: See if
        // this is needed

        hist_mj_SR->SetLineColor(kBlack);
        hist_mj_SR->SetFillColor(kViolet + 4);

        leg->AddEntry(hist_data_SR, "Data, low #mu");

        TH1D *hist_postfit = (TH1D *)hist_mj_SR->Clone(
            "hist_postfit");  // get the total postfit distribution for chi2

        int color[] = {13,     kCyan + 1, kOrange,
                       kGreen, kBlue,     kPink + 10};  // backup colors
        int ncolor = 0;
        vector<TString> vec_TString;
        vector<TH1D *> vec_TH1D;
        TString process_string = "";

        for (std::map<std::string, TH1D *>::iterator hist_iter =
                 hist_mcmap_SR.begin();
             hist_iter != hist_mcmap_SR.end(); hist_iter++) {
            hist_iter->second->SetLineColor(kBlack);
            hist_iter->second->SetFillColor(color[ncolor]);
            ncolor++;

            TString leg_name = hist_iter->first.c_str();
            if (leg_name == "Z") {
                leg_name = "Z #rightarrow l^{+} l ^{-}";
                hist_iter->second->SetFillColor(kGreen + 3);
            } else if (leg_name == "Signal") {
                if (Tch == "Wminusenu")
                    leg_name = "W^{-} #rightarrow e^{-} #nu";
                else if (Tch == "Wplusenu")
                    leg_name = "W^{+} #rightarrow e^{+} #nu";
                else if (Tch == "Wminusmunu")
                    leg_name = "W^{-} #rightarrow #mu^{-} #nu";
                else
                    leg_name = "W^{+} #rightarrow #mu^{+} #nu";
                process_string = leg_name;
                hist_iter->second->SetFillColor(0);
            } else if (leg_name == "W#to#tau#nu") {
                leg_name = "W #rightarrow l #nu BG";
                hist_iter->second->SetFillColor(kRed);
            } else if (leg_name == "Di-Boson") {
                leg_name = "Diboson";
                hist_iter->second->SetFillColor(kBlue);
            } else if (leg_name == "Top") {
                hist_iter->second->SetFillColor(kOrange);
            }
            // scale MC in SR control plots? 1/2
            TH1D *hist_temp = (TH1D *)hist_iter->second->Clone();
            hist_temp->SetDirectory(0);
            // hist_temp->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
            hist_postfit->Add(
                hist_temp);  // get the total postfit distribution for chi2

            // stack->Add(hist_temp);
            vec_TString.push_back(leg_name);
            vec_TH1D.push_back(hist_temp);
        }
        // add W->lnu
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "ChargeFlip") {
                for (int jj = 0; jj < int(vec_TString.size()); jj++) {
                    if (vec_TString[jj] == "W #rightarrow l #nu BG") {
                        vec_TH1D[jj]->Add(vec_TH1D[ii]);
                    }
                }
            }
        }
        // Fill stack and legend
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W^{-} #rightarrow e^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow e^{+} #nu" ||
                vec_TString[ii] == "W^{-} #rightarrow #mu^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow #mu^{+} #nu") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Z #rightarrow l^{+} l ^{-}") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W #rightarrow l #nu BG") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        leg->AddEntry(hist_mj_SR, "Multijet", "f");
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Top") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Diboson") {
                leg->AddEntry(vec_TH1D[ii], vec_TString[ii], "f");
            }
        }

        double stack_minimum = 1;
        int index_diboson = -1;
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Diboson") {
                stack->Add(vec_TH1D[ii]);
                stack_minimum = vec_TH1D[ii]->GetMinimum();
                index_diboson = ii;
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Top") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        stack->Add(hist_mj_SR);
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W #rightarrow l #nu BG") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "Z #rightarrow l^{+} l ^{-}") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        for (int ii = 0; ii < int(vec_TString.size()); ii++) {
            if (vec_TString[ii] == "W^{-} #rightarrow e^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow e^{+} #nu" ||
                vec_TString[ii] == "W^{-} #rightarrow #mu^{-} #nu" ||
                vec_TString[ii] == "W^{+} #rightarrow #mu^{+} #nu") {
                stack->Add(vec_TH1D[ii]);
            }
        }
        // show MJ fraction
        stack->SetTitle(Form("MJ fraction=%.3f, MJ scale=%.3f, MC scale=%.3f",
                            (*val_fit_vec.at(i))[mj_frac_str],
                            (*val_fit_vec.at(i))[fit_mj_scale_str],
                            (*val_fit_vec.at(i))[fit_ew_scale_str]));
        
        #if InternalLabel == 0
            stack->SetTitle("");
        #endif
        stack->Draw("HIST");
        SRCan->Update();

        if (Tvar.Contains("mT")) {
            stack->GetYaxis()->SetTitle("Events / 2 GeV");
        } else if ((Tvar.Contains("Pt") || Tvar.Contains("ptl") ) && !(Tvar.Contains("ptn"))) {
            stack->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else if (Tvar.Contains("ptn")) {
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else if (Tvar.Contains("uT")) {
            stack->GetYaxis()->SetTitle("Events / GeV");
        } else {
            stack->GetYaxis()->SetTitle("Events");
        }

        stack_minimum = vec_TH1D[index_diboson]->GetMinimum();
        stack->SetMaximum(hist_data_SR->GetMaximum() * 200);
        // stack->SetMaximum(hist_data_FR->GetMaximum()* 1.5);

        if (stack_minimum > 1e-4) {
            stack->SetMinimum(stack_minimum - 1e-4);
        } else {
            stack->SetMinimum(0.5);
        }

        stack->GetXaxis()->SetLabelOffset(2);
        // stack->GetXaxis()->SetLabelSize(0.0) ;
        stack->GetYaxis()->SetLabelSize(0.05);
        stack->GetYaxis()->SetLabelOffset(0.005);
        stack->GetYaxis()->SetTitleSize(0.065);
        stack->GetYaxis()->SetTitleOffset(0.95);
        hist_data_SR->SetMarkerSize(1);
        hist_data_SR->SetMarkerStyle(20);
        hist_data_SR->SetLineWidth(2);
        hist_data_SR->Draw("E,same");
        double show_chi2 = hist_data_SR->Chi2Test(
            hist_postfit, "CHI2,UW");  // get the chi2 value
        int show_ndf =
            show_chi2 / (hist_data_SR->Chi2Test(hist_postfit, "CHI2/NDF,UW")) +
            0.5;
        // cout << "testchi2 " << show_chi2 << " " << show_ndf << " "
        //      << hist_data_SR->GetBinContent(40) << " "
        //      << hist_postfit->GetBinContent(40) << endl;

        TH1D *aux_chi = new TH1D("aux_chi2" + TString::Itoa(i, 10) + "_" +
                                     process_string + Tvar + TSqrtS,
                                 "aux_chi2", 100, 0, 100);
        aux_chi->SetFillColor(0);
        aux_chi->SetLineColor(0);
        aux_chi->SetMarkerColor(0);
        leg->AddEntry(aux_chi, Form("#chi^{2}/dof = %i/%i",
                                    int(show_chi2 + 0.5), show_ndf));

        leg->Draw();
        l.SetTextFont(43);
        l.SetTextSize(25);
        l.SetTextColor(kBlack);
        l.DrawLatex(0.2, 0.86, "#font[72]{ATLAS}");
        // l.DrawLatex(0.26,0.82,"#font[42]{Internal}");
        process_string = "#scale[0.8]{" + process_string + "}";
        l.DrawLatex(0.2, 0.8, process_string);
        if (TSqrtS == "13") {
            l.DrawLatex(0.2, 0.74,
                        "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
        } else {
            l.DrawLatex(0.2, 0.74,
                        "#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
        }
    #if InternalLabel == 1
        l.DrawLatex(0.6, 0.38, "Fit Region QCD Evaluation");
        l.DrawLatex(0.6, 0.31,
                    Form("Isolation: [%1.2f, %1.2f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str]));
        l.DrawLatex(0.6, 0.24,
                    Form("FitRange: [%2.0f, %2.0f]", val_FR[fitval_down_str],
                         val_FR[fitval_up_str]));
    #endif

        // l.DrawLatex(0.63,0.48, Form("#scale[0.8]{#chi^{2} / ndf = %d/%d}",
        // int(show_chi2+0.5), show_ndf));
        pad1->SetLogy();

        //////l.DrawLatex(0.6,0.17, Form("chi^{2} / ndf = %1.2f",
        /// pow((*val_fit_vec.at(i))[mj_frac_chi2_str], 2)));

        SRCan->cd();
        // pad2->SetBottomMargin(0.4);
        // pad2->SetTopMargin(0);
        // pad2->SetGridx();
        // pad2->SetGridy();
        pad2->Draw("9");
        pad2->cd();

        TAxis *xaxis = stack->GetXaxis();

        TH1D *hratio = (TH1D *)hist_ew_SR->Clone(Form("SRratio_%d", i));

        // scale MC in SR control plots? 1/2
        //  hratio->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
        //
        hratio->Add(hist_mj_SR);

        hratio->SetMarkerSize(1);
        hratio->SetMarkerStyle(20);
        hratio->SetLineWidth(2);

        hratio->Divide(hist_data_SR, hratio);
        hratio->SetTitle("");
        hratio->SetXTitle(Var_name);
        hratio->SetAxisRange(0.75, 1.25, "Y");
        hratio->GetXaxis()->SetLabelSize(0.09);
        hratio->GetXaxis()->SetLabelOffset(0.02);
        hratio->GetXaxis()->SetTitleOffset(1.2);
        // hratio->GetXaxis()->SetTitleFont(43);
        hratio->GetXaxis()->SetTitleSize(0.11);

        hratio->GetYaxis()->SetLabelSize(0.09);
        hratio->GetYaxis()->SetLabelOffset(0.01);
        hratio->GetYaxis()->SetTitleSize(0.11);
        hratio->GetYaxis()->SetTitleOffset(0.6);
        // hratio->GetYaxis()->SetLabelFont(43) ;
        hratio->GetYaxis()->SetTitle("Data/Fit");
        hratio->GetYaxis()->CenterTitle(true);

        if (Tvar.Contains("mT")) {
            hratio->GetXaxis()->SetTitle("m_{T} [GeV]");
        } else if (Tvar.Contains("elPt")) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("Electron p_{T} [GeV]");
        } else if (Tvar.Contains("muPt")) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("Muon p_{T} [GeV]");
        } else if (Tvar.Contains("ptn")) {
            hratio->GetXaxis()->SetTitle("E_{T}^{miss} [GeV]");
        } else if (Tvar.Contains("ptl") && !(Tvar.Contains("ptn"))) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("p_{T} [GeV]");
        } else if (Tvar.Contains("uT")) {
            hratio->GetXaxis()->SetTitle("u_{T} [GeV]");
        } else if ( Tvar.Contains("Eta_") || Tvar.Contains("EtaSF")) {
            hratio->GetXaxis()->SetTitle("#eta");
        } else if (Tvar.Contains("Phi")) {
            hratio->GetXaxis()->SetTitle("#phi");
        } else if (Tvar.Contains("SETUE")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T}-u_{T} [GeV]");
        } else if (Tvar.Contains("SET")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T} [GeV]");
        } else if (Tvar.Contains("WpT")){
            hratio->GetXaxis()->SetTitle("W p_{T} [GeV]");
        } else if (Tvar.Contains("uPar")){
            hratio->GetXaxis()->SetTitle("u_{#parallel}[GeV]");
        } else if (Tvar.Contains("uPerp")){
            hratio->GetXaxis()->SetTitle("u_{#perp} [GeV]");
        }

        if (Tvar.Contains("mT") || Tvar.Contains("Pt") ||
            Tvar.Contains("ptn") || Tvar.Contains("ptl") || Tvar.Contains("uT") ||
            Tvar.Contains("SET") || Tvar.Contains("uPar") || Tvar.Contains("uPerp")){
            hratio->GetXaxis()->Set(hratio->GetXaxis()->GetNbins(),
                                    hratio->GetXaxis()->GetXmin() / 1000.,
                                    hratio->GetXaxis()->GetXmax() / 1000.);
        }

        float xmin = xaxis->GetXmin();
        float xmax = xaxis->GetXmax();
        if (Tvar.Contains("mT")) {
            xmin=0;
            xmax = 200;
        } else if ((Tvar.Contains("Pt") || Tvar.Contains("ptl")) && !(Tvar.Contains("ptn"))) {
            xmin = 25;
            xmax = 100;
        } else if (Tvar.Contains("ptn")) {
            xmin = 0;
            xmax = 100;
        } else if (Tvar.Contains("uT")) {
            xmin = 0;
            xmax = 100;
        } else if (Tvar.Contains("SET")) {
            xmin = 0;
            xmax = 1000;
        } else if (Tvar.Contains("uPerp") || Tvar.Contains("uPar")) {
            xmin = -100;
            xmax = 100;
        }

        vector<TArrow *> vec_ArrowUp;
        vector<TArrow *> vec_ArrowDown;

        for (int ibin = 0; ibin < hratio->GetNbinsX(); ibin++) {
            if (hratio->GetBinContent(ibin + 1) > 1.25 &&
                hratio->GetBinCenter(ibin + 1) > xmin &&
                hratio->GetBinCenter(ibin + 1) < xmax) {
                TArrow *arr_up = new TArrow(
                    hratio->GetBinCenter(ibin + 1), 1.21,
                    hratio->GetBinCenter(ibin + 1), 1.25, 0.01, "|>");
                arr_up->SetLineColor(kRed);
                arr_up->SetFillColor(kRed);
                vec_ArrowUp.push_back(arr_up);
            }
            if (hratio->GetBinContent(ibin + 1) < 0.75 &&
                hratio->GetBinCenter(ibin + 1) > xmin &&
                hratio->GetBinCenter(ibin + 1) < xmax &&
                hratio->GetBinContent(ibin + 1)) {
                TArrow *arr_down = new TArrow(
                    hratio->GetBinCenter(ibin + 1), 0.79,
                    hratio->GetBinCenter(ibin + 1), 0.75, 0.01, "|>");
                arr_down->SetLineColor(kRed);
                arr_down->SetFillColor(kRed);
                vec_ArrowDown.push_back(arr_down);
            }
        }

        TLine *line1 = new TLine(xmin, 1.1, xmax, 1.1);
        TLine *line2 = new TLine(xmin, 1, xmax, 1);
        TLine *line3 = new TLine(xmin, 0.9, xmax, 0.9);
        line1->SetLineStyle(2);
        line1->SetLineWidth(2);
        line2->SetLineStyle(2);
        line2->SetLineWidth(2);
        line3->SetLineStyle(2);
        line3->SetLineWidth(2);
        // line2->SetLineColor(kBlue);

        hratio->GetYaxis()->SetNdivisions(505);
        // hratio->GetYaxis()->SetTitleSize(22);
        // hratio->GetYaxis()->SetTitleFont(43);
        // hratio->GetYaxis()->SetTitleOffset(1.5);

        // hratio->SetMarkerSize(0.5);
        // hratio->SetMarkerStyle(8);
        hratio->SetMarkerColor(kBlack);
        hratio->SetLineColor(kBlack);
        hratio->Draw("E");
        line1->Draw("same");
        line2->Draw("same");
        line3->Draw("same");
        for (int iarrow = 0; iarrow < int(vec_ArrowUp.size()); iarrow++) {
            vec_ArrowUp[iarrow]->Draw();
        }
        for (int iarrow = 0; iarrow < int(vec_ArrowDown.size()); iarrow++) {
            vec_ArrowDown[iarrow]->Draw();
        }

        SRCan->Update();
        SRCan->SaveAs((outpath + "/SR.pdf").c_str());
        SRCan->SaveAs((outpath + "/SR.C").c_str());
    }
}



// #####################################################################################################################################
// Write Out
// #####################################################################################################################################

void MJmodules::goWriteOut() {
    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        std::ofstream oftxt;
        oftxt.open(_tempdir + "_MJoutput.txt", std::ofstream::trunc);
        oftxt << "CR_Loose_data: " << (hist_data_CR_loose_vec.at(i))->Integral()
              << std::endl;
        oftxt << "CR_Loose_ew: " << (hist_ew_CR_loose_vec.at(i))->Integral()
              << std::endl;
        oftxt << "CR_Loose_MJ: " << ((hist_mj_CR_loose_vec.at(i))->Integral())
              << std::endl;
        oftxt << "CR_Loose_MJ_stat_err: "
              << (*val_fit_vec.at(i))[mj_stat_err_CR_loose_str] << std::endl;
        oftxt << "CR_Loose_MJ_eff_err: "
              << (*val_fit_vec.at(i))[mj_eff_err_CR_loose_str] << std::endl;
        oftxt << "CR_Loose_MJ_lumi_err: "
              << (*val_fit_vec.at(i))[mj_lumi_err_CR_loose_str] << std::endl;
        oftxt << std::endl;
        oftxt << "Data_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_data_str]
              << std::endl;
        oftxt << "MC_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_ew_str]
              << std::endl;
        oftxt << "MJ_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_mj_str]
              << std::endl;
        // oftxt<< "EW factor debug: "<< (*val_fit_vec.at(i))[debug_ew_free]
        // <<std::endl; oftxt<< "MJ factor debug: "<<
        // (*val_fit_vec.at(i))[debug_mj_free] <<std::endl;
        oftxt << "EW_fraction: " << (*val_fit_vec.at(i))[ew_frac_str]
              << std::endl;
        oftxt << "MJ_fraction: " << (*val_fit_vec.at(i))[mj_frac_str]
              << std::endl;
        oftxt << "MJ_fraction_err: " << (*val_fit_vec.at(i))[mj_frac_err_str]
              << std::endl;
        oftxt << "EW_scale (data*frac/ew): "
              << (*val_fit_vec.at(i))[fit_ew_scale_str] << std::endl;
        oftxt << "MJ_scale (data*frac/mj): "
              << (*val_fit_vec.at(i))[fit_mj_scale_str] << std::endl;
        oftxt << "MJ_FR: " << (*val_fit_vec.at(i))[fit_mj_str] << std::endl;
        oftxt << "MJ_FR_err: " << (*val_fit_vec.at(i))[fit_mj_err_str]
              << std::endl;

        oftxt << "CR_Tight_data: " << (hist_data_CR_tight_vec.at(i))->Integral()
              << std::endl;
        oftxt << "CR_Tight_ew: " << (hist_ew_CR_tight_vec.at(i))->Integral()
              << std::endl;
        oftxt << "CR_Tight_MJ: " << (hist_mj_CR_tight_vec.at(i))->Integral()
              << std::endl;
        oftxt << "CR_Tight_MJ_stat_err: "
              << (*val_fit_vec.at(i))[mj_stat_err_CR_tight_str] << std::endl;
        oftxt << "CR_Tight_MJ_eff_err: "
              << (*val_fit_vec.at(i))[mj_eff_err_CR_tight_str] << std::endl;
        oftxt << "CR_Tight_MJ_lumi_err: "
              << (*val_fit_vec.at(i))[mj_lumi_err_CR_tight_str] << std::endl;

        oftxt << "Extrapolation_factor: "
              << (*val_fit_vec.at(i))[mj_extrapolation_factor_str] << std::endl;
        oftxt << "Extrapolation_factor_stat_err: "
              << (*val_fit_vec.at(i))[extrapolation_factor_stat_err_str]
              << std::endl;
        oftxt << "Extrapolation_factor_lumi_err: "
              << (*val_fit_vec.at(i))[extrapolation_factor_lumi_err_str]
              << std::endl;
        oftxt << "Extrapolation_factor_eff_err: "
              << (*val_fit_vec.at(i))[extrapolation_factor_eff_err_str]
              << std::endl;
        oftxt << "Extrapolation_factor_total_err: "
              << (*val_fit_vec.at(i))[extrapolation_factor_total_err_str]
              << std::endl;

        oftxt << "Isolation_mean: " << (*(val_CR_vec.at(i)))[iso_mid_str]
              << std::endl;

        oftxt << "MJ_normalized: " << (*val_fit_vec.at(i))[mj_normalized_str]
              << std::endl;
        oftxt << "MJ_normalized_fit_err: "
              << (*val_fit_vec.at(i))[mj_normalized_fit_err_str] << std::endl;
        oftxt << "MJ_normalized_stat_err: "
              << (*val_fit_vec.at(i))[mj_normalized_stat_err_str] << std::endl;
        oftxt << "MJ_normalized_eff_err: "
              << (*val_fit_vec.at(i))[mj_normalized_eff_err_str] << std::endl;
        oftxt << "MJ_normalized_lumi_err: "
              << (*val_fit_vec.at(i))[mj_normalized_lumi_err_str] << std::endl;
        oftxt << "MJ_normalized_Xs_err: "
              << (*val_fit_vec.at(i))[mj_normalized_Xs_err_str] << std::endl;
        oftxt << "MJ_normalized_total_err: "
              << (*val_fit_vec.at(i))[mj_normalized_total_err_str] << std::endl;

        oftxt.close();
    }

    std::ofstream scantxt;
    scantxt.open(outpath + "/Scan.txt", std::ofstream::trunc);
    scantxt << "p0: " << val_Scan[p0_str] << std::endl;
    scantxt << "p0_err: " << val_Scan[p0_err_str] << std::endl;
    scantxt << "p1: " << val_Scan[p1_str] << std::endl;
    scantxt << "p1_err: " << val_Scan[p1_err_str] << std::endl;
    scantxt << "ThisYield: "
            << val_Scan[p1_str] + extrap_target * val_Scan[p0_str]
            << std::endl;  // to 0.025 (baseline value) in SR
    scantxt.close();
}


// #####################################################################################################################################
// Fit Help Function
// #####################################################################################################################################


std::map<std::string, float> *MJmodules::doRooFit(TH1D *hdata, TH1D *hew,
                                                  TH1D *hmj, float fitval_down,
                                                  float fitval_up) {

    std::map<std::string, float> *fitresult =
        new std::map<std::string, float>();
    int fitbin_down = hdata->FindBin(fitval_down);
    int fitbin_up = hdata->FindBin(fitval_up) - 1;

    RooRealVar roofit("roofit", "rooft", fitval_down, fitval_up);
    RooDataHist rdhData("data", "Data", roofit, hdata);
    RooDataHist rdhEW("EW", "EW", roofit, hew);
    RooDataHist rdhQCD("QCD", "QCD", roofit, hmj);
    RooRealVar EW_yield("EW_yield", "EW fraction", 0.2, 0, 1);
    RooRealVar MJ_free("MJ_free", "MJ free", 1, 0,
                       100);  // try to free the scale of MJ template >1
    RooRealVar EW_free("EW_free", "EW free", 1, 0,
                       2);  // try to free the scale of MJ template >1

    RooHistPdf modelData("modelData", "modelData", roofit, rdhData);
    RooHistPdf modelEW("modelEW", "modelEW", roofit, rdhEW);
    RooHistPdf modelQCD("modelQCD", "modelQCD", roofit, rdhQCD);
    RooAddPdf model("model", "model", RooArgList(modelEW, modelQCD), EW_yield);

    double nom_EW_frac = hew->Integral(fitbin_down, fitbin_up) /
                         hdata->Integral(fitbin_down, fitbin_up);
    #if FixMCScale == 1
        RooGaussian fconstext("fconstext", "fconstext", EW_yield,
                            RooFit::RooConst(nom_EW_frac),
                            RooFit::RooConst(0.0001 * nom_EW_frac));
    #endif
    EW_yield.setVal(nom_EW_frac);
    // EW_yield.setConstant(true);
    // RooRealSumFunc
    // model_MJfree("model_MJfree","model_MJfree",RooArgList(modelEW,
    // modelQCD),RooArgList(EW_free, MJ_free)); RooRealSumPdf
    // model("model","model",RooArgList(model_MJfree), EW_yield);
    // EW_yield.setVal(EW_free.getVal()/(EW_free.getVal()+MJ_free.getVal()));

    RooFitResult *RFresult;
    #if FixMCScale == 1
        RFresult =
            model.fitTo(rdhData, RooFit::Range(fitval_down, fitval_up),
                        RooFit::SumCoefRange("TheRange"),
                        RooFit::ExternalConstraints(fconstext), RooFit::Save(true));
    #else
        RFresult =
            model.fitTo(rdhData, RooFit::Range(fitval_down, fitval_up),
                        RooFit::SumCoefRange("TheRange"), RooFit::Save(true));
    #endif
    int n_param = RFresult->floatParsFinal().getSize();
    cout << "RFresult" << endl;
    RFresult->floatParsFinal().Print("s");
    float s_chi2toN = sqrt((EW_yield.frame())->chiSquare(n_param) / n_param);
    cout << s_chi2toN << " " << n_param << endl;
    (*fitresult)[ew_frac_str] = EW_yield.getVal();
    (*fitresult)[ew_err_str] = EW_yield.getError();
    (*fitresult)[mj_frac_str] = 1 - EW_yield.getVal();
    (*fitresult)[mj_frac_err_str] =
        EW_yield.getError();  //* s_chi2toN;		//mul by chi2 failed..
    (*fitresult)[total_data_FR_str] =
        hdata->Integral(0, -1);  // total integral of data in FR
    (*fitresult)[total_ew_FR_str] =
        hew->Integral(0, -1);  // total integral EW+top in FR

    (*fitresult)[total_mj_FR_str] =
        hmj->Integral(0, -1);  // total integral of MJ template in CR1
    //(*fitresult)[total_mj_FR_str] = MJ_free.getVal()*hmj->Integral();
    (*fitresult)[fitrange_data_str] = hdata->Integral(
        fitbin_down, fitbin_up);  // integral of data in the fit range of FR
    (*fitresult)[fitrange_ew_str] = hew->Integral(
        fitbin_down, fitbin_up);  // integral of EW+top in the fit range of FR
    (*fitresult)[fitrange_mj_str] = hmj->Integral(
        fitbin_down, fitbin_up);  // integral of MJ in the fit range of CR1
    //(*fitresult)[fitrange_mj_str] =
    // MJ_free.getVal()*hmj->Integral(fitbin_down, fitbin_up);
    (*fitresult)[fit_mj_scale_str] =
        (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_str] /
        (*fitresult)[fitrange_mj_str];  // MJ in FR/MJ in CR1
    (*fitresult)[fit_mj_str] =
        (*fitresult)[fit_mj_scale_str] *
        (*fitresult)[total_mj_FR_str];  // The total integral of MJ in FR
    (*fitresult)[fit_mj_err_str] =
        (*fitresult)[fitrange_data_str] *
        (*fitresult)[mj_frac_err_str];  // propagate the error of fraction to
                                        // the error of MJ integral in FR
    (*fitresult)[fit_ew_scale_str] =
        (*fitresult)[fitrange_data_str] * (*fitresult)[ew_frac_str] /
        (*fitresult)[fitrange_ew_str];  // The scale of EW+top

    //******debug******
    (*fitresult)[debug_mj_FR_str] = hmj->Integral();
    (*fitresult)[debug_ew_free] = EW_free.getVal();
    (*fitresult)[debug_mj_free] = MJ_free.getVal();
    // end debug

    return fitresult;
}

std::map<std::string, float> *MJmodules::doTFractionFit(TH1D *hdata, TH1D *hew,
                                                        TH1D *hmj,
                                                        float fitval_down,
                                                        float fitval_up) {

    std::map<std::string, float> *fitresult =
        new std::map<std::string, float>();

    int fitbin_down = hdata->FindBin(fitval_down);
    int fitbin_up = hdata->FindBin(fitval_up + 0.001) - 1;

    std::cout << hdata->Integral() << " " << hew->Integral() << " "
              << hmj->Integral() << " " << std::endl;
    std::cout << fitval_down << " " << fitval_up << std::endl;
    std::cout << fitbin_down << " " << fitbin_up << std::endl;

    TObjArray *fit_array = new TObjArray(2);
    fit_array->Add(hew);
    fit_array->Add(hmj);
    TFractionFitter *fit = new TFractionFitter(hdata, fit_array);
    fit->Constrain(0, 0., 2.);

    fit->SetRangeX(fitbin_down, fitbin_up);

    double ew_frac = 0., ew_err = 0., mj_frac = 0., mj_err = 0.;
    int status = fit->Fit();
    if (status == 0) {
        fit->GetResult(0, ew_frac, ew_err);
        fit->GetResult(1, mj_frac, mj_err);
    } else {
        std::cout << "WARNNING::  TFractionFit Failed!" << std::endl;
        return fitresult;
    }
    float s_chi2toN = sqrt(fit->GetChisquare() / fit->GetNDF());
    (*fitresult)[ew_frac_str] = ew_frac;
    (*fitresult)[ew_err_str] = ew_err;
    (*fitresult)[mj_frac_str] = mj_frac;
    (*fitresult)[mj_frac_chi2_str] = s_chi2toN;
    (*fitresult)[mj_frac_err_str] =
        mj_err * s_chi2toN;  // fit error * root(chi2/N)
    (*fitresult)[total_data_str] = hdata->Integral();
    (*fitresult)[total_ew_str] = hew->Integral();
    (*fitresult)[total_mj_FR_str] = hmj->Integral();
    (*fitresult)[fitrange_data_str] = hdata->Integral(fitbin_down, fitbin_up);
    (*fitresult)[fitrange_ew_str] = hew->Integral(fitbin_down, fitbin_up);
    (*fitresult)[fitrange_mj_str] = hmj->Integral(fitbin_down, fitbin_up);
    (*fitresult)[fit_mj_scale_str] = (*fitresult)[fitrange_data_str] *
                                     (*fitresult)[mj_frac_str] /
                                     (*fitresult)[fitrange_mj_str];
    (*fitresult)[fit_mj_str] =
        (*fitresult)[fit_mj_scale_str] * (*fitresult)[total_mj_FR_str];
    (*fitresult)[fit_mj_err_str] =
        (*fitresult)[fitrange_data_str] * (*fitresult)[mj_frac_err_str];
    (*fitresult)[fit_ew_scale_str] = (*fitresult)[fitrange_data_str] *
                                     (*fitresult)[ew_frac_str] /
                                     (*fitresult)[fitrange_ew_str];

    return fitresult;
}





//---------------------------------------------------------------------------------------------------
// Shape correction function

vector<TH1D *> doShapeCorrection(vector<TH1D *>vec_input) {
    vector<TH1D *> vec_output;
    vector<double> vec_integral;

    for (int ii = 0; ii < int(vec_input.size()); ii++) {
        vec_integral.push_back(vec_input[ii]->Integral(0, -1));
        vec_input[ii]->Scale(1. / vec_input[ii]->Integral(0, -1));
    }
    for (int ii = 0; ii < int(vec_input.size()); ii++) {
        TH1D *h_output = (TH1D *)vec_input[ii]->Clone();
        h_output->Reset();

        h_output->Add(vec_input[0], 1.25);
        h_output->Add(vec_input[2], -0.25);
        h_output->Add(vec_input[1], 0.25);
        h_output->Add(vec_input[3], -0.25);

        // use this for CRs moved by 0.05 to the right
        //   h_output->Add(vec_input[0],1+0.25*1.5);
        //   h_output->Add(vec_input[2],-0.25*1.5);
        //   h_output->Add(vec_input[1],0.25*1.5);
        //   h_output->Add(vec_input[3],-0.25*1.5);

        h_output->Scale(vec_integral[ii] / h_output->Integral(0, -1));
        vec_output.push_back(h_output);
    }
    
    return vec_output;
}


//---------------------------------------------------------------------------------------------------
// Obtain MJ distributions

void MJmodules::MJ_extraction_CR_tight(TString Tvar) {
    //	MJ = data-MC in CRs
    if (!(hist_data_CR_tight_vec.size() != 0 &&
          hist_data_CR_tight_vec.size() == hist_ew_CR_tight_vec.size())) {
        std::cout << "WARNING:: CR_tight not compatible!!!" << std::endl;
        return;
    }

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        TH1D *_tempmj = (TH1D *)(hist_data_CR_tight_vec.at(i))->Clone(Form("MJ_extraction_CR_tight_%d", i));
        _tempmj->Add((hist_ew_CR_tight_vec.at(i)), -1.);
        hist_mj_CR_tight_vec.push_back(_tempmj);
    }
#if ShapeCorrection == 1
    if (!(Tvar.Contains("_uT"))){
        hist_mj_CR_tight_vec = doShapeCorrection(hist_mj_CR_tight_vec);
    }
#endif
    return;
}

void MJmodules::MJ_extraction_CR_loose() {
    //	MJ = data-MC in CRs
    if (!(hist_data_CR_loose_vec.size() != 0 &&
          hist_data_CR_loose_vec.size() == hist_ew_CR_loose_vec.size())) {
        std::cout << "WARNING:: CR_loose not compatible!!!" << std::endl;
        return;
    }

    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {
        TH1D *_tempmj = (TH1D *)(hist_data_CR_loose_vec.at(i))
                            ->Clone(Form("MJ_extraction_CR_loose_%d", i));
        _tempmj->Add((hist_ew_CR_loose_vec.at(i)), -1.);
        hist_mj_CR_loose_vec.push_back(_tempmj);
    }
#if ShapeCorrection == 1
    hist_mj_CR_loose_vec = doShapeCorrection(hist_mj_CR_loose_vec);
#endif
    return;
}

// #####################################################################################################################################
// Obtain MJ Distribution for Fit Inputs
// #####################################################################################################################################

void MJmodules::ObtainMJ_Wmass(
    map<string, float> Nmj, std::vector<float> err_Extrap,
    std::vector<float> err_Stat, std::vector<float> err_Tot, string outpath,
    map<string, vector<TH1D *>> hist_mc_antiiso,
    map<string, vector<TH1D *>> hist_data_antiiso,
    map<string, vector<TH1D *>> hist_mc_antiiso_moved,
    map<string, vector<TH1D *>> hist_data_antiiso_moved) { 
    ROOT::Math::MinimizerOptions::SetDefaultMinimizer("Minuit2");
    ROOT::Math::MinimizerOptions::SetDefaultStrategy(1);
    // ROOT::Math::MinimizerOptions::SetDefaultPrecision(1.e-8);
    ROOT::Math::MinimizerOptions::SetDefaultPrintLevel(2);
    vector<string> fitvar;
    map<string, vector<TH1D *>> hist_mj_antiiso, hist_mj_antiiso_moved;
    TFile *fout = new TFile(outpath.c_str(), "UPDATE");
    fout->cd();
    map<string, TH1D *> mjzero;
    map<string, TH1D *> mjdelta;
    int i_obs = 0;
    for (auto itr = hist_mc_antiiso.begin(); itr != hist_mc_antiiso.end();
         itr++) {
        string var_temp = itr->first;
        fitvar.push_back(var_temp);
        for (int j = 0; j < int((itr->second).size()); j++) {
            hist_mj_antiiso[var_temp].push_back((TH1D *)(hist_data_antiiso[var_temp]).at(j)->Clone((Form("mj_antiiso_%d", j) + var_temp).c_str()));
            hist_mj_antiiso[var_temp].at(j)->Add(hist_mc_antiiso[var_temp].at(j), -1.);
            hist_mj_antiiso[var_temp].at(j)->Scale(1. / hist_mj_antiiso[var_temp].at(j)->Integral(0, -1));

            hist_mj_antiiso_moved[var_temp].push_back((TH1D *)(hist_data_antiiso_moved[var_temp]).at(j)->Clone((Form("mj_antiiso_%d", j) + var_temp).c_str()));
            hist_mj_antiiso_moved[var_temp].at(j)->Add(hist_mc_antiiso_moved[var_temp].at(j), -1.);
            hist_mj_antiiso_moved[var_temp].at(j)->Scale(1. / hist_mj_antiiso_moved[var_temp].at(j)->Integral(0, -1));
        }

        // Nominal distribution
        mjzero[var_temp] = (TH1D *)hist_mj_antiiso[var_temp].at(0)->Clone(Form("mjzero_obs%d", i_obs));

        if (var_temp.find("_uT") != std::string::npos){
            
            // Shape variation on slice moved by 0.5
            mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));

            // Shape variation based on average
            // mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));
            // mjdelta[var_temp]->Scale(0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(1), 0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(2), 0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(3), 0.25);

            // std::cout << "No shape extrapolation for " << var_temp <<endl;
        }
        else {
            // Applying shape correction
            mjzero[var_temp]->Scale(1.25);
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(2),-0.25);         
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(1),0.25);
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(3),-0.25);

            // Shape variation based extrapolation with slices moved by 0.5
            mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));
            mjdelta[var_temp]->Scale(1+0.25*1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(1), 0.25*1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(2), -0.25*1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(3), -0.25*1.5);

            // std::cout << "Extrapolation done for " << var_temp <<endl;
        }
        
        i_obs++;
    }

    // Save for the Fit Inputs
    TDirectory *dir0 = fout->mkdir("hist");
    TDirectory *dir1 = fout->mkdir("StatErr_uphist");
    TDirectory *dir2 = fout->mkdir("StatErr_downhist");
    TDirectory *dir3 = fout->mkdir("ExtrapErr_uphist");
    TDirectory *dir4 = fout->mkdir("ExtrapErr_downhist");
    TDirectory *dir5 = fout->mkdir("shape_uphist");
    TDirectory *dir6 = fout->mkdir("shape_downhist");
    TDirectory *dir7 = fout->mkdir("TotYieldErr_uphist");
    TDirectory *dir8 = fout->mkdir("TotYieldErr_downhist");

    for (int i = 0; i < int(fitvar.size()); i++) {
        string var_temp = fitvar[i];
        
        // Nominal
        TH1D *MJ_nom = (TH1D *)mjzero[var_temp]->Clone(Form("Nom_obs%d", i));
        MJ_nom->Scale(Nmj[var_temp]);
        
        // Norm uncertainty 1
        TH1D *MJ_YieldUp1 = (TH1D *)MJ_nom->Clone(Form("YieldUp1_obs%d", i));
        MJ_YieldUp1->Scale((Nmj[var_temp] + fabs(err_Stat[i])) / Nmj[var_temp]);
        TH1D *MJ_YieldDown1 = (TH1D *)MJ_nom->Clone(Form("YieldDown1_obs%d", i));
        MJ_YieldDown1->Scale((Nmj[var_temp] - fabs(err_Stat[i])) / Nmj[var_temp]);

        // Norm uncertainty 2
        TH1D *MJ_YieldUp2 = (TH1D *)MJ_nom->Clone(Form("YieldUp2_obs%d", i));
        MJ_YieldUp2->Scale((Nmj[var_temp] + fabs(err_Extrap[i])) / Nmj[var_temp]);
        TH1D *MJ_YieldDown2 = (TH1D *)MJ_nom->Clone(Form("YieldDown2_obs%d", i));
        MJ_YieldDown2->Scale((Nmj[var_temp] - fabs(err_Extrap[i])) / Nmj[var_temp]);

        // Total norm uncertainty
        TH1D *MJ_YieldUp3 = (TH1D *)MJ_nom->Clone(Form("YieldUpTot_obs%d", i));
        MJ_YieldUp3->Scale((Nmj[var_temp] + fabs(err_Tot[i])) / Nmj[var_temp]);
        TH1D *MJ_YieldDown3 = (TH1D *)MJ_nom->Clone(Form("YieldDownTot_obs%d", i));
        MJ_YieldDown3->Scale((Nmj[var_temp] - fabs(err_Tot[i])) / Nmj[var_temp]);

        // Shape uncertainty
        TH1D *MJ_ShapeUp =(TH1D *)mjdelta[var_temp]->Clone(Form("ShapeUp_obs%d", i));
        MJ_ShapeUp->Scale(Nmj[var_temp]);
        TH1D *MJ_ShapeDown = (TH1D *)MJ_nom->Clone(Form("ShapeDown_ob1s%d", i));
        MJ_ShapeDown->Scale(2.);
        MJ_ShapeDown->Add(MJ_ShapeUp, -1.);
        
        dir0->cd();
        CleanNegative(MJ_nom);
        ConvertHistogramMeVtoGeV(MJ_nom);
        MJ_nom->Write((var_temp + "_cut8").c_str());

        dir1->cd();
        CleanNegative(MJ_YieldUp1);
        ConvertHistogramMeVtoGeV(MJ_YieldUp1);
        MJ_YieldUp1->Write((var_temp + "_cut8").c_str());
        
        dir2->cd();
        CleanNegative(MJ_YieldDown1);
        ConvertHistogramMeVtoGeV(MJ_YieldDown1);
        MJ_YieldDown1->Write((var_temp + "_cut8").c_str());

        dir3->cd();
        CleanNegative(MJ_YieldUp2);
        ConvertHistogramMeVtoGeV(MJ_YieldUp2);
        MJ_YieldUp2->Write((var_temp + "_cut8").c_str());
        
        dir4->cd();
        CleanNegative(MJ_YieldDown2);
        ConvertHistogramMeVtoGeV(MJ_YieldDown2);
        MJ_YieldDown2->Write((var_temp + "_cut8").c_str());

        dir5->cd();
        CleanNegative(MJ_ShapeUp);
        ConvertHistogramMeVtoGeV(MJ_ShapeUp);
        MJ_ShapeUp->Write((var_temp + "_cut8").c_str());

        dir6->cd();
        CleanNegative(MJ_ShapeDown);
        ConvertHistogramMeVtoGeV(MJ_ShapeDown);
        MJ_ShapeDown->Write((var_temp + "_cut8").c_str());

        dir7->cd();
        CleanNegative(MJ_YieldUp3);
        ConvertHistogramMeVtoGeV(MJ_YieldUp3);
        MJ_YieldUp3->Write((var_temp + "_cut8").c_str());
        
        dir8->cd();
        CleanNegative(MJ_YieldDown3);
        ConvertHistogramMeVtoGeV(MJ_YieldDown3);
        MJ_YieldDown3->Write((var_temp + "_cut8").c_str());
    }

    std::cout << "Close root file" << std::endl;
    fout->Close();
}



void MJmodules::CleanNegative(
    TH1D *hist) {  // set all the negative bin content to 0
    for (int ibin = 0; ibin <= hist->GetNbinsX(); ibin++) {
        if (hist->GetBinContent(ibin) < 0) {
            hist->SetBinContent(ibin, 0);
            hist->SetBinError(ibin, 0);
        }
    }
}

void MJmodules::ConvertHistogramMeVtoGeV(TH1D *&h_mev) {
    int nbins = h_mev->GetNbinsX();
    std::vector<double> edges_gev;
    for (int i = 1; i <= nbins; ++i) {
        edges_gev.push_back(h_mev->GetBinLowEdge(i) / 1000.0);
    }
    edges_gev.push_back(
        (h_mev->GetBinLowEdge(nbins) + h_mev->GetBinWidth(nbins)) / 1000.0);

    TH1D *h_gev = new TH1D((std::string(h_mev->GetName()) + "_GeV").c_str(),
                           h_mev->GetTitle(), nbins, &edges_gev[0]);
    for (int i = 1; i <= nbins; ++i) {
        h_gev->SetBinContent(i, h_mev->GetBinContent(i));
        h_gev->SetBinError(i, h_mev->GetBinError(i));
    }
    h_gev->GetXaxis()->SetTitle("[GeV]");
    h_gev->GetYaxis()->SetTitle(h_mev->GetYaxis()->GetTitle());
    delete h_mev;
    h_mev = h_gev;
}


// #####################################################################################################################################
// Do Linear fit acrossing variables
// #####################################################################################################################################


void MJmodules::fitLinear(string pt, int nbin, vector<string> var,
                          vector<Double_t *> *x, vector<Double_t *> *y,
                          vector<Double_t *> *e) {

    ofstream oftxt, oftxt2;
    oftxt.open((pt + "ScanFit.txt").c_str(), ofstream::trunc);
    int Color[] = {kBlue, kGreen, kBlack, 5, 6};
    TCanvas *myc =
        new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
    myc->SetGrid();
    TMultiGraph *mg = new TMultiGraph();
    vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
    vector<TF1 *> *fl = new vector<TF1 *>();
    vector<TF1 *> *fl2 = new vector<TF1 *>();
    vector<double> vec_CentralValue;  // the yield at 0.025
    vector<double> vec_InterceptErr;  // the difference of yield between 0 and 0.025
    vector<double> vec_StatErr;  // the stat uncertainty 
    
    int count_color = 0;
    double mean_chisquared = 0.;
    double mean_chisquared2 = 0.;
    // end hard code
    for (int i = 0; i < int(var.size()); i++) {

        TGraphErrors *_p =
            new TGraphErrors(nbin, x->at(i), y->at(i), 0, e->at(i));
        TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 100.);
        TFitResultPtr result =_p->Fit(_fl, "S");  // "S" means fit with the statistics returned
        double chi_squ = result->Chi2();

        TGraphErrors *_q = (TGraphErrors *)_p->Clone();
        TF1 *_fl2 = new TF1(var[i].c_str(), "[0]*x + [1] + [2]*x^2", 0, 100.);
        TFitResultPtr result2 = _q->Fit(_fl2, "S");
        double chi_squ2 = result2->Chi2();

        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            mean_chisquared += chi_squ / 3.;
            mean_chisquared2 += chi_squ2 / 3.;
        }

        //_p->SetMarkerStyle(4);
        _p->SetMinimum(0);
        _p->GetXaxis()->SetRangeUser(0, 1.5);  
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            _p->SetMarkerColor(Color[count_color]); _p->SetLineColor(Color[count_color]);
        }
        _fl = _p->GetFunction(var[i].c_str());
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            _fl->SetLineColor(Color[count_color]); count_color++;
        }
        _fl->SetLineWidth(2.5);
        _fl->SetRange(0., 1.5);

        _fl2 = _q->GetFunction(var[i].c_str());
        _fl2->SetLineColor(kPink + 9);
        _fl2->SetLineWidth(1.5);
        _fl2->SetRange(0., 1.5); 

        p->push_back(_p);
        fl->push_back(_fl);
        fl2->push_back(_fl2);
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            mg->Add(_p);
            // mg->Add(_q);
        }
        oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
        oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
        oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
        oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;

        // now check the extrapolated point 0.025 (instead of 0.00)
        //

        double _up, _down;

        _up = _fl->GetParameter(1) + _fl->GetParError(1) +
              (_fl->GetParameter(0) - _fl->GetParError(0)) * extrap_target;
        _down = _fl->GetParameter(1) - _fl->GetParError(1) +
                (_fl->GetParameter(0) + _fl->GetParError(0)) * extrap_target;
        double staterr_p0 = fabs(-_fl->GetParError(0)) * extrap_target;
        double staterr_p1 = fabs(_fl->GetParError(1));
        
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            vec_CentralValue.push_back(_fl->GetParameter(1) +_fl->GetParameter(0) * extrap_target);  // extrapolate to 0.025
            
            // difference between Y-intercept and central value is the first uncertainty
            vec_InterceptErr.push_back( _fl->GetParameter(1)); 
            
            // Stat error from linear fit
            vec_StatErr.push_back(sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2))); 

        }
        else {
            std::cout
                << "Only the first 3 observables are used for the linear scan!"
                << endl;
        }

        oftxt << var[i] << "_CenVal: " << (_up + _down) / 2. << endl;
        oftxt << var[i] << "_002Err: " << fabs(_fl->GetParameter(0) * extrap_target) << endl;
        oftxt << var[i] << "_StatErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2)) << endl;
        oftxt << var[i] << "_TotErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2) + pow(_fl->GetParameter(0)*extrap_target, 2)) << endl;
        oftxt << std::endl;
    }

    // oftxt << "CenVal: "<< (p1_up+p1_down)/2 << std::endl;
    // oftxt << "Err: "<< (p1_up-p1_down)/2 << std::endl;
    double output_CenVal = 0.;
    double output_CenExtrap = 0.;
    double output_CenStat = 0.;
    double output_Err = 0.;
    for (int i_vec = 0; i_vec < int(vec_CentralValue.size()); i_vec++) {
        output_CenVal += vec_CentralValue[i_vec];
    }
    output_CenVal /= vec_CentralValue.size();
    for (int i_vec = 0; i_vec < int(vec_InterceptErr.size()); i_vec++) {
        // if(fabs(vec_CentralValue[i_vec] -
        // vec_InterceptErr[i_vec])>output_Err)
        // output_Err=fabs(vec_CentralValue[i_vec] - vec_InterceptErr[i_vec]);
        output_CenExtrap += fabs(vec_InterceptErr[i_vec] - vec_CentralValue[i_vec]);
        output_CenStat += fabs(vec_StatErr[i_vec]);
    }
    output_CenExtrap /= vec_InterceptErr.size();
    output_CenStat /= vec_StatErr.size();
    output_Err = sqrt(pow(output_CenExtrap, 2) + pow(output_CenStat, 2));

    oftxt << "CenVal: " << output_CenVal << std::endl;  // avg central value
    oftxt << "CenExtrap: " << output_CenExtrap << std::endl;  // change extrapolation target
    oftxt << "CenStat: " << output_CenStat << std::endl;  // linear fit uncertainty
    oftxt << "Err: " << output_Err << std::endl;  // quad. sum of 2 sources

    TLegend *leg = new TLegend(0.7, 0.12, 0.9, 0.32);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (int i = 0; i < int(var.size()); i++) {
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            leg->AddEntry(fl->at(i), var[i].c_str(), "L");
        }
    }

    double x1[2];     // x values will be from 1 to 10
    double y1[2];     // y values will all be 10 (the horizontal line)
    double y_err[2];  // error bars (uncertainty)
    x1[0] = 0;
    x1[1] = 0.5;
    y1[0] = output_CenVal;
    y1[1] = output_CenVal;
    y_err[0] = output_Err;
    y_err[1] = output_Err;

    TGraphErrors *unc_graph = new TGraphErrors(2, x1, y1, nullptr, y_err);

    unc_graph->SetLineColor(kBlue);
    unc_graph->SetLineWidth(2);
    unc_graph->SetFillColorAlpha(kBlue, 0.6);
    unc_graph->SetFillStyle(1001);

    // for(int i = 0; i< n_var; i++){
    for (int i = 0; i < int(var.size()); i++) {
        if (var[i] == "ptn" || var[i] == "muPt" || var[i] == "elPt" || var[i] == "mT") {
            fl->at(i)->Draw("same");
            //		fl2->at(i)->Draw("same");
            //       p->at(i)->Draw("*same, error");
        }
    }

    mg->SetMinimum(0000.);
    mg->SetMaximum(1500);

    mg->Draw("ap");
    leg->Draw("same");
    // unc_graph->Draw("same, 3");
    mg->GetHistogram()->GetXaxis()->SetLimits(0., 0.5);
    mg->GetHistogram()->GetXaxis()->SetTitle("Isolation variable");
    // mg->GetHistogram()->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    mg->GetHistogram()->GetYaxis()->SetTitle("Evaluated MJ Yield");
    mg->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);

    TLine *verticalLine =
        new TLine(0.025, mg->GetHistogram()->GetYaxis()->GetXmin(), 0.025,
                  mg->GetHistogram()->GetYaxis()->GetXmax());
    verticalLine->SetLineColor(kRed);
    verticalLine->SetLineStyle(2);
    verticalLine->SetLineWidth(2);
    verticalLine->Draw("same");

    TLatex l;
    l.SetNDC();
    l.SetTextFont(43);
    l.SetTextSize(25);
    l.SetTextColor(kBlack);
    l.DrawLatex(0.2, 0.82, "#font[72]{ATLAS}");
    // l.DrawLatex(0.26,0.82,"#font[42]{Internal}");
    //  process_string="#scale[0.8]{"+process_string+"}";
    //  l.DrawLatex(0.2,0.8, process_string);
    //  if(TSqrtS == "13"){
    l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
    std::string chi2_str = "#scale[0.8]{Linear #chi^{2} = " +
                           std::to_string(int(std::round(mean_chisquared))) +
                           "}";
    l.DrawLatex(0.2, 0.7, chi2_str.c_str());
    std::string chi2_str2 = "#scale[0.8]{Quad. #chi^{2} = " +
                            std::to_string(int(std::round(mean_chisquared2))) +
                            "}";
    //		l.DrawLatex(0.2, 0.64, chi2_str2.c_str());
    // }
    // else{
    // 	l.DrawLatex(0.2,0.8,"#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
    // }

    myc->Modified();
    myc->Update();
    myc->SaveAs((pt + "LinearFit.pdf").c_str());
    myc->SaveAs((pt + "LinearFit.C").c_str());
}




// void MJmodules::fitLinear_old(string pt, int nbin, vector<string> var,
//                           vector<Double_t *> *x, vector<Double_t *> *y,
//                           vector<Double_t *> *e) {

//     ofstream oftxt, oftxt2;
//     oftxt.open((pt + "ScanFit.txt").c_str(), ofstream::trunc);
//     int Color[] = {kBlue, kGreen, kBlack, 5, 6};
//     TCanvas *myc =
//         new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
//     myc->SetGrid();
//     TMultiGraph *mg = new TMultiGraph();
//     vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
//     vector<TF1 *> *fl = new vector<TF1 *>();
//     vector<TF1 *> *fl2 = new vector<TF1 *>();
//     double p1_up = -10.;
//     double p1_down = 1e14;
//     vector<double> vec_CentralValue;  // the yield at 0.025 for each observable
//     vector<double> vec_InterceptErr;  // the difference of yield between 0 and
//                                       // 0.025, for each observable
//     // hard code for yield uncertainty 1/3
//     int count_met_uTbins = 0;
//     int count_mT_uTbins = 0;
//     double yield_met_uTbins = 0;
//     double yield_mT_uTbins = 0;
//     int count_color = 0;
//     double mean_chisquared = 0.;
//     double mean_chisquared2 = 0.;
//     // end hard code
//     for (int i = 0; i < int(var.size()); i++) {
//         std::cout << var[i] << " Mean isolation 1 " << (x->at(i))[0] << endl;
//         std::cout << var[i] << " Mean isolation 2 " << (x->at(i))[1] << endl;
//         std::cout << var[i] << " Mean isolation 3 " << (x->at(i))[2] << endl;
//         std::cout << var[i] << " Mean isolation 4 " << (x->at(i))[3] << endl;

//         TGraphErrors *_p =
//             new TGraphErrors(nbin, x->at(i), y->at(i), 0, e->at(i));
//         TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 100.);
//         TFitResultPtr result =
//             _p->Fit(_fl, "S");  // "S" means fit with the statistics returned
//         double chi_squ = result->Chi2();

//         TGraphErrors *_q = (TGraphErrors *)_p->Clone();
//         TF1 *_fl2 = new TF1(var[i].c_str(), "[0]*x + [1] + [2]*x^2", 0, 100.);
//         TFitResultPtr result2 = _q->Fit(_fl2, "S");
//         double chi_squ2 = result2->Chi2();

//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             mean_chisquared += chi_squ / 3.;
//             mean_chisquared2 += chi_squ2 / 3.;
//         }

//         //_p->SetMarkerStyle(4);
//         _p->SetMinimum(0);
//         _p->GetXaxis()->SetRangeUser(0, 1.5);  // test20230419
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             _p->SetMarkerColor(Color[count_color]);
//             _p->SetLineColor(Color[count_color]);
//         }
//         _fl = _p->GetFunction(var[i].c_str());
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             _fl->SetLineColor(Color[count_color]);
//             count_color++;
//         }
//         _fl->SetLineWidth(2.5);
//         _fl->SetRange(0., 1.5);  // test20230419

//         _fl2 = _q->GetFunction(var[i].c_str());
//         _fl2->SetLineColor(kPink + 9);
//         _fl2->SetLineWidth(1.5);
//         _fl2->SetRange(0., 1.5);  // test20230419

//         p->push_back(_p);
//         fl->push_back(_fl);
//         fl2->push_back(_fl2);
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             mg->Add(_p);
//             // mg->Add(_q);
//         }
//         oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
//         oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
//         oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
//         oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;

//         // now check the extrapolated point 0.025 (instead of 0.00)
//         //

//         double _up, _down;

//         _up = _fl->GetParameter(1) + _fl->GetParError(1) +
//               (_fl->GetParameter(0) - _fl->GetParError(0)) * extrap_target;
//         _down = _fl->GetParameter(1) - _fl->GetParError(1) +
//                 (_fl->GetParameter(0) + _fl->GetParError(0)) * extrap_target;
//         double staterr_p0 = fabs(-_fl->GetParError(0)) * extrap_target;
//         double staterr_p1 = fabs(_fl->GetParError(1));
//         if (_up > p1_up)
//             p1_up = _up;
//         if (_down < 0.)
//             _down = 0.;
//         if (_down < p1_down)
//             p1_down = _down;
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             vec_CentralValue.push_back(
//                 _fl->GetParameter(1) +
//                 _fl->GetParameter(0) * extrap_target);  // extrapolate to 0.025
//             vec_InterceptErr.push_back(
//                 _fl->GetParameter(1));  // difference between Y-intercept and
//                                         // central value is the uncertainty
//         }
//         // hard code for yield uncertainty 2/3
//         TString this_var = var[i];
//         if (this_var.BeginsWith("met_u")) {
//             count_met_uTbins++;
//             yield_met_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         } else if (this_var.BeginsWith("mT_u")) {
//             count_mT_uTbins++;
//             yield_mT_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         }
//         // end hard code
//         else {
//             std::cout
//                 << "Only the first 3 observables are used for the linear scan!"
//                 << endl;
//         }

//         oftxt << var[i] << "_CenVal: " << (_up + _down) / 2. << endl;
//         oftxt << var[i]
//               << "_002Err: " << fabs(_fl->GetParameter(0) * extrap_target)
//               << endl;
//         oftxt << var[i] << "_CenErr: " << fabs((_up - _down) / 2.) << endl;
//         oftxt << var[i]
//               << "_StatErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2))
//               << endl;
//         oftxt << std::endl;
//     }

//     // oftxt << "CenVal: "<< (p1_up+p1_down)/2 << std::endl;
//     // oftxt << "Err: "<< (p1_up-p1_down)/2 << std::endl;
//     double output_CenVal = 0.;
//     double output_CenExtrap = 0.;
//     double output_CenSlice = 0.;
//     double output_Err = 0.;
//     for (int i_vec = 0; i_vec < int(vec_CentralValue.size()); i_vec++) {
//         output_CenVal += vec_CentralValue[i_vec];
//     }
//     output_CenVal /= vec_CentralValue.size();
//     for (int i_vec = 0; i_vec < int(vec_InterceptErr.size()); i_vec++) {
//         // if(fabs(vec_CentralValue[i_vec] -
//         // vec_InterceptErr[i_vec])>output_Err)
//         // output_Err=fabs(vec_CentralValue[i_vec] - vec_InterceptErr[i_vec]);
//         output_CenExtrap +=
//             fabs(vec_InterceptErr[i_vec] - vec_CentralValue[i_vec]);
//     }
//     output_CenExtrap /= vec_InterceptErr.size();

//     // hard code for yield uncertainty 3/3
//     if (count_mT_uTbins >= 5) {
//         // if(fabs(yield_mT_uTbins-output_CenVal)>output_Err){
//         if (fabs(yield_mT_uTbins - output_CenVal) > output_CenSlice) {
//             // output_Err=fabs(yield_mT_uTbins - output_CenVal);
//             output_CenSlice = fabs(yield_mT_uTbins - output_CenVal);
//         }
//     }
//     if (count_met_uTbins == 5) {
//         // if(fabs(yield_met_uTbins-output_CenVal)>output_Err){
//         if (fabs(yield_met_uTbins - output_CenVal) > output_CenSlice) {
//             // output_Err=fabs(yield_met_uTbins-output_CenVal);
//             output_CenSlice = fabs(yield_met_uTbins - output_CenVal);
//         }
//     }
//     output_Err = sqrt(pow(output_CenExtrap, 2) + pow(output_CenSlice, 2));
//     // end hard code
//     oftxt << "CenVal: " << output_CenVal << std::endl;  // avg central value
//     oftxt << "CenExtrap: " << output_CenExtrap
//           << std::endl;  // change extrapolation target
//     oftxt << "CenSlice: " << output_CenSlice
//           << std::endl;                           // uT-dependence uncertainty
//     oftxt << "Err: " << output_Err << std::endl;  // quad. sum of 2 sources

//     TLegend *leg = new TLegend(0.7, 0.12, 0.9, 0.32);
//     leg->SetBorderSize(0);
//     leg->SetFillStyle(0);
//     for (int i = 0; i < int(var.size()); i++) {
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             leg->AddEntry(fl->at(i), var[i].c_str(), "L");
//         }
//     }

//     double x1[2];     // x values will be from 1 to 10
//     double y1[2];     // y values will all be 10 (the horizontal line)
//     double y_err[2];  // error bars (uncertainty)
//     x1[0] = 0;
//     x1[1] = 0.5;
//     y1[0] = output_CenVal;
//     y1[1] = output_CenVal;
//     y_err[0] = output_Err;
//     y_err[1] = output_Err;

//     TGraphErrors *unc_graph = new TGraphErrors(2, x1, y1, nullptr, y_err);

//     unc_graph->SetLineColor(kBlue);
//     unc_graph->SetLineWidth(2);
//     unc_graph->SetFillColorAlpha(kBlue, 0.6);
//     unc_graph->SetFillStyle(1001);

//     // for(int i = 0; i< n_var; i++){
//     for (int i = 0; i < int(var.size()); i++) {
//         if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
//             var[i] == "mT") {
//             fl->at(i)->Draw("same");
//             //		fl2->at(i)->Draw("same");
//             //       p->at(i)->Draw("*same, error");
//         }
//     }

//     mg->SetMinimum(0000.);
//     // mg->SetMaximum(8000);

//     mg->Draw("ap");
//     leg->Draw("same");
//     //	unc_graph->Draw("same, 3");
//     mg->GetHistogram()->GetXaxis()->SetLimits(0., 0.5);
//     mg->GetHistogram()->GetXaxis()->SetTitle("Isolation variable");
//     // mg->GetHistogram()->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
//     mg->GetHistogram()->GetYaxis()->SetTitle("Evaluated MJ Yield");
//     mg->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);

//     TLine *verticalLine =
//         new TLine(0.025, mg->GetHistogram()->GetYaxis()->GetXmin(), 0.025,
//                   mg->GetHistogram()->GetYaxis()->GetXmax());
//     verticalLine->SetLineColor(kRed);
//     verticalLine->SetLineStyle(2);
//     verticalLine->SetLineWidth(2);
//     verticalLine->Draw("same");

//     TLatex l;
//     l.SetNDC();
//     l.SetTextFont(43);
//     l.SetTextSize(25);
//     l.SetTextColor(kBlack);
//     l.DrawLatex(0.2, 0.82, "#font[72]{ATLAS}");
//     // l.DrawLatex(0.26,0.82,"#font[42]{Internal}");
//     //  process_string="#scale[0.8]{"+process_string+"}";
//     //  l.DrawLatex(0.2,0.8, process_string);
//     //  if(TSqrtS == "13"){
//     l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
//     std::string chi2_str = "#scale[0.8]{Linear #chi^{2} = " +
//                            std::to_string(int(std::round(mean_chisquared))) +
//                            "}";
//     l.DrawLatex(0.2, 0.7, chi2_str.c_str());
//     std::string chi2_str2 = "#scale[0.8]{Quad. #chi^{2} = " +
//                             std::to_string(int(std::round(mean_chisquared2))) +
//                             "}";
//     //		l.DrawLatex(0.2, 0.64, chi2_str2.c_str());
//     // }
//     // else{
//     // 	l.DrawLatex(0.2,0.8,"#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
//     // }

//     myc->Modified();
//     myc->Update();
//     myc->SaveAs((pt + "LinearFit.pdf").c_str());
//     myc->SaveAs((pt + "LinearFit.C").c_str());
// }




// // Linear fit acrossing ut/vars, for Intersection study

// void MJmodules::fitLinearND(string pt, int n,
//                             std::map<string, vector<Double_t *>> *x,
//                             std::map<string, vector<Double_t *>> *y,
//                             std::map<string, vector<Double_t *>> *e) {

//     ofstream oftxt, oftxt2;
//     oftxt.open((pt + "ScanFitND.txt").c_str(), ofstream::trunc);
//     string var[3] = {"pfo_mT", "pfo_met", "leppt"};
//     int n_var = 3;
//     // int Color[]={2,3,4,6};
//     int Color[] = {1, 2, 3, 4, 28};
//     // int Style[]={24, 26, 34, 27, 28, 29, 30};
//     int Style2[] = {10, 9, 3, 2, 1, 4};
//     TCanvas *myc =
//         new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
//     myc->SetGrid();
//     //   map<string, vector< TGraphErrors *> *>  mg;
//     TMultiGraph *mg = new TMultiGraph();

//     vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
//     vector<TF1 *> *fl = new vector<TF1 *>();
//     double p1_up = -10.;
//     double p1_down = 1e14;
//     int Nset = 0;

//     TLegend *legline = new TLegend(0.5, 0.3, 0.8, 0.5);
//     legline->SetBorderSize(0.);
//     for (auto _map = x->begin(); _map != x->end(); _map++, Nset++) {
//         string _ut = _map->first;
//         //      mg[_map->first] = new vector< TGraphErrors *>();

//         for (int i = 0; i < n_var; i++) {
//             TGraphErrors *_p = new TGraphErrors(n, (_map->second).at(i),
//                                                 ((*y)[_map->first]).at(i), 0,
//                                                 ((*e)[_map->first]).at(i));
//             TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 1.);
//             _p->Fit(_fl);
//             //_p->SetMarkerStyle(Style[Nset]);
//             _p->SetMarkerSize(1.8);
//             _p->SetMarkerColor(Color[i]);
//             _fl = _p->GetFunction(var[i].c_str());
//             _fl->SetLineColor(Color[i]);
//             _fl->SetLineWidth(1.5);
//             _fl->SetLineStyle(Style2[Nset]);
//             _fl->SetRange(0., 50);
//             p->push_back(_p);
//             fl->push_back(_fl);
//             if (i != 2)
//                 mg->Add(_p);
//             //      mg[_map->first]->push_back(_p);
//             if (i == 0) {
//                 TF1 *temp = (TF1 *)_fl->Clone(Form("temp%d", Nset));
//                 temp->SetLineColor(kBlack);
//                 // temp->SetMarkerStyle(Style[Nset]);
//                 legline->AddEntry(temp, _ut.c_str(), "P");
//             }
//             oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
//             oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
//             oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
//             oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;
//             //    oftxt<<std::endl;
//             //    double _up = _fl->GetParameter(1) + _fl->GetParError(1)  ;
//             //    double _down = _fl->GetParameter(1) - _fl->GetParError(1)  ;
//             // std::cout<<_up << " " << _down << " "<< std::endl;
//             //    if(_up>p1_up) p1_up = _up;
//             //    if(_down<0.) _down = 0.;
//             //    if(_down < p1_down) p1_down = _down;
//         }
//     }
//     oftxt << "CenVal: " << (p1_up + p1_down) / 2 << std::endl;
//     oftxt << "Err: " << (p1_up - p1_down) / 2 << std::endl;

//     TLegend *leg = new TLegend(0.7, 0.7, 0.9, 0.9);
//     for (int i = 0; i < n_var; i++)
//         leg->AddEntry(fl->at(i), var[i].c_str(), "L");
//     /*
//      for(int i = 0; i< n_var; i++){
//       fl->at(i)->Draw("same");
//       p->at(i)->Draw("*same");
//       }
//       */
//     //   mg->SetMaximum(45000);
//     //  auto _map2  = (mg.begin())->second;/
//     //  _map2->at(0)->SetMinimum(0.);
//     //  _map2->at(0) ->GetHistogram()->GetXaxis()->SetLimits(0.,50);
//     //  _map2->at(0) ->GetHistogram()->GetXaxis()->SetTitle("ptvarcone/pT[%]");
//     // _map2->at(0) ->GetHistogram()->GetYaxis()->SetTitle("evaluated MJ");
//     //  _map2->at(0) ->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);
//     //  mg->Draw("AP");
//     mg->SetMinimum(0.);

//     mg->Draw("AP");
//     mg->GetXaxis()->SetLimits(0., 50);
//     mg->GetXaxis()->SetTitle("ptvarcone/pT[%]");
//     mg->GetYaxis()->SetTitle("evaluated MJ");
//     mg->GetYaxis()->SetTitleOffset(1.55);
//     leg->Draw("same");
//     legline->Draw("same");

//     //  for(auto _map = mg.begin(); _map!=mg.end(); _map++ ){
//     //  auto _map2 = _map->second;
//     //  for(int i = 0; i < n_var-1; i++){
//     //   _map2->at(i)->Draw("APsame");
//     //  }

//     //}
//     myc->Update();
//     myc->SaveAs((pt + "NDLinearFit.png").c_str());
//     myc->SaveAs((pt + "NDLinearFit.C").c_str());
// }

// void MJmodules::fitLinearNew(string pt, int nbin, vector<string> var,
//                              vector<Double_t *> *x, vector<Double_t *> *y,
//                              vector<Double_t *> *e) {

//     ofstream oftxt, oftxt2;
//     oftxt.open((pt + "ScanFitNew.txt").c_str(), ofstream::trunc);
//     int count_color = 0;
//     int Color[] = {kBlue, kGreen, kBlack, 6, 7, kViolet};
//     TCanvas *myc =
//         new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
//     myc->SetGrid();
//     TMultiGraph *mg = new TMultiGraph();
//     vector<TF1 *> *fl = new vector<TF1 *>();

//     double p1_up = -10.;
//     double p1_down = 1e14;
//     vector<double> vec_CentralValue;
//     vector<double> vec_InterceptErr;
//     vector<TString> vec_var;
//     double yield_mT_uTbins = 0;
//     double yield_mT_lEta1_uTbins = 0;
//     double yield_mT_lEta2_uTbins = 0;
//     double yield_mT_lEta3_uTbins = 0;
//     double yield_mT_lEta4_uTbins = 0;

//     double yield_ptl_uTbins = 0;
//     double yield_ptl_lEta1_uTbins = 0;
//     double yield_ptl_lEta2_uTbins = 0;
//     double yield_ptl_lEta3_uTbins = 0;
//     double yield_ptl_lEta4_uTbins = 0;

//     Double_t *x_summed = new Double_t[4];
//     Double_t *y_summed = new Double_t[4];
//     Double_t *e_summed = new Double_t[4];

//     // Initialize the array to zero
//     std::fill(x_summed, x_summed + 4, 0.0);
//     std::fill(y_summed, y_summed + 4, 0.0);
//     std::fill(e_summed, e_summed + 4, 0.0);

//     for (int i = 0; i < int(var.size()); i++) {

//         TGraphErrors *_p =
//             new TGraphErrors(nbin, x->at(i), y->at(i), 0, e->at(i));
//         TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 100.);
//         _p->Fit(_fl);
//         _p->SetMinimum(0);
//         _p->GetXaxis()->SetRangeUser(0, 1.5);
//         _fl = _p->GetFunction(var[i].c_str());
//         _fl->SetRange(0., 1.5);
//         fl->push_back(_fl);

//         oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
//         oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
//         oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
//         oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;

//         TString this_var2 = var[i];
//         if (this_var2.BeginsWith("ptl_lEta4")) {
//             _p->SetMarkerColor(Color[count_color]);
//             _p->SetLineColor(Color[count_color]);
//             _fl->SetLineColor(Color[count_color]);
//             _fl->SetLineWidth(2);
//             count_color += 1;
//             mg->Add(_p);
//         }

//         double _up, _down;

//         _up = _fl->GetParameter(1) + _fl->GetParError(1) +
//               (_fl->GetParameter(0) - _fl->GetParError(0)) * extrap_target;
//         _down = _fl->GetParameter(1) - _fl->GetParError(1) +
//                 (_fl->GetParameter(0) + _fl->GetParError(0)) * extrap_target;
//         double staterr_p0 = fabs(-_fl->GetParError(0)) * extrap_target;
//         double staterr_p1 = fabs(_fl->GetParError(1));
//         if (_up > p1_up)
//             p1_up = _up;
//         if (_down < 0.)
//             _down = 0.;
//         if (_down < p1_down)
//             p1_down = _down;
//         if (var[i] == "muPt" || var[i] == "elPt" || var[i] == "ptl_lEta1" ||
//             var[i] == "ptl_lEta2" || var[i] == "ptl_lEta3" ||
//             var[i] == "ptl_lEta4" || var[i] == "mT" || var[i] == "mT_lEta1" ||
//             var[i] == "mT_lEta2" || var[i] == "mT_lEta3" ||
//             var[i] == "mT_lEta4") {
//             vec_var.push_back(var[i]);
//             vec_CentralValue.push_back(
//                 _fl->GetParameter(1) +
//                 _fl->GetParameter(0) * extrap_target);  // extrapolate to 0.025
//             vec_InterceptErr.push_back(
//                 _fl->GetParameter(1));  // difference between Y-intercept and
//                                         // central value is the uncertainty
//         }

//         TString this_var = var[i];
//         if (this_var.BeginsWith("mT_u"))
//             yield_mT_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("mT_lEta1_u"))
//             yield_mT_lEta1_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("mT_lEta2_u"))
//             yield_mT_lEta2_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("mT_lEta3_u"))
//             yield_mT_lEta3_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("mT_lEta4_u"))
//             yield_mT_lEta4_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;

//         if (this_var.BeginsWith("ptl_u"))
//             yield_ptl_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("ptl_lEta1_u"))
//             yield_ptl_lEta1_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("ptl_lEta2_u"))
//             yield_ptl_lEta2_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("ptl_lEta3_u"))
//             yield_ptl_lEta3_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;
//         else if (this_var.BeginsWith("ptl_lEta4_u")) {
//             yield_ptl_lEta4_uTbins +=
//                 _fl->GetParameter(1) + _fl->GetParameter(0) * extrap_target;

//             for (size_t j = 0; j < 4; ++j) {
//                 // Double_t* temp = new Double_t[size];
//                 x_summed[j] = x->at(i)[j];
//                 y_summed[j] = y->at(i)[j] + y_summed[j];
//                 e_summed[j] = sqrt(pow(e->at(i)[j], 2) + +pow(e_summed[j], 2));
//             }
//         }

//         oftxt << var[i] << "_CenVal: " << (_up + _down) / 2. << endl;
//         oftxt << var[i]
//               << "_002Err: " << fabs(_fl->GetParameter(0) * extrap_target)
//               << endl;
//         oftxt << var[i] << "_CenErr: " << fabs((_up - _down) / 2.) << endl;
//         oftxt << var[i]
//               << "_StatErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2))
//               << endl;
//         oftxt << var[i] << "_TotErr: "
//               << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2) +
//                       fabs(_fl->GetParameter(0) * extrap_target))
//               << endl;
//         oftxt << std::endl;
//     }

//     TGraphErrors *_p2 = new TGraphErrors(nbin, x_summed, y_summed, 0, e_summed);
//     TF1 *_fl2 = new TF1("summed_ut_slices", "x ++ 1", 0, 100.);
//     _p2->Fit(_fl2);
//     _p2->SetMinimum(0);
//     _p2->GetXaxis()->SetRangeUser(0, 1.5);
//     _fl2 = _p2->GetFunction("summed_ut_slices");
//     _fl2->SetRange(0., 1.5);
//     _p2->SetMarkerColor(kBlack);
//     _p2->SetLineColor(kBlack);
//     _fl2->SetLineColor(kBlack);
//     _fl2->SetLineWidth(2);
//     mg->Add(_p2);

//     TLegend *leg = new TLegend(0.7, 0.32, 0.9, 0.62);
//     leg->SetBorderSize(0);
//     leg->SetFillStyle(0);
//     for (int i = 0; i < int(var.size()); i++) {
//         TString this_var1 = var[i];
//         if (this_var1.BeginsWith("ptl_lEta4")) {
//             leg->AddEntry(fl->at(i), var[i].c_str(), "L");
//         }
//     }
//     leg->AddEntry(_fl2, "Summed u_{T} Slices", "L");

//     mg->Draw("ap");
//     leg->Draw("same");
//     mg->GetHistogram()->GetXaxis()->SetLimits(0., 0.5);
//     mg->GetHistogram()->GetXaxis()->SetTitle("Isolation variable");
//     mg->GetHistogram()->GetYaxis()->SetTitle("Evaluated MJ Yield");
//     mg->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);
//     TLine *verticalLine =
//         new TLine(0.025, mg->GetHistogram()->GetYaxis()->GetXmin(), 0.025,
//                   mg->GetHistogram()->GetYaxis()->GetXmax());
//     verticalLine->SetLineColor(kRed);
//     verticalLine->SetLineStyle(2);
//     verticalLine->SetLineWidth(2);
//     verticalLine->Draw("same");

//     TLatex l;
//     l.SetNDC();
//     l.SetTextFont(43);
//     l.SetTextSize(25);
//     l.SetTextColor(kBlack);
//     l.DrawLatex(0.2, 0.82, "#font[72]{ATLAS}");
//     l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");

//     myc->Modified();
//     myc->Update();
//     myc->SaveAs((pt + "LinearFit2.pdf").c_str());

//     oftxt << "================================================================="
//              "===================="
//           << endl;

//     for (int i = 0; i < int(vec_CentralValue.size()); i++) {

//         double yield_ut_bins = 0;
//         if (vec_var[i] == "mT")
//             yield_ut_bins = yield_mT_uTbins;
//         else if (vec_var[i] == "mT_lEta1")
//             yield_ut_bins = yield_mT_lEta1_uTbins;
//         else if (vec_var[i] == "mT_lEta2")
//             yield_ut_bins = yield_mT_lEta2_uTbins;
//         else if (vec_var[i] == "mT_lEta3")
//             yield_ut_bins = yield_mT_lEta3_uTbins;
//         else if (vec_var[i] == "mT_lEta4")
//             yield_ut_bins = yield_mT_lEta4_uTbins;
//         else if (vec_var[i] == "muPt" || vec_var[i] == "elPt")
//             yield_ut_bins = yield_ptl_uTbins;
//         else if (vec_var[i] == "ptl_lEta1")
//             yield_ut_bins = yield_ptl_lEta1_uTbins;
//         else if (vec_var[i] == "ptl_lEta2")
//             yield_ut_bins = yield_ptl_lEta2_uTbins;
//         else if (vec_var[i] == "ptl_lEta3")
//             yield_ut_bins = yield_ptl_lEta3_uTbins;
//         else if (vec_var[i] == "ptl_lEta4")
//             yield_ut_bins = yield_ptl_lEta4_uTbins;

//         double output_CenSlice = fabs(yield_ut_bins - vec_CentralValue[i]);
//         double output_CenExtrap =
//             fabs(vec_InterceptErr[i] - vec_CentralValue[i]);
//         double output_Err =
//             sqrt(pow(output_CenExtrap, 2) + pow(output_CenSlice, 2));

//         oftxt << vec_var[i] << "_CenVal: " << vec_CentralValue[i]
//               << std::endl;  // avg central value
//         oftxt << vec_var[i] << "_CenExtrap: " << output_CenExtrap
//               << std::endl;  // change extrapolation target
//         oftxt << vec_var[i] << "_CenSlice: " << output_CenSlice
//               << std::endl;  // uT-dependence uncertainty
//         oftxt << vec_var[i] << "_Err: " << output_Err
//               << std::endl;  // quad. sum of 2 sources
//         oftxt << std::endl;
//     }

//     // double output_CenVal=0.;
//     // double output_CenExtrap=0.;
//     // double output_CenSlice=0.;
//     // double output_Err=0.;
//     // for(int i_vec=0;i_vec<int(vec_CentralValue.size());i_vec++){
//     //   output_CenVal+=vec_CentralValue[i_vec];
//     // }
//     // output_CenVal/=vec_CentralValue.size();
//     // for(int i_vec=0;i_vec<int(vec_InterceptErr.size());i_vec++){
//     //   //if(fabs(vec_CentralValue[i_vec] -
//     //   vec_InterceptErr[i_vec])>output_Err)
//     //   output_Err=fabs(vec_CentralValue[i_vec] - vec_InterceptErr[i_vec]);
//     //   output_CenExtrap+=fabs(vec_InterceptErr[i_vec]-vec_CentralValue[i_vec]);
//     // }
//     // output_CenExtrap/=vec_InterceptErr.size();

//     // //hard code for yield uncertainty 3/3
//     // if(count_mT_uTbins>=5){
//     //   //if(fabs(yield_mT_uTbins-output_CenVal)>output_Err){
//     //   if(fabs(yield_mT_uTbins-output_CenVal)>output_CenSlice){
//     // 	//output_Err=fabs(yield_mT_uTbins - output_CenVal);
//     // 	output_CenSlice=fabs(yield_mT_uTbins - output_CenVal);
//     //   }
//     // }
//     // if(count_met_uTbins==5){
//     //   //if(fabs(yield_met_uTbins-output_CenVal)>output_Err){
//     //   if(fabs(yield_met_uTbins-output_CenVal)>output_CenSlice){
//     // 	//output_Err=fabs(yield_met_uTbins-output_CenVal);
//     // 	output_CenSlice=fabs(yield_met_uTbins-output_CenVal);
//     //   }
//     // }
//     // output_Err=sqrt(pow(output_CenExtrap,2)+pow(output_CenSlice,2));
//     // //end hard code
//     // oftxt << "CenVal: "<< output_CenVal << std::endl; // avg central value
//     // oftxt << "CenExtrap: "<< output_CenExtrap <<std::endl;// change
//     // extrapolation target oftxt << "CenSlice: " << output_CenSlice
//     // <<std::endl;// uT-dependence uncertainty oftxt << "Err: "<< output_Err <<
//     // std::endl;// quad. sum of 2 sources
// }

#endif