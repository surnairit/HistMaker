#ifndef ROOTHELPERS_C
#define ROOTHELPERS_C

#include "RootHelpers.h"


TVectorT<double>* RootHelpers::getVector(TH1* h) {

  int nx = h->GetXaxis()->GetNbins();
  TVectorT<double> vec(nx);

  for(int i=0; i<nx; i++)
    vec(i) = h->GetBinContent(i+1);

  return (TVectorT<double>*) vec.Clone();

}


TMatrixT<double>* RootHelpers::getMatrix(TH2* h) {

  int nx = h->GetXaxis()->GetNbins();
  int ny = h->GetYaxis()->GetNbins();
  TMatrixT<double> mat(nx,ny);

  cout << nx << " " << ny << endl;

  for(int i=0; i<nx; i++)
    for(int j=0; j<ny; j++)
      mat(i,j) = h->GetBinContent(i+1,j+1);

  return (TMatrixT<double>*) mat.Clone();

}


TH2D* RootHelpers::getOuterProduct(TH1D* h, bool diagonal, string name) {
  
  int      nbins = h->GetNbinsX();
  const TArrayD* xbins = h->GetXaxis()->GetXbins();
  TH2D* h2 = new TH2D( name.c_str(), name.c_str(), nbins, xbins->GetArray(), nbins, xbins->GetArray());

  for(int i=1; i<=nbins; i++)
    for(int j=i; j<=nbins; j++) {
      if ( i==j || !diagonal ) {
	h2->SetBinContent( i, j, h->GetBinContent(i)*h->GetBinContent(j) );
	if( j!=i )
	  h2->SetBinContent( j, i, h->GetBinContent(i)*h->GetBinContent(j) );
      }
    }

  return h2;

}



TH2D* RootHelpers::getCorrelationMatrix(TH2D* cov, double tolerance) {
 
  TString  name = cov->GetName(); 
  name.ReplaceAll("covariance","rho");
  name.ReplaceAll("cov","rho");
  name.ReplaceAll("Cov","Rho");
  if ( !name.Contains("rho") )
    name += "_rho";

  TH2D* rho = (TH2D*) cov->Clone();
  rho->SetNameTitle(name, name);

  int nbins = rho->GetNbinsX();  
  for(int i=1; i<=nbins; i++)
    for(int j=1; j<=nbins; j++) {
      if( fabs(cov->GetBinContent(i,j)-cov->GetBinContent(j,i))>tolerance ) {
	cout << cov->GetName() << " does not seem to be a covariance matrix - returning 0x0" << endl;
	delete rho;
	return 0x0;
      }
      rho->SetBinContent( i, j, cov->GetBinContent(i,j)/sqrt(cov->GetBinContent(i,i)*cov->GetBinContent(j,j)) );
    }

  return rho;

}



TH1D* RootHelpers::getErrorHistFromBinErrors(TH1D* h) {

  string name = h->GetName(); name += "_err";
  TH1D* h1 = (TH1D*) h->Clone(name.c_str());
  h1->Reset();

  for(int i=1; i<=h->GetNbinsX(); i++)
    h1->SetBinContent(i, h->GetBinError(i));

  return h1;

}



TH1D* RootHelpers::getErrorHistFromCovariance(TH2D* h) {

  string name = h->GetName(); name += "_err";
  TH1D* h1 = h->ProjectionX(name.c_str());
  h1->Reset();

  for(int i=1; i<=h->GetNbinsX(); i++)
    h1->SetBinContent(i, sqrt(h->GetBinContent(i,i)));

  return h1;

}



TH2D* RootHelpers::getCovarianceFromHistErrors(TH1D* h) {
  
  string    name = h->GetName(); name += "_cov";
  int      nbins = h->GetNbinsX();
  const TArrayD* xbins = h->GetXaxis()->GetXbins();
  
  TH2D* h2 = new TH2D( name.c_str(), name.c_str(), nbins, xbins->GetArray(), nbins, xbins->GetArray());

  for(int i=1; i<=nbins; i++)
    h2->SetBinContent( i, i, h->GetBinError(i)*h->GetBinError(i) );
  
  return h2;

}



