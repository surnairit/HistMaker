#include <TChain.h>
#include <TEnv.h>
#include <TFile.h>
#include <TH1.h>
#include <TH2.h>
#include <TLorentzVector.h>
#include <TROOT.h>
#include <TTree.h>
#include <stdio.h>

#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "MultiJetModules.h"
#include "StdArg.hpp"
#include "TClass.h"
#include "TDirectory.h"
#include "TDirectoryFile.h"
#include "TKey.h"
#include "TObjArray.h"
#include "TObjString.h"
#include "TObject.h"
#include "TString.h"
#include "TSystem.h"
#include "TSystemDirectory.h"

using namespace std;

vector<string> split(string str, string sep = " ");
vector<double> dsplit(string str, string pattern = " ");
void CutAndRebinHistogram(TH1D*& hist, double minXCut, int rebinFactor);
void getFiles(string path, vector<string> &files);

void dofit(string file);
void doscan(string file);
void doobtain(string file);

string iso_var = "ptcone20";
// string iso_var="topoetcone20";

int main(int argc, char **argv) {

    StdArg arg(argc, argv);
    arg.keys << "--input"
             << "--obtain"
             << "--fit"
             << "--scan";
    arg.Process();
    string input = "inputlist";
    bool isObtain = false;  //	Get MJ from CR using given numbers
    bool isFit = false;     //  Fit MJ with FR and CR
    bool isScan = false;    //	Scan MJ with all vars and isos
    if (arg.Key("--input"))
        input = arg.Get<string>("--input");
    if (arg.Key("--fit"))
        isFit = arg.Get<bool>("--fit");
    if (arg.Key("--obtain"))
        isObtain = arg.Get<bool>("--obtain");
    if (arg.Key("--scan"))
        isScan = arg.Get<bool>("--scan");

    if (isFit)
        dofit(input);
    else if (isObtain)
        doobtain(input);
    else if (isScan)
        doscan(input);
    else {
        cout << "missing input" << endl;
        return 1;
    }

    return 1;
}

