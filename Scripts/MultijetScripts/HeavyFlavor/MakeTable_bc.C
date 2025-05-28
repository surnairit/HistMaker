{
  gROOT->Reset();
  using namespace std;
  gStyle->SetOptStat(0);
  gROOT->SetBatch(kTRUE);

  TString channel[]={"minusmunu", "plusmunu"};
  TString cme[]={"13", "5"};
  TString var[]={"mT","met"};

  //20230323: after RIC, for CR+FR
  //20230329: no RIC, for SR only
  // TString version="20230329";
  
  for(int i_cme=0;i_cme<sizeof(cme)/sizeof(cme[0]);i_cme++){
    for(int i_ch=0;i_ch<sizeof(channel)/sizeof(channel[0]);i_ch++){
      cout<<cme[i_cme]+"TeV "+channel[i_ch]<<endl;
      TString name_b="mc16_13TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e3878_s3126_r10244_r10210_p3663.root";
      TString name_c="mc16_13TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e3878_s3126_r10244_r10210_p3663.root";
      if(cme[i_cme]=="5"){
        name_b="mc16_5TeV.361250.Pythia8B_A14_NNPDF23LO_bbTomu15.e7708_s3238_r10243_p3663.root";
	      name_c="mc16_5TeV.361251.Pythia8B_A14_NNPDF23LO_ccTomu15.e7708_s3238_r10243_p3663.root";
      }
      // TFile * file_b=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Processing/MJ_backes_test/MJ_backes_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_b, "READ");
      // TFile * file_c=TFile::Open("/afs/cern.ch/user/b/backes/private/W/HistMaker/Processing/MJ_backes_test/MJ_backes_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_c, "READ");
      TFile * file_b=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230329_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_b, "READ");
      TFile * file_c=TFile::Open("/eos/user/b/backes/W/MJ_Zhibo/v20230329_zwu_prod_MultijetEval/MultijetEval_w"+channel[i_ch]+"_MC_"+cme[i_cme]+"TeV/Nominal/"+name_c, "READ");
      TH1D * h1d_btight=(TH1D*)file_b->Get("W"+channel[i_ch]+"Selection_Tight/ptcone20topT_cut6");
      TH1D * h1d_ctight=(TH1D*)file_c->Get("W"+channel[i_ch]+"Selection_Tight/ptcone20topT_cut6");

      TH1D * h1d_bctight=(TH1D*)h1d_btight->Clone();
      h1d_bctight->Add(h1d_ctight);

      h1d_btight->GetXaxis()->SetRangeUser(0, 0.1);
      h1d_ctight->GetXaxis()->SetRangeUser(0, 0.1);
      h1d_bctight->GetXaxis()->SetRangeUser(0, 0.1);

      cout<<h1d_btight->Integral()<<" "<<h1d_btight->GetMean()<<" "<<h1d_btight->GetMeanError()<<endl;
      cout<<h1d_ctight->Integral()<<" "<<h1d_ctight->GetMean()<<" "<<h1d_ctight->GetMeanError()<<endl;
      cout<<h1d_bctight->Integral()<<" "<<h1d_bctight->GetMean()<<" "<<h1d_bctight->GetMeanError()<<endl;
    }
  }
}
