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
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone(Form("hist_ew_CR_tight_%d", (int)hist_ew_CR_tight_vec.size()));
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
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone(Form("hist_ew_CR_loose_%d", (int)hist_ew_CR_loose_vec.size()));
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

    goNormalization(Tvar);  // normalize the MJ in FR to SR

    goUncertainty();  // Uncertainties

    goScan();
    goPlot(Tvar, TSqrtS, Tch);
    goWriteOut();
}

//---------------------------------------------------------------------------------------------------
// Perform Fit
void MJmodules::goFit() {  // do the fit in all CRs and store result in val_fit_vec

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::map<std::string, float> *_tempfit = nullptr;
        cout << "----------------------------------------------------------------" << endl;
        cout << "Isolation fit in [" << 0.1 + i * 0.1 << ", " << 0.2 + i * 0.1 << "]" << endl;
        if (isRooFit)
            _tempfit = doRooFit(hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i),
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
void MJmodules::goNormalization(TString Tvar) {  // do the normalizat(i)on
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

        TH1D *_normalMJ = (TH1D *)(hist_mj_CR_tight_vec.at(i))->Clone(Form("normalized_MJ_%d", i));
        CleanNegative(_normalMJ);
        if (Tvar.Contains("_uT") || Tvar.Contains("_lEta")) {
            float xmin = 0.;
            if (Tvar.Contains("mT")) {
                xmin = 50000.0;
            }
            if (Tvar.Contains("ptl") || Tvar.Contains("ptn")) {
                xmin = 25000.0;
            }
            CustomSmooth(_normalMJ, xmin);
        }

        if (_normalMJ->Integral() != 0) {
            _normalMJ->Scale((*_fitmap)[fit_mj_str] / _normalMJ->Integral());
        }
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

float MJmodules::DivideUnc_Calculator(float ctr1, float err1, float ctr2, float err2) {
    return fabs(ctr1 / ctr2 * sqrt(pow(err1 / ctr1, 2) + pow(err2 / ctr2, 2)));
}

//---------------------------------------------------------------------------------------------------
// Scanning

void MJmodules::goScan() {  // do the Scan

    gErrorIgnoreLevel = kWarning;
    int n = val_fit_vec.size();
    Float_t *_x = new Float_t[n];
    Float_t *_y = new Float_t[n];
    Float_t *_e = new Float_t[n];
    for (int i = 0; i < n; i++) {
        _x[i] = (*(val_CR_vec.at(i)))[iso_mid_str];
        _y[i] = (*(val_fit_vec.at(i)))[mj_normalized_str] / (*(val_fit_vec.at(i)))[fit_mj_str];
        _e[i] = (*(val_fit_vec.at(i)))[mj_normalized_total_err_str] / (*(val_fit_vec.at(i)))[fit_mj_str];
        // only consider stat error of the templates as well as the uncertainty of the fit parameter
    }
    cout << "----------------------------------------------------------------" << endl;
    cout << "Scanning" << endl;

    TGraphErrors *_p = new TGraphErrors(n, _x, _y, 0, _e);
    _p->SetTitle("");
    _p->GetXaxis()->SetLimits(0, 0.5);  // test20230419
    //_p->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    _p->GetXaxis()->SetTitle("Isolation variable");
    _p->GetYaxis()->SetTitle("#varepsilon");
    _p->SetMinimum(0);
    TF1 *_fl = new TF1("FitFunction", "x ++ 1", 0, 1.);
    _p->Fit(_fl);
    _p->SetMarkerStyle(9);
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
    TCanvas *SCan = new TCanvas("Scan", "Fitting TGraphErrors with linear functions");
    SCan->SetGrid();
    _p->Draw("ap, error");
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
    // SCan->SaveAs((outpath + "/Scan.png").c_str());
    SCan->SaveAs((outpath + "/Scan.pdf").c_str());

    val_Scan[p0_str] = _fl->GetParameter(0);
    val_Scan[p0_err_str] = _fl->GetParError(0);
    val_Scan[p1_str] = _fl->GetParameter(1);
    val_Scan[p1_err_str] = _fl->GetParError(1);
}

// #####################################################################################################################################
// Plotting
// #####################################################################################################################################

void MJmodules::goPlot(TString Tvar, TString TSqrtS, TString Tch) {  // draw some plot

    gErrorIgnoreLevel = kWarning;  // ignore messages while plotting
    system(("mkdir -p " + outpath).c_str());

    //---------------------------------------------------------------------------------------------------
    // Fit Region plot

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        if (i > 0) {
            continue;
        }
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
        TH1D *hist_mj_FR = (TH1D *)(hist_mj_CR_loose_vec.at(i))->Clone(Form("hist_mj_FR_%d", i));
        hist_mj_FR->Scale((*(val_fit_vec.at(i)))[fit_mj_str] / hist_mj_FR->Integral());

        hist_mj_FR->SetLineColor(kBlack);
        hist_mj_FR->SetFillColor(kViolet + 4);

        leg->AddEntry(hist_data_FR, "Data, low #mu");

        TH1D *hist_postfit = (TH1D *)hist_mj_FR->Clone(
            "hist_postfit");  // get the total postfit distribution for chi2

        int color[] = {13, kCyan + 1, kOrange,
                       kGreen, kBlue, kPink + 10};  // backup colors
        int ncolor = 0;
        vector<TString> vec_TString;
        vector<TH1D *> vec_TH1D;
        TString process_string = "";

        for (std::map<std::string, TH1D *>::iterator hist_iter = hist_mcmap_FR.begin();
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
            hist_postfit->Add(hist_temp);  // get the total postfit distribution for chi2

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
        double show_chi2 = hist_data_FR->Chi2Test(hist_postfit, "CHI2,UW");  // get the chi2 value
        int show_ndf = show_chi2 / (hist_data_FR->Chi2Test(hist_postfit, "CHI2/NDF,UW")) + 0.5;

        TH1D *aux_chi = new TH1D("aux_chi2" + TString::Itoa(i, 10) + "_" +
                                     process_string + Tvar + TSqrtS,
                                 "aux_chi2", 100, 0, 100);
        aux_chi->SetFillColor(0);
        aux_chi->SetLineColor(0);
        aux_chi->SetMarkerColor(0);
        leg->AddEntry(aux_chi, Form("#chi^{2}/dof = %i/%i", int(show_chi2 + 0.5), show_ndf));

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

        // pad1->SetLogy();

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
        } else if (Tvar.Contains("ptl") && !(Tvar.Contains("ptn"))) {
            hratio->GetXaxis()->SetRangeUser(25.e3, 100.e3);
            hratio->GetXaxis()->SetTitle("p_{T} [GeV]");
        } else if (Tvar.Contains("uT")) {
            hratio->GetXaxis()->SetTitle("u_{T} [GeV]");
        } else if (Tvar.Contains("Eta_") || Tvar.Contains("EtaSF")) {
            hratio->GetXaxis()->SetTitle("#eta");
        } else if (Tvar.Contains("Phi")) {
            hratio->GetXaxis()->SetTitle("#phi");
        } else if (Tvar.Contains("SETUE")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T}-u_{T} [GeV]");
        } else if (Tvar.Contains("SET")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T} [GeV]");
        } else if (Tvar.Contains("WpT")) {
            hratio->GetXaxis()->SetTitle("W p_{T} [GeV]");
        } else if (Tvar.Contains("uPar")) {
            hratio->GetXaxis()->SetTitle("u_{#parallel}[GeV]");
        } else if (Tvar.Contains("uPerp")) {
            hratio->GetXaxis()->SetTitle("u_{#perp} [GeV]");
        }

        if (Tvar.Contains("mT") || Tvar.Contains("Pt") ||
            Tvar.Contains("ptn") || Tvar.Contains("ptl") || Tvar.Contains("uT") ||
            Tvar.Contains("SET") || Tvar.Contains("uPar") || Tvar.Contains("uPerp")) {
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
        // FRCan->SaveAs((outpath + "/FR.C").c_str());
    }

    //---------------------------------------------------------------------------------------------------
    // Signal Region plot

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        if (i > 0) {
            continue;
        }
        TCanvas *SRCan = new TCanvas(Form("SRCan_%d", i), "Data MC Compare SR", 850, 650);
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

        TH1D *hist_mj_SR = (TH1D *)(hist_mj_normalized_vec.at(i))->Clone(Form("hist_mj_SR_%d", i));
        hist_mj_SR->Scale(std::max(val_Scan[p1_str] + extrap_target * val_Scan[p0_str], 0.));

        hist_mj_SR->SetLineColor(kBlack);
        hist_mj_SR->SetFillColor(kViolet + 4);

        leg->AddEntry(hist_data_SR, "Data, low #mu");

        TH1D *hist_postfit = (TH1D *)hist_mj_SR->Clone(
            "hist_postfit");  // get the total postfit distribution for chi2

        int color[] = {13, kCyan + 1, kOrange,
                       kGreen, kBlue, kPink + 10};  // backup colors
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
        } else if ((Tvar.Contains("Pt") || Tvar.Contains("ptl")) && !(Tvar.Contains("ptn"))) {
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
        int show_ndf = show_chi2 / (hist_data_SR->Chi2Test(hist_postfit, "CHI2/NDF,UW")) + 0.5;

        TH1D *aux_chi = new TH1D("SRaux_chi2" + TString::Itoa(i, 10) + "_" +
                                     process_string + Tvar + TSqrtS,
                                 "aux_chi2", 100, 0, 100);
        aux_chi->SetFillColor(0);
        aux_chi->SetLineColor(0);
        aux_chi->SetMarkerColor(0);
        leg->AddEntry(aux_chi, Form("#chi^{2}/dof = %i/%i", int(show_chi2 + 0.5), show_ndf));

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
        } else if (Tvar.Contains("Eta_") || Tvar.Contains("EtaSF")) {
            hratio->GetXaxis()->SetTitle("#eta");
        } else if (Tvar.Contains("Phi")) {
            hratio->GetXaxis()->SetTitle("#phi");
        } else if (Tvar.Contains("SETUE")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T}-u_{T} [GeV]");
        } else if (Tvar.Contains("SET")) {
            hratio->GetXaxis()->SetTitle("#Sigma E_{T} [GeV]");
        } else if (Tvar.Contains("WpT")) {
            hratio->GetXaxis()->SetTitle("W p_{T} [GeV]");
        } else if (Tvar.Contains("uPar")) {
            hratio->GetXaxis()->SetTitle("u_{#parallel}[GeV]");
        } else if (Tvar.Contains("uPerp")) {
            hratio->GetXaxis()->SetTitle("u_{#perp} [GeV]");
        }

        if (Tvar.Contains("mT") || Tvar.Contains("Pt") ||
            Tvar.Contains("ptn") || Tvar.Contains("ptl") || Tvar.Contains("uT") ||
            Tvar.Contains("SET") || Tvar.Contains("uPar") || Tvar.Contains("uPerp")) {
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

        SRCan->Update();
        SRCan->SaveAs((outpath + "/SR.pdf").c_str());
        // SRCan->SaveAs((outpath + "/SR.C").c_str());
    }
}