void dofit(string file) {

    MJmodules *test = new MJmodules();

    std::map<std::string, vector<std::string> *> map_mc;

    TString set_file = file;
    TString outdir = "./Output/";

    TEnv *m_set = new TEnv();
    m_set->ReadFile(set_file, EEnvLevel(0));

    std::string ch = m_set->GetValue("Channel", "");
    double SqrtS = std::stod(m_set->GetValue(
        "SqrtS",
        "13"));  // general scale to MC, not recommended  (for lumi test
    std::string var = m_set->GetValue("Var", "");
    std::string cat_iso = m_set->GetValue("CatIso", iso_var.c_str());
    std::string ut_cut = m_set->GetValue("ut_cut", "");
    std::string pdata = m_set->GetValue("Data", "");
    // std::string NoRICpdata = m_set->GetValue("NoRIC", ""); // test20230419
    std::string pmc = m_set->GetValue("MC", "");
    std::string mc_name = m_set->GetValue("MC_name", "");
    bool isRooFit = m_set->GetValue("isRooFit", false);
    float mc_scale = std::stod(m_set->GetValue(
        "MC_scale",
        "1.0"));  // general scale to MC, not recommended  (for lumi test

    test->SetMCScale(mc_scale);
    if (isRooFit)
        test->SetRooFit();

    std::vector<TFile *> vdata, vsig, vbkg;
    TFile *data;
    vector<TFile *> vmc;
    vector<string> vpmc, vmc_name;
    vpmc = split(pmc);
    vmc_name = split(mc_name);

    string tightDir = ch + "Selection_Tight";
    string looseDir = ch + "Selection_Loose";
    
    string cuttight = m_set->GetValue("cuttight", "");
    string cutloose = m_set->GetValue("cutloose", "");
    // string cuttight = "cut6";  // cut6 for original, cut7 for uT<25GeV
    //                            // //default tight region(SR,CR2) cut
    // string cutloose =
    //     "cut4";  // cut4 default loose region(FR,CR1), cut5 includes the uT<25 cut
    // TString utcut = ut_cut;
    // if(utcut.Contains("15")) cutloose = "cut7";
    // //needed if an additional cut on ptW is placed else
    // if(utcut.Contains("20")) cutloose = "cut6"; else if(utcut.Contains("30"))
    // cutloose = "cut5"; else cutloose = "cut5"; // cut4 for default ; cut 5
    // for uT<25GeV ; cut6 for mT>10GeV; cut7 for mT>25GeV;

    // fit range:
    //
    TString Tvar = var;
    TString Tch = ch;
    TString TSqrtS = TString::Itoa(int(SqrtS), 10);
    bool isMu = Tch.Contains("mu");
    string svar;
    float range_down = -200.;
    float range_up = 200.;
    // To change the step length of isolation, modify iso_cut and iso_interval

    // double iso_cut=0.1;		//MJB		//FR and SR, default=0.1
    // double iso_interval=0.1;//step length in CRs, 0.1 recommended
    //
    // double Nslices=4;

    int rebin = 1; //3;
    int rebin_cutoff_CR = 0.; //25000;
    int rebin_cutoff_SR = 0.; //25000;

    // if(Tvar.Contains("mT"))	 {range_down = 0.; range_up = 60.; svar=
    // "m^{T}[GeV]"; }
    if (Tvar.Contains("mT")) {
        range_down = 0.e3;
        range_up = 150.e3;
        svar = "m^{T}[MeV]";
        rebin_cutoff_CR = 0;
        rebin_cutoff_SR = 0 ; //50000;
    }  // extend the fit range to include the Jacobian peak
    // if(Tvar.Contains("met"))	 {range_down = 0.; range_up = 25.; svar =
    // "E_{T}#{miss}[GeV]";}
    if (Tvar.Contains("met")) {
        range_down = 0.e3;
        range_up = 100.e3;
        svar = "E_{T}#{miss}[MeV]";
        rebin_cutoff_CR = 0;
        rebin_cutoff_SR = 0 ; //25000;
    }
    if (Tvar.Contains("uT")) {
        range_down = 0.e3;
        range_up = 100.e3;
        svar = "u_{T} [GeV]";
        rebin_cutoff_CR = 0;
        rebin_cutoff_SR = 0 ; //25000;
    }


    // if(Tvar.Contains("Pt"))	 {range_down = 25.; range_up = 34.; if(isMu)
    // svar = "muon p_{T}[GeV]"; else svar = "elec p_{T}[GeV]"; }
    // if(Tvar.Contains("Pt"))	 {range_down = 25; range_up = 100.e3; if(isMu)
    // svar = "muon p_{T}[MeV]"; else svar = "elec p_{T}[MeV]"; }
    if (Tvar.Contains("Pt") || Tvar.Contains("pt")) {
        range_down = 25.e3;
        range_up = 100.e3;
        if (isMu)
            svar = "muon p_{T}[MeV]";
        else
            svar = "elec p_{T}[MeV]";
    }
    if (Tvar.Contains("dPhi")) {
        range_down = 0;
        range_up = 7;
        svar = "delta Phi";
    }  // delta Phi

    // vector<int> bin = {0,2,3,4,5,6,7,8};		//step : 0.05 of
    // ptcone20/pT non-hard coded prefer
    //  vector<int> bin;
    //  bin.push_back(0);
    //  bin.push_back(iso_cut/0.05);
    //  for(int ii=0;ii<Nslices;ii++){
    //    bin.push_back(int((ii+1)*iso_interval/0.05)+iso_cut/0.05);
    //    std::cout << int((ii+1)*iso_interval/0.05)+iso_cut/0.05 << endl;
    //  }

    // MJB
    //  vector<int> bin = {1,3,5,7,9,11};    //use this for CRs moved by 0.05 to
    //  the right
    vector<int> bin = {0, 2, 4, 6, 8, 10};  // use this for default CRs

    test->InputVarName(svar);

    // a new function? with var / up /down input?

    // Get data and EW files
    //
    data = TFile::Open(pdata.c_str());

    // TFile * NoRICdata=TFile::Open(NoRICpdata.c_str(),"READ"); // test20230419

    //	if(vpmc.size() != vmc_name.size()) {cout<< "Missing EW process name"
    //<<endl; return 0;}
    for (unsigned int i = 0; i < vpmc.size(); i++) {
        TFile *_temp = TFile::Open((vpmc.at(i)).c_str());
        vmc.push_back(_temp);
    }
    // Get all histograms

    for (unsigned int i = 0; i < bin.size() - 1; i++) {

        // data: signal region, fit region, control 1, control 2
        TH2F *_temp2D;
        TH1D *_temp1D;
        vector<TH1D *> *_tempMC = new vector<TH1D *>();

        string _cut;
        _cut = cuttight;

        _temp2D = (TH2F *)data->Get(
            (tightDir + "/" + var + "_vs_" + iso_var + "topT_" + _cut).c_str());
        cout << "GetHist: "
             << tightDir + "/" + var + "_vs_" + iso_var + "topT_" + _cut
             << endl;
        // for the calculation of isolation center
        test->vec_datatight_finebin.push_back(
            _temp2D->Integral(0, -1, 2 * i + 1, 2 * i + 1));
        test->vec_datatight_finebin.push_back(
            _temp2D->Integral(0, -1, 2 * i + 2, 2 * i + 2));

        // _temp1D	=
        // _temp2D->ProjectionX((tightDir+_temp2D->GetName()+Form("_%stopT_%d",iso_var,
        // i)+"_Data_Tight").c_str(), bin.at(i)+1,bin.at(i+1));

        // MJB
        if (i == 0)
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_Data_Tight")
                    .c_str(),
                1, 2);
        else
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_Data_Tight")
                    .c_str(),
                bin.at(i) + 1, bin.at(i + 1));

        // _temp1D	=
        // _temp2D->ProjectionX((tightDir+_temp2D->GetName()+"_"+iso_var+"topT_"+std::to_string(i)+"_Data_Tight").c_str(),
        // bin.at(i)+1,bin.at(i+1));

        // _temp1D->Rebin(rebin);
        CutAndRebinHistogram(_temp1D, rebin_cutoff_SR, rebin);

        if (i == 0)
            test->InputData_SR(_temp1D);
        else
            test->MultiInputData_CR_tight(_temp1D);

        _cut = cutloose;

        _temp2D = (TH2F *)data->Get(
            (looseDir + "/" + var + "_vs_" + iso_var + "topT_" + _cut).c_str());
        // TH2F * NoRIC_temp2D = (TH2F
        // *)NoRICdata->Get((looseDir+"/"+var+"_vs_"+iso_var+"topT_"+_cut).c_str());
        // // test20230419

        // for the calculation of isolation center
        test->vec_dataloose_finebin.push_back(
            _temp2D->Integral(0, -1, 2 * i + 1, 2 * i + 1));
        test->vec_dataloose_finebin.push_back(
            _temp2D->Integral(0, -1, 2 * i + 2, 2 * i + 2));

        // if(0)_temp1D =
        // NoRIC_temp2D->ProjectionX((looseDir+_temp2D->GetName()+Form("_%stopT_%d",iso_var,
        // i)+"_Data_Loose").c_str(), bin.at(i)+1,bin.at(i+1)); // test20230419
        // else
        //    _temp1D =
        //    _temp2D->ProjectionX((looseDir+_temp2D->GetName()+Form("_%stopT_%d",iso_var,
        //    i)+"_Data_Loose").c_str(), bin.at(i)+1,bin.at(i+1)); //
        //    test20230419

        // MJB
        if (i == 0)
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_Data_Loose")
                    .c_str(),
                1, 2);
        else
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_Data_Loose")
                    .c_str(),
                bin.at(i) + 1, bin.at(i + 1));

        // _temp1D	=
        // _temp2D->ProjectionX((tightDir+_temp2D->GetName()+"_"+iso_var+"topT_"+std::to_string(i)+"_Data_Loose").c_str(),
        // bin.at(i)+1,bin.at(i+1));
        // _temp1D->Rebin(rebin);
        CutAndRebinHistogram(_temp1D, rebin_cutoff_CR, rebin);

        if (i == 0)
            test->InputData_FR(_temp1D);
        else
            test->MultiInputData_CR_loose(_temp1D);

        _cut = cuttight;
        _tempMC->clear();
        string _str = tightDir;
        for (unsigned int j = 0; j < vmc.size(); j++) {
            _temp2D = (TH2F *)(vmc.at(j))->Get(
                (_str + "/" + var + "_vs_" + iso_var + "topT_" + _cut).c_str());
            if (j == 0) {  // only study the uT<1000 cut
                // for the calculation of isolation center
                test->vec_MCtight_finebin.push_back(
                    _temp2D->Integral(0, -1, 2 * i + 1, 2 * i + 1));
                test->vec_MCtight_finebin.push_back(
                    _temp2D->Integral(0, -1, 2 * i + 2, 2 * i + 2));
            }

            // _temp1D =
            // _temp2D->ProjectionX((_str+_temp2D->GetName()+Form("_%stopT_%d_",iso_var,i)+
            // vmc_name.at(j)+_str).c_str(), bin.at(i)+1,bin.at(i+1));

            // MJB
            if (i == 0)
                _temp1D = _temp2D->ProjectionX(
                    (_str + _temp2D->GetName() + "_" + iso_var + "topT_" +
                     std::to_string(i) + "_" + vmc_name.at(j) + _str)
                        .c_str(),
                    1, 2);
            else
                _temp1D = _temp2D->ProjectionX(
                    (_str + _temp2D->GetName() + "_" + iso_var + "topT_" +
                     std::to_string(i) + "_" + vmc_name.at(j) + _str)
                        .c_str(),
                    bin.at(i) + 1, bin.at(i + 1));

            // _temp1D	=
            // _temp2D->ProjectionX((_str+_temp2D->GetName()+"_"+iso_var+"topT_"+std::to_string(i)+"_"+
            // vmc_name.at(j)+_str).c_str(), bin.at(i)+1,bin.at(i+1));
            // _temp1D->Rebin(rebin);
            CutAndRebinHistogram(_temp1D, rebin_cutoff_SR, rebin);

            _tempMC->push_back(_temp1D);
        }
        if (i == 0)
            test->InputMC_SR(*_tempMC, vmc_name);
        else
            test->MultiInputMC_CR_tight(*_tempMC, vmc_name);

        _cut = cutloose;
        _tempMC->clear();
        _str = looseDir;
        for (unsigned int j = 0; j < vmc.size(); j++) {
            _temp2D = (TH2F *)(vmc.at(j))->Get(
                (_str + "/" + var + "_vs_" + iso_var + "topT_" + _cut).c_str());
            if (j == 0) {  // only study the uT<1000 cut
                // for the calculation of isolation center
                test->vec_MCloose_finebin.push_back(
                    _temp2D->Integral(0, -1, 2 * i + 1, 2 * i + 1));
                test->vec_MCloose_finebin.push_back(
                    _temp2D->Integral(0, -1, 2 * i + 2, 2 * i + 2));
            }
            //   _temp1D =
            //   _temp2D->ProjectionX((_str+_temp2D->GetName()+Form("_%stopT_%d_",iso_var,i)+
            //   vmc_name.at(j)+_str).c_str(), bin.at(i)+1,bin.at(i+1));

            // MJB
            if (i == 0)
                _temp1D = _temp2D->ProjectionX(
                    (_str + _temp2D->GetName() + "_" + iso_var + "topT_" +
                     std::to_string(i) + "_" + vmc_name.at(j) + _str)
                        .c_str(),
                    1, 2);
            else
                _temp1D = _temp2D->ProjectionX(
                    (_str + _temp2D->GetName() + "_" + iso_var + "topT_" +
                     std::to_string(i) + "_" + vmc_name.at(j) + _str)
                        .c_str(),
                    bin.at(i) + 1, bin.at(i + 1));

            //   _temp1D	=
            //   _temp2D->ProjectionX((_str+_temp2D->GetName()+"_"+iso_var+"topT_"+std::to_string(i)+"_"+
            //   vmc_name.at(j)+_str).c_str(), bin.at(i)+1,bin.at(i+1));
            // _temp1D->Rebin(rebin);
            CutAndRebinHistogram(_temp1D, rebin_cutoff_CR, rebin);
            _tempMC->push_back(_temp1D);
        }
        if (i == 0)
            test->InputMC_FR(*_tempMC, vmc_name);
        else
            test->MultiInputMC_CR_loose(*_tempMC, vmc_name);
    }

    TH1F *CR2_data_ptcone20 = nullptr, *CR2_ew_ptcone20 = nullptr,
         *CR2_mj_ptcone20 = nullptr;

    for (unsigned int j = 0; j < vmc.size(); j++) {
        // TH1F * temp1D = (TH1F
        // *)(vmc.at(j))->Get((tightDir+"/"+iso_var+"topT_"+cuttight).c_str());
        TH1F *temp1D = (TH1F *)(vmc.at(j))->Get(
            (tightDir + "/" + cat_iso + "topT_" + cuttight).c_str());
        // debug
        //  cout<<tightDir+"/"+cat_iso+"topT_"+cuttight<<" "<<j<<endl;
        if (j == 0)
            CR2_ew_ptcone20 = temp1D;
        else
            CR2_ew_ptcone20->Add(temp1D);
    }
    // CR2_data_ptcone20 =  (TH1F
    // *)data->Get((tightDir+"/"+iso_var+"topT_"+cuttight).c_str());
    CR2_data_ptcone20 = (TH1F *)data->Get(
        (tightDir + "/" + cat_iso + "topT_" + cuttight).c_str());
    CR2_mj_ptcone20 = (TH1F *)CR2_data_ptcone20->Clone("mj_ptcone20topT");
    // debug
    //  cout<<CR2_ew_ptcone20->GetName()<<endl;
    CR2_mj_ptcone20->Add(CR2_ew_ptcone20, -1.);

    std::vector<float> iso_mid;

    for (unsigned int i = 1; i < bin.size() - 1; i++) {
        TH1F *temp =
            (TH1F *)CR2_mj_ptcone20->Clone(Form("mj_ptcone20_bin%d", i));
        int down = temp->FindBin(0.05 * bin.at(i) +
                                 0.0001);  // 0.05 is the unit of "bin"
        int up = temp->FindBin(0.05 * bin.at(i + 1) - 0.0001);
        temp->GetXaxis()->SetRange(down, up);
        iso_mid.push_back(temp->GetMean());
    }
    // std::vector<float> iso = {0.1, 0.15 , 0.2, 0.25, 0.30, 0.35, 0.4};
    //  std::vector<float> iso;
    //  iso.push_back(iso_cut);
    //  for(int ii=0;ii<Nslices;ii++){
    //    iso.push_back(iso_cut+(ii+1)*iso_interval);
    //  }

    // MJB
    //  std::vector<float> iso = {0.15,0.25,0.35,0.45,0.55}; 	//use this for
    //  CRs moved by 0.05 to the right
    std::vector<float> iso = {0.1, 0.2, 0.3, 0.4,
                              0.5};  // use this for default CRs

    test->InputIsolationVec_CR(iso, iso_mid);
    // test->InputIsolation_FR(0, iso_cut);
    test->InputIsolation_FR(0, 0.1);  // MJB
    test->InputFitValueRange(range_down, range_up);
    test->Process(Tvar, TSqrtS, Tch);
    return;
}