TH1D* RootHelpers::getTH1FromGraph(TGraphErrors* g, TH1D* hmodel) {
  
  TH1D* hnew = (TH1D*) hmodel->Clone();
  hnew->Reset();

  for(int i=0; i<g->GetN(); i++) {
    
    double x, y, yerr;
    g->GetPoint(i, x, y);
    yerr = g->GetErrorY(i);
    
    int ibin = hnew->FindBin(x);
    
    hnew->SetBinContent(ibin,y);
    hnew->SetBinError(ibin,yerr);

  }

  return hnew;

}



TH1* RootHelpers::redefineHistAxis(TH1* h, int nbins, double* binning) {
  
  TString htype = h->ClassName();
  string name = h->GetName(); name += "_newAxis";
  TH1* hnew = 0x0;

  if( htype.Contains("TH1") && nbins==h->GetNbinsX() ) {
    hnew = new TH1D( name.c_str(), name.c_str(), nbins, binning);
    hnew->GetXaxis()->SetTitle( h->GetXaxis()->GetTitle() );
    hnew->GetYaxis()->SetTitle( h->GetYaxis()->GetTitle() );
    for(int i=1; i<=nbins; i++) {
      hnew->SetBinContent(i, h->GetBinContent(i) );
      hnew->SetBinError(i, h->GetBinError(i) );
    }
  } else if( htype.Contains("TH2") && nbins==h->GetNbinsX() && nbins==h->GetNbinsY() ) {
    hnew = new TH2D( name.c_str(), name.c_str(), nbins, binning, nbins, binning);
    hnew->GetXaxis()->SetTitle( h->GetXaxis()->GetTitle() );
    hnew->GetYaxis()->SetTitle( h->GetYaxis()->GetTitle() );
    for(int i=1; i<=nbins; i++)
      for(int j=1; j<=nbins; j++) {
	hnew->SetBinContent(i, j, h->GetBinContent(i,j) );
	hnew->SetBinError(i, j, h->GetBinError(i,j) );
      }    
  }
  
  return hnew;

}



TH1* RootHelpers::getCombinedHist(TH1* h1, TH1* h2, bool withChi2Penalty) {

  TH1* hnew = 0x0;

  if( h1->GetNbinsX()!=h2->GetNbinsX() || h1->GetNbinsY()!=h2->GetNbinsY() || h1->GetNbinsZ()!=h2->GetNbinsZ() ) {
    cout << "getCombinedHist : incompatible histograms" << endl;
    return hnew;
  }

  TString htype = h1->ClassName();
  string name = h1->GetName(); name += "_combined";
  
  if( htype.Contains("TH1") )
    hnew = (TH1D*) h1->Clone(name.c_str());
  if( htype.Contains("TH2") )
    hnew = (TH2D*) h1->Clone(name.c_str());
  if( htype.Contains("TH3") )
    hnew = (TH3D*) h1->Clone(name.c_str());
  hnew->Reset();

  for(int i=1; i<=h1->GetNbinsX(); i++)
    for(int j=1; j<=h1->GetNbinsY(); j++)
      for(int k=1; k<=h1->GetNbinsZ(); k++) {

	double v1 = h1->GetBinContent(i,j,k);
	double v2 = h2->GetBinContent(i,j,k);
	
	double w1 = 1;
	double w2 = 1;
	if( h1->GetBinError(i,j,k)>0 && h2->GetBinError(i,j,k)>0 ) {
	  w1 = 1./h1->GetBinError(i,j,k)/h1->GetBinError(i,j,k);
	  w2 = 1./h2->GetBinError(i,j,k)/h2->GetBinError(i,j,k);
	}

	double value = (v1*w1 + v2*w2)/(w1 + w2);
	double error = 1./sqrt(w1 + w2);

	if( withChi2Penalty ) {

	  double chi2 = (v1 - v2)*(v1 - v2)/(1/w1 + 1/w2);
	  if(chi2>1) error *= sqrt(chi2);

	}

	hnew->SetBinContent(i,j,k,value);
	hnew->SetBinError(i,j,k,error);

      }
  
  return hnew;

}
  


