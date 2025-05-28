{
  gROOT->Reset();
  using namespace std;

  TString path_hist="***/Merge/MergeHist";
  TString path_yield="***/MJfit/PTW_1000.";
  bool InvertNeg = false; // artificially invert the negative bins
  bool RemoveNeg = true; // set negative bins to zero
  bool RootSmooth = true; // TH1::Smooth()
  int FitRangeStartBin=31;
  int FitRangeEndBin=50;
  
  // range of projection
  int IsoStartBin_CR2=3;
  int IsoEndBin_slice1=4;
  int IsoEndBin_CR2=10;
  
  int N_cats=20;
  //int cme[]={5};
  int cme[]={5,13};
  //TString channel[]={"minusenu"};
  TString channel[]={"minusenu", "plusenu", "minusmunu", "plusmunu"};
  TString arr_catname[]={
	"uT1_lEta1", "uT1_lEta2", "uT1_lEta3", "uT1_lEta4",
	"uT2_lEta1", "uT2_lEta2", "uT2_lEta3", "uT2_lEta4",
	"uT3_lEta1", "uT3_lEta2", "uT3_lEta3", "uT3_lEta4",
	"uT4_lEta1", "uT4_lEta2", "uT4_lEta3", "uT4_lEta4",
	"uT5_lEta1", "uT5_lEta2", "uT5_lEta3", "uT5_lEta4"
  };

  for(int i_cme=0;i_cme<sizeof(cme)/sizeof(cme[0]);i_cme++){
    for(int i_channel=0;i_channel<sizeof(channel)/sizeof(channel[0]);i_channel++){
      TString fname_ew=path_hist+"/"+TString::Itoa(cme[i_cme],10)+"TeV/w"+channel[i_channel]+"/ew.root";
      TString fname_data=path_hist+"/"+TString::Itoa(cme[i_cme],10)+"TeV/w"+channel[i_channel]+"/data.root";
      TString fname_yield=path_yield+"/"+TString::Itoa(cme[i_cme],10)+"TeV/w"+channel[i_channel]+"/ScanFit/ScanFit.txt";
      cout<<fname_yield<<endl;

      TEnv *m_set = new TEnv();
      m_set->ReadFile(fname_yield,EEnvLevel(0));
      double yield_central = stod(m_set->GetValue("CenVal", "1.0"));
      double yield_var1 = stod(m_set->GetValue("CenExtrap", "1.0"));

      //cout<<fname_ew<<" "<<fname_data<<endl;
      TFile * f_ew=TFile::Open(fname_ew,"READ");
      TFile * f_data=TFile::Open(fname_data,"READ");
      vector<TH1D*> vec_hist_MJ;
      vector<TH1D*> vec_hist_yield1up;
      vector<TH1D*> vec_hist_yield1down;
      vector<TH1D*> vec_hist_shape1up;
      vector<TH1D*> vec_hist_shape1down;
      double sum_integral_MJ=0;
      double sum_integral_shape1=0;
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	TString histname="W"+channel[i_channel]+"Selection_Tight/ptl_"+arr_catname[i_cat]+"_vs_ptcone20topT_cut6";
	
	// project to 1D -> smoothing -> data-EW-top = MJ
	TH2D * h2d_ew=(TH2D*)f_ew->Get(histname);
	TH2D * h2d_MJ=(TH2D*)f_data->Get(histname);

	TString histname_temp="";
	
	TH1D * h1d_ew_central_ori=(TH1D*)h2d_ew->ProjectionX(TString(h2d_ew->GetName())+"_EWcentral", IsoStartBin_CR2, IsoEndBin_slice1);
	TH1D * h1d_ew_central=new TH1D("temp", "", 100, 0, 100);
	histname_temp=h1d_ew_central_ori->GetName();
	h1d_ew_central_ori->SetName(histname_temp+"_original");
	h1d_ew_central->SetName(histname_temp);

	TH1D * h1d_ew_shape1_ori=(TH1D*)h2d_ew->ProjectionX(TString(h2d_ew->GetName())+"_EWshape1", IsoStartBin_CR2, IsoEndBin_CR2);
	TH1D * h1d_ew_shape1=new TH1D("temp", "", 100, 0, 100);
	histname_temp=h1d_ew_shape1_ori->GetName();
	h1d_ew_shape1_ori->SetName(histname_temp+"_original");
	h1d_ew_shape1->SetName(histname_temp);

	TH1D * h1d_MJ_central_ori=(TH1D*)h2d_MJ->ProjectionX(TString(h2d_MJ->GetName())+"_MJcentral", IsoStartBin_CR2, IsoEndBin_slice1);
	TH1D * h1d_MJ_central=new TH1D("temp", "", 100, 0, 100);
	histname_temp=h1d_MJ_central_ori->GetName();
	h1d_MJ_central_ori->SetName(histname_temp+"_original");
	h1d_MJ_central->SetName(histname_temp);

	TH1D * h1d_MJ_shape1_ori=(TH1D*)h2d_MJ->ProjectionX(TString(h2d_MJ->GetName())+"_MJshape1", IsoStartBin_CR2, IsoEndBin_CR2);
	TH1D * h1d_MJ_shape1=new TH1D("temp", "", 100, 0, 100);
	histname_temp=h1d_MJ_shape1_ori->GetName();
	h1d_MJ_shape1_ori->SetName(histname_temp+"_original");
	h1d_MJ_shape1->SetName(histname_temp);

	for(int ii=0;ii<=100;ii++){
	  h1d_ew_central->SetBinContent(ii, h1d_ew_central_ori->GetBinContent(ii));
	  h1d_ew_central->SetBinError(ii, h1d_ew_central_ori->GetBinError(ii));
	  
	  h1d_ew_shape1->SetBinContent(ii, h1d_ew_shape1_ori->GetBinContent(ii));
	  h1d_ew_shape1->SetBinError(ii, h1d_ew_shape1_ori->GetBinError(ii));
	  
	  h1d_MJ_central->SetBinContent(ii, h1d_MJ_central_ori->GetBinContent(ii));
	  h1d_MJ_central->SetBinError(ii, h1d_MJ_central_ori->GetBinError(ii));
	  
	  h1d_MJ_shape1->SetBinContent(ii, h1d_MJ_shape1_ori->GetBinContent(ii));
	  h1d_MJ_shape1->SetBinError(ii, h1d_MJ_shape1_ori->GetBinError(ii));
	}

	if(RootSmooth){
	  h1d_MJ_central->GetXaxis()->SetRangeUser(26, 60);
	  h1d_ew_central->GetXaxis()->SetRangeUser(26, 60);
	  h1d_MJ_shape1->GetXaxis()->SetRangeUser(26, 60);
	  h1d_ew_shape1->GetXaxis()->SetRangeUser(26, 60);
	  h1d_MJ_central->Smooth(1, "R");
	  h1d_ew_central->Smooth(1, "R");
	  h1d_MJ_shape1->Smooth(1, "R");
	  h1d_ew_shape1->Smooth(1, "R");
	}

	h1d_MJ_central->SetDirectory(0);
	h1d_MJ_shape1->SetDirectory(0);
	
	h1d_MJ_central->Add(h1d_ew_central,-1);
	h1d_MJ_shape1->Add(h1d_ew_shape1,-1);
	
	if(InvertNeg){
	  for(int ibin=1;ibin<=h1d_MJ_central->GetNbinsX();ibin++){
	    if(h1d_MJ_central->GetBinContent(ibin)<0){
	      h1d_MJ_central->SetBinContent(ibin, -h1d_MJ_central->GetBinContent(ibin));
	    }
            if(h1d_MJ_shape1->GetBinContent(ibin)<0){
	      h1d_MJ_shape1->SetBinContent(ibin, -h1d_MJ_shape1->GetBinContent(ibin));
	    }
	  }
	}
	sum_integral_MJ+=h1d_MJ_central->Integral();
	sum_integral_shape1+=h1d_MJ_shape1->Integral(FitRangeStartBin, FitRangeEndBin);
	vec_hist_MJ.push_back(h1d_MJ_central);
	vec_hist_shape1up.push_back(h1d_MJ_shape1);
      }
      f_ew->Close();
      f_data->Close();

      //normalization
      double yield_FitRange=0;
      for(int i_cat=0;i_cat<N_cats;i_cat++){
        TH1D * htemp_yield1up=(TH1D*)vec_hist_MJ[i_cat]->Clone(); // yield 1 up variation
        TH1D * htemp_yield1down=(TH1D*)vec_hist_MJ[i_cat]->Clone(); // yield 1 down variation
        vec_hist_MJ[i_cat]->Scale(yield_central/sum_integral_MJ);
	yield_FitRange+=vec_hist_MJ[i_cat]->Integral(FitRangeStartBin, FitRangeEndBin);
        htemp_yield1up->Scale((yield_central+yield_var1)/sum_integral_MJ);
        htemp_yield1down->Scale((yield_central-yield_var1)/sum_integral_MJ);
	//cout<<yield_central<<" "<<yield_var1<<" "<<(yield_central-yield_var1)/sum_integral_MJ<<" "<<htemp_yield1up->Integral()<<" "<<htemp_yield1down->Integral()<<endl;
        vec_hist_yield1up.push_back(htemp_yield1up);
        vec_hist_yield1down.push_back(htemp_yield1down);
      }
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_shape1up[i_cat]->Scale(yield_FitRange/sum_integral_shape1);
	TH1D * htemp_shape1down=(TH1D*)vec_hist_MJ[i_cat]->Clone();
	htemp_shape1down->Scale(2);
	htemp_shape1down->Add(vec_hist_shape1up[i_cat],-1);
	vec_hist_shape1down.push_back(htemp_shape1down);
      }

      if(RemoveNeg){
        // Simple removal of empty bins in the shape variations?
        for(int i_cat=0;i_cat<N_cats;i_cat++){
	  for(int ibin=1;ibin<=vec_hist_shape1up[i_cat]->GetNbinsX();ibin++){
	    if(vec_hist_MJ[i_cat]->GetBinContent(ibin)<0){ // No morphing when central value of MJ = 0
	      vec_hist_MJ[i_cat]->SetBinContent(ibin,0);
	      vec_hist_yield1up[i_cat]->SetBinContent(ibin, 0);
	      vec_hist_yield1down[i_cat]->SetBinContent(ibin, 0);
	      vec_hist_shape1up[i_cat]->SetBinContent(ibin, 0);
	      vec_hist_shape1down[i_cat]->SetBinContent(ibin, 0);
	    }
	    if(vec_hist_shape1up[i_cat]->GetBinContent(ibin)<0){
	      vec_hist_shape1up[i_cat]->SetBinContent(ibin, 0);
	    }
            if(vec_hist_shape1down[i_cat]->GetBinContent(ibin)<0){
	      vec_hist_shape1down[i_cat]->SetBinContent(ibin, 0);
	    }
	  }
        }
      }

      TFile * f_out=TFile::Open("MJ"+TString::Itoa(cme[i_cme],10)+"TeV_W"+channel[i_channel]+"_ptl.root","RECREATE");
      TDirectory * dir0 = f_out->mkdir("hist");
      TDirectory * dir1 = f_out->mkdir("MJyield1up");
      TDirectory * dir2 = f_out->mkdir("MJyield1down");
      TDirectory * dir3 = f_out->mkdir("MJshape1up");
      TDirectory * dir4 = f_out->mkdir("MJshape1down");
      dir0->cd();
      
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_MJ[i_cat]->Write("ptl_"+arr_catname[i_cat]+"_cut8");
      }
      dir1->cd();
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_yield1up[i_cat]->Write("ptl_"+arr_catname[i_cat]+"_cut8");
      }
      dir2->cd();
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_yield1down[i_cat]->Write("ptl_"+arr_catname[i_cat]+"_cut8");
      }
      dir3->cd();
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_shape1up[i_cat]->Write("ptl_"+arr_catname[i_cat]+"_cut8");
      }
      dir4->cd();
      for(int i_cat=0;i_cat<N_cats;i_cat++){
	vec_hist_shape1down[i_cat]->Write("ptl_"+arr_catname[i_cat]+"_cut8");
      }
      f_out->cd();
      f_out->Close();
    }//end: channel
  }//end :CME
}