void doscan(string file) {

    string dir_path = file;
    // std::string::size_type sz;
    vector<string> set_files;
    string outdir = "./ScanFit/";
    system(("mkdir -p " + outdir).c_str());
    cout << "Now using constum configs under " + dir_path << endl;
    vector<string> vars;
    getFiles(file, set_files);
    vector<Double_t *> *x, *y;
    map<string, vector<Double_t *>> *e;

    x = new vector<Double_t *>();
    y = new vector<Double_t *>();
    e = new map<string, vector<Double_t *>>();
    int nbin = 0;
    vector<string> errs;
    for (int i = 0; i < int(set_files.size());
         i++) {  // tempfit_var, var = met, mT, pT
        TEnv *m_set = new TEnv();
        m_set->ReadFile((dir_path + set_files.at(i)).c_str(), EEnvLevel(0));
        string _var = m_set->GetValue("Var", "");
        vars.push_back(_var);

        vector<string> results = split((string)m_set->GetValue("Result", ""));
        errs = split((string)m_set->GetValue("Error", "total"));
        vector<double> isoup = dsplit((string)m_set->GetValue("Iso_up", ""));
        vector<double> isodown =
            dsplit((string)m_set->GetValue("Iso_down", ""));
        int n = results.size();
        Double_t *_x = new Double_t[n];
        Double_t *_y = new Double_t[n];
        //  Double_t *_e = new Double_t[n];
        x->push_back(_x);
        y->push_back(_y);
        //  e->push_back(_e);
        nbin = results.size();
        for (auto _err : errs) {
            Double_t *_e = new Double_t[n];
            ((*e)[_err]).push_back(_e);
        }
        for (int k = 0; k < int(results.size());
             k++) {  // NumberOfPoints4Extrapolation
            TEnv *m_set2 = new TEnv();
            m_set2->ReadFile((results.at(k)).c_str(), EEnvLevel(0));
            string sc = m_set2->GetValue("MJ_normalized", "1000");
            // double test =
            // std::stod(m_set2->GetValue("MJ_normalized","1000"));
            (x->at(i))[k] =
                std::stod(m_set2->GetValue("Isolation_mean", "1000"));
            (y->at(i))[k] =
                std::stod(m_set2->GetValue("MJ_normalized", "1000"));

            for (auto _err : errs) {
                TString _str = "MJ_normalized_" + _err + "_err";
                ((*e)[_err].at(i))[k] = std::stod(m_set2->GetValue(_str, "0."));
            }
        }
    }
    MJmodules *test = new MJmodules();
    for (auto _err : errs) {
        // outdir = "./ScanFit/"+_err+"/";
        outdir = "./ScanFit/";
        system(("mkdir -p " + outdir).c_str());
        test->fitLinear(outdir, nbin, vars, x, y,
                        &(*e)[_err]);  // NumberOfPoints4Extrapolation
        test->fitLinearNew(outdir, nbin, vars, x, y, &(*e)[_err]);
    }
    return;
}

