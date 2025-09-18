#include "LHAPDFHelper.cxx"
#include "FitResult.cxx"
#include "AnalysisHelpers.cxx"
#include "analysis.cxx"
#include "PlotHelper.cxx"
#include "../AtlasStyle.C"


void plots_pdf(string path) {

  // distributions

  cout << "PATH " << path << endl;
  
  vector<PlotVar> plotvars;
  plotvars.push_back( PlotVar( path+"Selection/uT_cut8",    0,  25, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( path+"Selection/mT_cut8",   50, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( path+"Selection/elPt_cut8", 25,  60, 1, 0.95, 1.05) );

  SetAtlasStyle();

  // legends
  
  // reference files

  string dummy, filenom;
  ifstream fnom("tmp_nominal.txt");
  fnom >> dummy >> filenom;

  // MSHT20

  plots(filenom, "_PDF274", plotvars, "MSHT20nnlo_as118", true);
  
  // HERAPDF20

  plots(filenom, "_PDF612", plotvars, "HERAPDF20_NNLO_EIG", true);
  
  // CT18ANNLO

  plots(filenom, "_PDF142", plotvars, "CT18ANNLO", true);
  
  // CT18NNLO

  plots(filenom, "_PDF140", plotvars, "CT18NNLO", true);
  
  // NNPDF31

  plots(filenom, "_PDF3044", plotvars, "NNPDF31_nnlo_as_0118_hessian", true);
  
  // NNPDF40

  plots(filenom, "_PDF3316", plotvars, "NNPDF40_nnlo_hessian_pdfas", true);
  
}



