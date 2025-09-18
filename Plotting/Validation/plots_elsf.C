#include "LHAPDFHelper.cxx"
#include "FitResult.cxx"
#include "AnalysisHelpers.cxx"
#include "analysis.cxx"
#include "PlotHelper.cxx"
#include "../AtlasStyle.C"


void plots_elsf(string path, string outdir) {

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

  // SF systematics

  plots(filenom, "Sys_FullSim", plotvars, outdir);
  
}