// #####################################################################################################################################
// Write Out
// #####################################################################################################################################

void MJmodules::goWriteOut() {
    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {
        std::string _tempdir = outpath + "/" + Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str], (*(val_CR_vec.at(i)))[iso_up_str]);
        std::ofstream oftxt;
        oftxt.open(_tempdir + "_MJoutput.txt", std::ofstream::trunc);
        oftxt << "CR_Loose_data: " << (hist_data_CR_loose_vec.at(i))->Integral() << std::endl;
        oftxt << "CR_Loose_ew: " << (hist_ew_CR_loose_vec.at(i))->Integral() << std::endl;
        oftxt << "CR_Loose_MJ: " << ((hist_mj_CR_loose_vec.at(i))->Integral()) << std::endl;
        oftxt << "CR_Loose_MJ_stat_err: " << (*val_fit_vec.at(i))[mj_stat_err_CR_loose_str] << std::endl;
        oftxt << "CR_Loose_MJ_eff_err: " << (*val_fit_vec.at(i))[mj_eff_err_CR_loose_str] << std::endl;
        oftxt << "CR_Loose_MJ_lumi_err: " << (*val_fit_vec.at(i))[mj_lumi_err_CR_loose_str] << std::endl;
        oftxt << std::endl;
        oftxt << "Data_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_data_str] << std::endl;
        oftxt << "MC_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_ew_str] << std::endl;
        oftxt << "MJ_FR_fitrange: " << (*val_fit_vec.at(i))[fitrange_mj_str] << std::endl;
        // oftxt << "EW factor debug: "<< (*val_fit_vec.at(i))[debug_ew_free] << std::endl;
        // oftxt << "MJ factor debug: "<< (*val_fit_vec.at(i))[debug_mj_free] << std::endl;
        oftxt << "EW_fraction: " << (*val_fit_vec.at(i))[ew_frac_str] << std::endl;
        oftxt << "MJ_fraction: " << (*val_fit_vec.at(i))[mj_frac_str] << std::endl;
        oftxt << "MJ_fraction_err: " << (*val_fit_vec.at(i))[mj_frac_err_str] << std::endl;
        oftxt << "EW_scale: " << (*val_fit_vec.at(i))[fit_ew_scale_str] << std::endl;
        oftxt << "EW_scale_err: " << (*val_fit_vec.at(i))[fit_ew_scale_err_str] << std::endl;
        oftxt << "MJ_scale: " << (*val_fit_vec.at(i))[fit_mj_scale_str] << std::endl;
        oftxt << "MJ_scale_err: " << (*val_fit_vec.at(i))[fit_mj_scale_err_str] << std::endl;
        oftxt << "MJ_FR: " << (*val_fit_vec.at(i))[fit_mj_str] << std::endl;
        oftxt << "MJ_FR_err: " << (*val_fit_vec.at(i))[fit_mj_err_str] << std::endl;
        oftxt << std::endl;

        oftxt << "CR_Tight_data: " << (hist_data_CR_tight_vec.at(i))->Integral() << std::endl;
        oftxt << "CR_Tight_ew: " << (hist_ew_CR_tight_vec.at(i))->Integral() << std::endl;
        oftxt << "CR_Tight_MJ: " << (hist_mj_CR_tight_vec.at(i))->Integral() << std::endl;
        oftxt << "CR_Tight_MJ_stat_err: " << (*val_fit_vec.at(i))[mj_stat_err_CR_tight_str] << std::endl;
        oftxt << "CR_Tight_MJ_eff_err: " << (*val_fit_vec.at(i))[mj_eff_err_CR_tight_str] << std::endl;
        oftxt << "CR_Tight_MJ_lumi_err: " << (*val_fit_vec.at(i))[mj_lumi_err_CR_tight_str] << std::endl;
        oftxt << std::endl;

        oftxt << "Extrapolation_factor: " << (*val_fit_vec.at(i))[mj_extrapolation_factor_str] << std::endl;
        oftxt << "Extrapolation_factor_stat_err: " << (*val_fit_vec.at(i))[extrapolation_factor_stat_err_str] << std::endl;
        oftxt << "Extrapolation_factor_lumi_err: " << (*val_fit_vec.at(i))[extrapolation_factor_lumi_err_str] << std::endl;
        oftxt << "Extrapolation_factor_eff_err: " << (*val_fit_vec.at(i))[extrapolation_factor_eff_err_str] << std::endl;
        oftxt << "Extrapolation_factor_total_err: " << (*val_fit_vec.at(i))[extrapolation_factor_total_err_str] << std::endl;

        oftxt << "Isolation_mean: " << (*(val_CR_vec.at(i)))[iso_mid_str] << std::endl;

        oftxt << "MJ_normalized: " << (*val_fit_vec.at(i))[mj_normalized_str] << std::endl;
        oftxt << "MJ_normalized_fit_err: " << (*val_fit_vec.at(i))[mj_normalized_fit_err_str] << std::endl;
        oftxt << "MJ_normalized_stat_err: " << (*val_fit_vec.at(i))[mj_normalized_stat_err_str] << std::endl;
        oftxt << "MJ_normalized_eff_err: " << (*val_fit_vec.at(i))[mj_normalized_eff_err_str] << std::endl;
        oftxt << "MJ_normalized_lumi_err: " << (*val_fit_vec.at(i))[mj_normalized_lumi_err_str] << std::endl;
        oftxt << "MJ_normalized_Xs_err: " << (*val_fit_vec.at(i))[mj_normalized_Xs_err_str] << std::endl;
        oftxt << "MJ_normalized_total_err: " << (*val_fit_vec.at(i))[mj_normalized_total_err_str] << std::endl;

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

