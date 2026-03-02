#ifndef ANALYSIS_CXX
#define ANALYSIS_CXX

#include "AnalysisHelpers.h"
#include "FitResult.h"
#include "PlotHelper.h"

// Helper for Scetlib
void fill_coll_Scetlib(ifstream &filein, vector<string> &varstnp, vector<string> &varsnonpert, vector<string> &varsalphas) {
    string dummy, file;
    while (filein >> dummy >> file) {
        if (dummy.find("UP") != std::string::npos) {
            if (dummy.find("lambda") != std::string::npos) {
                varsnonpert.push_back(file);
            }

            if (dummy.find("gamma") != std::string::npos ||
                dummy.find("b_qg") != std::string::npos ||
                dummy.find("b_qqV") != std::string::npos ||
                dummy.find("h_qqV") != std::string::npos ||
                dummy.find("s_UP") != std::string::npos) {
                varstnp.push_back(file);
            }
        }
        if (dummy.find("as_116") != std::string::npos ||
            dummy.find("as_120") != std::string::npos) {
            varsalphas.push_back(file);
        }
        if (dummy.find("NOMINAL") != std::string::npos) {
            varsnonpert.push_back(file);
            varstnp.push_back(file);
            varsalphas.push_back(file);
        }
    }
}

// when there is one distribution to compare in each file

void plots(vector<string> vfiles, vector<string> titles, vector<PlotVar> plotvars, string outdir, bool ispdfvar = false) {

    PlotHelper ph;
    LHAPDFHelper lh;

    ph.noLabel = false;
    ph.legendOption = "l";
    ph.legendXmin = 0.75;
    ph.legendYmin = 0.65;

    double scale = 1.;
    bool symmhess = false;
    bool symmhessas = false;
    if (ispdfvar) {
        scale = lh.getErrorScale(outdir);
        if (lh.getErrorType(outdir) == "symmhessian")
            symmhess = true;
        if (lh.getErrorType(outdir) == "symmhessian+as")
            symmhessas = true;
    }

    //  string dirname = outdir + "/PDFset_" + to_string(pdfset) + "_" + lh.getName(pdfset);

    for (unsigned i = 0; i < plotvars.size(); i++) {

        vector<TH1 *> vhist;
        for (unsigned j = 0; j < vfiles.size(); j++) {
            TFile f(vfiles[j].c_str());
            vhist.push_back((TH1 *)f.Get((plotvars[i].m_name).c_str()));
            std::cout << "File: " << vfiles[j] << "  Histogram: " << plotvars[i].m_name << std::endl;
            vhist[j]->SetDirectory(0);
            vhist[j]->SetTitle(titles[j].c_str());
            vhist[j]->Rebin(plotvars[i].m_rebin);
        }

        // ph.norm=false;
        // ph.ratio=false;
        // ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax,               -999,               -999, outdir);

        // ph.norm=false;
        // ph.ratio=true;
        // ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, plotvars[i].m_ymin, plotvars[i].m_ymax, outdir);

        // ph.norm=true;
        // ph.ratio=true;
        // ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, plotvars[i].m_ymin, plotvars[i].m_ymax, outdir);

        ph.norm = true;
        ph.ratio = false;
        ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, -999, -999, outdir);

        ph.norm = false;
        ph.ratio = true;
        ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, plotvars[i].m_ymin, plotvars[i].m_ymax, outdir);
    }
}

// when one file contains several reweighted distributions

