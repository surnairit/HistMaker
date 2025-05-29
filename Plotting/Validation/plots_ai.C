#include "LHAPDFHelper.cxx"
#include "FitResult.cxx"
#include "AnalysisHelpers.cxx"
#include "analysis.cxx"
#include "PlotHelper.cxx"
#include "../AtlasStyle.C"


void plots_ai(string path, string chan) {

  // distributions

  cout << "PATH " << path << endl;
  
  vector<PlotVar> plotvars;
  plotvars.push_back( PlotVar( "TruthSelection/truthpT_cut1",   0,  100, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthy_cut1",    0,   5, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthptl_cut1", 20,  60, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthmT_cut1",  40, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a0TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a1TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a2TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a3TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a4TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a5TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a6TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );
  plotvars.push_back( PlotVar( "TruthAnalysis/a7TruthCS_vs_pt", 0, 100, 1, 0.9, 1.0 ) );

  SetAtlasStyle();

  // legends
  
  vector<string> legends1;
  legends1.push_back("Powheg");
  legends1.push_back("NLO  A_{0}-A_{4}");
  legends1.push_back("NLO  A_{0}-A_{7}");
  legends1.push_back("NNLO A_{0}-A_{7}");

  // reference files

  vector<string> vars1;
  vars1.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aioff.root").c_str());
  vars1.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aistd.root").c_str());
  vars1.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aistd2.root").c_str());
  vars1.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aistd3.root").c_str());

  plots(vars1, legends1, plotvars, "aivar_20250510");

  
  // legends
  
  vector<string> legends2;
  legends2.push_back("Powheg");
  legends2.push_back("NLO  A_{0}-A_{4}");
  legends2.push_back("NNLO A_{0}-A_{4}");
  legends2.push_back("NNLO A_{0}-A_{7}");

  // reference files

  vector<string> vars2;
  vars2.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aioff.root").c_str());
  vars2.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aiold3.root").c_str());
  vars2.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aiold.root").c_str());
  vars2.push_back((path+"/"+chan+"/"+"PDFVar/mc16_5TeV.603394.PhPy8EG_AZNLO_Wminusenu_v2_r10243_var_aiold2.root").c_str());

  plots(vars2, legends2, plotvars, "aivar_20250526");

  
}



