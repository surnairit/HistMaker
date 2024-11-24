#include "LHAPDFHelper.cxx"
#include "FitResult.cxx"
#include "AnalysisHelpers.cxx"
#include "analysis.cxx"
#include "PlotHelper.cxx"
#include "../AtlasStyle.C"


void plots_qcd() {

  // distributions

  vector<PlotVar> plotvars;
  plotvars.push_back( PlotVar( "TruthSelection/truthpT_cut1",   0,  50, 1, 0.90, 1.10) );
  plotvars.push_back( PlotVar( "TruthSelection/truthy_cut1",    0,   5, 1, 0.90, 1.10) );
  plotvars.push_back( PlotVar( "TruthSelection/truthptl_cut1", 20,  60, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthmT_cut1",  40, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "WplusenuSelection/elPt_cut6",  25,  60, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "WplusenuSelection/mT_cut6",    50, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "WplusenuSelection/uT_cut6",     0,  50, 1, 0.95, 1.05) );

  vector<PlotVar> plotvars2;
  plotvars2.push_back( PlotVar( "WplusenuSelection/uT_cut8",    0,  25, 1, 0.985, 1.015) );
  plotvars2.push_back( PlotVar( "WplusenuSelection/mT_cut8",   50, 120, 1, 0.985, 1.015) );
  plotvars2.push_back( PlotVar( "WplusenuSelection/elPt_cut8", 25,  60, 1, 0.985, 1.015) );

  SetAtlasStyle();

  // legends
  
  vector<string> legends1;
  legends1.push_back("Nominal");
  legends1.push_back("#alpha_{S} = 0.116");
  legends1.push_back("#alpha_{S} = 0.120");
  legends1.push_back("g_{1} = 0.3");
  legends1.push_back("g_{1} = 0.7");
  legends1.push_back("Powheg");

  vector<string> legends2;
  legends2.push_back("Nominal");
  legends2.push_back("m_{b} = 4 GeV");
  legends2.push_back("m_{b} = 5.5 GeV");
  legends2.push_back("m_{c} = 1.2 GeV");
  legends2.push_back("m_{c} = 1.6 GeV");
  legends2.push_back("Powheg");

  // MSHT20

  // ... alphaS, g1
  
  vector<string> vars;
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem9.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem12.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.3_as_as118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.7_as_as118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "MSHT20nnlo1");
  plots(vars[5], "_PDF274", plotvars2, "MSHT20nnlo1");

  // ... mb, mc
  
  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118_mb_mem1.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118_mb_mem6.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118_mc_mem1.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118_mc_mem8.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends2, plotvars, "MSHT20nnlo2");
  
  // HERAPDF20

  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_HERAPDF20_13TeV_g1_0.5_as_118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_HERAPDF20_13TeV_g1_0.5_as_116.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_HERAPDF20_13TeV_g1_0.5_as_120.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_HERAPDF20_13TeV_g1_0.3_as_118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_HERAPDF20_13TeV_g1_0.7_as_118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "HERAPDF20");
  plots(vars[5], "_PDF612", plotvars2, "HERAPDF20");
  
  // CT18ANNLO

  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18ANNLO_13TeV_g1_0.5_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18ANNLO_13TeV_g1_0.5_as_0116.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18ANNLO_13TeV_g1_0.5_as_0120.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18ANNLO_13TeV_g1_0.3_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18ANNLO_13TeV_g1_0.7_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "CT18ANNLO");
  plots(vars[5], "_PDF142", plotvars2, "CT18ANNLO");
  
  // CT18NNLO

  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0116.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0120.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.7_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "CT18NNLO");
  plots(vars[5], "_PDF140", plotvars2, "CT18NNLO");
  
  // NNPDF31

  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0116.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0120.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF31_13TeV_g1_0.3_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF31_13TeV_g1_0.7_as_0118.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "NNPDF31");
  plots(vars[5], "_PDF3044", plotvars2, "NNPDF31");
  
  // NNPDF40

  vars.clear();
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01180.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01160.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF40_13TeV_g1_0.5_as_01200.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF40_13TeV_g1_0.3_as_01180.root");
  vars.push_back("../PDFVar2/test2_electrons_var_DYTURBO_NNLL_NNPDF40_13TeV_g1_0.7_as_01180.root");
  vars.push_back("../PDFVar2/test2_electrons_var_.root");
  
  plots(vars, legends1, plotvars, "NNPDF40");
  plots(vars[5], "_PDF3316", plotvars2, "NNPDF40");
  
  // references

  string fname = (string)std::getenv("WZDIR")+"/../CalibCorr/wzkin/PtY_ReweightInput_WZ_dyturbo-1.4.root";
  TFile fref(fname.c_str());
  vector<TH1*> vh;
  TCanvas c;
  int icol[] = {1, 2, 4, 6, 8, 1, 2, 4, 6, 8};
  SetAtlasStyle();
  gSystem->Exec("mkdir -p closure");
  
  // ... MSHT20

  TFile fmsht1("MSHT20nnlo1/truthpT_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fmsht1.Get(("truthpT_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem9/ptwplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem12/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.3_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.7_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.925,1.075);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_msht_pt.pdf");

  vh.clear();
  TFile fmsht2("MSHT20nnlo1/truthy_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fmsht2.Get(("truthy_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem9/ywplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem12/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.3_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.7_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.975,1.025);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_msht_y.pdf");
  
  // ... CT18NNLO

  vh.clear();
  TFile fct181("CT18NNLO/truthpT_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fct181.Get(("truthpT_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0116/ptwplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0120/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.7_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.925,1.075);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_ct18_pt.pdf");

  vh.clear();
  TFile fct182("CT18NNLO/truthy_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fct182.Get(("truthy_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0116/ywplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0120/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.7_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.975,1.025);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_ct18_y.pdf");
  
  // ... NNPFD31

  vh.clear();
  TFile fnn311("NNPDF31/truthpT_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fnn311.Get(("truthpT_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0116/ptwplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0120/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.3_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.7_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,50); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.925,1.075);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_nn31_pt.pdf");

  vh.clear();
  TFile fnn312("NNPDF31/truthy_cut1_norm_overlay.root");
  for(int i=0; i<5; i++)
    vh.push_back( (TH1*)fnn312.Get(("truthy_cut1_"+to_string(i)).c_str()) );
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0116/ywplus") );  vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0120/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.3_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.7_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25); vh.back()->GetXaxis()->SetRangeUser(0,5); 
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.975,1.025);
      vh[i]->Draw();
    } else if(i>4)
      vh[i]->Draw("same");
    else
      vh[i]->Draw("hist same");
  }
  c.SaveAs("closure/compref_nn31_y.pdf");
  
}