std::map<std::string, float> *MJmodules::doRooFit(
    TH1D *hdata,
    TH1D *hew,
    TH1D *hmj,
    float fitval_down,
    float fitval_up) {
    auto *fitresult = new std::map<std::string, float>();

    RooMsgService::instance().setGlobalKillBelow(RooFit::WARNING);  // disable print of fit settings

    // --------------------------------------------------
    // Fit range bins
    // --------------------------------------------------
    int fitbin_down = hdata->FindBin(fitval_down);
    int fitbin_up = hdata->FindBin(fitval_up) - 1;

    // --------------------------------------------------
    // Clone templates so originals are untouched
    // --------------------------------------------------
    TH1D *hew_fit = (TH1D *)hew->Clone("hew_fit");
    TH1D *hmj_fit = (TH1D *)hmj->Clone("hmj_fit");

    hew_fit->SetDirectory(nullptr);
    hmj_fit->SetDirectory(nullptr);

    // --------------------------------------------------
    // Protect against empty bins (important for RooHistPdf)
    // --------------------------------------------------
    for (int i = 1; i <= hew_fit->GetNbinsX(); ++i) {
        if (hew_fit->GetBinContent(i) <= 0)
            hew_fit->SetBinContent(i, 1e-6);
        if (hmj_fit->GetBinContent(i) <= 0)
            hmj_fit->SetBinContent(i, 1e-6);
    }

    // --------------------------------------------------
    // Normalize templates to UNITY IN FIT RANGE
    // --------------------------------------------------
    double intEW = hew_fit->Integral(fitbin_down, fitbin_up);
    double intMJ = hmj_fit->Integral(fitbin_down, fitbin_up);

    if (intEW > 0)
        hew_fit->Scale(1.0 / intEW);
    if (intMJ > 0)
        hmj_fit->Scale(1.0 / intMJ);

    // --------------------------------------------------
    // Observable
    // --------------------------------------------------
    RooRealVar x("x", "x", fitval_down, fitval_up);

    // --------------------------------------------------
    // Data & templates as RooDataHist
    // --------------------------------------------------
    RooDataHist data("data", "data", x, hdata);
    RooDataHist ew("ew", "ew", x, hew_fit);
    RooDataHist mj("mj", "mj", x, hmj_fit);

    // --------------------------------------------------
    // PDFs (shape only!)
    // --------------------------------------------------
    RooHistPdf pdfEW("pdfEW", "EW pdf", x, ew);
    RooHistPdf pdfMJ("pdfMJ", "MJ pdf", x, mj);

    // --------------------------------------------------
    // Nominal yields IN FIT RANGE
    // --------------------------------------------------
    double nData = hdata->Integral(fitbin_down, fitbin_up);
    double nEW = hew->Integral(fitbin_down, fitbin_up);
    double nMJ = hmj->Integral(fitbin_down, fitbin_up);

    // --------------------------------------------------
    // Extended fit parameters (yields)
    // --------------------------------------------------
    RooRealVar nEW_fit("nEW_fit", "EW yield", nEW, 0.5 * nEW, 3.0 * nEW);
    RooRealVar nMJ_fit("nMJ_fit", "MJ yield", nMJ, 0. * nMJ, 100.0 * nMJ);

    // --------------------------------------------------
    // Model
    // --------------------------------------------------
    RooAddPdf model(
        "model", "EW + MJ model",
        RooArgList(pdfEW, pdfMJ),
        RooArgList(nEW_fit, nMJ_fit));

    // --------------------------------------------------
    // Fit
    // --------------------------------------------------
    RooFitResult *rf = model.fitTo(
        data,
        RooFit::Extended(true),
        RooFit::Range(fitval_down, fitval_up),
        RooFit::Save(true),
        RooFit::MaxCalls(10000),
        RooFit::Verbose(false),
        RooFit::PrintLevel(-1)  // set to 1 for debugging
    );

    rf->Print("v");

    // Debug
    // std::cout << "nData = " << nData << std::endl;
    // std::cout << "MINUIT status = " << rf->status() << std::endl; // should be 0
    // std::cout << "covQual = " << rf->covQual() << std::endl; // should be 3
    // std::cout << "EDM = " << rf->edm() << std::endl; // should be small (estimated distance to minimum)

    // --------------------------------------------------
    // Extract results
    // --------------------------------------------------
    double ew_yield = nEW_fit.getVal();
    double mj_yield = nMJ_fit.getVal();
    double ew_err = nEW_fit.getError();
    double mj_err = nMJ_fit.getError();

    (*fitresult)[fit_mj_str] = mj_yield;
    (*fitresult)[fit_mj_err_str] = mj_err;

    (*fitresult)[ew_frac_str] = ew_yield / (ew_yield + mj_yield);
    (*fitresult)[mj_frac_str] = mj_yield / (ew_yield + mj_yield);
    (*fitresult)[ew_err_str] = ew_err / (ew_yield + mj_yield);
    (*fitresult)[mj_frac_err_str] = mj_err / (ew_yield + mj_yield);

    (*fitresult)[fit_mj_scale_str] = mj_yield / nMJ;
    (*fitresult)[fit_mj_scale_err_str] = mj_err / nMJ;
    (*fitresult)[fit_ew_scale_str] = ew_yield / nEW;
    (*fitresult)[fit_ew_scale_err_str] = ew_err / nEW;

    (*fitresult)[fitrange_data_str] = nData;
    (*fitresult)[fitrange_ew_str] = nEW;
    (*fitresult)[fitrange_mj_str] = nMJ;

    return fitresult;
}

