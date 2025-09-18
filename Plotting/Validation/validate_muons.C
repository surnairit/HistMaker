
#include "beamer.C"


void validate_muons(string outfile, string title, string histopath) {

  string file, varname;
  vector<string> allvar, foundvar, missvar;

  cout << histopath << endl;
  
  ifstream i1("tmp_nominal.txt");
  i1 >> varname >> file;
  TFile fnom(file.c_str());
  TH1* hnom = (TH1*)fnom.Get(histopath.c_str());
  hnom->SetDirectory(0);
  hnom->Scale(1./hnom->Integral());
  hnom->SetTitle("Nominal");
  cout << hnom->GetEntries() << endl;
  string hname=hnom->GetName();

  ifstream i2("tmp_variations.txt");
  vector<TH1*> hvvar;
  vector<string> svvar;
  while(i2 >> varname >> file) {
    cout << varname << " " << file << endl;
    allvar.push_back(varname);
    if(file=="Missing") {
      missvar.push_back(varname);
    } else {
      TFile fvar(file.c_str());
      TH1* h = (TH1*)fvar.Get(histopath.c_str());
      h->SetDirectory(0);
      h->Scale(1./h->Integral());
      h->Divide(hnom);
      h->SetTitle(varname.c_str());
      hvvar.push_back(h);    
      svvar.push_back(varname);
      foundvar.push_back(varname);
    }
  }

  ofstream oftex(outfile);
  beamer_begin(oftex, title.c_str());

  gStyle->SetOptStat(0);
  TCanvas c;
  for(int i=0; i<hvvar.size(); i=i+2) {
 
    hvvar[i]->GetXaxis()->SetRangeUser(15.,60.);
    hvvar[i]->GetZaxis()->SetRangeUser(.99,1.01);
    hvvar[i]->Draw();
    c.SaveAs((hname+"_"+svvar[i]+".pdf").c_str());

    hvvar[i+1]->GetXaxis()->SetRangeUser(15.,60.);
    hvvar[i+1]->GetZaxis()->SetRangeUser(.99,1.01);
    hvvar[i+1]->Draw();
    c.SaveAs((hname+"_"+svvar[i+1]+".pdf").c_str());

    string plot1 = hname+"_"+svvar[i];
    findAndReplaceAll(plot1, "_", "\\_");
    string plot2 = hname+"_"+svvar[i+1];
    findAndReplaceAll(plot2, "_", "\\_");
    string title = plot1;
    //    findAndReplaceAll(title, "\\_\\_1up", "");
    beamer_slide(oftex, title, plot1, plot2);

  }

  beamer_slide(oftex, allvar, missvar);
  beamer_end(oftex);

}



