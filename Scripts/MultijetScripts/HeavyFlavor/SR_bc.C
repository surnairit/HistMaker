{
  gROOT->Reset();
  using namespace std;
  gStyle->SetOptStat(0);
  gROOT->SetBatch(kTRUE);

  TString channel[]={"plusmunu"}; //{"minusmunu", "plusmunu"};
  TString cme[]={"13"}; //{"13", "5"};
  TString var[]={"mT","met"};
 
  TString version = "20230323";
  TString version_SRbc = "20230329";

  for(int i_cme=0;i_cme<sizeof(cme)/sizeof(cme[0]);i_cme++){
    for(int i_ch=0;i_ch<sizeof(channel)/sizeof(channel[0]);i_ch++){
      cout<<cme[i_cme]+"TeV "+channel[i_ch]<<endl;
      TString name_b="mc16_13TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e3878_s3126_r10244_r10210_p3663.root";
      TString name_c="mc16_13TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e3878_s3126_r10244_r10210_p3663.root";
      if(cme[i_cme]=="5"){
        name_b="mc16_5TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e7708_s3238_r10243_p3663.root";
		name_c="mc16_5TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e7708_s3238_r10243_p3663.root";
      }
      TFile * file_b=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230323_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_b, "READ");
      TFile * file_c=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230323_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_c, "READ");
      TFile * file_MJ=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Scripts/MultijetScripts/MJplot/PTW_1000./"+cme[i_cme]+"TeV/W"+channel[i_ch]+".root","READ");
      
      for(int i_var=0;i_var<sizeof(var)/sizeof(var[0]);i_var++){  
        
	TH2D * h2d_btight=(TH2D*)file_b->Get("W"+channel[i_ch]+"Selection_Tight/"+var[i_var]+"_vs_ptcone20topT_cut6");
	TH1D * h1d_btight=(TH1D*)h2d_btight->ProjectionX("h1d_btight"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);
	
	TH2D * h2d_ctight=(TH2D*)file_c->Get("W"+channel[i_ch]+"Selection_Tight/"+var[i_var]+"_vs_ptcone20topT_cut6");
	TH1D * h1d_ctight=(TH1D*)h2d_ctight->ProjectionX("h1d_ctight"+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),1,2);
	
	TH1D * h1d_bctight=(TH1D*) h1d_btight->Clone();
	h1d_bctight->Add(h1d_ctight);
	
	TH1D * hMJ=(TH1D*)file_MJ->Get("hist/"+var[i_var]);
	double int_MC=h1d_bctight->Integral(0,-1);
	double int_DD=hMJ->Integral(0,-1);
	h1d_btight->Scale(int_DD/int_MC);
	h1d_ctight->Scale(int_DD/int_MC);
	h1d_bctight->Scale(int_DD/int_MC);

	if(var[i_var]=="met"){
	  h1d_btight->GetXaxis()->SetRangeUser(20e3, 100e3);
	  h1d_ctight->GetXaxis()->SetRangeUser(20e3, 100e3);
	  h1d_bctight->GetXaxis()->SetRangeUser(20e3, 100e3);
	  hMJ->GetXaxis()->SetRangeUser(20e3, 100e3);
	}
	else if(var[i_var]=="mT"){
          h1d_btight->GetXaxis()->SetRangeUser(50e3, 120e3);
	  h1d_ctight->GetXaxis()->SetRangeUser(50e3, 120e3);
	  h1d_bctight->GetXaxis()->SetRangeUser(50e3, 120e3);
	  hMJ->GetXaxis()->SetRangeUser(50e3, 120e3);
	}
	
	
	TCanvas * c_tight=new TCanvas("Esti. to Pred. "+TString::Itoa(i_cme,10)+TString::Itoa(i_ch,10)+TString::Itoa(i_var,10),"Esti. Pred. Compare",10,10,700,700);
	//h1d_EW->Draw("h,same");
	//h1d_bcloose->Draw("same");
	TPad *pad2 = new TPad("pad2", "pad2", 0, 0.05, 1, 0.3);
	TPad *pad1 = new TPad("pad1", "pad1", 0, 0.3, 1, 1.0);
	pad1->SetBottomMargin(0);
	pad1->Draw();
	pad1->cd(); 

        TLegend * leg = new TLegend(0.65,0.55,0.85,0.85);
	leg->SetBorderSize(0);

	//h1d_EW->SetLineColor(kBlack);
	h1d_btight->SetLineColor(kBlack);
	h1d_ctight->SetLineColor(kBlack);
	//h1d_EW->SetFillColor(kOrange);
	h1d_btight->SetFillColor(kBlue);
	h1d_ctight->SetFillColor(kGreen);
	THStack * stack = new THStack("stack","");
	h1d_btight->GetXaxis()->SetLabelSize(0);
	h1d_ctight->GetXaxis()->SetLabelSize(0);
	stack->Add(h1d_ctight);
	stack->Add(h1d_btight);

	hMJ->SetFillColor(kWhite);
	hMJ->SetLineColor(kBlack);
	hMJ->SetLineStyle(1);
	hMJ->SetMarkerStyle(8);
	hMJ->SetMarkerSize(0.5);

	leg->AddEntry(hMJ,"Data-driven","P");
	leg->AddEntry(h1d_btight, "b#bar{b}", "f");
	leg->AddEntry(h1d_ctight, "c#bar{c}", "f");
	stack->Draw("HIST");
	hMJ->Draw("he,same");
	leg->Draw();
        stack->SetMaximum(hMJ->GetMaximum()*1.2);
	if(h1d_bctight->GetMaximum()>hMJ->GetMaximum()){
	  stack->SetMaximum(h1d_bctight->GetMaximum()*1.2);
	}
	stack->SetMinimum(0.001);
	stack->GetYaxis()->SetTitle("Entries");	
        stack->GetXaxis()->SetLabelSize(0.0) ;
        if(var[i_var]=="met"){
	  stack->GetXaxis()->SetRangeUser(20e3,100e3);
	}
	else if(var[i_var]=="mT"){
	  stack->GetXaxis()->SetRangeUser(50e3,120e3);
	}
	stack->GetYaxis()->SetLabelSize(0.03) ;
	stack->GetYaxis()->SetTitleOffset(1.3);
	
	c_tight->cd();
	pad2->SetBottomMargin(0.4);
	pad2->SetTopMargin(0);
	pad2->SetGridx();
	pad2->SetGridy();
	pad2->Draw();
	pad2->cd();

	TH1D * hratio=(TH1D*)h1d_bctight->Clone();
	hratio->Divide(hMJ,hratio);
	if(var[i_var]=="met"){
	  hratio->GetXaxis()->SetRangeUser(20e3,100e3);
	}
	else if(var[i_var]=="mT"){
	  hratio->GetXaxis()->SetRangeUser(50e3,120e3);
	}
	hratio->SetTitle("");
	hratio->SetAxisRange(0.25,1.75,"Y") ;
	hratio->GetXaxis()->SetLabelSize(0.12) ;
	hratio->GetXaxis()->SetTitleOffset(4.);;
	hratio->GetXaxis()->SetTitleFont(43);;
	hratio->GetXaxis()->SetTitleSize(25);;
	hratio->GetYaxis()->SetLabelSize(25) ;
	hratio->GetYaxis()->SetLabelFont(43) ;
	hratio->GetYaxis()->SetTitle("Esti./Pred.");
	hratio->GetYaxis()->SetNdivisions(505);
	hratio->GetYaxis()->SetTitleSize(15);
	hratio->GetYaxis()->SetTitleFont(43);
	hratio->GetYaxis()->SetTitleOffset(1.55);
	hratio->SetMarkerSize(0.5);
	hratio->SetMarkerStyle(8);
	hratio->Draw("E");

	c_tight->cd();
	
	c_tight->SaveAs("bc_SR_"+cme[i_cme]+"TeV_w"+channel[i_ch]+"_"+var[i_var]+".pdf");
      }
    }
  }
}
