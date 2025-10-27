#include "LHAPDFHelper.cxx"
#include "FitResult.cxx"
#include "AnalysisHelpers.cxx"
#include "analysis.cxx"
#include "PlotHelper.cxx"
#include "../AtlasStyle.C"


void plots_qcd(string path) {

  // distributions

 cout << "PATH " << path << endl;
  
  vector<PlotVar> plotvars;
  plotvars.push_back( PlotVar( "TruthSelection/truthpT_cut1",   0, 100, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthy_cut1",    0,   5, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthptl_cut1", 20,  60, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( "TruthSelection/truthmT_cut1",  40, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( path+"Selection/muPt_cut6",     25,  60, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( path+"Selection/mT_cut6",       50, 120, 1, 0.95, 1.05) );
  plotvars.push_back( PlotVar( path+"Selection/uT_cut6",        0,  50, 1, 0.95, 1.05) );

  vector<PlotVar> plotvars2;
  plotvars2.push_back( PlotVar( path+"Selection/uT_cut8",    0,  25, 1, 0.95, 1.05) );
  plotvars2.push_back( PlotVar( path+"Selection/mT_cut8",   50, 120, 1, 0.95, 1.05) );
  plotvars2.push_back( PlotVar( path+"Selection/elPt_cut8", 25,  60, 1, 0.95, 1.05) );

  SetAtlasStyle();

  // legends
  
  vector<string> legends1;
  legends1.push_back("Nominal");
  legends1.push_back("#alpha_{S} = 0.116");
  legends1.push_back("#alpha_{S} = 0.120");
  legends1.push_back("g_{1} = 0.3");
  legends1.push_back("g_{1} = 0.7");
  legends1.push_back("Powheg");
  legends1.push_back("Powheg, old rew.");

  vector<string> legends2;
  legends2.push_back("Nominal");
  legends2.push_back("m_{b} = 4 GeV");
  legends2.push_back("m_{b} = 5.5 GeV");
  legends2.push_back("m_{c} = 1.2 GeV");
  legends2.push_back("m_{c} = 1.6 GeV");
  legends2.push_back("Powheg");
  legends2.push_back("Powheg, old rew.");

  vector<string> legends3;
  legends3.push_back("Nominal");
  legends3.push_back("#Gamma_{cusp} UP");
  legends3.push_back("#Gamma_{#mu}^{q} UP");
  legends3.push_back("#Gamma_{#nu} UP");
  legends3.push_back("b_{qg} UP");
  legends3.push_back("b_{qqV} UP");
  legends3.push_back("b_{qqV}^{h} UP");
  legends3.push_back("s UP");

  vector<string> legends4;
  legends4.push_back("Nominal");
  legends4.push_back("b_{0}/b_{max}^{#nu} UP");
  legends4.push_back("#lambda_{2}^{#nu} UP");
  legends4.push_back("#lambda_{4}^{#nu} UP");
  legends4.push_back("#lambda_{#infty}^{#nu} UP");
  legends4.push_back("#lambda_{2} UP");
  legends4.push_back("#lambda_{4} UP");
  legends4.push_back("#lambda_{#infty} UP");

  // reference files
  vector<string> vars;
  string dummy, filenom, fileold, file;
  ifstream fnom("tmp_nominal.txt");
  fnom >> dummy >> filenom;
  ifstream fold("tmp_oldqcd.txt");
  fold >> dummy >> fileold;


  // CT18NNLO_as_0118
  vector<string> varstnp;
  vector<string> varsnonpert;
  ifstream fct18as("tmp_CT18NNLO_as_0118_variations.txt");
  while (fct18as >> dummy >> file) {
      if (dummy.find("UP") != std::string::npos) {
        if (dummy.find("lambda") != std::string::npos ||
            dummy.find("b0_over_bmax") != std::string::npos) {
            varsnonpert.push_back(file);
        }

        if (dummy.find("gamma") != std::string::npos ||
          dummy.find("b_qg") != std::string::npos ||
          dummy.find("b_qqV") != std::string::npos ||
          dummy.find("h_qqV") != std::string::npos ||
          dummy.find("s_UP") != std::string::npos) {
          varstnp.push_back(file);
      }
    }
    if (dummy.find("NOMINAL") != std::string::npos) {
        varsnonpert.push_back(file);
        varstnp.push_back(file);
    }
  }
  std::cout << "varsnonpert size: " << varsnonpert.size() << std::endl;
  std::cout << "varstnp size: " << varstnp.size() <<
    std::endl;
  std::cout << "legends4 size: " << legends4.size() << std::endl;
  std::cout << "legends3 size: " << legends3.size() << std::endl;
  plots(varsnonpert, legends4, plotvars, "CT18NNLOas0118nonpert");
  plots(varstnp, legends3, plotvars, "CT18NNLOas0118");

  // CT18ANNLO_as_0118
  varstnp.clear();
  varsnonpert.clear();
  ifstream fct18aas("tmp_CT18ANNLO_as_0118_variations.txt");
  while (fct18aas >> dummy >> file) {
      if (dummy.find("UP") != std::string::npos) {
        if (dummy.find("lambda") != std::string::npos ||
            dummy.find("b0_over_bmax") != std::string::npos ||
            dummy.find("NOMINAL") != std::string::npos) {
            varsnonpert.push_back(file);
        }

        if (dummy.find("gamma") != std::string::npos ||
          dummy.find("b_qg") != std::string::npos ||
          dummy.find("b_qqV") != std::string::npos ||
          dummy.find("h_qqV") != std::string::npos ||
          dummy.find("s_UP") != std::string::npos ||
          dummy.find("NOMINAL") != std::string::npos) {
          varstnp.push_back(file);
      }
    }
  }
  plots(varsnonpert, legends4, plotvars, "CT18ANNLOas0118nonpert");
  plots(varstnp, legends3, plotvars, "CT18ANNLOas0118");

  // MSHT20nnlo_as118
  varstnp.clear();
  varsnonpert.clear();
  ifstream ifmshtas("tmp_MSHT20nnlo_as118_variations.txt");
  while (ifmshtas >> dummy >> file) {
      if (dummy.find("UP") != std::string::npos) {
        if (dummy.find("lambda") != std::string::npos ||
            dummy.find("b0_over_bmax") != std::string::npos ||
            dummy.find("NOMINAL") != std::string::npos) {
            varsnonpert.push_back(file);
        }

        if (dummy.find("gamma") != std::string::npos ||
          dummy.find("b_qg") != std::string::npos ||
          dummy.find("b_qqV") != std::string::npos ||
          dummy.find("h_qqV") != std::string::npos ||
          dummy.find("s_UP") != std::string::npos ||
          dummy.find("NOMINAL") != std::string::npos) {
          varstnp.push_back(file);
      }
    }
  }
  plots(varsnonpert, legends4, plotvars, "MSHT20nnloas118nonpert");
  plots(varstnp, legends3, plotvars, "MSHT20nnloas118");

  // NNPDF40_nnlo_as_01180
  varstnp.clear();
  varsnonpert.clear();
  ifstream fnn40as("tmp_NNPDF40_nnlo_as_01180_variations.txt");
  while (fnn40as >> dummy >> file) {
      if (dummy.find("UP") != std::string::npos) {
        if (dummy.find("lambda") != std::string::npos ||
            dummy.find("b0_over_bmax") != std::string::npos ||
            dummy.find("NOMINAL") != std::string::npos) {
            varsnonpert.push_back(file);
        }

        if (dummy.find("gamma") != std::string::npos ||
          dummy.find("b_qg") != std::string::npos ||
          dummy.find("b_qqV") != std::string::npos ||
          dummy.find("h_qqV") != std::string::npos ||
          dummy.find("s_UP") != std::string::npos ||
          dummy.find("NOMINAL") != std::string::npos) {
          varstnp.push_back(file);
      }
    }
  }
  plots(varsnonpert, legends4, plotvars, "NNPDF40nnloas01180nonpert");
  plots(varstnp, legends3, plotvars, "NNPDF40nnloas01180");

  // NNPDF31_nnlo_as_0118
  varstnp.clear();
  varsnonpert.clear();
  ifstream fnn31as("tmp_NNPDF31_nnlo_as_0118_variations.txt");
  while (fnn31as >> dummy >> file) {
      if (dummy.find("UP") != std::string::npos) {
        if (dummy.find("lambda") != std::string::npos ||
            dummy.find("b0_over_bmax") != std::string::npos ||
            dummy.find("NOMINAL") != std::string::npos) {
            varsnonpert.push_back(file);
        }

        if (dummy.find("gamma") != std::string::npos ||
          dummy.find("b_qg") != std::string::npos ||
          dummy.find("b_qqV") != std::string::npos ||
          dummy.find("h_qqV") != std::string::npos ||
          dummy.find("s_UP") != std::string::npos ||
          dummy.find("NOMINAL") != std::string::npos) {
          varstnp.push_back(file);
      }
    }
  }
  plots(varsnonpert, legends4, plotvars, "NNPDF31nnloas0118nonpert");
  plots(varstnp, legends3, plotvars, "NNPDF31nnloas0118");

  // MSHT20

  // ... alphaS, g1
  

  ifstream ifmsht1("tmp_MSHT20nnlo_ag_variations.txt");
  while(ifmsht1 >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "MSHT20nnlo1");

  // ... mb, mc
  
  vars.clear();
  ifstream ifmsht2("tmp_MSHT20nnlo_mq_variations.txt");
  while(ifmsht2 >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends2, plotvars, "MSHT20nnlo2");
  
  // HERAPDF20

  vars.clear();
  ifstream fhera("tmp_HERAPDF20_variations.txt");
  while(fhera >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "HERAPDF20");
  
  // CT18ANNLO

  vars.clear();
  ifstream fct18a("tmp_CT18ANNLO_variations.txt");
  while(fct18a >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "CT18ANNLO");
  
  // CT18NNLO

  vars.clear();
  ifstream fct18("tmp_CT18NNLO_variations.txt");
  while(fct18 >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "CT18NNLO");
  
  // NNPDF31

  vars.clear();
  ifstream fnn31("tmp_NNPDF31_variations.txt");
  while(fnn31 >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "NNPDF31");
  
  // NNPDF40

  vars.clear();
  ifstream fnn40("tmp_NNPDF40_variations.txt");
  while(fnn40 >> dummy >> file) {
    vars.push_back(file);
  }  
  vars.push_back(filenom);
  vars.push_back(fileold);
  plots(vars, legends1, plotvars, "NNPDF40");
  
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem9/ptwplus") );  vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem12/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.3_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.7_as_as118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,50);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {  
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.95,1.05);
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem9/ywplus") );  vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.5_as_mem12/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.3_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_MSHT20nnlo_13TeV_g1_0.7_as_as118/ywplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,5);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0116/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0120/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.7_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,50);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.95,1.05);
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0116/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.5_as_0120/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.3_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_CT18NNLO_13TeV_g1_0.7_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,5);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0116/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0120/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.3_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.7_as_0118/ptwplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,50);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {
    vh[i]->Divide(vh[0]);
    if(i==9) {
      vh[i]->GetYaxis()->SetRangeUser(.95,1.05);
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
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0116/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.5_as_0120/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.3_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  vh.push_back( (TH1*)fref.Get("DYTURBO_NNLL_NNPDF31_13TeV_g1_0.7_as_0118/ywplus") ); vh.back()->SetMarkerStyle(25);
  for(int i=9; i>=0; i--) {
    cout << i << " " << vh[i] << endl;
    vh[i]->GetXaxis()->SetRangeUser(0,5);
    vh[i]->Scale(1./vh[i]->Integral());
    vh[i]->SetMarkerColor(icol[i]);
    vh[i]->SetLineColor(icol[i]);
  }
  for(int i=9; i>=0; i--) {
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