TH1D* RootHelpers::getCombinedHist(TH1D* h1, TH1D* h2, double xmin, double xmax, bool withChi2Penalty) {

  TString htype = h1->ClassName();
  string name = h1->GetName(); name += "_combined";
  
  TH1D* hnew = (TH1D*) h1->Clone(name.c_str());

  for(int i=1; i<=h1->GetNbinsX(); i++) {

    double x = h1->GetBinCenter(i);
    if( x<xmin || x>xmax)
      continue;
    
    double v1 = h1->GetBinContent(i);
    double v2 = h2->GetBinContent(i);
    
    double w1 = 1;
    double w2 = 1;
    if( h1->GetBinError(i)>0 && h2->GetBinError(i)>0 ) {
      w1 = 1./h1->GetBinError(i)/h1->GetBinError(i);
      w2 = 1./h2->GetBinError(i)/h2->GetBinError(i);
    }
    
    double value = (v1*w1 + v2*w2)/(w1 + w2);
    double error = 1./sqrt(w1 + w2);
    
    if( withChi2Penalty ) {
      
      double chi2 = (v1 - v2)*(v1 - v2)/(1/w1 + 1/w2);
      if(chi2>1) error *= sqrt(chi2);
      
    }
    
    hnew->SetBinContent(i,value);
    hnew->SetBinError(i,error);
    
  }
  
  return hnew;
  
}
  


void RootHelpers::getQuadraticSum(TH1D* hUpdated, TH1D* hOther) {

  for(int i=1; i<=hUpdated->GetNbinsX(); i++) {
    double sum = hUpdated->GetBinContent(i)*hUpdated->GetBinContent(i)+hOther->GetBinContent(i)*hOther->GetBinContent(i);
    hUpdated->SetBinContent(i,sqrt(sum));
  }

}



void RootHelpers::getAveragedHist(TH1* h1, double xmin, double xmax, bool averageErrors, bool fromFit) {

  double avval = 0;
  if( fromFit ) {
    TF1 fAverage("fAverage","[0]",xmin,xmax);
    h1->Fit("fAverage","rN");
    avval = fAverage.GetParameter(0);
  } else {
    int nb=0; 
    for(int i=1; i<=h1->GetNbinsX(); i++)
      if( h1->GetXaxis()->GetBinCenter(i)>xmin && h1->GetXaxis()->GetBinCenter(i)<xmax ) {
	avval += h1->GetBinContent(i);
	nb++;
      }
    avval /= nb;
  }

  double averr = 0; int nb=0;
  for(int i=1; i<=h1->GetNbinsX(); i++)
    if( h1->GetXaxis()->GetBinCenter(i)>xmin && h1->GetXaxis()->GetBinCenter(i)<xmax ) {
      h1->SetBinContent(i,avval);
      averr += h1->GetBinError(i);
      nb++;
    }
  averr /= nb;
  
  if( averageErrors )
    for(int i=1; i<=h1->GetNbinsX(); i++)
      if( h1->GetXaxis()->GetBinCenter(i)>xmin && h1->GetXaxis()->GetBinCenter(i)<xmax )
	h1->SetBinError(i,averr);
  
}



TH2D* RootHelpers::getDiagonalMatrix (TH2D* cov, string name) {
 
  TH2D* diag = (TH2D*) cov->Clone(name.c_str());
  diag->Reset();

  int nbins = diag->GetNbinsX();  
  for(int j=1; j<=nbins; j++)
    diag->SetBinContent( j, j, cov->GetBinContent(j,j) );
  
  return diag;

}



TMatrixT<double>* RootHelpers::getDiagonalMatrix(TMatrixT<double>* cov) {
 
  int nx = cov->GetNrows();
  TMatrixT<double> diag(nx,nx);

  for(int i=0; i<nx; i++)
    diag(i,i) = (*cov)(i,i);
  
  return (TMatrixT<double>*) diag.Clone();

}