void plots(string file, string wildcard, vector<PlotVar> plotvars, string outdir, bool ispdfvar = false) {

    PlotHelper ph;
    LHAPDFHelper lh;
    ph.noLegend = true;
    ph.noLabel = false;
    ph.allBlack = true;

    double scale = 1.;
    bool symmhess = false;
    bool symmhessas = false;
    if (ispdfvar) {
        scale = 1. / lh.getErrorScale(outdir);
        if (scale == -999.) {
            cout << "plots: outdir = " << outdir << " is not a valid PDF name" << endl;
            return;
        }
        if (lh.getErrorType(outdir) == "symmhessian")
            symmhess = true;
        if (lh.getErrorType(outdir) == "symmhessian+as")
            symmhessas = true;
    }

    TFile f(file.c_str());

    for (unsigned i = 0; i < plotvars.size(); i++) {

        string hpath = plotvars[i].m_name;
        string hbase = basename(hpath.c_str());
        hpath.erase(hpath.find(hbase) - 1, hbase.length() + 1);  // -1 to remove the "/"

        vector<TH1 *> vhist = getHistVariations(&f, hpath, hbase, wildcard, scale);
        if (vhist.size() == 0) {
            cout << "Variations " << wildcard << "* not found in " << file << endl;
            return;
        }

        if (symmhessas) {
            cout << "plots: symmhessian+as PDF; Removing last two eigensets" << endl;
            cout << "plots: vhist size = " << vhist.size();
            vhist.pop_back();
            vhist.pop_back();
            cout << " -> " << vhist.size() << endl;
        }

        for (unsigned i = 0; i < vhist.size(); i++)
            cout << i << " " << vhist[i]->GetName() << endl;
        for (unsigned j = 0; j < vhist.size(); j++) {
            vhist[j]->SetDirectory(0);
            vhist[j]->Rebin(plotvars[i].m_rebin);
        }

        ph.norm = false;
        ph.ratio = false;
        ph.quadsum = true;
        ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, -999, -999, outdir);

        ph.norm = false;
        ph.ratio = true;
        ph.quadsum = true;
        ph.compare(vhist, "", "", plotvars[i].m_xmin, plotvars[i].m_xmax, plotvars[i].m_ymin, plotvars[i].m_ymax, outdir);
    }
}

// // when there is one distribution to fit in each file

// void fits(vector<string> vfiles, vector<string> titles, string hdir, vector<PlotVar> fitvars, FitResult& shifts, double refmass=80400.) {

//   TFile f0(vfiles[0].c_str());

//   for(unsigned k=0; k<fitvars.size(); k++) {

//     vector<double> bias;
//     vector<TH1*> vtmp  = getTemplates(&f0, hdir, fitvars[k].m_name, bias, fitvars[k].m_xmin, fitvars[k].m_xmax, fitvars[k].m_rebin);

//     for(unsigned i=0; i<vfiles.size(); i++) {

//       TFile* fPsd = TFile::Open(vfiles[i].c_str());
//       cout << fPsd << " " << vfiles[i] << endl;
//       TH1* hnominal = (TH1*) fPsd->Get((hdir+"/"+fitvars[k].m_name).c_str());
//       hnominal->Rebin(fitvars[k].m_rebin);
//       hnominal->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax);
//       hnominal->Scale(1./hnominal->Integral());

//       //      cout << "HNOM    " << hnominal->Integral() << endl;
//       // for(unsigned i=0; i<vtmp.size(); i++)
//       // 	cout << "HTMP  " << i << " " << vtmp[i]->Integral() << endl;

//       pair<double,double> mw_val_err = fitmW(vtmp, bias, hnominal, refmass);
//       //      cout << "valeur de la masse " << mw_val_err.first-refmass << " +/- " << mw_val_err.second << "   " << vfiles[i] << endl;

//       delete fPsd;
//       shifts.addResult(titles[i], fitvars[k].m_name, fitvars[k].m_xmin, fitvars[k].m_xmax, mw_val_err.first-refmass, fabs(mw_val_err.second));

//     }

//   }

// }

// // when one file contains several reweighted distributions to fit

// void fits(string file, string wildcard, int refset, string hdir, vector<PlotVar> fitvars, FitResult& shifts, double refmass=80400., bool dovars=true) {

//   cout << endl << "Fitting : " << endl;
//   cout << " - file : " << file << endl;
//   cout << " - pdf :  " << refset << endl;

//   TFile f(file.c_str());

//   for(unsigned k=0; k<fitvars.size(); k++) {

//     vector<double> bias;
//     vector<TH1*> vtmp  = getTemplates(&f, hdir, fitvars[k].m_name, bias, fitvars[k].m_xmin, fitvars[k].m_xmax, fitvars[k].m_rebin);

//     vector<TH1*> vhist = getHistVariations(&f, hdir, fitvars[k].m_name, wildcard, refset);

