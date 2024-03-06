int validation(string newname, string oldname, string dirname, string pdfname,
               bool docutflow = true) {

    gErrorIgnoreLevel = kWarning;

    int iok = 0;
    TCanvas c;

    TFile* fNew = TFile::Open(newname.c_str());
    TFile* fOld = TFile::Open(oldname.c_str());

    if (docutflow) {
        TH1* newCF = (TH1*)fNew->Get((dirname + "CutFlow").c_str());
        TH1* oldCF = (TH1*)fOld->Get((dirname + "CutFlow").c_str());

        c.Print((pdfname + "[").c_str());
        cout << "Histogram comparisons:" << endl;

        newCF->Add(oldCF, -1);
        if (newCF->GetSumOfWeights() != 0.)
            iok++;
        newCF->Draw();
        c.Print(pdfname.c_str());
        cout << " - " << setw(40) << oldCF->GetName() << "   "
             << (newCF->GetSumOfWeights() / oldCF->GetSumOfWeights()) * 100.
             << " %" << endl;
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
        hNew->Add(hOld, -1);
        if (hNew->GetSumOfWeights() != 0.)
            iok++;
        hNew->Draw();
        c.Print(pdfname.c_str());
        cout << " - " << setw(40) << hOld->GetName() << "   "
             << (hNew->GetSumOfWeights() / hOld->GetSumOfWeights()) * 100.
             << " %" << endl;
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
