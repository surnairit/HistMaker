#ifndef ANALYSISHELPERS_CXX
#define ANALYSISHELPERS_CXX

#include "AnalysisHelpers.h"

using namespace std;

LHAPDFHelper lh;

vector<TH1*> getHistVariations(TFile* f, string hdir, string hname, string pattern, double scale) {
  
  TH1* hnom = (TH1*) f->Get((hdir+"/"+hname).c_str());

  cout << hdir << " " << hnom << endl;
  
  f->cd((hdir+"_WeightVariations").c_str());
  TList* list = gDirectory->GetListOfKeys() ;
  TIter next(list) ;
  TKey* key ;
  vector<TH1*> vTemp;

  while ( (key = (TKey*)next()) ) {
    
    string histoname = key->GetName();

    //    if (histoname.find(hname)==std::string::npos)
    if (histoname.find(hname)!=0)
      continue;
    
    if (histoname.find(pattern)==std::string::npos)
      continue;

    TH1* hvar =  (TH1*) f->Get((hdir+"_WeightVariations/"+histoname).c_str());
    hvar->Scale(scale);
    hvar->Add(hnom);
    vTemp.push_back(hvar);

  }

  return vTemp; 

}

vector<TH1*> getPDFVariations(vector<TH1*> vhist, int centralset) {

  vector<TH1*> vTemp;
  
  for(unsigned int i=0; i<vhist.size(); i++) {
    
    string histoname = vhist[i]->GetName();

    if(histoname.find("_PDF")==std::string::npos)
      continue;

    histoname.replace(0,histoname.find("_PDF")+string("_PDF").length(),"");
    int iset = stoi(histoname);
    if(iset<centralset || iset>=centralset+lh.getNMembers(centralset))
      continue;
    
    vTemp.push_back(vhist[i]);

  }
    
  return vTemp;

}

vector<TH1*> getMWVariations(vector<TH1*> vhist, vector<double>& v){

  vector<TH1*> vTemp;

  for(unsigned int i=0; i<vhist.size(); i++) {

    string histoname = vhist[i]->GetName();

    cout << histoname << endl;

    if(histoname.find("dG000")== std::string::npos)
      continue;

    cout << "caca" << endl;

    std::string start_delim = "dM";
    std::string stop_delim = "_dG000";
    unsigned first_delim_pos = histoname.find(start_delim);
    unsigned end_pos_of_first_delim = first_delim_pos + start_delim.length();
    unsigned last_delim_pos = histoname.find(stop_delim);      
    string partbias = histoname.substr(end_pos_of_first_delim, last_delim_pos - end_pos_of_first_delim); 

    std::string::size_type sz; 
    double bias = stod(partbias,&sz); 

    vTemp.push_back(vhist[i]);
    v.push_back(bias);

  }

  return vTemp;

}








double getError(vector<double> v, VariationType vtype, double scale) { 
  
  double Verrp = 0;
  double Verrm = 0; 

  for (unsigned int i=0; i<v.size(); i++) {

    switch(vtype) {
    
    case kOffset : 
      if(v[i]>0) 
	Verrp += v[i]*v[i]/scale/scale; 
      else 
	Verrm += v[i]*v[i]/scale/scale;
      break;
    case kToys: 
      Verrp += v[i]*v[i]/scale/scale; 
      break;
    }

  }

  double error = 0.;  
  switch(vtype) {
    case kOffset :
      error = (sqrt(Verrp)+sqrt(Verrm))/2.;
      break;
    case kToys:
      error = sqrt(Verrp/(v.size()-1));
      break;
  }
  
  return error;

}


double getPosError(double value, vector<double> v, VariationType vtype, double scale) {
  
  double Verr = 0;

  for (unsigned int i=0; i<v.size(); i++) {
    switch(vtype) {
    case kOffset : 
      if(v[i]>value) 
	Verr += (v[i]-value)*(v[i]-value)/scale/scale; 
      //      cout << " getPosError " << Verr << endl;
    case kToys: 
      Verr += 0; 
    }
  } 

  return sqrt(Verr);

}


void getHistPosError(TH1* hnom, vector<TH1*> hvar, TH1* herr, VariationType vtype, double scale) {
  
  herr->Reset();

  for(int i=1; i<=hnom->GetNbinsX(); i++) {

    vector<double> verr;
    for(unsigned int j=0; j<hvar.size(); j++) {
      verr.push_back( hvar[j]->GetBinContent(i) );
      //      cout << j << " " << verr[j] << endl;
    }
    double err = getPosError(hnom->GetBinContent(i), verr, kOffset, scale);
    //    cout << "tot pos " << err << endl;

    herr->SetBinContent(i,hnom->GetBinContent(i)+err);

  }

}


double getNegError(double value, vector<double> v, VariationType vtype, double scale){ 
  
  double Verr = 0;

  for (unsigned int i=0; i<v.size(); i++) {
    switch(vtype) {
    case kOffset : 
      if(v[i]<value) 
	Verr += (v[i]-value)*(v[i]-value)/scale/scale; 
    case kToys: 
      Verr += 0; 
    }
  } 

  return sqrt(Verr);

}


void getHistNegError(TH1* hnom, vector<TH1*> hvar, TH1* herr, VariationType vtype, double scale) {
  
  herr->Reset();

  for(int i=1; i<=hnom->GetNbinsX(); i++) {

    //    double value = hnom->GetBinContent(i);

    vector<double> verr;
    for(unsigned int j=0; j<hvar.size(); j++) {
      verr.push_back( hvar[j]->GetBinContent(i) );
      //      cout << j << " " << verr[j] << endl;
    }
    double err = getNegError(hnom->GetBinContent(i), verr, kOffset, scale);
    //    cout << "tot neg " << err << endl;

    herr->SetBinContent(i,hnom->GetBinContent(i)-err);

  }

}


double getCorrelation(vector<double> v1, vector<double> v2){

  double cov = 0, mean1 = 0, mean2 = 0; 
  double corr = 0, sigma1 = 0, sigma2 = 0; 

  if (v1.size() != v2.size()) cout << " something wrong" << endl; //  
  unsigned int n = v1.size();

  for (unsigned int i=0; i<v1.size(); i++) { 
    cov += v1[i]*v2[i]/n;
    mean1 += v1[i]/n;
    mean2 += v2[i]/n;
    sigma1 += v1[i]*v1[i]/n; 
    sigma2 += v2[i]*v2[i]/n;
  }

  corr = (cov-mean1*mean2) / sqrt(sigma1-mean1*mean1) / sqrt(sigma2-mean2*mean2);
  cout << " la correlation " << corr << endl; 
  return corr; 
  
}

#endif