//     unsigned imax = vhist.size();
//     if(!dovars)
//       imax = 1;

//     cout << "   - obs :  " << fitvars[k].m_name << endl;
//     cout << "   - tmps : " << vtmp.size() << endl;
//     cout << "   - vars : " << vhist.size() << endl;

//     for(unsigned i=0; i<imax; i++) {

//       vhist[i]->Rebin(fitvars[k].m_rebin);
//       vhist[i]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin, fitvars[k].m_xmax);
//       vhist[i]->Scale(1./vhist[i]->Integral());
//       pair<double,double> mw_val_err = fitmW(vtmp, bias, vhist[i], refmass);

//       // UGLY : because the MiNNLO sample has 331100 instead of 331500 elsewhere
//       string pdfname = vhist[i]->GetTitle();
//       // if(pdfname=="PDFset331100")
//       // 	pdfname = "PDFset331500";

//       shifts.addResult(pdfname, fitvars[k].m_name, fitvars[k].m_xmin, fitvars[k].m_xmax, mw_val_err.first-refmass, fabs(mw_val_err.second));

//     }

//   }

// }

// // PMCS special

// void fits_pmcs(vector<string> vfiles, vector<string> titles, string hdir, vector<PlotVar> fitvars, FitResult& shifts, double refmass=80400.) {

//   TFile f0(vfiles[0].c_str());

//   for(unsigned k=0; k<fitvars.size(); k++) {

//     //    vector<double> bias = {-80., -40., 0., 40., 80.};
//     vector<double> bias = {-40., 0., 40.};

//     vector<TH1*> vtmp;
//     vtmp.push_back( (TH1*) f0.Get((hdir+"/"+fitvars[k].m_name+"_78").c_str()) ); vtmp[0]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax); vtmp[0]->Scale(1./vtmp[0]->Integral());
//     vtmp.push_back( (TH1*) f0.Get((hdir+"/"+fitvars[k].m_name+"_79").c_str()) ); vtmp[1]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax); vtmp[1]->Scale(1./vtmp[1]->Integral());
//     vtmp.push_back( (TH1*) f0.Get((hdir+"/"+fitvars[k].m_name+"_80").c_str()) ); vtmp[2]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax); vtmp[2]->Scale(1./vtmp[2]->Integral());
//     // vtmp.push_back( (TH1*) f0.Get((hdir+"/"+fitvars[k].m_name+"_51").c_str()) ); vtmp[3]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax); vtmp[3]->Scale(1./vtmp[3]->Integral());
//     // vtmp.push_back( (TH1*) f0.Get((hdir+"/"+fitvars[k].m_name+"_52").c_str()) ); vtmp[4]->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax); vtmp[4]->Scale(1./vtmp[4]->Integral());

//     for(unsigned i=0; i<vfiles.size(); i++) {

//       TFile* fPsd = TFile::Open(vfiles[i].c_str());
//       //      TH1* hnominal = (TH1*) fPsd->Get((hdir+"/"+fitvars[k].m_name+"_50").c_str());
//       TH1* hnominal = (TH1*) fPsd->Get((hdir+"/"+fitvars[k].m_name+"_79").c_str());
//       hnominal->Rebin(fitvars[k].m_rebin);
//       hnominal->GetXaxis()->SetRangeUser(fitvars[k].m_xmin,fitvars[k].m_xmax);
//       hnominal->Scale(1./hnominal->Integral());

//       // cout << "HNOM    " << hnominal->Integral() << endl;
//       // for(unsigned i=0; i<vtmp.size(); i++)
//       // 	cout << "HTMP  " << i << " " << vtmp[i]->Integral() << endl;

//       pair<double,double> mw_val_err = fitmW(vtmp, bias, hnominal, refmass);
//       //      cout << "valeur de la masse " << mw_val_err.first-refmass << " +/- " << mw_val_err.second << "   " << vfiles[i] << endl;

//       delete fPsd;
//       shifts.addResult(titles[i], fitvars[k].m_name, fitvars[k].m_xmin, fitvars[k].m_xmax, mw_val_err.first-refmass, fabs(mw_val_err.second));

//     }

//   }

// }

#endif