TMatrixT<double>* RootHelpers::getCorrelationMatrix(TMatrixT<double>* cov) {
 
  int nx = cov->GetNrows();
  int ny = cov->GetNcols();
  if(nx!=ny) {
    std::cout << "RootHelpers::getCorrelationMatrix : nx!=ny" << std::endl;
    return 0;
  }

  TMatrixT<double> corr(nx,nx);

  for(int i=0; i<nx; i++)
    for(int j=0; j<nx; j++)
      corr(i,j) = (*cov)(i,j)/sqrt((*cov)(i,i)*(*cov)(j,j));
  
  return (TMatrixT<double>*) corr.Clone();

}



TH1D* RootHelpers::getDiagonalHisto(TH2D* cov, string name) {
 
  TH1D* diag = cov->ProjectionX(name.c_str());
  diag->Reset();

  int nbins = diag->GetNbinsX();  
  for(int j=1; j<=nbins; j++)
    diag->SetBinContent( j, cov->GetBinContent(j,j) );
  
  return diag;

}



TGraphErrors* RootHelpers::getGraphFromTH1(TH1D* h, TH2D* cov, double shiftx, bool isLog) {

  TGraphErrors graph;
  string name = h->GetName(); name += "_graph";
  graph.SetNameTitle(name.c_str(), name.c_str());

  if( cov )
    if( h->GetNbinsX()!=cov->GetNbinsX() || h->GetNbinsX()!=cov->GetNbinsY() ) {
      cout << "getGraphFromTH1 : inconsistent binning, return 0x0" << endl;
      return 0x0;
    }
  
  for( int i=h->GetXaxis()->GetFirst(); i<=h->GetXaxis()->GetLast(); i++ ) {
    if( !isLog )
      graph.SetPoint( i-1, h->GetBinCenter(i) + shiftx, h->GetBinContent(i) );
    else
      graph.SetPoint( i-1, h->GetBinCenter(i)*(1+shiftx), h->GetBinContent(i) );
      
    if( cov==0 )
      graph.SetPointError( i-1, 0., h->GetBinError(i) );
    else
      graph.SetPointError( i-1, 0., sqrt(cov->GetBinContent(i,i)) );
  }

  return (TGraphErrors*) graph.Clone();

}


bool RootHelpers::printContents(string fname, TH1* h1, TH1* h2, TH1* h3, TH1* h4, bool latex, int precision) {

  int nbin1, nbin2, nbin3, nbin4;
  nbin1 = nbin2 = nbin3 = nbin4 = 0;
  double err2, err3, err4;
  
  if (!h1 )
    return false;
  else
    nbin1 = h1->GetNbinsX();
  
  if( h2 ) {
    nbin2 = h2->GetNbinsX();
    if( nbin2!=nbin1)
      return false;
  }

  if( h3 ) {
    nbin3 = h3->GetNbinsX();
    if( nbin3!=nbin1)
      return false;
  }

  if( h4 ) {
    nbin4 = h4->GetNbinsX();
    if( nbin4!=nbin1)
      return false;
  }

  ofstream of(fname.c_str());
  of.precision(precision);
  of << setiosflags(ios::right);

  ofstream rf(("Rivet_"+fname).c_str());
  rf.precision(precision);
  rf << setiosflags(ios::right);

  string intercolumn = "\t";
  if( latex ) {
    intercolumn = " & ";
    of << "\\begin{tabular}{ccccccc}" << endl << "\\hline" << endl;
  }

  cout << endl;
  for(int i=1; i<=nbin1; i++) {

    err2 = err3 = err4 = 0;

    of << h1->GetXaxis()->GetBinLowEdge(i) << intercolumn << h1->GetXaxis()->GetBinUpEdge(i) << intercolumn 
       << setw(8) << setprecision(precision) << h1->GetBinContent(i);

    rf << h1->GetXaxis()->GetBinLowEdge(i) << "\t" << h1->GetXaxis()->GetBinUpEdge(i) << "\t"
       << setw(8) << setprecision(precision) << h1->GetBinContent(i);

    if( h2 ) {
      err2 = h2->GetBinContent(i);
      of << intercolumn << setw(8) << setprecision(precision) << sqrt(err2)/h1->GetBinContent(i)*100.;
    }

    if( h3 ) {
      err3 = h3->GetBinContent(i);
      of << intercolumn << setw(8) << setprecision(precision) << sqrt(err3)/h1->GetBinContent(i)*100.;
    }

    if( h4 ) {
      err4 = h4->GetBinContent(i);
      of << intercolumn << setw(8) << setprecision(precision) << sqrt(err4)/h1->GetBinContent(i)*100.;
    }

    of << intercolumn << setw(8) << setprecision(precision) << sqrt(err2+err3+err4)/h1->GetBinContent(i)*100.;
    if( latex )
      of << " \\\\ ";
    of << endl;

    rf << "\t" << sqrt(err2+err3+err4) << "\t" << sqrt(err2+err3+err4) << endl;

  }
 
  if( latex )
    of << "\\hline" << "\\end{tabular}" << endl;

  of.close();
  rf.close();

  return true;

}



