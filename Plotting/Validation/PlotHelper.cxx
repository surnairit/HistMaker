#ifndef PLOTHELPER_CXX
#define PLOTHELPER_CXX

#include "PlotHelper.h"

using namespace std;

PlotVar::PlotVar(string name, double xmin, double xmax, int rebin, double ymin, double ymax) {

    m_name = name;
    m_xmin = xmin;
    m_xmax = xmax;
    m_ymin = ymin;
    m_ymax = ymax;
    m_rebin = rebin;
}

PlotVar::~PlotVar() {
}

PlotHelper::PlotHelper() {

    //  SetAtlasStyle();
}

PlotHelper::~PlotHelper() {
}

void PlotHelper::labelize(string label) {

    TLatex* ltx = new TLatex(labelX, labelY, label.c_str());
    ltx->SetTextSize(.045);
    ltx->SetTextFont(42);
    ltx->SetNDC();
    ltx->Draw("same");
}

void PlotHelper::compare(const vector<TH1*> const_vh, string xtitle, string ytitle, double xmin, double xmax, double ymin, double ymax, string prefix) {

    TCanvas c;

    if (logy)
        c.SetLogy();

    vector<TH1*> vh;
    vh.reserve(const_vh.size());

    for (auto h : const_vh)
        vh.push_back((TH1*)h->Clone());

    int icol[] = {1, 2, 4, 6, 8, 45, 50, 94};

    if (xtitle != "")
        vh[0]->GetXaxis()->SetTitle(xtitle.c_str());
    if (ytitle != "")
        vh[0]->GetYaxis()->SetTitle(ytitle.c_str());

    if (xmin != -999 && xmax != -999)
        for (unsigned int i = 0; i < vh.size(); i++)
            vh[i]->GetXaxis()->SetRangeUser(xmin, xmax);

    char ytit[99];
    //  sprintf(ytit,"Entries / %.1f",vh[0]->GetBinWidth(1));
    //  vh[0]->GetYaxis()->SetTitle(ytit);

    if (norm) {
        for (unsigned int i = 0; i < vh.size(); i++)
            vh[i]->Scale(1. / vh[i]->Integral());
        sprintf(ytit, "Normmalized entries / %.1f", vh[0]->GetBinWidth(1));
        vh[0]->GetYaxis()->SetTitle(ytit);
    }

    TH1* hquadm = 0x0;
    TH1* hquadp = 0x0;

    if (ratio) {
        for (int i = vh.size() - 1; i >= 0; i--)
            vh[i]->Divide(vh[0]);
        vh[0]->GetYaxis()->SetTitle("Ratio");
        if (quadsum) {
            hquadm = (TH1*)vh[0]->Clone("hquadm");
            hquadm->SetLineColor(kBlue - 7);
            hquadm->SetLineWidth(2);
            hquadp = (TH1*)vh[0]->Clone("hquadp");
            hquadp->SetLineColor(kBlue - 7);
            hquadp->SetLineWidth(2);
            getHistPosError(vh[0], vh, hquadp, kOffset, 1.);
            getHistNegError(vh[0], vh, hquadm, kOffset, 1.);
        }
    }

    for (unsigned int i = 0; i < vh.size(); i++) {
        vh[i]->SetMarkerSize(.5);
        vh[i]->SetLineColor(kRed - 9);
        vh[i]->SetLineWidth(1);
        if (!allBlack) {
            vh[i]->SetLineWidth(2);
            vh[i]->SetLineColor(icol[i]);
            vh[i]->SetMarkerColor(icol[i]);
        }
        if (i == 0) {
            if (ymin != -999 && ymax != -999) {
                vh[0]->SetMinimum(ymin);
                vh[0]->SetMaximum(ymax);
            } else {
                vh[0]->SetMaximum(1.5 * (vh[0]->GetBinContent(vh[0]->GetMaximumBin())));
            }
            vh[0]->Draw("hist");
        } else
            vh[i]->Draw("hist same");
    }

    if (ratio and quadsum) {
        hquadp->Draw("hist same");
        hquadm->Draw("hist same");
    }

    double lxmin = legendXmin;
    double lxmax = lxmin + .15;
    double lymin = legendYmin;
    double lymax = lymin + 0.04 * vh.size();
    TLegend leg(lxmin, lymin, lxmax, lymax);
    leg.SetBorderSize(0);
    leg.SetTextSize(.035);
    leg.SetTextFont(42);
    for (unsigned i = 0; i < vh.size(); i++)
        leg.AddEntry(vh[i], vh[i]->GetTitle(), legendOption.c_str());
    if (!noLegend)
        leg.Draw();

    if (!noLabel)
        labelize(prefix);

    string plotname = vh[0]->GetName();
    (norm == true) ? plotname += "_norm" : plotname += "_abs";
    (ratio == true) ? plotname += "_ratio" : plotname += "_overlay";
    if (prefix != "") {
        gSystem->Exec(("mkdir -p " + prefix).c_str());
        plotname = prefix + "/" + plotname;
    }
    c.SaveAs((plotname + ".eps").c_str());
    c.SaveAs((plotname + ".pdf").c_str());
    c.SaveAs((plotname + ".png").c_str());
    c.SaveAs((plotname + ".C").c_str());

    TFile froot((plotname + ".root").c_str(), "recreate");
    for (int i = 0; i < vh.size(); i++) {
        vh[i]->SetName(((string)vh[i]->GetName() + "_" + to_string(i)).c_str());
        vh[i]->Write();
    }
    froot.Close();
}

#endif