void doobtain(string file) {
    string outdir = "./Out_plotMJ/";
    system(("mkdir -p " + outdir).c_str());
    std::cout << "Make output directory" << std::endl;

    TEnv *m_set = new TEnv();
    TEnv *m_set2 = new TEnv();
    m_set->ReadFile(file.c_str(), EEnvLevel(0));
    string ch = m_set->GetValue("Channel", "");
    // bool isSmooth = m_set->GetValue("Smooth",0);
    string p_ew_antiiso = m_set->GetValue("EW", "");
    string p_data_antiiso = m_set->GetValue("data", "");
    vector<string> vars = split(m_set->GetValue("Vars", ""));
    string scanfile = m_set->GetValue("scanvalue", "");
    m_set2->ReadFile(scanfile.c_str(), EEnvLevel(0));
    // float ctr = m_set2->GetValue("CenVal", 0.);
    // float err_Extrap = m_set2->GetValue("CenExtrap", 0.);// The yield
    // uncertainty receives two sources. float err_Slice =
    // m_set2->GetValue("CenSlice", 0.); vector<float> ctr_vec (vars.size());
    map<string, float> ctr_vec;
    vector<float> err_extrap_vec(vars.size());
    vector<float> err_stat_vec(vars.size());

    for (unsigned int j = 0; j < vars.size(); j++) {
        // ctr_vec[j] = m_set2->GetValue((vars[j] + "_CenVal").c_str(), 0.);
        ctr_vec[vars[j]] = m_set2->GetValue((vars[j] + "_CenVal").c_str(), 0.);
        // std::cout << vars[j] << "  " << ctr_vec[j] <<endl;
        err_extrap_vec[j] = m_set2->GetValue((vars[j] + "_002Err").c_str(), 0.);
        err_stat_vec[j] = m_set2->GetValue((vars[j] + "_StatErr").c_str(), 0.);
    }

    map<string, vector<TH1D *>> hist_mc_antiiso, hist_data_antiiso;
    vector<int> bin = {0, 2, 4, 6, 8, 10};
    TFile *data = TFile::Open(p_data_antiiso.c_str());
    TFile *mc = TFile::Open(p_ew_antiiso.c_str());

    string tightDir = ch + "Selection_Tight";
    string cuttight = m_set->GetValue("cuttight", "");

    

    int rebin = 1; //3;

    for (unsigned int i = 1; i < bin.size() - 1; i++) {
        for (unsigned int j = 0; j < vars.size(); j++) {
            string var = vars[j];
            TH2F *_temp2D;
            TH1D *_temp1D;
            string _cut;
            _cut = cuttight;
            _temp2D = (TH2F *)data->Get(
                (tightDir + "/" + var + "_vs_" + iso_var + "topT_" + _cut)
                    .c_str());
            // _temp1D =
            // _temp2D->ProjectionX((tightDir+_temp2D->GetName()+Form("_%stopT_%d",iso_var,i)+"_Data_Tight").c_str(),
            // bin.at(i)+1,bin.at(i+1));
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_Data_Tight")
                    .c_str(),
                bin.at(i) + 1, bin.at(i + 1));
            CutAndRebinHistogram(_temp1D, 0, rebin);
            hist_data_antiiso[var].push_back(_temp1D);
            _temp2D = (TH2F *)mc->Get(
                (tightDir + "/" + var + "_vs_" + iso_var + "topT_" + _cut)
                    .c_str());
            // _temp1D =
            // _temp2D->ProjectionX((tightDir+_temp2D->GetName()+Form("_%stopT_%d",iso_var,
            // i)+"_EW_Tight").c_str(), bin.at(i)+1,bin.at(i+1));
            _temp1D = _temp2D->ProjectionX(
                (tightDir + _temp2D->GetName() + "_" + iso_var + "topT_" +
                 std::to_string(i) + "_EW_Tight")
                    .c_str(),
                bin.at(i) + 1, bin.at(i + 1));
            CutAndRebinHistogram(_temp1D, 0, rebin);
            hist_mc_antiiso[var].push_back(_temp1D);
        }
    }
    MJmodules *test = new MJmodules();
    // test->ObtainMJ(ctr,err_Extrap, err_Slice, outdir+ch+".root",
    // hist_mc_antiiso, hist_data_antiiso); //,isSmooth);// The yield
    // uncertainty receives two sources.
    test->ObtainMJ_Wmass(
        ctr_vec, err_extrap_vec, err_stat_vec, outdir + ch + ".root",
        hist_mc_antiiso,
        hist_data_antiiso);  //,isSmooth);// The yield uncertainty receives two
                             // sources.

    std::cout << "do ObtainMJ" << std::endl;
    return;
}

