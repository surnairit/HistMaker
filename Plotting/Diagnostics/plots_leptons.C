


void findAndReplaceAll( std::string& data,  
                        const std::string& match,  
                        const std::string& replace) 
{ 
   // Get the first occurrence 
   size_t pos = data.find(match); 
 
   // Repeat till end is reached 
   while( pos != std::string::npos) 
    { 
        data.replace(pos, match.size(), replace); 
      
       // Get the next occurrence from the current position 
        pos = data.find(match, pos+replace.size()); 
    } 
} 



void beamer_begin(ofstream& out, string title) {

  out << "\\documentclass{beamer}" << endl;
  out << "\\title{"+title+"}" << endl;
  out << "\\date{\\today}" << endl;
  out << "\\begin{document}" << endl;
  out << "\\maketitle" << endl;

}

void beamer_end(ofstream& out) {

  out << "\\end{document}" << endl;

}

void beamer_slide(ofstream& out, string title, string plot1, string plot2) {

  out << "\\begin{frame}" << endl;
  out << "\\frametitle{"+title+"}" << endl;
  out << "\\includegraphics[width=0.49\\textwidth]{"+plot1+"}" << endl;
  out << "\\includegraphics[width=0.49\\textwidth]{"+plot2+"}" << endl;
  out << "\\end{frame}" << endl;

}

void beamer_slide(ofstream& out, vector<string> allvars, vector<string> missvars) {

  out << "\\begin{frame}" << endl;
  out << "\\frametitle{Summary}" << endl;
  out << "\\begin{itemize}" << endl;
  out << "\\item Variations:";
  for(int i=0; i<allvars.size(); i++) {
    findAndReplaceAll(allvars[i], "_", "\\_");
    out << allvars[i] << " ";
  }
  out << endl;
  out << "\\item Missing:";
  for(int i=0; i<missvars.size(); i++) {
    findAndReplaceAll(missvars[i], "_", "\\_");
    out << missvars[i] << " ";
  }
  if(missvars.size()==0)
    out << "None" << endl;
  out << endl;
  out << "\\end{itemize}" << endl;
  out << "\\end{frame}" << endl;

}



void plots_leptons(string outfile, string title, string histopath) {

  string file, varname;
  vector<string> allup, foundup, missup, alldn, founddn, missdn;

  ifstream i1("tmp_nominal.txt");
  i1 >> varname >> file;
  TFile fnom(file.c_str());
  TH2D* hnom = (TH2D*)fnom.Get(histopath.c_str());
  hnom->SetDirectory(0);
  hnom->Scale(1./hnom->Integral());
  hnom->SetTitle("Nominal");
  cout << hnom->GetEntries() << endl;

  ifstream i2("tmp_upvariations.txt");
  vector<TH2D*> hvup;
  vector<string> svup;
  while(i2 >> varname >> file) {
    cout << varname << " " << file << endl;
    allup.push_back(varname);
    if(file=="Missing") {
      missup.push_back(varname);
    } else {
      TFile fvar(file.c_str());
      TH2D* h = (TH2D*)fvar.Get(histopath.c_str());
      h->SetDirectory(0);
      h->Scale(1./h->Integral());
      h->Divide(hnom);
      h->SetTitle(varname.c_str());
      hvup.push_back(h);    
      svup.push_back(varname);
      foundup.push_back(varname);
    }
  }

  ifstream i3("tmp_dnvariations.txt");
  vector<TH2D*> hvdn;
  vector<string> svdn;
  while(i3 >> varname >> file) {
    cout << varname << " " << file << endl;
    alldn.push_back(varname);
    if(file=="Missing") {
      missdn.push_back(varname);
    } else {
      TFile fvar(file.c_str());
      TH2D* h = (TH2D*)fvar.Get(histopath.c_str());
      h->SetDirectory(0);
      h->Scale(1./h->Integral());
      h->Divide(hnom);
      h->SetTitle(varname.c_str());
      hvdn.push_back(h);    
      svdn.push_back(varname);
      founddn.push_back(varname);
    }
  }

  ofstream oftex(outfile);
  beamer_begin(oftex, title.c_str());

  gStyle->SetOptStat(0);
  TCanvas c;
  for(int i=0; i<hvup.size(); i++) {
 
    hvup[i]->GetXaxis()->SetRangeUser(15.,60.);
    hvup[i]->GetZaxis()->SetRangeUser(.975,1.025);
    hvup[i]->Draw();
    c.SaveAs((svup[i]+".pdf").c_str());

    hvdn[i]->GetXaxis()->SetRangeUser(15.,60.);
    hvdn[i]->GetZaxis()->SetRangeUser(.975,1.025);
    hvdn[i]->Draw();
    c.SaveAs((svdn[i]+".pdf").c_str());

    string plot1 = svup[i];
    findAndReplaceAll(plot1, "_", "\\_");
    string plot2 = svdn[i];
    findAndReplaceAll(plot2, "_", "\\_");
    string title = plot1;
    findAndReplaceAll(title, "\\_\\_1up", "");
    beamer_slide(oftex, title, plot1, plot2);

  }

  beamer_slide(oftex, allup, missup);
  beamer_slide(oftex, alldn, missdn);
  beamer_end(oftex);

}