bool RootHelpers::printContents(string fname, TH2* h, bool labels, bool latex, int precision) {

  ofstream of(fname.c_str());
  of.precision(precision);
  of << setiosflags(ios::right);

  string intercolumn = "\t";
  if( latex )
    intercolumn = " & ";

  int nbins1 = h->GetNbinsX();
  if( latex && nbins1>15 )
    nbins1 /= 2;

  if( latex ) {
    of << "\\begin{tabular}{";
    if( labels )
      of << "c";
    for(int i=1; i<=nbins1; i++)
      of << "c";
    of << "}" << endl;
  }

  if( labels ) {
    for(int i=1; i<=nbins1; i++)
      of << resetiosflags(ios::fixed) << intercolumn << h->GetXaxis()->GetBinLowEdge(i) << "-" << h->GetXaxis()->GetBinUpEdge(i);
    if( latex )
      of << " \\\\ \\\\ ";
    of << endl;
  }

  for(int j=1; j<=h->GetNbinsY(); j++) {
    if( labels )
      of << resetiosflags(ios::fixed) << setprecision(6) << h->GetYaxis()->GetBinLowEdge(j) << "-" << h->GetYaxis()->GetBinUpEdge(j) << intercolumn;
    for(int i=1; i<=nbins1; i++) {
      of << setw(4) << setiosflags(ios::fixed) << setprecision(2) << h->GetBinContent(i,j);
      if(i<nbins1)
	of << intercolumn;
    }
    if( latex )
      of << " \\\\ ";
    of << endl;
  }

  if( latex && nbins1==h->GetNbinsX() )
    of << "\\end{tabular}" << endl;

  if( latex && nbins1<h->GetNbinsX() ) {
    of << " \\\\ " << endl;    
    if( labels ) {
      for(int i=nbins1+1; i<=h->GetNbinsX(); i++)
	of << resetiosflags(ios::fixed) << setprecision(6) << intercolumn << h->GetXaxis()->GetBinLowEdge(i) << "-" << h->GetXaxis()->GetBinUpEdge(i);
      of << " \\\\ \\\\ " << endl;
    }
    for(int j=1; j<=h->GetNbinsY(); j++) {
      if( labels )
	of << resetiosflags(ios::fixed) << setprecision(6) << h->GetYaxis()->GetBinLowEdge(j) << "-" << h->GetYaxis()->GetBinUpEdge(j) << intercolumn;
      for(int i=nbins1+1; i<=h->GetNbinsX(); i++) {
	of << setiosflags(ios::fixed) << setw(4) << setprecision(2) << h->GetBinContent(i,j);
	if(i<h->GetNbinsX())
	  of << intercolumn;
      }
      of << " \\\\ " << endl;
    }
    of << "\\end{tabular}" << endl;
  }
  
  of.close();
  return true;  
}


