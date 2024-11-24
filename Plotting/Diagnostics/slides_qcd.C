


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

void beamer_slide(ofstream& out, string title, string plot1) {

  out << "\\begin{frame}" << endl;
  out << "\\frametitle{"+title+"}" << endl;
  out << "\\includegraphics[width=0.7\\textwidth]{"+plot1+"}" << endl;
  out << "\\end{frame}" << endl;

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



void slides_qcd(string outfile, string title, string plotlist) {

  string plot1, plot2;
  ifstream lst(plotlist.c_str());
    
  ofstream oftex(outfile);
  beamer_begin(oftex, title.c_str());

  while(lst >> plot1 >> plot2) {

    findAndReplaceAll(plot1, "_", "\\_");
    findAndReplaceAll(plot2, "_", "\\_");

    string title = plot1+" \\\\ "+plot2;
    findAndReplaceAll(title,".pdf","");
    findAndReplaceAll(title, "MUR1\\_MUF1\\_", "");

    beamer_slide(oftex, title, plot1, plot2);

  }

  //  beamer_slide(oftex, allup, missup);
  beamer_end(oftex);

}



