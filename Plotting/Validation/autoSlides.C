
#include "beamer.C"

void autoSlides(string outfile, string title, string plotlist) {

  string plot1, plot2;
  ifstream lst(plotlist.c_str());
    
  ofstream oftex(outfile);
  findAndReplaceAll(title, "_", "\\_");
  beamer_begin(oftex, title);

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