void RootHelpers::getHighestAsym(TMatrixT<double>* m) {

  int nx = m->GetNrows();
  int ny = m->GetNcols();

  double asymMax = 0.;
  int imax = 0;
  int jmax = 0;
  
  for(int i=0; i<nx; i++)
    for(int j=0; j<ny; j++) {
      double asym = ((*m)(i,j)-(*m)(j,i))/((*m)(i,j)+(*m)(j,i));
      if( asym>asymMax ) {
	asymMax = asym;
	imax = i;
	jmax = j;
      }
    }
  
  cout << "Highest asymmetry (rel.) : " << asymMax << " ( " << imax << " , " << jmax << " )" << endl;

}


TMatrixT<double>* RootHelpers::invertElements(TMatrixT<double>* cov) {

  int nx = cov->GetNrows();
  int ny = cov->GetNcols();
  TMatrixT<double> mat(nx,ny);

  for(int i=0; i<nx; i++)
    for(int j=0; j<ny; j++)
      if( (*cov)(i,j)!=0 )
	mat(i,j) = 1./(*cov)(i,j);

  return (TMatrixT<double>*) mat.Clone();

}


TH1D* RootHelpers::Abs(TH1D* h) {
  
  TH1D* h2 = (TH1D*) h->Clone();
  h2->Reset();
  
  for(int i=1; i<= h->GetNbinsX(); i++) {
    h2->SetBinContent(i, fabs(h->GetBinContent(i)));
    h2->SetBinError(i, .001);
  }
  
  return h2;
}


void RootHelpers::FitAndReplace(TH1D* h, TF1* f, bool plot) {
  
  h->Fit(f,"rq");
  h->Fit(f,"rq");
  h->Fit(f,"rq");
  h->Fit(f,"rq");
  
  if( plot ) {
    TCanvas c;
    h->DrawCopy();
    f->Draw("same");
  }

  for(int i=1; i<= h->GetNbinsX(); i++) 
    if(h->GetBinCenter(i)>f->GetXmin() && h->GetBinCenter(i)<f->GetXmax())
      h->SetBinContent(i, f->Eval(h->GetBinCenter(i)));

  if( plot ) {
    h->SetLineColor(2);
    h->SetLineWidth(2);
    h->SetLineStyle(2);
    h->DrawCopy("hist same");
    TCanvas c; 
    string plotname = h->GetName();
    c.SaveAs((plotname+"_fit.png").c_str());
  }
  
}


void RootHelpers::RebinAndDivide(TH1* h, int n) {
  
  h->Rebin(n);

  for(int i=1; i<=h->GetNbinsX(); i++) {
    h->SetBinContent(i, h->GetBinContent(i)/n);
    h->SetBinError(i, h->GetBinError(i)/n);
  }

}


void RootHelpers::AddConstant(TH1* h, double a) {
  
  for(int i=1; i<h->GetNbinsX(); i++)
    h->SetBinContent(i, h->GetBinContent(i)+a);

}


