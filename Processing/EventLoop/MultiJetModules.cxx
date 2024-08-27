#ifndef MULTIJETMODULES_CXX
#define MULTIJETMODULES_CXX

#define PREFIT 0
#define POSTFIT 1
#define FixMCScale 0
#define DoubleZ 0  // just for test
#define ShapeCorrection 1

#include "MultiJetModules.h"

#include "Math/MinimizerOptions.h"
using namespace std;
MJmodules::MJmodules() {}
MJmodules::~MJmodules() {}

// double ErrEffi(float cr1_data, float cr1_ew, float cr2_data, float cr2_ew);
// double Err_Div(double cen1, double err1, double cen2, double err2){
//     return  sqrt(pow(err1/cen1,2) + pow(err2/cen2,2));
//     }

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

// FR inputs

void MJmodules::InputData_FR(TH1D *hist) {
    hist_data_FR = hist;
    return;
}

void MJmodules::InputMC_FR(std::vector<TH1D *> hist_vec,
                           std::vector<std::string> name_vec) {
    hist_mcmap_FR.clear();

    if (hist_vec.size() == 0 || hist_vec.size() != name_vec.size()) {
        std::cout << "WARNNING ::   FR MC hist and name mis-matching !!"
                  << std::endl;
        return;
    }

    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone("hist_ew_FR");
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        hist_mcmap_FR[name_vec.at(i)] = hist_vec.at(i);
#if DoubleZ == 1
        if (name_vec.at(i) == "Z") {
            hist_mcmap_FR[name_vec.at(i)]->Scale(2);
            std::cout << "double Z bkg" << std::endl;
        }
#endif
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

// SR inputs
//
void MJmodules::InputData_SR(TH1D *hist) {
    hist_data_SR = hist;
    return;
}

void MJmodules::InputMC_SR(std::vector<TH1D *> hist_vec,
                           std::vector<std::string> name_vec) {
    hist_mcmap_SR.clear();
    if (hist_vec.size() != name_vec.size())
        std::cout << "WARNNING ::   SR MC hist and name mis-matching !!"
                  << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))->Clone("hist_ew_FR");
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        hist_mcmap_SR[name_vec.at(i)] = hist_vec.at(i);
        // debug
        // cout<<"InputMC_SR ";
        // cout<<hist_mcmap_FR[name_vec.at(i)]->GetName()<<endl;
        //_tempew->Add(hist_mcmap_FR[name_vec.at(i)], global_MC_Scale);
        _tempew->Add(hist_mcmap_SR[name_vec.at(i)], global_MC_Scale);
    }
    hist_ew_SR = _tempew;
    return;
}

// CR  inputs
//
void MJmodules::MultiInputData_CR_tight(TH1D *hist) {
    hist_data_CR_tight_vec.push_back(hist);
    return;
}

void MJmodules::MultiInputMC_CR_tight(std::vector<TH1D *> hist_vec,
                                      std::vector<std::string> name_vec) {
    std::map<std::string, TH1D *> *_tempmap =
        new std::map<std::string, TH1D *>();
    if (hist_vec.size() != name_vec.size())
        std::cout << "WARNNING ::   CR_tight MC hist and name mis-matching !!"
                  << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))
                        ->Clone(Form("hist_ew_CR_tight_%d",
                                     (int)hist_ew_CR_tight_vec.size()));
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
        // debug
        cout << "MultiInputMC_CR_tight ";
        cout << hist_vec.at(i)->GetName() << endl;
        _tempew->Add(hist_vec.at(i), global_MC_Scale);
    }
    hist_mcmap_CR_tight_vec.push_back(_tempmap);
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
        std::cout << "WARNNING ::   CR_loose MC hist and name mis-matching !!"
                  << std::endl;
    TH1D *_tempew = (TH1D *)(hist_vec.at(0))
                        ->Clone(Form("hist_ew_CR_loose_%d",
                                     (int)hist_ew_CR_loose_vec.size()));
    _tempew->Reset();
    for (unsigned int i = 0; i < hist_vec.size(); i++) {
        (*_tempmap)[name_vec.at(i)] = hist_vec.at(i);
        // debug
        cout << "MultiInputMC_CR_loose ";
        cout << hist_vec.at(i)->GetName() << endl;
#if DoubleZ == 1
        if (name_vec.at(i) == "Z") {
            hist_vec.at(i)->Scale(2);
            std::cout << "Double Z bkg" << std::endl;
        }
#endif
        _tempew->Add(hist_vec.at(i), global_MC_Scale);
    }
    hist_mcmap_CR_loose_vec.push_back(_tempmap);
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

void MJmodules::InputFitBinRange(int fitbin_down, int fitbin_up) {
    val_FR[fitbin_down_str] = fitbin_down;
    val_FR[fitbin_up_str] = fitbin_up;

    if (hist_data_FR) {
        val_FR[fitval_down_str] = hist_data_FR->GetBinLowEdge(fitbin_down);
        val_FR[fitval_up_str] = hist_data_FR->GetBinLowEdge(fitbin_up) +
                                hist_data_SR->GetBinWidth(fitbin_up);
    }
    return;
}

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

void MJmodules::Process() {
    //	SetRooFit();
    //	SetTFractionFit();
    // Get MJ in CRs from MJ fit (data - EW)
    //
    MJ_extraction_CR_tight();
    MJ_extraction_CR_loose();

    // Do Fit
    goFit();  // do the fit in all CRs and store result in val_fit_vec

    goNormalization();  // normalize the MJ in FR to SR

    goUncertainty();  // Uncertainties

    goScan();
    goPlot();
    goWriteOut();
}

void MJmodules::goFit() {  // do the fit in all CRs and store result in
                           // val_fit_vec

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::map<std::string, float> *_tempfit = NULL;
        if (isRooFit)
            _tempfit =
                doRooFit(hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i),
                         val_FR[fitval_down_str], val_FR[fitval_up_str]);
        if (isTFractionFit)
            _tempfit = doTFractionFit(
                hist_data_FR, hist_ew_FR, hist_mj_CR_loose_vec.at(i),
                val_FR[fitval_down_str], val_FR[fitval_up_str]);
        val_fit_vec.push_back(_tempfit);
    }
    return;
}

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
        cout << "ApproMCStatErr: " << staterr_numerator << " "
             << staterr_denominator << " " << sqrt(h_input->Integral(0, -1))
             << endl;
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

        // float data_stat_err_CR_loose = sqrt(total_data_CR_loose);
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

        // float data_stat_err_CR_tight = sqrt(total_data_CR_tight);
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

void MJmodules::goScan() {  // do the Scan

    unsigned int n = val_fit_vec.size();
    Float_t *_x = new Float_t[n];
    Float_t *_y = new Float_t[n];
    Float_t *_e = new Float_t[n];
    for (unsigned int i = 0; i < n; i++) {
        _x[i] = (*(val_CR_vec.at(i)))[iso_mid_str];
        _y[i] = (*(val_fit_vec.at(i)))[mj_normalized_str];
        _e[i] = (*(val_fit_vec.at(
            i)))[mj_normalized_total_err_str];  // only consider stat error of
                                                // the templates as well as the
                                                // uncertainty of the fit
                                                // parameter
    }

    TGraphErrors *_p = new TGraphErrors(n, _x, _y, 0, _e);
    _p->SetTitle("");
    _p->GetXaxis()->SetLimits(0, 0.5);
    //_p->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    _p->GetXaxis()->SetTitle("Isolation variable");
    _p->SetMinimum(0);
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
    auto r = system(("mkdir -p " + outpath).c_str());
    if (r == -1)
        cout << "Warning, failed to do "
             << "mkdir -p " + outpath << endl;
    SCan->SaveAs((outpath + "/Scan.png").c_str());
    SCan->SaveAs((outpath + "/Scan.pdf").c_str());

    val_Scan[p0_str] = _fl->GetParameter(0);
    val_Scan[p0_err_str] = _fl->GetParError(0);
    val_Scan[p1_str] = _fl->GetParameter(1);
    val_Scan[p1_err_str] = _fl->GetParError(1);
}

