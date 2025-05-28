{
  gROOT->Reset();
  using namespace std;
  gStyle->SetOptStat(0);
  gROOT->SetBatch(kTRUE);

  int isDDYield=1;
  TString channel[]={"minusmunu"}; //{"minusmunu", "plusmunu"};
  TString cme[]={"13"}; //{"13", "5"};
  TString var[]={"mT","met"};

  TString version = "20230323";
  // MJ yield in FR !!! Manual input !!!
  double vec_DDYield[]={373013.00, 388591.33, 83490.1, 88480.133};
  int index_yield=-1;

  for(int i_cme=0;i_cme<sizeof(cme)/sizeof(cme[0]);i_cme++){
    for(int i_ch=0;i_ch<sizeof(channel)/sizeof(channel[0]);i_ch++){
      index_yield++;
      cout<<cme[i_cme]+"TeV "+channel[i_ch]<<endl;
      TString name_b="mc16_13TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e3878_s3126_r10244_r10210_p3663.root";
      TString name_c="mc16_13TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e3878_s3126_r10244_r10210_p3663.root";
      if(cme[i_cme]=="5"){
        name_b="mc16_5TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e7708_s3238_r10243_p3663.root";
	name_c="mc16_5TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e7708_s3238_r10243_p3663.root";
      }

      TFile * file_b=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Processing/MJ_backes_test/MJ_backes_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_b);
      TFile * file_c=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Processing/MJ_backes_test/MJ_backes_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_c);
      TFile * file_data=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Scripts/MultijetScripts/Merge/MergeHist/"+cme[i_cme]+"TeV/w"+channel[i_ch]+"/data.root");
      TFile * file_EW=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Scripts/MultijetScripts/Merge/MergeHist/"+cme[i_cme]+"TeV/w"+channel[i_ch]+"/ew.root");

    //   TFile * file_b=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230323_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_b);
    //   TFile * file_c=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230323_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_c);
    //   TFile * file_data=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Scripts/MultijetScripts/Merge/MergeHist/"+cme[i_cme]+"TeV/w"+channel[i_ch]+"/data.root");
    //   TFile * file_EW=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Scripts/MultijetScripts/Merge/MergeHist/"+cme[i_cme]+"TeV/w"+channel[i_ch]+"/ew.root");
      
      TH1D * h1d_bloose0=(TH1D*)file_b->Get("W"+channel[i_ch]+"Selection_Loose/ptcone20topT_cut4");
      TH1D * h1d_cloose0=(TH1D*)file_c->Get("W"+channel[i_ch]+"Selection_Loose/ptcone20topT_cut4");
      TH1D * h1d_bcloose0=(TH1D*) h1d_bloose0->Clone();
      h1d_bcloose0->Add(h1d_cloose0);
      
      TH1D * h1d_btight=(TH1D*)file_b->Get("W"+channel[i_ch]+"Selection_Tight/ptcone20topT_cut6");
      TH1D * h1d_ctight=(TH1D*)file_c->Get("W"+channel[i_ch]+"Selection_Tight/ptcone20topT_cut6");
      TH1D * h1d_bctight=(TH1D*) h1d_btight->Clone();
      h1d_bctight->Add(h1d_ctight);

      h1d_btight->GetXaxis()->SetRangeUser(0,0.1);
      h1d_ctight->GetXaxis()->SetRangeUser(0,0.1);
      h1d_bctight->GetXaxis()->SetRangeUser(0,0.1);
      cout<<h1d_btight->GetMean()<<" "<<h1d_btight->GetMeanError()<<" "<<h1d_btight->Integral(1,100)<<endl;
      cout<<h1d_ctight->GetMean()<<" "<<h1d_ctight->GetMeanError()<<" "<<h1d_ctight->Integral(1,100)<<endl;
      cout<<h1d_bctight->GetMean()<<" "<<h1d_bctight->GetMeanError()<<" "<<h1d_bctight->Integral(1,100)<<endl;

      double vec_CR2_iso[4];//find the isolation center in CR2
      double vec_iso_err[4];
      for(int ii=0;ii<4;ii++){
	h1d_bctight->GetXaxis()->SetRangeUser(0.1*(ii+1),0.1*(ii+2));
	vec_CR2_iso[ii]=h1d_bctight->GetMean();
      }
      
      double Nmj_FR=h1d_bcloose0->Integral(1,100);
      double Nmj_CR1=h1d_bcloose0->Integral(101,200);
      double Nmj_CR2=h1d_bctight->Integral(101,200);
      //cout<<"ABCD: "<<Nmj_FR*Nmj_CR2/Nmj_CR1<<endl;
      h1d_bctight->Rebin(100);
      h1d_bcloose0->Rebin(100);
      cout<<"Nmj "<<h1d_bctight->GetBinContent(1)<<" "<<h1d_bctight->GetBinError(1)<<endl;
      double Nmj_ABCD=h1d_bcloose0->GetBinContent(1)*h1d_bctight->GetBinContent(2)/h1d_bcloose0->GetBinContent(2);
      double err_ABCD=Nmj_ABCD*sqrt(pow(h1d_bcloose0->GetBinError(1)/h1d_bcloose0->GetBinContent(1),2)+pow(h1d_bctight->GetBinError(2)/h1d_bctight->GetBinContent(2),2)+pow(h1d_bcloose0->GetBinError(2)/h1d_bcloose0->GetBinContent(2),2));
      cout<<"ABCD: "<<Nmj_ABCD<<" "<<err_ABCD<<endl;

      double vec_eff_val[4];
      double vec_eff_err[4];
      TH1D * hcopy_bctight=(TH1D*)h1d_bctight->Clone();
      cout<<hcopy_bctight->GetBinWidth(1)<<" "<<h1d_bcloose0->GetBinWidth(1)<<endl;
      hcopy_bctight->Divide(h1d_bcloose0);
      for(int ii=0;ii<4;ii++){
	vec_eff_val[ii]=hcopy_bctight->GetBinContent(ii+2);
	vec_eff_err[ii]=hcopy_bctight->GetBinError(ii+2);
      }
      TGraphErrors * g_eff=new TGraphErrors(4, vec_CR2_iso, vec_eff_val, vec_iso_err, vec_eff_err);
      TF1 * pol1_fit=new TF1("pol1_fit","[0]+[1]*x",0,0.5);
      TCanvas * c0=new TCanvas();
      g_eff->SetMinimum(0);
      g_eff->GetXaxis()->SetLimits(0,0.5);
      g_eff->Draw();
      g_eff->Fit("pol1_fit","R","",0,0.5);
      double val0=pol1_fit->GetParameter(0);
      double perr0=pol1_fit->GetParError(0);
      double val1=pol1_fit->GetParameter(1);
      double perr1=pol1_fit->GetParError(1);
      cout<<val0+val1*0.038<<" "<<(val0+val1*0.038)*h1d_bcloose0->GetBinContent(1)<<endl;

      for(int i_var=0;i_var<sizeof(var)/sizeof(var[0]);i_var++){  
        
        TH2D * h2d_bloose=(TH2D*)file_b->Get("W"+channel[i_ch]+"Selection_Loose/"+var[i_var]+"_vs_ptcone20topT_cut4");
	TH1D * h1d_bloose=(TH1D*)h2d_bloose->ProjectionX("h1d_bloose"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);
	
	TH2D * h2d_cloose=(TH2D*)file_c->Get("W"+channel[i_ch]+"Selection_Loose/"+var[i_var]+"_vs_ptcone20topT_cut4");
	TH1D * h1d_cloose=(TH1D*)h2d_cloose->ProjectionX("h1d_cloose"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);
	
	TH1D * h1d_bcloose=(TH1D*) h1d_bloose->Clone();
	h1d_bcloose->Add(h1d_cloose);
		
	
	TH2D * h2d_data=(TH2D*)file_data->Get("W"+channel[i_ch]+"Selection_Loose/"+var[i_var]+"_vs_ptcone20topT_cut4");
	TH1D * h1d_data=(TH1D*)h2d_data->ProjectionX("h1d_data"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);
        TH2D * h2d_EW=(TH2D*)file_EW->Get("W"+channel[i_ch]+"Selection_Loose/"+var[i_var]+"_vs_ptcone20topT_cut4");
	TH1D * h1d_EW=(TH1D*)h2d_EW->ProjectionX("h1d_EW"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);

	TCanvas * c_loose=new TCanvas("Data to Pred.","Data Pred. Compare",10,10,700,700);
	//h1d_EW->Draw("h,same");
	//h1d_bcloose->Draw("same");
	TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
	TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
	pad1->SetBottomMargin(0);
	pad1->Draw();
	pad1->cd(); 

        TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
	leg->SetBorderSize(0);

	h1d_EW->SetLineColor(kBlack);
	h1d_bloose->SetLineColor(kBlack);
	h1d_cloose->SetLineColor(kBlack);
	h1d_EW->SetFillColor(kOrange);
	h1d_bloose->SetFillColor(kBlue);
	h1d_cloose->SetFillColor(kGreen);
	double Data_int=h1d_data->Integral(0,-1);
	if(isDDYield){//scale to the data-driven yield
	  h1d_bloose->Scale(vec_DDYield[index_yield]/h1d_bcloose->Integral(0,-1));
	  h1d_cloose->Scale(vec_DDYield[index_yield]/h1d_bcloose->Integral(0,-1));
	}
	double MC_int=h1d_bloose->Integral(0,-1)+h1d_cloose->Integral(0,-1)+h1d_EW->Integral(0,-1);
	//cout<<target_int<<" "<<h1d_data->Integral(0,-1)<<" "<<h1d_EW->Integral(0,-1)<<" "<<h1d_bloose->Integral(0,-1)<<" "<<h1d_cloose->Integral(0,-1)<<" "<<h1d_cloose->GetBinError(50)<<endl;
	h1d_bloose->Scale(Data_int/MC_int);
	h1d_cloose->Scale(Data_int/MC_int);
	h1d_EW->Scale(Data_int/MC_int);
	THStack * stack = new THStack("stack","");
	h1d_EW->GetXaxis()->SetLabelSize(0);
	h1d_data->GetXaxis()->SetLabelSize(0);
	h1d_bloose->GetXaxis()->SetLabelSize(0);
	h1d_cloose->GetXaxis()->SetLabelSize(0);
	stack->Add(h1d_cloose);
	stack->Add(h1d_bloose);
	stack->Add(h1d_EW);

	h1d_data->SetFillColor(kWhite);
	h1d_data->SetLineColor(kBlack);
	h1d_data->SetLineStyle(1);
	h1d_data->SetMarkerStyle(8);
	h1d_data->SetMarkerSize(0.5);

	leg->AddEntry(h1d_data,"Data","P");
	leg->AddEntry(h1d_EW, "EW+top", "f");
	leg->AddEntry(h1d_bloose, "b#bar{b}", "f");
	leg->AddEntry(h1d_cloose, "c#bar{c}", "f");
	stack->Draw("HIST");
	h1d_data->Draw("he,same");
	leg->Draw();
        stack->SetMaximum(h1d_data->GetMaximum()* 1.2);
	stack->SetMinimum(0.001);
	stack->GetYaxis()->SetTitle("Entries");	
        stack->GetXaxis()->SetLabelSize(0.0) ;
	stack->GetYaxis()->SetLabelSize(0.03) ;
	stack->GetYaxis()->SetTitleOffset(1.3);
	
	c_loose->cd();
	pad2->SetBottomMargin(0.4);
	pad2->SetTopMargin(0);
	pad2->SetGridx();
	pad2->SetGridy();
	pad2->Draw();
	pad2->cd();

	TH1D * hratio=(TH1D*)h1d_bcloose->Clone();
	hratio->Scale(Data_int/MC_int);
	hratio->Add(h1d_EW);
	hratio->Divide(h1d_data,hratio);
	hratio->SetTitle("");
	hratio->SetAxisRange(0.75,1.25,"Y") ;
	hratio->GetXaxis()->SetLabelSize(0.12) ;
	hratio->GetXaxis()->SetTitleOffset(4.);;
	hratio->GetXaxis()->SetTitleFont(43);;
	hratio->GetXaxis()->SetTitleSize(25);;
	hratio->GetYaxis()->SetLabelSize(25) ;
	hratio->GetYaxis()->SetLabelFont(43) ;
	hratio->GetYaxis()->SetTitle("Data/Pred.");
	hratio->GetYaxis()->SetNdivisions(505);
	hratio->GetYaxis()->SetTitleSize(15);
	hratio->GetYaxis()->SetTitleFont(43);
	hratio->GetYaxis()->SetTitleOffset(1.55);
	hratio->SetMarkerSize(0.5);
	hratio->SetMarkerStyle(8);
	hratio->Draw("E");

	c_loose->cd();
	if(isDDYield) c_loose->SaveAs("bc_FR_"+cme[i_cme]+"TeV_w"+channel[i_ch]+"_"+var[i_var]+"_scale.pdf");
	else c_loose->SaveAs("bc_FR_"+cme[i_cme]+"TeV_w"+channel[i_ch]+"_"+var[i_var]+".pdf");
      }
    }
  }
}