std::map<std::string, float> *MJmodules::doTFractionFit(TH1D *hdata, TH1D *hew, TH1D *hmj, float fitval_down, float fitval_up) {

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

vector<TH1D *> doShapeCorrection(vector<TH1D *> vec_input) {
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
    if (!(Tvar.Contains("_uT"))) {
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
    map<string, float> Nmj, map<string, float> err_Extrap,
    map<string, float> err_Fit, map<string, float> err_Qua, map<string, float> err_Tot, string outpath,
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

            hist_mj_antiiso_moved[var_temp].push_back((TH1D *)(hist_data_antiiso_moved[var_temp]).at(j)->Clone((Form("mj_antiiso_%d", j) + var_temp).c_str()));
            hist_mj_antiiso_moved[var_temp].at(j)->Add(hist_mc_antiiso_moved[var_temp].at(j), -1.);
            CleanNegative(hist_mj_antiiso[var_temp].at(j));
            CleanNegative(hist_mj_antiiso_moved[var_temp].at(j));

            // Smoothing
            if (var_temp.find("_uT") != std::string::npos || var_temp.find("_lEta") != std::string::npos) {
                float xmin = 0.;
                if (var_temp.find("mT") != std::string::npos) {
                    xmin = 50000.0;
                }
                if (var_temp.find("ptl") != std::string::npos || var_temp.find("ptn") != std::string::npos) {
                    xmin = 25000.0;
                }
                CustomSmooth(hist_mj_antiiso[var_temp].at(j), xmin);
                CustomSmooth(hist_mj_antiiso_moved[var_temp].at(j), xmin);
            }

            hist_mj_antiiso[var_temp].at(j)->Scale(1. / hist_mj_antiiso[var_temp].at(j)->Integral(0, -1));
            hist_mj_antiiso_moved[var_temp].at(j)->Scale(1. / hist_mj_antiiso_moved[var_temp].at(j)->Integral(0, -1));
        }

        // Nominal distribution
        mjzero[var_temp] = (TH1D *)hist_mj_antiiso[var_temp].at(0)->Clone(Form("mjzero_obs%d", i_obs));

        if (var_temp.find("_uT") != std::string::npos) {

            // Shape variation on slice moved by 0.5
            mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));

            // Shape variation based on average
            // mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));
            // mjdelta[var_temp]->Scale(0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(1), 0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(2), 0.25);
            // mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(3), 0.25);

            // std::cout << "No shape extrapolation for " << var_temp <<endl;
        } else {
            // Applying shape correction
            mjzero[var_temp]->Scale(1.25);
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(2), -0.25);
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(1), 0.25);
            mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(3), -0.25);

            // Shape variation based extrapolation with slices moved by 0.5
            mjdelta[var_temp] = (TH1D *)hist_mj_antiiso_moved[var_temp].at(0)->Clone(Form("mjdelta_obs%d", i_obs));
            mjdelta[var_temp]->Scale(1 + 0.25 * 1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(1), 0.25 * 1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(2), -0.25 * 1.5);
            mjdelta[var_temp]->Add(hist_mj_antiiso_moved[var_temp].at(3), -0.25 * 1.5);

            // std::cout << "Extrapolation done for " << var_temp <<endl;
        }

        i_obs++;
    }

    // Save for the Fit Inputs
    TDirectory *dir0 = fout->mkdir("hist");
    TDirectory *dir1 = fout->mkdir("FitErr_uphist");
    TDirectory *dir2 = fout->mkdir("FitErr_downhist");
    TDirectory *dir3 = fout->mkdir("ExtrapErr_uphist");
    TDirectory *dir4 = fout->mkdir("ExtrapErr_downhist");
    TDirectory *dir5 = fout->mkdir("QuadErr_uphist");
    TDirectory *dir6 = fout->mkdir("QuadErr_downhist");
    TDirectory *dir7 = fout->mkdir("shape_uphist");
    TDirectory *dir8 = fout->mkdir("shape_downhist");
    TDirectory *dir9 = fout->mkdir("TotYieldErr_uphist");
    TDirectory *dir10 = fout->mkdir("TotYieldErr_downhist");

    for (int i = 0; i < int(fitvar.size()); i++) {
        string var_temp = fitvar[i];
        double nomYield = Nmj[var_temp];

        // Nominal
        TH1D *MJ_nom = (TH1D *)mjzero[var_temp]->Clone(Form("Nom_obs%d", i));
        MJ_nom->Scale(std::max(1., nomYield));

        // Norm uncertainty 1
        TH1D *MJ_YieldUp1 = (TH1D *)MJ_nom->Clone(Form("YieldUp1_obs%d", i));
        MJ_YieldUp1->Scale(std::max((nomYield + fabs(err_Fit[var_temp])), 1.) / std::max(nomYield, 1.));
        TH1D *MJ_YieldDown1 = (TH1D *)MJ_nom->Clone(Form("YieldDown1_obs%d", i));
        MJ_YieldDown1->Scale((std::max(nomYield, double(fabs(err_Fit[var_temp]))) - fabs(err_Fit[var_temp])) / nomYield);

        // Norm uncertainty 2
        TH1D *MJ_YieldUp2 = (TH1D *)MJ_nom->Clone(Form("YieldUp2_obs%d", i));
        MJ_YieldUp2->Scale(std::max((nomYield + fabs(err_Extrap[var_temp])), 1.) / std::max(nomYield, 1.));
        TH1D *MJ_YieldDown2 = (TH1D *)MJ_nom->Clone(Form("YieldDown2_obs%d", i));
        MJ_YieldDown2->Scale((std::max(nomYield, double(fabs(err_Extrap[var_temp]))) - fabs(err_Extrap[var_temp])) / nomYield);

        // Norm uncertainty 3
        TH1D *MJ_YieldUp3 = (TH1D *)MJ_nom->Clone(Form("YieldUp3_obs%d", i));
        MJ_YieldUp3->Scale(std::max((nomYield + fabs(err_Qua[var_temp])), 1.) / std::max(nomYield, 1.));
        TH1D *MJ_YieldDown3 = (TH1D *)MJ_nom->Clone(Form("YieldDown3_obs%d", i));
        MJ_YieldDown3->Scale((std::max(nomYield, double(fabs(err_Qua[var_temp]))) - fabs(err_Qua[var_temp])) / nomYield);

        // Total norm uncertainty
        TH1D *MJ_YieldUpTot = (TH1D *)MJ_nom->Clone(Form("YieldUpTot_obs%d", i));
        MJ_YieldUpTot->Scale(std::max((nomYield + fabs(err_Tot[var_temp])), 1.) / std::max(nomYield, 1.));
        TH1D *MJ_YieldDownTot = (TH1D *)MJ_nom->Clone(Form("YieldDownTot_obs%d", i));
        MJ_YieldDownTot->Scale((std::max(nomYield, double(fabs(err_Tot[var_temp]))) - fabs(err_Tot[var_temp])) / nomYield);

        // Shape uncertainty
        TH1D *MJ_ShapeUp = (TH1D *)mjdelta[var_temp]->Clone(Form("ShapeUp_obs%d", i));
        MJ_ShapeUp->Scale(std::max(1., nomYield));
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
        CleanNegative(MJ_YieldUp3);
        ConvertHistogramMeVtoGeV(MJ_YieldUp3);
        MJ_YieldUp3->Write((var_temp + "_cut8").c_str());

        dir6->cd();
        CleanNegative(MJ_YieldDown3);
        ConvertHistogramMeVtoGeV(MJ_YieldDown3);
        MJ_YieldDown3->Write((var_temp + "_cut8").c_str());

        dir7->cd();
        CleanNegative(MJ_ShapeUp);
        ConvertHistogramMeVtoGeV(MJ_ShapeUp);
        MJ_ShapeUp->Write((var_temp + "_cut8").c_str());

        dir8->cd();
        CleanNegative(MJ_ShapeDown);
        ConvertHistogramMeVtoGeV(MJ_ShapeDown);
        MJ_ShapeDown->Write((var_temp + "_cut8").c_str());

        dir9->cd();
        CleanNegative(MJ_YieldUpTot);
        ConvertHistogramMeVtoGeV(MJ_YieldUpTot);
        MJ_YieldUpTot->Write((var_temp + "_cut8").c_str());

        dir10->cd();
        CleanNegative(MJ_YieldDownTot);
        ConvertHistogramMeVtoGeV(MJ_YieldDownTot);
        MJ_YieldDownTot->Write((var_temp + "_cut8").c_str());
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

void MJmodules::CustomSmooth(TH1D *h, float xmin) {

    // Get axis and save original range
    TAxis *xax = h->GetXaxis();
    double xmin_old = xax->GetXmin();
    double xmax_old = xax->GetXmax();

    xax->SetRangeUser(xmin, xmax_old);
    h->Smooth(1, "R");
    xax->SetRangeUser(xmin_old, xmax_old);
}

// #####################################################################################################################################
// Do linear fit across variables
// #####################################################################################################################################

void MJmodules::fitLinear(string pt, int nbin, vector<string> var, vector<Double_t *> *x, vector<Double_t *> *y, vector<Double_t *> *e, Double_t TSqrtS, bool testScan) {

    gErrorIgnoreLevel = kWarning;
    ofstream oftxt, oftxt2;
    oftxt.open((pt + "ScanFit.txt").c_str(), ofstream::trunc);
    int Color[] = {kBlue, kGreen, kBlack, 5, 6};

    TMultiGraph *mg = new TMultiGraph();
    TMultiGraph *mg_lEta = new TMultiGraph();
    TMultiGraph *mg_lEta_uT = new TMultiGraph();

    vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
    vector<TF1 *> *fl = new vector<TF1 *>();
    vector<TF1 *> *fl2 = new vector<TF1 *>();

    int count_color = 0, count_color_lEta = 0, count_color_lEta_uT = 0;
    double mean_chisquared_std = 0., mean_chisquared2_std = 0.,
           mean_chisquared_lEta = 0., mean_chisquared2_lEta = 0.,
           mean_chisquared_lEta_uT = 0., mean_chisquared2_lEta_uT = 0.;

    std::set<std::string> list_variables = {"ptn", "muPt", "elPt", "mT"};
    std::set<std::string> list_variables_lEta = {"ptl_lEta1", "mT_lEta1", "ptn_lEta1"};
    std::set<std::string> list_variables_lEta_uT = {"ptl_uT1_lEta1", "mT_uT1_lEta1", "ptn_uT1_lEta1"};

    for (int i = 0; i < int(var.size()); i++) {
        cout << endl
             << "----------------------------------------------------------------" << endl;
        cout << var[i] << endl;
        TGraphErrors *_p = new TGraphErrors(nbin, x->at(i), y->at(i), 0, e->at(i));
        TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 100.);
        TFitResultPtr result = _p->Fit(_fl, "S");  // "S" means fit with the statistics returned

        TGraphErrors *_q = (TGraphErrors *)_p->Clone();
        TF1 *_fl2 = new TF1(var[i].c_str(), "[0]*x + [1] + [2]*x^2", 0, 100.);
        TFitResultPtr result2 = _q->Fit(_fl2, "S");

        _p->SetMarkerStyle(8);
        _p->SetLineWidth(2);
        _p->SetMinimum(0);
        _p->GetXaxis()->SetRangeUser(0, 1.5);
        _fl = _p->GetFunction(var[i].c_str());
        _fl->SetLineWidth(2.5);
        _fl->SetRange(0., 1.5);

        _fl2 = _q->GetFunction(var[i].c_str());
        _fl2->SetLineColor(kPink + 9);
        _fl2->SetLineWidth(2);
        _fl2->SetRange(0., 1.5);

        p->push_back(_p);
        fl->push_back(_fl);
        fl2->push_back(_fl2);

        if (list_variables.count(var[i]) || testScan) {
            mean_chisquared_std += result->Chi2() / 3.;
            mean_chisquared2_std += result2->Chi2() / 3.;
            _p->SetMarkerColor(Color[count_color]);
            _p->SetLineColor(Color[count_color]);
            _fl->SetLineColor(Color[count_color]);
            count_color++;
            mg->Add(_p);
            mg->Add(_q);
        }
        if (list_variables_lEta.count(var[i]) && !testScan) {
            mean_chisquared_lEta += result->Chi2() / 3.;
            mean_chisquared2_lEta += result2->Chi2() / 3.;
            _p->SetMarkerColor(Color[count_color_lEta]);
            _p->SetLineColor(Color[count_color_lEta]);
            _fl->SetLineColor(Color[count_color_lEta]);
            count_color_lEta++;
            mg_lEta->Add(_p);
            mg_lEta->Add(_q);
        }
        if (list_variables_lEta_uT.count(var[i]) && !testScan) {
            mean_chisquared_lEta_uT += result->Chi2() / 3.;
            mean_chisquared2_lEta_uT += result2->Chi2() / 3.;
            _p->SetMarkerColor(Color[count_color_lEta_uT]);
            _p->SetLineColor(Color[count_color_lEta_uT]);
            _fl->SetLineColor(Color[count_color_lEta_uT]);
            count_color_lEta_uT++;
            mg_lEta_uT->Add(_p);
            mg_lEta_uT->Add(_q);
        }

        oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
        oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
        oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
        oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;

        double _up, _down;
        _up = _fl->GetParameter(1) + _fl->GetParError(1) + (_fl->GetParameter(0) - _fl->GetParError(0)) * extrap_target;
        _down = _fl->GetParameter(1) - _fl->GetParError(1) + (_fl->GetParameter(0) + _fl->GetParError(0)) * extrap_target;
        double staterr_p0 = fabs(-_fl->GetParError(0)) * extrap_target;
        double staterr_p1 = fabs(_fl->GetParError(1));

        oftxt << var[i] << "_CenVal: " << (_up + _down) / 2. << endl;
        oftxt << var[i] << "_002Err: " << fabs(_fl->GetParameter(0) * extrap_target) << endl;
        oftxt << var[i] << "_FitErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2)) << endl;
        oftxt << var[i] << "_QuaErr: " << fabs(_fl2->Eval(0.025) - _fl->Eval(0.025)) << endl;
        oftxt << var[i] << "_TotErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2) + pow(_fl->GetParameter(0) * extrap_target, 2) + pow(_fl2->Eval(0.025) - _fl->Eval(0.025), 2)) << endl;
        oftxt << std::endl;
    }

    linearPlot(pt, "_Standard", list_variables, var, *fl, *fl2, *p, mg, mean_chisquared_std, mean_chisquared2_std, TSqrtS, testScan);
    if (!testScan) {
        linearPlot(pt, "_lEta", list_variables_lEta, var, *fl, *fl2, *p, mg_lEta, mean_chisquared_lEta, mean_chisquared2_lEta, TSqrtS, false);
        linearPlot(pt, "_lEta_uT", list_variables_lEta_uT, var, *fl, *fl2, *p, mg_lEta_uT, mean_chisquared_lEta_uT, mean_chisquared2_lEta_uT, TSqrtS, false);
    }
}