void MJmodules::goPlot() {  // draw some plot

    auto r = system(("mkdir -p " + outpath).c_str());
    if (r == -1)
        cout << "Warning, failed to do "
             << "mkdir -p " + outpath << endl;
    // FitRegion : data, MC and QCD Control plot and rat(i)o

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        r = system(("mkdir -p " + _tempdir).c_str());
        if (r == -1)
            cout << "Warning, failed to do "
                 << "mkdir -p " + _tempdir << endl;
        TCanvas *FRCan = new TCanvas(Form("FRCan_%d", i), "Data MC Compare", 10,
                                     10, 700, 700);
        gStyle->SetOptStat(kFALSE);
        TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
        TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
        pad1->SetBottomMargin(0);
        pad1->Draw();
        pad1->cd();

        THStack *stack = new THStack("stack FRCan", "");
        TLegend *leg = new TLegend(0.65, 0.55, 0.85, 0.85);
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
        hist_mj_FR->SetFillColor(kRed);

        leg->AddEntry(hist_data_FR, "data", "P");
        leg->AddEntry(hist_mj_FR, "MultiJet", "f");

        stack->Add(hist_mj_FR);

        TH1D *hist_postfit = (TH1D *)hist_mj_FR->Clone(
            "hist_postfit");  // get the total postfit distribution for chi2

        int color[] = {13,     kCyan + 1, kOrange,
                       kGreen, kBlue,     kPink + 10};  // backup colors
        int ncolor = 0;
        for (std::map<std::string, TH1D *>::iterator hist_iter =
                 hist_mcmap_FR.begin();
             hist_iter != hist_mcmap_FR.end(); hist_iter++) {
            hist_iter->second->SetLineColor(kBlack);
            hist_iter->second->SetFillColor(color[ncolor]);
            ncolor++;

            // scale MC in FR control plots? 1/2
            TH1D *hist_temp = (TH1D *)hist_iter->second->Clone();
            hist_temp->SetDirectory(0);
            hist_temp->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
            hist_postfit->Add(
                hist_temp);  // get the total postfit distribution for chi2
            stack->Add(hist_temp);
            // stack->Add(hist_iter->second);
            //

            leg->AddEntry(hist_iter->second, hist_iter->first.c_str(), "f");
        }
        // show MJ fraction
#if POSTFIT == 1
        stack->SetTitle(Form("MJ fraction=%.3f, MJ scale=%.3f, MC scale=%.3f",
                             (*val_fit_vec.at(i))[mj_frac_str],
                             (*val_fit_vec.at(i))[fit_mj_scale_str],
                             (*val_fit_vec.at(i))[fit_ew_scale_str]));
#elif PREFIT == 1
        stack->SetTitle("Prefit: MJ scale=1 & MC scale=1");
#endif
        stack->Draw("HIST");
        FRCan->Update();
        stack->SetMaximum(hist_data_FR->GetMaximum() * 1.2);
        stack->SetMinimum(0.01);
        stack->GetYaxis()->SetTitle("Entries");
        stack->GetXaxis()->SetLabelSize(0.0);
        stack->GetYaxis()->SetLabelSize(0.03);
        stack->GetYaxis()->SetTitleOffset(1.3);
        hist_data_FR->Draw("E,same");
        double show_chi2 = hist_data_FR->Chi2Test(
            hist_postfit, "CHI2,UW");  // get the chi2 value
        int show_ndf =
            show_chi2 / (hist_data_FR->Chi2Test(hist_postfit, "CHI2/NDF,UW")) +
            0.5;
        cout << "testchi2 " << show_chi2 << " " << show_ndf << " "
             << hist_data_FR->GetBinContent(40) << " "
             << hist_postfit->GetBinContent(40) << endl;
        leg->Draw();
        l.SetTextFont(43);
        l.SetTextSize(20);
        l.SetTextColor(kBlack);
        l.DrawLatex(0.6, 0.45, "#font[72]{ATLAS Internal}");
        l.DrawLatex(0.6, 0.38, "Fit Region QCD Evaluation");
        l.DrawLatex(0.6, 0.31,
                    Form("Isolation: [%1.2f, %1.2f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str]));
        l.DrawLatex(0.6, 0.24,
                    Form("FitRange: [%2.0f, %2.0f]", val_FR[fitval_down_str],
                         val_FR[fitval_up_str]));
        // l.DrawLatex(0.6,0.17, Form("chi^{2} / ndf = %1.2f",
        // pow((*val_fit_vec.at(i))[mj_frac_chi2_str], 2)));
        l.DrawLatex(0.6, 0.17,
                    Form("chi^{2} / ndf = %1.2f/%d", show_chi2, show_ndf));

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
        TLine *line2 = new TLine(xmin, 1, xmax, 1);
        line2->SetLineColor(kBlue);

        TH1D *hratio = (TH1D *)hist_ew_FR->Clone(Form("FRratio_%d", i));
        // scale MC in FR control plots? 1/2
        hratio->Scale((*(val_fit_vec.at(i)))[fit_ew_scale_str]);
        //
        hratio->Add(hist_mj_FR);

        hratio->Divide(hist_data_FR, hratio);
        hratio->SetTitle("");
        hratio->SetXTitle(Var_name);
        hratio->SetAxisRange(0.75, 1.25, "Y");
        hratio->GetXaxis()->SetLabelSize(0.12);
        hratio->GetXaxis()->SetTitleOffset(4.);
        ;
        hratio->GetXaxis()->SetTitleFont(43);
        ;
        hratio->GetXaxis()->SetTitleSize(25);
        ;
        hratio->GetYaxis()->SetLabelSize(25);
        hratio->GetYaxis()->SetLabelFont(43);
        hratio->GetYaxis()->SetTitle("Data/(EW+QCD)");
        hratio->GetYaxis()->SetNdivisions(505);
        hratio->GetYaxis()->SetTitleSize(15);
        hratio->GetYaxis()->SetTitleFont(43);
        hratio->GetYaxis()->SetTitleOffset(1.55);
        hratio->SetMarkerSize(0.5);
        hratio->SetMarkerStyle(8);
        hratio->Draw("E");
        line2->Draw("same");
        FRCan->Update();
        FRCan->SaveAs((_tempdir + "/FR.pdf").c_str());
        FRCan->SaveAs((_tempdir + "/FR.root").c_str());
    }

    // Signal Region control plots with rat(i)o

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {

        TCanvas *SRCan = new TCanvas(Form("SRCan_%d", i), "Data MC Compare", 10,
                                     10, 700, 700);
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        r = system(("mkdir -p " + _tempdir).c_str());
        if (r == -1)
            cout << "Warning, failed to do "
                 << "mkdir -p " + _tempdir << endl;
        gStyle->SetOptStat(kFALSE);
        TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
        TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
        pad1->SetBottomMargin(0);
        pad1->Draw();
        pad1->cd();

        THStack *stack = new THStack(Form("stack SRCan_%d", i), "");
        TLegend *leg = new TLegend(0.65, 0.55, 0.85, 0.85);
        TLatex l;
        l.SetNDC();
        leg->SetBorderSize(0);

        TH1D *hist_data_SR_copy =
            (TH1D *)hist_data_SR->Clone(Form("hist_data_SR_%d", i));
        hist_data_SR_copy->SetLineColor(kBlack);
        hist_data_SR_copy->SetFillColor(kWhite);
        TH1D *hist_mj_SR = (TH1D *)(hist_mj_normalized_vec.at(i))
                               ->Clone(Form("hist_mj_SR_%d", i));
        hist_mj_SR->SetLineColor(kBlack);
        hist_mj_SR->SetFillColor(kRed);

        leg->AddEntry(hist_data_SR_copy, "data", "P");
        leg->AddEntry(hist_mj_SR, "MultiJet", "f");

        // normalized the control plot in SR???
        // double
        // SRnormalization=hist_data_SR->Integral(0,-1)/(hist_mj_SR->Integral(0,-1)+hist_ew_SR->Integral(0,-1));
        stack->Add(hist_mj_SR);

        int color[] = {13,     kCyan + 1, kOrange,
                       kGreen, kBlue,     kPink + 10};  // backup colors
        int ncolor = 0;
        for (std::map<std::string, TH1D *>::iterator hist_iter =
                 hist_mcmap_SR.begin();
             hist_iter != hist_mcmap_SR.end(); hist_iter++) {
            hist_iter->second->SetLineColor(kBlack);
            hist_iter->second->SetFillColor(color[ncolor]);
            ncolor++;
            stack->Add(hist_iter->second);
            leg->AddEntry(hist_iter->second, hist_iter->first.c_str(), "f");
        }
#if POSTFIT == 1
        stack->SetTitle(Form("MJ fraction in FR=%.3f, MJ scale=%.3f",
                             (*val_fit_vec.at(i))[mj_frac_str],
                             (*val_fit_vec.at(i))[fit_mj_scale_str]));
#elif PREFIT == 1
        stack->SetTitle("Prefit: MJ scale=1 & MC scale=1");
#endif
        stack->Draw("HIST");
        SRCan->Update();
        stack->GetYaxis()->SetTitle("Entries");
        stack->GetXaxis()->SetLabelSize(0.0);
        stack->GetYaxis()->SetLabelSize(0.04);
        hist_data_SR_copy->Draw("E,same");
        leg->Draw();
        l.SetTextFont(43);
        l.SetTextSize(20);
        l.SetTextColor(kBlack);
        l.DrawLatex(0.22, 0.85, "#font[72]{ATLAS Internal}");
        l.DrawLatex(0.22, 0.78, "Signal Region");
        l.DrawLatex(0.22, 0.71,
                    Form("Isolation: [%1.2f, %1.2f];  FitRange: [%2.0f, %2.0f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str],
                         val_FR[fitval_down_str], val_FR[fitval_up_str]));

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
        TLine *line2 = new TLine(xmin, 1, xmax, 1);
        line2->SetLineColor(kBlue);

        TH1D *hratio = (TH1D *)hist_ew_SR->Clone(Form("FRratio_%d", i));
        hratio->Add(hist_mj_SR);

        hratio->Divide(hist_data_SR_copy, hratio);
        hratio->SetTitle("");
        hratio->SetXTitle(Var_name);
        hratio->SetAxisRange(0.75, 1.25, "Y");
        hratio->GetXaxis()->SetLabelSize(0.12);
        hratio->GetXaxis()->SetTitleOffset(4.);
        ;
        hratio->GetXaxis()->SetTitleFont(43);
        ;
        hratio->GetXaxis()->SetTitleSize(25);
        ;
        hratio->GetYaxis()->SetLabelSize(25);
        hratio->GetYaxis()->SetLabelFont(43);
        hratio->GetYaxis()->SetTitle("Data/(EW+QCD)");
        hratio->GetYaxis()->SetNdivisions(505);
        hratio->GetYaxis()->SetTitleSize(15);
        hratio->GetYaxis()->SetTitleFont(43);
        hratio->GetYaxis()->SetTitleOffset(1.55);
        hratio->SetMarkerSize(0.7);
        hratio->Draw("E");
        line2->Draw("same");
        SRCan->SaveAs((_tempdir + "/SR.pdf").c_str());
        SRCan->SaveAs((_tempdir + "/SR.root").c_str());
    }

    // CR tight, MJ = data -EW
    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {

        TCanvas *CRTightCan = new TCanvas(Form("CRTightCan_%d", i),
                                          "Data MC Compare", 10, 10, 700, 700);
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        r = system(("mkdir -p " + _tempdir).c_str());
        if (r == -1)
            cout << "Warning, failed to do "
                 << "mkdir -p " + _tempdir << endl;
        gStyle->SetOptStat(kFALSE);
        THStack *stack = new THStack("stack CRTightCan", "");
        TLegend *leg = new TLegend(0.65, 0.55, 0.85, 0.85);
        TLatex l;
        l.SetNDC();
        leg->SetBorderSize(0);

        l.DrawLatex(0.22, 0.85, "#font[72]{ATLAS Internal}");
        l.DrawLatex(0.22, 0.78, "ControlRegion Tight");
        l.DrawLatex(0.22, 0.71,
                    Form("Isolation: [%1.2f, %1.2f];  FitRange: [%2.0f, %2.0f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str],
                         val_FR[fitval_down_str], val_FR[fitval_up_str]));

        (hist_data_CR_tight_vec.at(i))->SetLineColor(kBlack);
        (hist_data_CR_tight_vec.at(i))->SetFillColor(kWhite);
        (hist_ew_CR_tight_vec.at(i))->SetLineColor(kBlack);
        (hist_ew_CR_tight_vec.at(i))->SetFillColor(kWhite);

        TH1D *hist_mj_CR_tight = (TH1D *)(hist_mj_CR_tight_vec.at(i))
                                     ->Clone(Form("hist_mj_CR_tight_%d", i));
        hist_mj_CR_tight->SetLineColor(kBlack);
        hist_mj_CR_tight->SetFillColor(kRed);

        stack->Add(hist_mj_CR_tight);
        stack->Add(hist_ew_CR_tight_vec.at(i));

        leg->AddEntry((hist_data_CR_tight_vec.at(i)), "data", "P");
        leg->AddEntry(hist_mj_CR_tight, "MultiJet", "f");
        leg->AddEntry(hist_ew_CR_tight_vec.at(i), "EW+top", "f");
        (hist_data_CR_tight_vec.at(i))->SetTitle("");
        (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitle(Var_name);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetRange(0.75, 1.25);
        (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetLabelSize(0.12);
        (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleOffset(4.);
        ;
        (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleFont(43);
        ;
        (hist_data_CR_tight_vec.at(i))->GetXaxis()->SetTitleSize(25);
        ;
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetLabelSize(25);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetLabelFont(43);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitle("Entries");
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetNdivisions(505);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleSize(25);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleFont(43);
        (hist_data_CR_tight_vec.at(i))->GetYaxis()->SetTitleOffset(1.55);

#if PREFIT == 1 || POSTFIT == 1
        stack->SetTitle("Control Region 2, MJ=Data-EW-top");
#endif
        stack->Draw("HIST");
        hist_data_CR_tight_vec.at(i)->SetName("data_CR_tight" +
                                              TString::Itoa(i, 10));
        (hist_data_CR_tight_vec.at(i))->Draw("Esame");
        leg->Draw("same");
        CRTightCan->SaveAs((_tempdir + "/CRtight.pdf").c_str());
        CRTightCan->SaveAs((_tempdir + "/CRtight.root").c_str());
    }

    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {

        TCanvas *CRLooseCan = new TCanvas(Form("CRLooseCan_%d", i),
                                          "Data MC Compare", 10, 10, 700, 700);
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        r = system(("mkdir -p " + _tempdir).c_str());
        if (r == -1)
            cout << "Warning, failed to do "
                 << "mkdir -p " + _tempdir << endl;
        gStyle->SetOptStat(kFALSE);
        THStack *stack = new THStack("stack CRLooseCan", "");
        TLegend *leg = new TLegend(0.65, 0.55, 0.85, 0.85);
        TLatex l;
        l.SetNDC();
        leg->SetBorderSize(0);

        l.DrawLatex(0.22, 0.85, "#font[72]{ATLAS Internal}");
        l.DrawLatex(0.22, 0.78, "ControlRegion Loose");
        l.DrawLatex(0.22, 0.71,
                    Form("Isolation: [%1.2f, %1.2f];  FitRange: [%2.0f, %2.0f]",
                         (*(val_CR_vec.at(i)))[iso_down_str],
                         (*(val_CR_vec.at(i)))[iso_up_str],
                         val_FR[fitval_down_str], val_FR[fitval_up_str]));

        (hist_data_CR_loose_vec.at(i))->SetLineColor(kBlack);
        (hist_data_CR_loose_vec.at(i))->SetFillColor(kWhite);
        (hist_ew_CR_loose_vec.at(i))->SetLineColor(kBlack);
        (hist_ew_CR_loose_vec.at(i))->SetFillColor(kWhite);

        TH1D *hist_mj_CR_loose = (TH1D *)(hist_mj_CR_loose_vec.at(i))
                                     ->Clone(Form("hist_mj_CR_loose_%d", i));
        hist_mj_CR_loose->SetLineColor(kBlack);
        hist_mj_CR_loose->SetFillColor(kRed);

        stack->Add(hist_mj_CR_loose);
        stack->Add(hist_ew_CR_loose_vec.at(i));

        leg->AddEntry((hist_data_CR_loose_vec.at(i)), "data", "P");
        leg->AddEntry(hist_mj_CR_loose, "MultiJet", "f");
        leg->AddEntry(hist_ew_CR_loose_vec.at(i), "EW+top", "f");

        (hist_data_CR_loose_vec.at(i))->SetTitle("");
        (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitle(Var_name);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetRange(0.75, 1.25);
        (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetLabelSize(0.12);
        (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleOffset(4.);
        ;
        (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleFont(43);
        ;
        (hist_data_CR_loose_vec.at(i))->GetXaxis()->SetTitleSize(25);
        ;
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetLabelSize(25);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetLabelFont(43);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitle("Entries");
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetNdivisions(505);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleSize(25);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleFont(43);
        (hist_data_CR_loose_vec.at(i))->GetYaxis()->SetTitleOffset(1.55);
#if PREFIT == 1 || POSTFIT == 1
        stack->SetTitle("Control Region 1, MJ=Data-EW-top");
#endif
        stack->Draw("HIST");
        hist_data_CR_loose_vec.at(i)->SetName("data_CR_loose" +
                                              TString::Itoa(i, 10));
        (hist_data_CR_loose_vec.at(i))->Draw("Esame");
        leg->Draw("same");
        CRLooseCan->Modified();
        CRLooseCan->Update();
        CRLooseCan->SaveAs((_tempdir + "/CRloose.pdf").c_str());
        CRLooseCan->SaveAs((_tempdir + "/CRloose.root").c_str());
    }
}

void MJmodules::goWriteOut() {
    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {
        std::string _tempdir =
            outpath + "/" +
            Form("%1.2f_%1.2f", (*(val_CR_vec.at(i)))[iso_down_str],
                 (*(val_CR_vec.at(i)))[iso_up_str]);
        auto r = system(("mkdir -p " + _tempdir).c_str());
        if (r == -1)
            cout << "Warning, failed to do "
                 << "mkdir -p " + _tempdir << endl;
        std::ofstream oftxt;
        oftxt.open(_tempdir + "/MJoutput.txt", std::ofstream::trunc);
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
    scantxt << "ThisYield: " << val_Scan[p1_str] + 0.025 * val_Scan[p0_str]
            << std::endl;  // to 0.025 in SR
    scantxt.close();
}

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
#if PREFIT == 1
    (*fitresult)[ew_frac_str] = nom_EW_frac;
    (*fitresult)[mj_frac_str] = hmj->Integral(fitbin_down, fitbin_up) /
                                hdata->Integral(fitbin_down, fitbin_up);
#endif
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

vector<TH1D *> doShapeCorrection(
    vector<TH1D *> vec_input  //, vector<double> vec_IsoData,
    // vector<double> vec_IsoMC
) {  // vec_input is of size 4 (CR1 slices), range of vec_Iso
     // 10 (2 SR + 8 iso slices, binning = 0.05)
    vector<TH1D *> vec_output;
    vector<double> vec_integral;

    /*
    vector<double> vec_IsoCenter;
    for(int islice=0;islice<vec_IsoData.size();islice++){
      double count_bin1=vec_IsoData[islice]-vec_IsoMC[islice];
      double count_bin2=vec_IsoData[islice+1]-vec_IsoMC[islice+1];
      vec_IsoCenter.push_back(0.05*islice+(0.025*count_bin1+0.075*count_bin2)/(count_bin1+count_bin2));
      cout<<"IsoCenter: "<<islice<<" "<<count_bin1<<" "<<count_bin2<<"
    "<<0.05*islice+(0.025*count_bin1+0.075*count_bin2)/(count_bin1+count_bin2)<<endl;
      islice++;
    }
    */

    if (vec_input.size() == 4) {
        for (unsigned int ii = 0; ii < vec_input.size(); ii++) {
            vec_integral.push_back(vec_input[ii]->Integral(0, -1));
            vec_input[ii]->Scale(1. / vec_input[ii]->Integral(0, -1));
        }
        for (unsigned int ii = 0; ii < vec_input.size(); ii++) {
            TH1D *h_output = (TH1D *)vec_input[ii]->Clone();
            h_output->Reset();
            // double
            // coef1=0.5*(vec_IsoCenter[1]-vec_IsoCenter[0])/(vec_IsoCenter[3]-vec_IsoCenter[1]);
            // double
            // coef2=0.5*(vec_IsoCenter[1]-vec_IsoCenter[0])/(vec_IsoCenter[4]-vec_IsoCenter[2]);
            // h_output->Add(vec_input[0],1.+coef1);
            // h_output->Add(vec_input[2],0-coef1);
            // h_output->Add(vec_input[1],coef2);
            // h_output->Add(vec_input[3],0-coef2);
            h_output->Add(vec_input[0], 1.25);
            h_output->Add(vec_input[2], -0.25);
            h_output->Add(vec_input[1], 0.25);
            h_output->Add(vec_input[3], -0.25);

            // h_output->Add(vec_input[1], 2.);
            // h_output->Add(vec_input[3], -1.);

            h_output->Scale(vec_integral[ii] / h_output->Integral(0, -1));
            vec_output.push_back(h_output);
        }
    }
    return vec_output;
}

void MJmodules::MJ_extraction_CR_tight() {
    //	MJ = data-MC in CRs
    //
    if (!(hist_data_CR_tight_vec.size() != 0 &&
          hist_data_CR_tight_vec.size() == hist_mcmap_CR_tight_vec.size())) {
        std::cout << "WARNNING:: CR_tight not well input!!!" << std::endl;
        return;
    }

    for (unsigned int i = 0; i < hist_data_CR_tight_vec.size(); i++) {
        TH1D *_tempmj = (TH1D *)(hist_data_CR_tight_vec.at(i))
                            ->Clone(Form("MJ_extraction_CR_tight_%d", i));
        _tempmj->Add((hist_ew_CR_tight_vec.at(i)), -1.);
        hist_mj_CR_tight_vec.push_back(_tempmj);
    }
#if ShapeCorrection == 1
    hist_mj_CR_tight_vec = doShapeCorrection(
        hist_mj_CR_tight_vec);  //, vec_datatight_finebin, vec_MCtight_finebin);
#endif
    return;
}

void MJmodules::MJ_extraction_CR_loose() {
    //	MJ = data-MC in CRs
    //
    if (!(hist_data_CR_loose_vec.size() != 0 &&
          hist_data_CR_loose_vec.size() == hist_mcmap_CR_loose_vec.size())) {
        std::cout << "WARNNING:: CR_loose not well input!!!" << std::endl;
        return;
    }

    for (unsigned int i = 0; i < hist_data_CR_loose_vec.size(); i++) {
        TH1D *_tempmj = (TH1D *)(hist_data_CR_loose_vec.at(i))
                            ->Clone(Form("MJ_extraction_CR_loose_%d", i));
        _tempmj->Add((hist_ew_CR_loose_vec.at(i)), -1.);
        hist_mj_CR_loose_vec.push_back(_tempmj);
    }
#if ShapeCorrection == 1
    hist_mj_CR_loose_vec = doShapeCorrection(
        hist_mj_CR_loose_vec);  //, vec_dataloose_finebin, vec_MCloose_finebin);
#endif
    return;
}

// plot the MJ out of CR tight data and ew

void MJmodules::ObtainMJ(double Nmj, double err, string outpath,
                         map<string, vector<TH1D *>> hist_mc_antiiso,
                         map<string, vector<TH1D *>> hist_data_antiiso) {
    // bool doSmooth) {
    ROOT::Math::MinimizerOptions::SetDefaultMinimizer("Minuit2");
    ROOT::Math::MinimizerOptions::SetDefaultStrategy(1);
    // ROOT::Math::MinimizerOptions::SetDefaultPrecision(1.e-8);
    ROOT::Math::MinimizerOptions::SetDefaultPrintLevel(2);
    // double T;
    vector<int> bin = {0, 2, 4, 6,
                       8, 10};  // not used in this function? default 0.1, 0.2,
                                // 0.3, 0.4 0.5 of ptcone20topT
    vector<string> fitvar;
    map<string, vector<TH1D *>> hist_mj_antiiso;
    std::cout << outpath << std::endl;
    TFile *fout = new TFile(outpath.c_str(), "UPDATE");
    fout->cd();
    // now retrive hists: MJ = data-MC
    map<string, TH1D *> mjzero;
    map<string, TH1D *> mjdelta;
    int i_obs = 0;
    for (auto itr = hist_mc_antiiso.begin(); itr != hist_mc_antiiso.end();
         itr++) {  // loop over observables
        string var_temp = itr->first;
        fitvar.push_back(var_temp);
        // debug
        std::cout << var_temp << " number = " << Nmj << ", err=" << err
                  << std::endl;
        // end debug
        for (unsigned int j = 0; j < (itr->second).size(); j++) {
            hist_mj_antiiso[var_temp].push_back(
                (TH1D *)(hist_data_antiiso[var_temp])
                    .at(j)
                    ->Clone((Form("mj_antiiso_%d", j) + var_temp).c_str()));
            hist_mj_antiiso[var_temp].at(j)->Add(
                hist_mc_antiiso[var_temp].at(j), -1.);
            std::cout << "template" << j << ": "
                      << hist_mj_antiiso[var_temp].at(j)->GetBinContent(30)
                      << " " << hist_mj_antiiso[var_temp].at(j)->GetBinError(30)
                      << std::endl;
            // if(doSmooth) hist_mj_antiiso[var_temp].at(j))->Smooth();
            // if(var_temp=="met" || var_temp=="mT" || var_temp=="WpT_Reco" ||
            // var_temp=="muPt" || var_temp=="elPt")
            // hist_mj_antiiso[var_temp].at(j)->Smooth();
            hist_mj_antiiso[var_temp].at(j)->Scale(
                1. / hist_mj_antiiso[var_temp].at(j)->Integral(0, -1));
        }
        mjzero[var_temp] = (TH1D *)hist_mj_antiiso[var_temp].at(0)->Clone(
            Form("mjzero_obs%d", i_obs));
        std::cout << mjzero[var_temp]->Integral(0, -1) << " "
                  << mjzero[var_temp]->GetBinContent(30) << " "
                  << mjzero[var_temp]->GetBinError(30) << std::endl;
        mjdelta[var_temp] = (TH1D *)mjzero[var_temp]->Clone(
            Form("mjdelta_obs%d", i_obs));  // this is the shape variation (the
                                            // first isolation slice in CR2)
        std::cout << mjzero[var_temp]->GetBinContent(30) << " with error "
                  << mjzero[var_temp]->GetBinError(30) << std::endl;
        mjzero[var_temp]->Scale(1.25);
        mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(2), -0.25);
        std::cout << mjzero[var_temp]->Integral(0, -1) << " "
                  << mjzero[var_temp]->GetBinContent(30) << " "
                  << mjzero[var_temp]->GetBinError(30) << std::endl;
        mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(1), 0.25);
        std::cout << mjzero[var_temp]->Integral(0, -1) << " "
                  << mjzero[var_temp]->GetBinContent(30) << " "
                  << mjzero[var_temp]->GetBinError(30) << std::endl;
        mjzero[var_temp]->Add(hist_mj_antiiso[var_temp].at(3), -0.25);
        std::cout << mjzero[var_temp]->Integral(0, -1) << " "
                  << mjzero[var_temp]->GetBinContent(30) << " "
                  << mjzero[var_temp]->GetBinError(30) << std::endl;
        mjzero[var_temp]->Scale(
            1. /
            mjzero[var_temp]->Integral(0, -1));  // this is the nominal MJ shape

        std::cout << mjdelta[var_temp]->Integral(0, -1) << " "
                  << mjzero[var_temp]->Integral(0, -1) << std::endl;
        // mjdelta[var_temp]->Add(hist_mj_antiiso[var_temp].at(0),-1);
        i_obs++;
    }
    // perform shape extrapolation
    // int i =0;
    /*for(auto itr= hist_mj_antiiso.begin(); itr!= hist_mj_antiiso.end(); itr++,
    i++){ string var_temp = itr->first; vector<TH1D *> _delta; for(int j = 0; j
    < itr->second.size()-1; j++){ _delta.push_back((TH1D
    *)(hist_mj_antiiso[var_temp].at(j))->Clone(Form("mj_delta_%d_%d",i,j)));
                    _delta.at(j)->Add(hist_mj_antiiso[var_temp].at(j+1), -1.);
            }
            mjzero[var_temp] = (TH1D
    *)(hist_mj_antiiso[var_temp].at(0))->Clone(Form("mj_zero_%d",i)); for(int j
    =0; j < itr->second.size()-1; j++){ mjzero[var_temp]->Add(
    _delta.at(j), 1./(itr->second.size()-1));
            }
            for(int j =1; j <= mjzero[var_temp]->GetNbinsX(); j ++){
                    mjzero[var_temp]->SetBinError(j,
    fabs(mjzero[var_temp]->GetBinContent(j)-
    hist_mj_antiiso[var_temp].at(0)->GetBinContent(j)));
            }
    }*/

    // save the variations
    TDirectory *dir0 = fout->mkdir("hist");
    TDirectory *dir1 = fout->mkdir("smoothshapeNP1_uphist");
    TDirectory *dir2 = fout->mkdir("smoothshapeNP1_downhist");
    TDirectory *dir3 = fout->mkdir("smoothshapeNP2_uphist");
    TDirectory *dir4 = fout->mkdir("smoothshapeNP2_downhist");
    TDirectory *dir5 = fout->mkdir("smoothshapeNP3_uphist");
    TDirectory *dir6 = fout->mkdir("smoothshapeNP3_downhist");
    TDirectory *dir7 = fout->mkdir("smoothshapeNP4_uphist");
    TDirectory *dir8 = fout->mkdir("smoothshapeNP4_downhist");
    TDirectory *dir9 = fout->mkdir("intersectionpoint_uphist");
    TDirectory *dir10 = fout->mkdir("intersectionpoint_downhist");
    TDirectory *dir11 = fout->mkdir("shape_uphist");
    TDirectory *dir12 = fout->mkdir("shape_downhist");
    // TDirectory * dir13 = fout->mkdir("ref_hist");
    // TDirectory * dir14 = fout->mkdir("ref_shape");

    for (unsigned int i = 0; i < fitvar.size(); i++) {
        TH1D *central_fit;
        TH1D *shapevar_fit;
        string var_temp = fitvar[i];
        TH1D *MJ_nom = (TH1D *)mjzero[var_temp]->Clone(Form("Nom_obs%d", i));
        MJ_nom->Scale(Nmj);
        vector<TH1D *> hist_ParVar;
        for (int i_ParVar = 0; i_ParVar < 8;
             i_ParVar++) {  // 8 variations because of 4 parameters
            TH1D *temp_ParVar =
                (TH1D *)MJ_nom->Clone(Form("ParVar%d_obs%d", i_ParVar, i));
            hist_ParVar.push_back(temp_ParVar);
        }
        if (var_temp ==
            "WpT_Reco00") {  // do smoothing for uT, doesn't work at high uT
            central_fit = SmoothHist(MJ_nom, hist_ParVar, Nmj);
        } else
            central_fit = MJ_nom;

        // TH1D *
        // MJ_YieldUp=(TH1D*)mjzero[var_temp]->Clone(Form("YieldUp_obs%d",i));
        TH1D *MJ_YieldUp = (TH1D *)central_fit->Clone(Form("YieldUp_obs%d", i));
        MJ_YieldUp->Scale((Nmj + fabs(err)) / Nmj);
        // TH1D *
        // MJ_YieldDown=(TH1D*)mjzero[var_temp]->Clone(Form("YieldDown_obs%d",i));
        TH1D *MJ_YieldDown =
            (TH1D *)central_fit->Clone(Form("YieldDown_obs%d", i));
        MJ_YieldDown->Scale((Nmj - fabs(err)) / Nmj);

        // do smoothing for shape variation as well
        TH1D *MJ_ShapeUp =
            (TH1D *)mjdelta[var_temp]->Clone(Form("ShapeUp_obs%d", i));
        MJ_ShapeUp->Scale(Nmj);
        // TH1D *
        // MJ_ShapeDown=(TH1D*)mjzero[var_temp]->Clone(Form("ShapeDown_obs%d",i));
        TH1D *MJ_ShapeDown =
            (TH1D *)central_fit->Clone(Form("ShapeDown_obs%d", i));
        if (var_temp ==
            "WpT_Reco00") {  // do smoothing for uT, doesn't work at high uT
            vector<TH1D *> vec_empty;
            shapevar_fit = SmoothHist(MJ_ShapeUp, vec_empty, Nmj);
        } else
            shapevar_fit = MJ_ShapeUp;
        MJ_ShapeDown->Scale(2.);
        // MJ_ShapeDown->Add(mjdelta[var_temp],-1.);
        MJ_ShapeDown->Add(shapevar_fit, -1.);
        // save the output
        if (var_temp == "WpT_Reco")
            var_temp = "WpT_Reco_cut7";
        else if (var_temp == "elEtaSF")
            var_temp = "elEta";
        else if (var_temp == "muEtaSF")
            var_temp = "muEta";
        // the nominal + statistical error if no smoothing
        dir0->cd();
        CleanNegative(MJ_nom);
        // MJ_nom->Write(var_temp.c_str());
        central_fit->Write(var_temp.c_str());
        // the smoothing NPs, for now just use the nominal (no smoothing)
        dir1->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[0]->Write(var_temp.c_str());
        dir2->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[1]->Write(var_temp.c_str());
        dir3->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[2]->Write(var_temp.c_str());
        dir4->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[3]->Write(var_temp.c_str());
        dir5->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[4]->Write(var_temp.c_str());
        dir6->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[5]->Write(var_temp.c_str());
        dir7->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[6]->Write(var_temp.c_str());
        dir8->cd();
        MJ_nom->Write(var_temp.c_str());
        // hist_ParVar[7]->Write(var_temp.c_str());
        // yield and shape uncertainty
        dir9->cd();
        CleanNegative(MJ_YieldUp);
        MJ_YieldUp->Write(var_temp.c_str());
        dir10->cd();
        CleanNegative(MJ_YieldDown);
        MJ_YieldDown->Write(var_temp.c_str());
        dir11->cd();
        CleanNegative(MJ_ShapeUp);
        // MJ_ShapeUp->Write(var_temp.c_str());
        shapevar_fit->Write(var_temp.c_str());
        dir12->cd();
        CleanNegative(MJ_ShapeDown);
        MJ_ShapeDown->Write(var_temp.c_str());
        // dir13->cd();
        // MJ_nom->Write(var_temp.c_str());
        // dir14->cd();
        // MJ_ShapeUp->Write(var_temp.c_str());
    }

    /*for(int i = 0; i < fitvar.size(); i++){
            string var_temp = fitvar[i];
            double err_nor = err/Nmj;
            TH1F * error =  (TH1F *)mjzero[var_temp]->Clone(Form("error_%d",i));
            TH1F * delta =  (TH1F *)mjzero[var_temp]->Clone(Form("delta_%d",i));
            for(int j =1; j <= mjzero[var_temp]->GetNbinsX(); j ++)  {
                    if(mjzero[var_temp]->GetBinContent(j) !=0 &&
hist_data_antiiso[var_temp].at(0)->GetBinContent(j)!=0) delta->SetBinContent(j,
sqrt(pow(mjzero[var_temp]->GetBinError(j)/(mjzero[var_temp]->GetBinContent(j)),2)+
1./hist_data_antiiso[var_temp].at(0)->GetBinContent(j)));
            }
            float test1 = mjzero[var_temp]->Integral();
            T = Nmj/test1;
            mjzero[var_temp]->Scale(T);
            for(int j =1; j <= mjzero[var_temp]->GetNbinsX(); j ++)  {
                    //delta->SetBinContent(j, mjzero[var_temp]->GetBinContent(j)
* delta->GetBinContent(j )); mjzero[var_temp]->SetBinError(j,
mjzero[var_temp]->GetBinContent(j) * delta->GetBinContent(j));
            }
            TH1F * up = (TH1F *) mjzero[var_temp]->Clone(Form("up_%d",i));
            up->Scale( (Nmj+err)/Nmj);
            TH1F * down =  (TH1F *)mjzero[var_temp]->Clone(Form("down_%d",i));
            down->Scale((Nmj-err)/Nmj);
//    up->Add(delta);
//    down->Add(delta, -1);
            dir1-> cd();
            mjzero[var_temp]->Write(var_temp.c_str());
            dir2-> cd();
            up->Write(var_temp.c_str());
            dir3-> cd();
            down->Write(var_temp.c_str());
            if(var_temp == "elEta"){					//just
incase dir1-> cd(); mjzero[var_temp]->Write("muEta"); dir2-> cd();
                    up->Write("muEta");
                    dir3-> cd();
                    down->Write("muEta");
            }
    }*/
    std::cout << "Close root file" << std::endl;
    fout->Close();
}

TH1D *MJmodules::SmoothHist(
    TH1D *hist, std::vector<TH1D *> hist_ParVar,
    double input_yield) {  // non-linear fit both for central value and shape
                           // variation
    // TF1 * uTSmoothFunc=new
    // TF1("uTSmoothing","[0]*log([1]*x+1)*exp([2]*x)",0,100);
    TF1 *uTSmoothFunc = new TF1("uTSmoothing", "[0]*x/(1+[1]*x*x)", 0, 100);
    uTSmoothFunc->SetParameter(0, 1);
    uTSmoothFunc->SetParameter(1, 1);
    // uTSmoothFunc->SetParameter(2,1);
    // TF1 * uTSmoothFunc=new TF1("uTSmoothing","landau",0,1000);
    /*uTSmoothFunc->SetParameter(0,50);
    uTSmoothFunc->SetParLimits(0,0.1,1e4);
    uTSmoothFunc->SetParameter(1,10);
    uTSmoothFunc->SetParLimits(1,0.1,50);
    uTSmoothFunc->SetParameter(2,3);
    uTSmoothFunc->SetParLimits(2,0.1,50);*/
    // uTSmoothFunc->SetParameter(3,-0.1);
    // recover the yield
    TH1D *h_fit = (TH1D *)hist->Clone();
    TH1D *h_copy = (TH1D *)hist->Clone();
    h_fit->Reset();
    // h_copy->Rebin(2);
    // h_copy->Scale(1./h_copy->Integral(0,-1));
    double central_scale = 1.;
    h_copy->Fit("uTSmoothing", "R", "", 0, 100);
    // save the fit results
    // double arr_par[3];
    // double arr_err[3];
    // for (int ii = 0; ii < 3; ii++) {
    // arr_par[ii]=uTSmoothFunc->GetParameter(ii);
    // arr_err[ii]=uTSmoothFunc->GetParError(ii);
    // }
    // smoothed central value
    for (int ibin = 1; ibin <= hist->GetNbinsX(); ibin++) {
        double bin_center = h_fit->GetBinCenter(ibin);
        double this_width = h_fit->GetBinWidth(ibin) / h_fit->GetBinWidth(1);
        h_fit->SetBinContent(ibin, this_width * uTSmoothFunc->Eval(bin_center));
        h_fit->SetBinError(ibin, 0);
    }
    central_scale = input_yield / h_fit->Integral(0, -1);
    h_fit->Scale(central_scale);
    // variations
    for (unsigned int ii = 0; ii < hist_ParVar.size(); ii++) {
    }
    // return the central value
    return h_fit;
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

// Do Linear fit acrossing variables

void MJmodules::fitLinear(string pt, int nbin, vector<string> var,
                          vector<Double_t *> *x, vector<Double_t *> *y,
                          vector<Double_t *> *e) {

    ofstream oftxt, oftxt2;
    oftxt.open((pt + "ScanFit.txt").c_str(), ofstream::trunc);
    int Color[] = {1, 2, 3, 4, 28};
    TCanvas *myc =
        new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
    myc->SetGrid();
    TMultiGraph *mg = new TMultiGraph();
    vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
    vector<TF1 *> *fl = new vector<TF1 *>();
    double p1_up = -10.;
    double p1_down = 1e14;
    vector<double> vec_CentralValue;  // the yield at 0.025 for each observable
    vector<double> vec_InterceptErr;  // the difference of yield between 0 and
                                      // 0.025, for each observable
    // hard code for yield uncertainty 1/3
    int count_met_uTbins = 0;
    int count_mT_uTbins = 0;
    double yield_met_uTbins = 0;
    double yield_mT_uTbins = 0;
    int count_color = 0;
    // end hard code
    for (unsigned int i = 0; i < var.size(); i++) {
        TGraphErrors *_p =
            new TGraphErrors(nbin, x->at(i), y->at(i), 0, e->at(i));
        TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 100.);
        _p->Fit(_fl);
        //_p->SetMarkerStyle(4);
        _p->SetMinimum(0);
        _p->GetXaxis()->SetRangeUser(0, 0.5);
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            _p->SetMarkerColor(Color[count_color]);
        }
        _fl = _p->GetFunction(var[i].c_str());
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            _fl->SetLineColor(Color[count_color]);
            count_color++;
        }
        _fl->SetLineWidth(1);
        _fl->SetRange(0., 0.5);
        p->push_back(_p);
        fl->push_back(_fl);
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            mg->Add(_p);
        }
        oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
        oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
        oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
        oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;

        // now check the extrapolated point 0.025 (instead of 0.00)
        //

        double _up, _down;
        _up = _fl->GetParameter(1) + _fl->GetParError(1) +
              (_fl->GetParameter(0) - _fl->GetParError(0)) * 0.025;
        _down = _fl->GetParameter(1) - _fl->GetParError(1) +
                (_fl->GetParameter(0) + _fl->GetParError(0)) * 0.025;
        double staterr_p0 = fabs(-_fl->GetParError(0)) * 0.025;
        double staterr_p1 = fabs(_fl->GetParError(1));
        if (_up > p1_up)
            p1_up = _up;
        if (_down < 0.)
            _down = 0.;
        if (_down < p1_down)
            p1_down = _down;
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            vec_CentralValue.push_back(_fl->GetParameter(1) +
                                       _fl->GetParameter(0) *
                                           0.025);  // extrapolate to 0.025
            vec_InterceptErr.push_back(
                _fl->GetParameter(1));  // difference between Y-intercept and
                                        // central value is the uncertainty
        }
        // hard code for yield uncertainty 2/3
        TString this_var = var[i];
        if (this_var.BeginsWith("met_ut")) {
            count_met_uTbins++;
            yield_met_uTbins +=
                _fl->GetParameter(1) + _fl->GetParameter(0) * 0.025;
        } else if (this_var.BeginsWith("mT_ut")) {
            count_mT_uTbins++;
            yield_mT_uTbins +=
                _fl->GetParameter(1) + _fl->GetParameter(0) * 0.025;
        }
        // end hard code
        else {
            std::cout
                << "Only the first 3 observables are used for the linear scan!"
                << endl;
        }

        oftxt << var[i] << "_CenVal: " << (_up + _down) / 2. << endl;
        oftxt << var[i] << "_002Err: " << fabs(_fl->GetParameter(0) * 0.025)
              << endl;
        oftxt << var[i] << "_CenErr: " << fabs((_up - _down) / 2.) << endl;
        oftxt << var[i]
              << "_StatErr: " << sqrt(pow(staterr_p0, 2) + pow(staterr_p1, 2))
              << endl;
        oftxt << std::endl;
    }

    // oftxt << "CenVal: "<< (p1_up+p1_down)/2 << std::endl;
    // oftxt << "Err: "<< (p1_up-p1_down)/2 << std::endl;
    double output_CenVal = 0.;
    double output_Err = 0.;
    for (unsigned int i_vec = 0; i_vec < vec_CentralValue.size(); i_vec++) {
        output_CenVal += vec_CentralValue[i_vec];
    }
    output_CenVal /= vec_CentralValue.size();
    for (unsigned int i_vec = 0; i_vec < vec_InterceptErr.size(); i_vec++) {
        if (fabs(vec_CentralValue[i_vec] - vec_InterceptErr[i_vec]) >
            output_Err)
            output_Err =
                fabs(vec_CentralValue[i_vec] - vec_InterceptErr[i_vec]);
    }

    // hard code for yield uncertainty 3/3
    if (count_mT_uTbins == 5) {
        if (fabs(yield_mT_uTbins - output_CenVal) > output_Err) {
            output_Err = fabs(yield_mT_uTbins - output_CenVal);
        }
    }
    if (count_met_uTbins == 5) {
        if (fabs(yield_met_uTbins - output_CenVal) > output_Err) {
            output_Err = fabs(yield_met_uTbins - output_CenVal);
        }
    }
    // end hard code
    oftxt << "CenVal: " << output_CenVal << std::endl;
    oftxt << "Err: " << output_Err << std::endl;

    TLegend *leg = new TLegend(0.7, 0.12, 0.9, 0.32);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (unsigned int i = 0; i < var.size(); i++) {
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            leg->AddEntry(fl->at(i), var[i].c_str(), "L");
        }
    }

    // for(int i = 0; i< n_var; i++){
    for (unsigned int i = 0; i < var.size(); i++) {
        if (var[i] == "met" || var[i] == "muPt" || var[i] == "elPt" ||
            var[i] == "mT") {
            fl->at(i)->Draw("same");
            p->at(i)->Draw("*same, error");
        }
    }

    mg->SetMinimum(0000.);
    // mg->SetMaximum(8000);

    mg->Draw("ap");
    leg->Draw("same");
    mg->GetHistogram()->GetXaxis()->SetLimits(0., 0.5);
    mg->GetHistogram()->GetXaxis()->SetTitle("Isolation variable");
    // mg->GetHistogram()->GetXaxis()->SetTitle("ptcone20/Min(pT,50)[%]");
    mg->GetHistogram()->GetYaxis()->SetTitle("evaluated MJ");
    mg->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);
    myc->Modified();
    myc->Update();
    myc->SaveAs((pt + "LinearFit.pdf").c_str());
    myc->SaveAs((pt + "LinearFit.C").c_str());
}

// Linear fit acrossing ut/vars, for Intersection study

void MJmodules::fitLinearND(string pt, int n,
                            std::map<string, vector<Double_t *>> *x,
                            std::map<string, vector<Double_t *>> *y,
                            std::map<string, vector<Double_t *>> *e) {

    ofstream oftxt, oftxt2;
    oftxt.open((pt + "ScanFitND.txt").c_str(), ofstream::trunc);
    string var[3] = {"pfo_mT", "pfo_met", "leppt"};
    int n_var = 3;
    // int Color[]={2,3,4,6};
    int Color[] = {1, 2, 3, 4, 28};
    // int Style[] = {24, 26, 34, 27, 28, 29, 30};
    int Style2[] = {10, 9, 3, 2, 1, 4};
    TCanvas *myc =
        new TCanvas("myc", "Fitting 3 TGraphErrors with linear functions");
    myc->SetGrid();
    //   map<string, vector< TGraphErrors *> *>  mg;
    TMultiGraph *mg = new TMultiGraph();

    vector<TGraphErrors *> *p = new vector<TGraphErrors *>();
    vector<TF1 *> *fl = new vector<TF1 *>();
    double p1_up = -10.;
    double p1_down = 1e14;
    int Nset = 0;

    TLegend *legline = new TLegend(0.5, 0.3, 0.8, 0.5);
    legline->SetBorderSize(0.);
    for (auto _map = x->begin(); _map != x->end(); _map++, Nset++) {
        string _ut = _map->first;
        //      mg[_map->first] = new vector< TGraphErrors *>();

        for (int i = 0; i < n_var; i++) {
            TGraphErrors *_p = new TGraphErrors(n, (_map->second).at(i),
                                                ((*y)[_map->first]).at(i), 0,
                                                ((*e)[_map->first]).at(i));
            TF1 *_fl = new TF1(var[i].c_str(), "x ++ 1", 0, 1.);
            _p->Fit(_fl);
            //_p->SetMarkerStyle(Style[Nset]);
            _p->SetMarkerSize(1.8);
            _p->SetMarkerColor(Color[i]);
            _fl = _p->GetFunction(var[i].c_str());
            _fl->SetLineColor(Color[i]);
            _fl->SetLineWidth(1.5);
            _fl->SetLineStyle(Style2[Nset]);
            _fl->SetRange(0., 50);
            p->push_back(_p);
            fl->push_back(_fl);
            if (i != 2)
                mg->Add(_p);
            //      mg[_map->first]->push_back(_p);
            if (i == 0) {
                TF1 *temp = (TF1 *)_fl->Clone(Form("temp%d", Nset));
                temp->SetLineColor(kBlack);
                // temp->SetMarkerStyle(Style[Nset]);
                legline->AddEntry(temp, _ut.c_str(), "P");
            }
            oftxt << var[i] << "_p0: " << _fl->GetParameter(0) << std::endl;
            oftxt << var[i] << "_p1: " << _fl->GetParameter(1) << std::endl;
            oftxt << var[i] << "_p0_err: " << _fl->GetParError(0) << std::endl;
            oftxt << var[i] << "_p1_err: " << _fl->GetParError(1) << std::endl;
            //    oftxt<<std::endl;
            //    double _up = _fl->GetParameter(1) + _fl->GetParError(1)  ;
            //    double _down = _fl->GetParameter(1) - _fl->GetParError(1)  ;
            // std::cout<<_up << " " << _down << " "<< std::endl;
            //    if(_up>p1_up) p1_up = _up;
            //    if(_down<0.) _down = 0.;
            //    if(_down < p1_down) p1_down = _down;
        }
    }
    oftxt << "CenVal: " << (p1_up + p1_down) / 2 << std::endl;
    oftxt << "Err: " << (p1_up - p1_down) / 2 << std::endl;

    TLegend *leg = new TLegend(0.7, 0.7, 0.9, 0.9);
    for (int i = 0; i < n_var; i++)
        leg->AddEntry(fl->at(i), var[i].c_str(), "L");
    /*
     for(int i = 0; i< n_var; i++){
      fl->at(i)->Draw("same");
      p->at(i)->Draw("*same");
      }
      */
    //   mg->SetMaximum(45000);
    //  auto _map2  = (mg.begin())->second;/
    //  _map2->at(0)->SetMinimum(0.);
    //  _map2->at(0) ->GetHistogram()->GetXaxis()->SetLimits(0.,50);
    //  _map2->at(0) ->GetHistogram()->GetXaxis()->SetTitle("ptvarcone/pT[%]");
    // _map2->at(0) ->GetHistogram()->GetYaxis()->SetTitle("evaluated MJ");
    //  _map2->at(0) ->GetHistogram()->GetYaxis()->SetTitleOffset(1.55);
    //  mg->Draw("AP");
    mg->SetMinimum(0.);

    mg->Draw("AP");
    mg->GetXaxis()->SetLimits(0., 50);
    mg->GetXaxis()->SetTitle("ptvarcone/pT[%]");
    mg->GetYaxis()->SetTitle("evaluated MJ");
    mg->GetYaxis()->SetTitleOffset(1.55);
    leg->Draw("same");
    legline->Draw("same");

    //  for(auto _map = mg.begin(); _map!=mg.end(); _map++ ){
    //  auto _map2 = _map->second;
    //  for(int i = 0; i < n_var-1; i++){
    //   _map2->at(i)->Draw("APsame");
    //  }

    //}
    myc->Update();
    myc->SaveAs((pt + "NDLinearFit.png").c_str());
    myc->SaveAs((pt + "NDLinearFit.C").c_str());
}

#endif
