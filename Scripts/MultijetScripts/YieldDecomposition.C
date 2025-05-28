{
  gROOT->Reset();
  using namespace std;
  TString version="20230323";
  TString cme="5";
  TString channel[]={"minusenu", "plusenu", "minusmunu", "plusmunu"};
  TString tex_process[]={"W^{-} #rightarrow e^{-} #nu", "W^{+} #rightarrow e^{+} #nu", "W^{-} #rightarrow #mu^{-} #nu", "W^{+} #rightarrow #mu^{+} #nu"};
  TString vec_obs[]={"mT","met","Pt"};
  TString iso_slice[]={"0.10_0.20", "0.20_0.30", "0.30_0.40", "0.40_0.50"};
  //int color[]={1, 2, 3, 4, 28};
  int color[]={1, 2, 4, 28, 3};
  for(int i_ch=0;i_ch<sizeof(channel)/sizeof(channel[0]);i_ch++){
    vector<TGraphErrors*> vec_gFR;//the yield in FR
    vector<TGraphErrors*> vec_gCR;//the CR2/CR1 factor
    TLegend * leg=new TLegend(0.12, 0.135, 0.34, 0.335);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for(int i_obs=0;i_obs<sizeof(vec_obs)/sizeof(vec_obs[0]);i_obs++){
      TString suffix="";
      if(vec_obs[i_obs]=="Pt" && (channel[i_ch]=="minusenu" || channel[i_ch]=="plusenu")) suffix="el";
      if(vec_obs[i_obs]=="Pt" && (channel[i_ch]=="minusmunu" || channel[i_ch]=="plusmunu")) suffix="mu";
      double center[4]={};
      double errorx[4]={0.,0.,0.,0.};
      double FR_val[4]={};
      double FR_err[4]={};
      double CR_val[4]={};
      double CR_err[4]={};
      for(int i_slice=0;i_slice<sizeof(iso_slice)/sizeof(iso_slice[0]);i_slice++){
	TString filename="/sps/atlas/z/zwu/pTW_plots/MJprod_backup/MJfit_"+version+"/PTW_1000./"+cme+"TeV/w"+channel[i_ch]+"/"+suffix+vec_obs[i_obs]+"/"+iso_slice[i_slice]+"/MJoutput.txt";
	TEnv * m_set=new TEnv();
	m_set->ReadFile(filename, EEnvLevel(0));
	center[i_slice]=stod(m_set->GetValue("Isolation_mean","1"));//iso mean in CR2
	FR_val[i_slice]=stod(m_set->GetValue("MJ_FR","1"));
	FR_err[i_slice]=stod(m_set->GetValue("MJ_FR_err","1"));
	CR_val[i_slice]=stod(m_set->GetValue("Extrapolation_factor","1"));
	CR_err[i_slice]=stod(m_set->GetValue("Extrapolation_factor_total_err","1"));
	cout<<i_slice<<endl;
	cout<<"MJ_normalized_fit_err = "<<m_set->GetValue("MJ_normalized_fit_err","1")<<endl;
	cout<<"MJ_normalized_stat_err = "<<m_set->GetValue("MJ_normalized_stat_err","1")<<endl;
	cout<<"MJ_normalized_total_err = "<<m_set->GetValue("MJ_normalized_total_err","1")<<endl;
      }
      TGraphErrors * temp_gFR=new TGraphErrors(4, center, FR_val, errorx, FR_err);
      TGraphErrors * temp_gCR=new TGraphErrors(4, center, CR_val, errorx, CR_err);

      temp_gFR->SetName("gFR_obs"+TString::Itoa(i_obs,10));
      temp_gCR->SetName("gCR_obs"+TString::Itoa(i_obs,10));

      temp_gFR->SetLineColor(color[i_obs]);
      temp_gFR->SetMarkerColor(color[i_obs]);
      temp_gCR->SetLineColor(color[i_obs]);
      temp_gFR->SetMarkerStyle(5);
      temp_gFR->SetMarkerStyle(22);
      temp_gFR->SetMarkerSize(1);
      TString this_leg="";
      if(vec_obs[i_obs]=="mT"){
	this_leg="Fit to m_{T} (FR)";
      }
      else if(vec_obs[i_obs]=="met"){
	this_leg="Fit to E_{T}^{miss} (FR)";
      }
      else if(vec_obs[i_obs]=="Pt" && suffix=="el"){
	this_leg="Fit to p_{T}^{e} (FR)";
      }
      else if(vec_obs[i_obs]=="Pt" && suffix=="mu"){
	this_leg="Fit to p_{T}^{#mu} (FR)";
      }
      leg->AddEntry(temp_gFR, this_leg, "pe");
      //leg->AddEntry(temp_gFR, suffix+vec_obs[i_obs],"l");
      vec_gFR.push_back(temp_gFR);
      vec_gCR.push_back(temp_gCR);
    }
    double Yrange_min=0;
    double Yrange_max=0;
    if(cme=="5"){//5 TeV
      if(channel[i_ch]=="minusenu" || channel[i_ch]=="plusenu"){
	Yrange_min=110e3;
	Yrange_max=230e3;
      }
      else{
	Yrange_min=63e3;
	Yrange_max=117e3;
      }
    }
    else{//13 TeV
      if(channel[i_ch]=="minusenu" || channel[i_ch]=="plusenu"){
	Yrange_min=585e3;
	Yrange_max=1115e3;
      }
      else{
	Yrange_min=191e3;
	Yrange_max=609e3;
      }
    }
    TCanvas * c1=new TCanvas();
    c1->SetTicks(1,1);
    //c1->SetGrid();
    for(int ii=0;ii<vec_gFR.size();ii++){
      TF1 * FitFunc=new TF1("FitFunc","[0]+[1]*x",0,0.5);
      FitFunc->SetLineColor(color[ii]);
      //vec_gFR[ii]->SetMarkerStyle(5);
      //vec_gFR[ii]->SetMarkerSize(3);cout<<"obs "<<ii<<" "<<vec_gFR[ii]->GetMarkerSize()<<endl;
      if(ii==0){
	//vec_gFR[ii]->SetTitle("MJ yield in FR: "+cme+"TeV, W"+channel[i_ch]);
	vec_gFR[ii]->SetTitle("");
	vec_gFR[ii]->GetXaxis()->SetLimits(0,0.5);
	//vec_gFR[ii]->GetXaxis()->SetTitle("p_{T}^{cone20}/Min(p_{T}, 50 GeV)");
	vec_gFR[ii]->GetXaxis()->SetTitle("Isolation variable");
	vec_gFR[ii]->GetXaxis()->SetTitleSize(0.04);
	vec_gFR[ii]->GetXaxis()->SetTitleOffset(1);
	vec_gFR[ii]->GetXaxis()->SetTickSize(0.02);
	vec_gFR[ii]->GetYaxis()->SetTitle("Number of multijet events");
	vec_gFR[ii]->GetYaxis()->SetRangeUser(Yrange_min, Yrange_max);
	vec_gFR[ii]->GetYaxis()->SetTitleSize(0.04);
	vec_gFR[ii]->GetYaxis()->SetTitleOffset(1.1);
	vec_gFR[ii]->GetYaxis()->SetTickSize(0.02);
	vec_gFR[ii]->Draw("ape");
      }
      else{
	vec_gFR[ii]->Draw("same, pe");
      }
      vec_gFR[ii]->Fit("FitFunc","Q","",0,0.5);
    }
    TLatex l;
    l.SetNDC();
    l.SetTextFont(43);
    l.SetTextSize(25);
    l.SetTextColor(kBlack);
    l.DrawLatex(0.15,0.83,"#font[72]{ATLAS}");
    //l.DrawLatex(0.28,0.83,"#font[42]{Internal}");
    l.DrawLatex(0.15,0.786,"#scale[0.8]{"+tex_process[i_ch]+"}");
    if(cme == "13"){
      l.DrawLatex(0.15,0.74,"#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
    }
    else{
      l.DrawLatex(0.15,0.74,"#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
    }
    leg->Draw();
    TCanvas * c2=new TCanvas();
    c2->SetTicks(1,1);
    //c2->SetGrid();
    for(int ii=0;ii<vec_gFR.size();ii++){
      if(ii==0){
	//vec_gCR[ii]->SetTitle("CR2/CR1 for MJ: "+cme+"TeV, W"+channel[i_ch]);
	vec_gCR[ii]->SetTitle("");
	vec_gCR[ii]->GetXaxis()->SetLimits(0,0.5);
	//vec_gCR[ii]->GetXaxis()->SetTitle("p_{T}^{cone20}/Min(p_{T}, 50 GeV)");
	vec_gCR[ii]->GetXaxis()->SetTitle("Isolation variable");
	vec_gCR[ii]->GetXaxis()->SetTitleOffset(1);
	vec_gCR[ii]->GetXaxis()->SetTitleSize(0.04);
	vec_gCR[ii]->GetXaxis()->SetTickSize(0.02);
	vec_gCR[ii]->GetYaxis()->SetRangeUser(0,0.089);
        vec_gCR[ii]->SetMarkerStyle(22);
        vec_gCR[ii]->SetMarkerColor(2);
        vec_gCR[ii]->SetLineColor(2);
	//vec_gCR[ii]->GetYaxis()->SetTitle("#varepsilon");
	//vec_gCR[ii]->GetYaxis()->SetTitle("N_{MJ}^{CR2} / N_{MJ}^{CR1}");
	vec_gCR[ii]->GetYaxis()->SetTitle("Efficiency");
	vec_gCR[ii]->GetYaxis()->SetTitleOffset(1.1);
	vec_gCR[ii]->GetYaxis()->SetTitleSize(0.04);
	vec_gCR[ii]->GetYaxis()->SetTickSize(0.02);
        vec_gCR[ii]->Draw("ape");
	vec_gCR[ii]->Fit("pol1","Q","",0,0.48);
        l.DrawLatex(0.15,0.83,"#font[72]{ATLAS}");
        //l.DrawLatex(0.28,0.83,"#font[42]{Internal}");
        l.DrawLatex(0.15,0.786,"#scale[0.8]{"+tex_process[i_ch]+"}");
        if(cme == "13"){
          l.DrawLatex(0.15,0.74,"#scale[0.8]{#sqrt{s} = 13 TeV, 338 pb^{-1}}");
	  vec_gCR[ii]->GetYaxis()->SetRangeUser(0.005, 0.095);
        }
        else{
          l.DrawLatex(0.15,0.74,"#scale[0.8]{#sqrt{s} = 5.02 TeV, 255 pb^{-1}}");
	  vec_gCR[ii]->GetYaxis()->SetRangeUser(0, 0.058);
        }
      }
      else{
        //vec_gCR[ii]->Draw("same");
      }
    //leg->Draw();
    }
    //c1->SaveAs("./FRyield_W"+channel[i_ch]+"_"+cme+"TeV_ShapeCorr.pdf");
  }
}
