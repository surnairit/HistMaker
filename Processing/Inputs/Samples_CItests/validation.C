void drawHistos(TCanvas& c, TH1* hold, TH1* hnew, string pdfname) {
    gStyle->SetOptTitle(kFALSE);
    gStyle->SetOptStat(0);
    TH1* hdiff = (TH1*)hnew->Clone();
    hdiff->Divide(hold);
    hdiff->SetTitle((hnew->GetName() + string(" Ratio")).c_str());
    hdiff->GetYaxis()->SetRangeUser(0.95, 1.05);
    hold->SetTitle((hold->GetName() + string(" old")).c_str());
    hnew->SetTitle((hnew->GetName() + string(" new")).c_str());
    hold->SetLineColor(kRed);
    hold->SetMarkerColor(kRed);
    hold->SetMarkerStyle(20);
    hold->SetMarkerSize(.5);
    hnew->SetLineColor(kBlue);
    hnew->SetMarkerColor(kBlue);
    hnew->SetMarkerStyle(24);
    hnew->SetMarkerSize(.5);
    hnew->SetLineStyle(2);
    c.cd(1);
    c.cd(1)->SetTopMargin(0);
    hold->Draw();
    hnew->Draw("same");
    c.cd(1)->BuildLegend();
    c.cd(2);
    c.cd(2)->SetTopMargin(0);
    hdiff->Draw();
    c.cd(2)->BuildLegend();
    c.cd();
    c.Print(pdfname.c_str());
}

int validation(string newname, string oldname, string dirname, string pdfname,
               bool docutflow = true) {

    gErrorIgnoreLevel = kWarning;

    int iok = 0;
    TCanvas c;
    c.Divide(1, 2);
    TFile* fNew = TFile::Open(newname.c_str());
    TFile* fOld = TFile::Open(oldname.c_str());

    c.Print((pdfname + "[").c_str());

    if (docutflow) {
        TH1* newCF = (TH1*)fNew->Get((dirname + "CutFlow").c_str());
        TH1* oldCF = (TH1*)fOld->Get((dirname + "CutFlow").c_str());
        TH1* diffCF = (TH1*)newCF->Clone();
        diffCF->Add(oldCF, -1);
        if (diffCF->GetSumOfWeights() != 0.)
            iok++;
        drawHistos(c, oldCF, newCF, pdfname);
        cout << "Histogram comparisons:" << endl;
        cout << " - " << setw(40) << oldCF->GetName() << "   "
             << (newCF->GetSumOfWeights() / oldCF->GetSumOfWeights()) * 100.
             << " %     iok = " << iok << endl;
    }

    fNew->cd(dirname.c_str());
    TKey* key;
    TIter next(gDirectory->GetListOfKeys());
    while ((key = (TKey*)next())) {
        TString testname = key->GetName();
        if (!testname.Contains("_cut7"))
            continue;
        TH1* hNew = (TH1*)fNew->Get((dirname + "/" + key->GetName()).c_str());
        TH1* hOld = (TH1*)fOld->Get((dirname + "/" + key->GetName()).c_str());
        if ((string)hNew->ClassName() != "TH1D")
            continue;
        TH1* hDiff = (TH1*)hNew->Clone();
        hDiff->Add(hOld, -1);
        if (hDiff->GetSumOfWeights() != 0.)
            iok++;
        drawHistos(c, hOld, hNew, pdfname);
        cout << "Histogram comparisons:" << endl;
        cout << " - " << setw(40) << hOld->GetName() << "   "
             << (hNew->GetSumOfWeights() / hOld->GetSumOfWeights()) * 100.
             << " %     iok = " << iok << endl;
    }

    c.Print((pdfname + "]").c_str());
    cout << "Status : " << iok << endl;
    if (iok > 0)
        cout << "Output differs from reference. If this is expected, update "
             << oldname << " using the CI artifacts" << endl;
    else
        cout << "Output and reference agree" << endl;

    return iok;
}
