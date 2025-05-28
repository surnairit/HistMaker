{
  gROOT->Reset();
  using namespace std;
  //gROOT->SetBatch(kTRUE);
  //https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/Run2IsolationHarmonisation
  gStyle->SetOptStat(0);
  gStyle->SetOptFit(1011);
  TString str_ch[]={"minusenu","plusenu","minusmunu","plusmunu"};
  int cme[]={5, 13};
  int isSave=0;
  for(int i_cme=0;i_cme<sizeof(cme)/sizeof(cme[0]);i_cme++){
  for(int i_ch=0;i_ch<sizeof(str_ch)/sizeof(str_ch[0]);i_ch++){
  // !!! change the version of the production here !!!
  //v20230104: no correction
  //v20230109: with Recoil Isolation Correction (RIC), for Xs analysis
  //v20230322: no RIC, new recoil calibration
  //v20230323: after RIC, new recoil calibration
  TString str_path="/sps/atlas/groups/WMass/histograms/v20230323_zwu_prod_MultijetEval/MultijetEval_w"+str_ch[i_ch]+"_DATA_"+TString::Itoa(cme[i_cme],10)+"TeV/Nominal";
  TString str_file="data.root";
  TString iso_var="ptcone20";
  TString str_hist="uParLepton_vs_"+iso_var+"_cut4";
  TFile * f=TFile::Open(str_path+"/"+str_file,"READ");
  vector<TString> vec_hname;
  vec_hname.push_back("W"+str_ch[i_ch]+"Selection_Loose/"+str_hist);

  vector<TString> vec_title;
  TString iso_var_comb=iso_var;
  if(str_ch[i_ch]=="plusenu" || str_ch[i_ch]=="minusenu"){
    //iso_var_comb="Max(ptcone20,topoetcone20)";
  }
  vec_title.push_back("upar_lepton vs "+iso_var_comb+" (uT<1 TeV)");
  vector<TH2D*> vec_hist;
  for(int ii=0;ii<vec_hname.size();ii++){
    TH2D * htemp=(TH2D*)f->Get(vec_hname[ii]);
    //htemp->SetTitle(vec_title[ii]);//set title
    htemp->SetTitle("");//set title
    htemp->GetXaxis()->SetTitle(iso_var_comb+" [GeV]");
    htemp->GetYaxis()->SetTitle("u^{#font[12]{l}}_{||} [GeV]");
    htemp->GetYaxis()->SetRangeUser(-1000,1000);
    //htemp->RebinY(10);
    vec_hist.push_back(htemp);
  }
  vector<TH1D*> vec_avg;
  //vector<TProfile*> vec_avg;
  double Nbins=vec_hist[0]->GetNbinsX();
  for(int ii=0;ii<vec_hname.size();ii++){
    TString avgname=vec_hist[ii]->GetName();
    avgname=avgname+"_avg";
    TH1D * avg_temp=new TH1D(avgname,"",Nbins,0,Nbins);
    for(int ibin=0;ibin<Nbins;ibin++){
      TH1D * temp_projy=(TH1D*)vec_hist[ii]->ProjectionY("",ibin+1,ibin+1);
      //use median instead of mean? -> Does not make a big difference
      /*double temp_int=temp_projy->Integral()/2.;
      double temp_accu=0;
      double temp_median=0.;
      //int debug_bin=-1.;
      for(int jbin=1;jbin<=temp_projy->GetNbinsX();jbin++){
	if(temp_accu+temp_projy->GetBinContent(jbin)<temp_int){
	  temp_accu+=temp_projy->GetBinContent(jbin);
	}
	else{
	  temp_median=(temp_int-temp_accu)/temp_projy->GetBinContent(jbin)+temp_projy->GetBinLowEdge(jbin);
	  //debug_bin=jbin;
	  break;
	}
      }
      //if(ii==2 && ibin==11) cout<<temp_projy->GetMean()<<" "<<temp_median<<" "<<temp_int<<" "<<temp_accu<<" "<<temp_projy->Integral()<<" "<<debug_bin<<" "<<temp_projy->GetBinContent(debug_bin)<<endl;
      avg_temp->SetBinContent(ibin+1, temp_median);*/
      avg_temp->SetBinContent(ibin+1, temp_projy->GetMean());
      avg_temp->SetBinError(ibin+1, temp_projy->GetMeanError());
    }
    //vec_avg.push_back(vec_hist[ii]->ProfileX());
    vec_avg.push_back(avg_temp);
  }
  vector<TCanvas*> vec_canvas;
  TLegend * leg=new TLegend(0.54, 0.69, 0.89, 0.89);
  leg->SetBorderSize(0);
  //leg->AddEntry(vec_avg[0], "    #scale[0.8]{<u^{#font[12]{l}}_{||}>}    ");
  //leg->AddEntry(vec_avg[0], "    #scale[0.8]{<u^{#font[12]{l}}_{||}>}    ");
  //leg->AddEntry(vec_avg[0],"","");
  for(int ii=0;ii<vec_hname.size();ii++){
    TCanvas * ctemp=new TCanvas();
    vec_hist[ii]->GetYaxis()->SetRangeUser(-80,80);
    vec_hist[ii]->GetYaxis()->SetLabelSize(0.05);
    vec_hist[ii]->GetYaxis()->SetTitleSize(0.05);
    vec_hist[ii]->GetYaxis()->SetTitleOffset(0.9);
    vec_hist[ii]->GetXaxis()->SetLabelSize(0.05);
    vec_hist[ii]->GetXaxis()->SetTitleSize(0.05);
    vec_hist[ii]->GetXaxis()->SetTitleOffset(0.9);
    vec_hist[ii]->GetZaxis()->SetLabelSize(0.045);
    vec_hist[ii]->GetZaxis()->SetLabelOffset(-0.003);
    vec_hist[ii]->Draw("colz");
    ctemp->SetLogz();
    vec_avg[ii]->SetLineColor(kRed);
    vec_avg[ii]->Draw("he,same");
    TFitResultPtr fitR=vec_avg[ii]->Fit("pol1","RS+","",5,25);
    if(fitR) fitR->Print();
    TF1 * funcF=vec_avg[ii]->GetFunction("pol1");
    double slope=funcF->GetParameter(1);
    double sErr=funcF->GetParError(1);
    cout<<slope<<" "<<sErr<<endl;
    funcF->SetLineColor(kOrange);
    leg->AddEntry(vec_avg[0], "    #scale[0.8]{<u^{#font[12]{l}}_{||}>}    ","le");
    leg->AddEntry(funcF, "  #scale[0.8]{Linear Fit}","l");
    leg->AddEntry(vec_avg[0],"","");
    leg->Draw();
    TLatex stext;
    stext.DrawLatex(16.8, 41, Form("Slope = %.3f #pm %.3f", slope, sErr));
    ctemp->Update();
    vec_canvas.push_back(ctemp);
  }
  
  }
  }
}