TH1D* RootHelpers::getHistFromTextfile(string fname, string hname, bool relErrors, int nSources) {
  
  ifstream input;
  input.open( fname.c_str() );
  
  int nbins=0;
  std::vector<double> binning;
  std::vector<double> value;
  std::vector<double> errUp;
  std::vector<double> errDn;

  while( input ) {

    string line;
    getline(input, line);

    cout << line << endl;

    if ( line.find("#")==0 )
      continue;
    
    istringstream iss(line);    
    vector<string> tokens;
    copy(istream_iterator<string>(iss), istream_iterator<string>(), back_inserter<vector<string> >(tokens));

    double err1 = 0.;
    double err2 = 0.;
    cout << "toot " << tokens.size() << " " << 3+2*nSources << endl;

    if( tokens.size()!=4 && tokens.size()!=3+2*(unsigned)nSources )
      continue;
    
    cout << "toot" << endl;
    nbins++;
    binning.resize(nbins+1);
    binning[nbins-1] = atof(tokens[0].c_str());
    binning[nbins]   = atof(tokens[1].c_str());

    value.push_back( atof(tokens[2].c_str()) );

    err1 += pow(atof(tokens[3].c_str()),2);
    if( tokens.size()==4 )
      err2 += pow(atof(tokens[3].c_str()),2);
    else if( tokens.size()>=5 )
      err2 += pow(atof(tokens[4].c_str()),2);

    if( tokens.size()==7 ) {
      err1 += pow(atof(tokens[5].c_str()),2);
      err2 += pow(atof(tokens[6].c_str()),2);
    }
    errUp.push_back( sqrt(err1) );
    errDn.push_back( sqrt(err2) );
  }
  
  TH1D h(hname.c_str(), hname.c_str(), nbins, &binning[0]);

  for(int i=0; i<nbins; i++) {
    h.SetBinContent(i+1, value[i]);
    if( !relErrors)
      h.SetBinError(i+1, .5*(errUp[i]+errDn[i]));
    else
      h.SetBinError(i+1, .5*(errUp[i]+errDn[i])*value[i]/100.);
  }

  return (TH1D*) h.Clone();

}


void RootHelpers::getSymmetrizedHist(TH1* h, int iaxis) {

  int xsym = 1;
  int ysym = 1;
  if( iaxis==1 )
    xsym = 2;
  else if( iaxis==2 )
    ysym = 2;
    
  for(int i=1; i<=h->GetNbinsX()/xsym; i++)
    for(int j=1; j<=h->GetNbinsY()/ysym; j++) {

      double x1 = h->GetBinContent(i,j);
      double d1 = fabs(h->GetBinError(i,j));
      double x2=0., d2=0.;
      if(iaxis==1) {
	x2 = h->GetBinContent(h->GetNbinsX()+1-i,j);
	d2 = fabs(h->GetBinError(h->GetNbinsX()+1-i,j));
      } else if(iaxis==2) {
	x2 = h->GetBinContent(i,h->GetNbinsY()+1-j);
	d2 = fabs(h->GetBinError(i,h->GetNbinsY()+1-j));
      }
      
      double x=0., d=0.;
      if( d1!=0 && d2!=0 ) {
	x = (x1/d1/d1 + x2/d2/d2)/(1./d1/d1 + 1./d2/d2);
	d = 1./sqrt(1./d1/d1 + 1./d2/d2);
      } else if( d1==0 || d2==0) {
	x = (x1+x2)/2.;
	d = (d1+d2)/2.;
      }
      
      //      cout << i << " " << j << " " << x1 << " " << d1 << " " << x2 << " " << d2 << " " << x << " " << d << endl;
      
      h->SetBinContent(i,j,x);
      h->SetBinError(i,j,d);
      if(iaxis==1) {
	h->SetBinContent(h->GetNbinsX()+1-i,j,x);
	h->SetBinError(h->GetNbinsX()+1-i,j,d);
      } else if(iaxis==2) {
	h->SetBinContent(i,h->GetNbinsY()+1-j,x);
	h->SetBinError(i,h->GetNbinsY()+1-j,d);
      }

    }
  
}

void RootHelpers::shiftPoints(TGraph* g, double shift) {

  for(int i=0; i<g->GetN(); i++) {
    double x, y;
    g->GetPoint(i,x,y);
    g->SetPoint(i,x+shift,y);
  }

}


void RootHelpers::scalePoints(TGraph* g, double scale) {

  for(int i=0; i<g->GetN(); i++) {
    double x, y;
    g->GetPoint(i,x,y);
    g->SetPoint(i,x,y*scale);
  }

}


void RootHelpers::scalePoints(TGraphErrors* g, double scale) {

  for(int i=0; i<g->GetN(); i++) {
    double x, y, dx, dy;
    g->GetPoint(i,x,y);
    dx = g->GetErrorX(i);
    dy = g->GetErrorY(i);
    g->SetPoint(i,x,y*scale);
    g->SetPointError(i,dx,dy*scale);
  }

}


#endif