void getFiles(string path, vector<string> &files) {
    TSystemDirectory dir(path.c_str(), path.c_str());
    TList *_files = dir.GetListOfFiles();
    if (_files) {
        TSystemFile *file;
        TString fname;
        TIter next(_files);
        while ((file = (TSystemFile *)next())) {
            fname = file->GetName();
            if (fname.Contains("fit")) {
                files.push_back((string)fname);
            }
        }
    }
}

vector<string> split(string str, string pattern) {
    vector<string> result;
    string::size_type temp;
    // std::string::size_type sz;
    // cout<<str<<endl;
    if (pattern.empty())
        return result;
    str = str + pattern;
    int size = str.size();
    for (int i = 0; i < size; i++) {
        temp = str.find(pattern, i);
        if (int(temp) < size) {
            string s = str.substr(i, temp - i);
            result.push_back(s);
            i = temp + pattern.size() - 1;
        }
    }
    return result;
}

vector<double> dsplit(string str, string pattern) {
    vector<double> result;
    string::size_type temp;
    // std::string::size_type sz;
    if (pattern.empty())
        return result;
    str = str + pattern;
    int size = str.size();
    for (int i = 0; i < int(size); i++) {
        temp = str.find(pattern, i);
        if (int(temp) < size) {
            string s = str.substr(i, temp - i);
            result.push_back(stod(s));
            i = temp + pattern.size() - 1;
        }
    }
    return result;
}

