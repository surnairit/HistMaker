void mergeAlpha() {

  TFile f1("ElecCalib_2017_13TeV.root");
  TFile f2("ElecCalib_2018_13TeV.root");

  double v1, w1, v2, w2, value, error;

  TH1D* a1 = (TH1D*) f1.Get("alpha");
  TH1D* a2 = (TH1D*) f2.Get("alpha");

  TH1D* aa = (TH1D*) a1->Clone("aa");
  aa->Reset();

  for(int i=1; i<=a1->GetNbinsX(); i++) {

    v1 = a1->GetBinContent(i);
    w1 = 1./a1->GetBinError(i)/a1->GetBinError(i);
    v2 = a2->GetBinContent(i);
    w2 = 1./a2->GetBinError(i)/a2->GetBinError(i);

    value = (v1*w1+v2*w2)/(w1+w2);
    error = 1./sqrt(w1+w2);

    aa->SetBinContent(i,value);
    aa->SetBinError(i,error);

  }

  TH1D* c1 = (TH1D*) f1.Get("cCalo");
  TH1D* c2 = (TH1D*) f2.Get("cCalo");

  TH1D* cc = (TH1D*) c1->Clone("cc");
  cc->Reset();

  for(int i=1; i<=c1->GetNbinsX(); i++) {

    v1 = c1->GetBinContent(i);
    w1 = 1./c1->GetBinError(i)/c1->GetBinError(i);
    v2 = c2->GetBinContent(i);
    w2 = 1./c2->GetBinError(i)/c2->GetBinError(i);

    value = (v1*w1+v2*w2)/(w1+w2);
    error = 1./sqrt(w1+w2);

    cc->SetBinContent(i,value);
    cc->SetBinError(i,error);

  }

  TFile fout("ElecCalib_2017+2018_13TeV.root","recreate");
  aa->Write("alpha");
  cc->Write("cCalo");
  fout.Close();

}