void MJmodules::linearPlot(string pt, string vcase, std::set<std::string> list_variables, vector<string> var,
                           vector<TF1 *> fl, vector<TF1 *> fl2, vector<TGraphErrors *> p, TMultiGraph *mg,
                           double mean_chisquared, double mean_chisquared2, Double_t TSqrtS, bool testScan) {

    TCanvas *myc = new TCanvas(("myc" + vcase).c_str(), "Fitting 3 TGraphErrors with linear functions");
    TLegend *leg = new TLegend(0.7, 0.12, 0.9, 0.32);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (int i = 0; i < int(var.size()); i++) {
        if (list_variables.count(var[i]) || testScan) {
            leg->AddEntry(fl.at(i), var[i].c_str(), "L");
            fl.at(i)->Draw("same");
            fl2.at(i)->Draw("same");
            p.at(i)->Draw("same, error");
        }
    }
    leg->AddEntry(fl2.at(0), "Quadratic Fit", "L");

    mg->SetMinimum(0000.);
    // mg->SetMaximum(1500);
    mg->Draw("ap");
    leg->Draw("same");
    mg->GetHistogram()->GetXaxis()->SetLimits(0., 0.5);
    mg->GetHistogram()->GetXaxis()->SetTitle("Isolation variable");
    // mg->GetHistogram()->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    mg->GetHistogram()->GetYaxis()->SetTitle("Evaluated MJ Yield");
    mg->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);

    TLine *verticalLine = new TLine(0.025, mg->GetHistogram()->GetYaxis()->GetXmin(), 0.025, mg->GetHistogram()->GetYaxis()->GetXmax());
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
    l.DrawLatex(0.35, 0.82, "#font[42]{Internal}");

    if (TSqrtS == 13) {
        l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
    } else {
        l.DrawLatex(0.2, 0.76, "#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
    }

    std::ostringstream ss1, ss2;
    ss1 << std::fixed << std::setprecision(2) << mean_chisquared;
    std::string chi2_str = "#scale[0.7]{Linear #chi^{2}/dof = " + ss1.str() + " / 2}";
    l.DrawLatex(0.2, 0.7, chi2_str.c_str());

    ss2 << std::fixed << std::setprecision(2) << mean_chisquared2;
    std::string chi2_str2 = "#scale[0.7]{Quad. #chi^{2}/dof = " + ss2.str() + " / 1}";
    l.DrawLatex(0.2, 0.64, chi2_str2.c_str());

    myc->Modified();
    myc->Update();
    myc->SaveAs((pt + "LinearFit" + vcase + ".pdf").c_str());
    // myc->SaveAs((pt + "LinearFit" + vcase + ".C").c_str());
}

#endif