void CutAndRebinHistogram(TH1D*& hist, double minXCut, int rebinFactor) {
    if (!hist) {
        std::cerr << "Error: Input histogram is null." << std::endl;
        return;
    }

    // Get original info
    int nbins = hist->GetNbinsX();
    double xmax = hist->GetXaxis()->GetXmax();

    // Find the first bin with center >= minXCut
    int startBin = hist->FindBin(minXCut);
    double newXmin = hist->GetBinLowEdge(startBin);
    int newNbins = nbins - startBin + 1;

    if (newNbins <= 0) {
        std::cerr << "Warning: No bins left after x >= " << minXCut << std::endl;
        delete hist;
        hist = nullptr;
        return;
    }

    // Create a new histogram
    TString name = TString(hist->GetName()) + "_cut_rebinned";
    TH1D* newHist = new TH1D(name, hist->GetTitle(), newNbins, newXmin, xmax);

    // Copy content from old to new
    for (int i = startBin; i <= nbins; ++i) {
        double content = hist->GetBinContent(i);
        double error = hist->GetBinError(i);
        int newBin = newHist->FindBin(hist->GetBinCenter(i));
        newHist->SetBinContent(newBin, content);
        newHist->SetBinError(newBin, error);
    }

    // Rebin and Replace
    newHist->Rebin(rebinFactor);
    delete hist;
    hist = newHist;
}