// Script to apply a selection to a TTree in a TFile and (optionally) save only
// specified variables To compile:
//   $(root-config --cxx) -o skim skim.cxx $(root-config --libs --cflags)

#include "skim.h"

#include "ROOT/RDFHelpers.hxx"
#include "ROOT/RDataFrame.hxx"
#include "TChain.h"
#include "TFile.h"
#include "TH1D.h"

using namespace std;

int main(int argc, const char **argv) {
    if (argc < 3) {  // print usage
        cout << "Usage: skim input.root[:treename] output.root [selection] "
                "[variables,to,save]"
             << endl;
        return 0;
    }

    // First argument: parse input file and tree names
    TString input(argv[1]);
    TString filename, treename;
    TString tok;
    Ssiz_t from = 0;
    bool isfirst = true;
    while (input.Tokenize(tok, from, ":")) {
        if (isfirst)
            filename = tok;
        else
            treename = tok;
        isfirst = false;
    }
    if (treename.Strip() == "")
        treename = "treeAnaWZ";

    vector<TString> filenames;
    if (!filename.EndsWith(".root")) {  // assume this is a text file containing
                                        // a list of files
        ifstream input_file(filename);
        if (!input_file.is_open()) {
            cerr << "Could not open the file - '" << tok.Data() << "'" << endl;
        } else {
            string line;
            while (getline(input_file, line)) {
                TString tline = TString(line.c_str());
                tline = tline.Strip(TString::kBoth);
                if (tline.BeginsWith("#") || tline == "")
                    continue;
                filenames.push_back(tline);
            }
        }
    } else {
        filenames.push_back(filename);
    }

    // Other arguments
    TString output(argv[2]);
    TString selection("1>0");
    if (argc > 3)
        selection = argv[3];

    // ROOT::EnableImplicitMT();  // Tell ROOT you want to go parallel

    // make the RDataFrame
    TChain tch(treename);
    for (auto f : filenames)
        tch.Add(f);
    ROOT::RDataFrame d(tch);

    // optional: select columns to save
    vector<string> vars;
    if (argc > 4) {
        TString varlist(argv[4]);
        tok = "";
        from = 0;
        while (varlist.Tokenize(tok, from, ",")) {
            if (!d.HasColumn(tok.Data()))
                continue;
            vars.push_back(tok.Data());
        }
    } else {
        vars = d.GetColumnNames();
    }

    // remove duplicates
    set<string> vars_s(vars.begin(), vars.end());
    vars = vector<string>(vars_s.begin(), vars_s.end());

    // print what we have parsed
    cout << "Input file: " << filename.Data() << endl;
    cout << "Input tree: " << treename.Data() << endl;
    cout << "Output file: " << output.Data() << endl;
    cout << "Selection: " << selection.Data() << endl;
    cout << "Variables to save: ";
    for (auto v : vars)
        cout << v << " ";
    cout << endl;

    // Apply the filter
    auto d_filtered = d.Filter(selection.Data(), selection.Data());
    auto cutReport = d_filtered.Report();
    auto n_pass = d_filtered.Count();

#if ROOT_VERSION_CODE >= ROOT_VERSION(6, 26, 0)
    // turn RVec's into std::vector's (need ROOT version >= 6.26 for Redefine)
    for (auto &&colName : vars) {
        TString coltype(d.GetColumnType(colName));
        auto i = coltype.Index("RVec");
        if (i > 0) {
            auto coltype_old = coltype;
            coltype = coltype.ReplaceAll("ROOT::VecOps::RVec", "std::vector");
            d_filtered = d_filtered.Redefine(
                colName, TString(coltype + "(" + colName + ".begin()," +
                                 colName + ".end())")
                             .Data());
        }
    }
#endif

#if ROOT_VERSION_CODE >= \
    ROOT_VERSION(6, 30, 0)  // ROOT now has a built-in progress bar
    ROOT::RDF::Experimental::AddProgressBar(d_filtered);
#endif
    cout << "Will start processing " << filename.Data() << " ("
         << filenames.size() << " files)..." << endl;
    d_filtered.Snapshot(treename, output, vars);
    cout << "Done! " << *n_pass << " entries written to " << output.Data()
         << endl;
    cutReport->Print();

    // copy the CutFlow histo if present
    TFile *f_in = TFile::Open(filenames[0]);
    TH1D *h = (TH1D *)f_in->Get("CutFlow");
    if (h) {
        h = NULL;
        for (auto f : filenames) {
            f_in = TFile::Open(f);
            if (!h)
                h = (TH1D *)f_in->Get("CutFlow");
            else
                h->Add((TH1D *)f_in->Get("CutFlow"));
        }

        TFile *f_out = TFile::Open(output, "UPDATE");
        f_out->cd();

        // // add the skim to the cutflow histo
        // for (int i=1; i<h->GetNbinsX(); i++) {
        //    if (TString(h->GetXaxis()->GetBinLabel(i)) == "" &&
        //    h->GetBinContent(i)==0) {
        //       h->GetXaxis()->SetBinLabel(i,selection.Data());
        //       h->SetBinContent(i,*n_pass);
        //       break;
        //    }
        // }

        // write the histo
        h->Write();
        f_out->Close();
        cout << "Added CutFlow histo to " << output << endl;
    }
}
