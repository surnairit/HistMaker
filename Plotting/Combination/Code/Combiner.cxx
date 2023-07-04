#include "Combiner.h"

Combiner::Combiner(vector<Result*> svec, bool debug) {

    m_debug = debug;
    m_svec = svec;

    setupChannels();
    setupUncertainties();
    setupHMatrix();
    setupJointResult();

}


Combiner::~Combiner() {

}



void Combiner::setupChannels() {

  int ioffset = 0;
  for(int i=0; i<(int)m_svec.size(); i++) {      

    m_soffset.push_back(ioffset);
    int nbins = m_svec[i]->getNbins();
    ioffset += nbins;

    for(int j=0; j<nbins; j++) {
      stringstream sstr1; sstr1 << m_svec[i]->getObservableName() << "_b" << std::setfill('0') << std::setw(3) << j << "_" << m_svec[i]->getChannelName();
      m_channels.push_back( sstr1.str() );
      stringstream sstr2; sstr2 << m_svec[i]->getObservableName() << "_b" << std::setfill('0') << std::setw(3) << j;
      if( find(m_observables.begin(), m_observables.end(), sstr2.str()) == m_observables.end() )
	m_observables.push_back( sstr2.str() );
    }
    
  }
  
  m_soffset.push_back(ioffset);
  m_nobs = (int) m_observables.size();
  m_rank = (int) m_channels.size(); 
  
  cout << endl << "Combiner::setupChannels :" << endl << endl;
  cout << " - List of channels: " << m_rank << endl;
  for(int i=0; i<(int)m_rank; i++)
    cout << setw(15) << m_channels[i] << endl;
  cout << " - List of observables: " << m_nobs << endl;
  for(int i=0; i<(int)m_nobs; i++)
    cout << setw(15) << m_observables[i] << endl;
  cout << endl;
  
}


void Combiner::setupUncertainties() {
  
  for(int i=0; i<(int)m_svec.size(); i++) {
    
    vector<string> names = m_svec[i]->getAllSourceNames();

    for(int j=0; j<(int)names.size(); j++)
      if(names[j]=="StatData" || names[j]=="StatMC")
     	names[j] = names[j] + "_" + m_svec[i]->getChannelName();

    m_errorNames.insert( m_errorNames.end(), names.begin(), names.end() );    
    for(int j=0; j<(int)names.size(); j++)
      if( count(m_errorNames.begin(), m_errorNames.end(), names[j])>1 ) {
	m_errorNames.erase( remove(m_errorNames.begin(), m_errorNames.end(), names[j]), m_errorNames.end()); 
	m_errorNames.push_back(names[j]);
      }
    
  }
  
  m_nsys = (int) m_errorNames.size();
  
  cout << endl << "Combiner::setupUncertainties :" << endl << endl;
  cout << " - Total nb of sources: " << m_nsys << endl;    
  cout << " - Source names: " << endl << "    ";
  for(int i=0; i<(int)m_errorNames.size(); i++)
    cout << " " << m_errorNames[i];
  cout << endl;
  
}



void Combiner::setupHMatrix() {

  m_HMatrix.ResizeTo(m_rank, m_nobs);

  for(int i=0; i<m_rank; i++)
    for(int j=0; j<m_nobs; j++)
      if( m_channels[i].find(m_observables[j])!=string::npos )
	m_HMatrix(i,j) = 1;

  // debug info
  
  if( m_debug ) {
    cout << endl << "Combiner::setupHMatrix :" << m_HMatrix.GetNrows() << "x" << m_HMatrix.GetNcols() << endl << endl;
    cout << setw(15) << "";
    for(int i=0; i<m_nobs; i++)
      cout << setw(11) << m_observables[i];
    cout << endl << endl;
    for(int i=0; i<m_rank; i++) {
      cout << setw(15) << m_channels[i];
      for(int j=0; j<m_nobs; j++)
	cout << setw(11) << m_HMatrix(i,j);
      cout << endl;
    }
  }

}



bool Combiner::setupJointResult() {

  // measured distribution
  
  m_jointValue.ResizeTo( m_rank );
  for(int i=0; i<(int)m_svec.size(); i++)
    for(int j=0; j<m_svec[i]->getNbins(); j++)
      m_jointValue(m_soffset[i]+j) = m_svec[i]->getNominalResult()[j];
  
  // set up covariance
  
  m_jointCovariance.ResizeTo(m_rank, m_rank);
  TMatrixT<double> contrib(m_rank, m_rank);

  // ... stat and diagonal terms

  //  contrib.Zero();
  // for(int k=0; k<(int)m_svec.size(); k++)    
  //   for (int i=0; i<m_svec[k]->getNbins(); i++)
  //     for (int j=0; j<m_svec[k]->getNbins(); j++)
  // 	contrib(m_soffset[k]+i,m_soffset[k]+j) =
  // 	  (m_svec[k]->getCovarianceBySource("StatData",Result::Absolute))(i,j);
  
  // cout << "StatData" << endl;
  // contrib.Print();
  // m_jointCovariance += contrib;
  // cout << "Total covariance this far" << endl;
  // m_jointCovariance.Print();  
  // m_jointCovContrib.push_back(contrib);
  
  // ... systematics

  for(int i=0; i<(int)m_errorNames.size(); i++) {
    
    if(m_errorNames[i].find("StatData")!=string::npos) { // data stats      
      for(int k=0; k<(int)m_svec.size(); k++) { // results
	if(m_errorNames[i]!=("StatData_"+m_svec[k]->getChannelName()))
	  continue;
	contrib.Zero();
	for (int i=0; i<m_svec[k]->getNbins(); i++)
	  for (int j=0; j<m_svec[k]->getNbins(); j++) // bins
	    contrib(m_soffset[k]+i,m_soffset[k]+j) =
	      (m_svec[k]->getCovarianceBySource("StatData",Result::Absolute))(i,j);	
      }
      
    } else if(m_errorNames[i].find("StatMC")!=string::npos) { // MC stats
      for(int k=0; k<(int)m_svec.size(); k++) { // results
	if(m_errorNames[i]!=("StatMC_"+m_svec[k]->getChannelName()))
	  continue;
	contrib.Zero();	
	for (int i=0; i<m_svec[k]->getNbins(); i++)
	  for (int j=0; j<m_svec[k]->getNbins(); j++) // bins
	    contrib(m_soffset[k]+i,m_soffset[k]+j) =
	      (m_svec[k]->getCovarianceBySource("StatMC",Result::Absolute))(i,j);
      }
      
    } else { // syst
      contrib.Zero();
      for(int j1=0; j1<(int)m_svec.size(); j1++)
	for(int j2=0; j2<(int)m_svec.size(); j2++) // results
	  for (int k1=0; k1<m_svec[j1]->getNbins(); k1++)
	    for (int k2=0; k2<m_svec[j2]->getNbins(); k2++) // bins
	      contrib(m_soffset[j1]+k1,m_soffset[j2]+k2) =
		m_svec[j1]->getErrorBySource(m_errorNames[i],Result::Absolute)(k1) *
		m_svec[j2]->getErrorBySource(m_errorNames[i],Result::Absolute)(k2);
    }
    
    m_jointCovContrib.push_back(contrib);
    m_jointCovariance += contrib;
    if( m_debug ) {
      cout << "Error source : " << m_errorNames[i] << endl;
      contrib.Print();    
      cout << "Total covariance this far" << endl;
      m_jointCovariance.Print();  
    }
    
  }
    
  // debug info
  
  if( m_debug ) {
    cout << endl << "Combiner::setupJointResult :" << endl;
    cout << endl << "  -> Joint value " << endl << endl;
    for(int i=0; i<m_rank; i++)
      cout << setw(20) << m_channels[i] << setw(15) << m_jointValue(i) << endl;
    cout << endl << "  -> Joint covariance " << endl << endl;
    cout << setw(20) << "";
    for(int i=0; i<m_rank; i++)
      cout << setw(15) << m_channels[i];
    cout << endl;
    for(int i=0; i<m_rank; i++) {
      cout << setw(20) << m_channels[i];
      for(int j=0; j<m_rank; j++) 
	cout << setw(15) << m_jointCovariance(i,j);
      cout << endl;
    }
  }

  // initialize combined results to 0
  
  m_lsqChiSquare = 0;

  // done
  
  return true;

}



void Combiner::combine() {

  // Hat matrix

  TMatrixT<double> HT(m_HMatrix.GetNcols(), m_HMatrix.GetNrows());
  HT.Transpose(m_HMatrix);
  
  // Tricks to stabilize the covariance inversions:
  // - channel1 and channel2 central values and errors are scaled by channel1 central values, to effectively combine two ~flat distributions
  // - invert correlation rather than covariance matrices
 
  // combined total covariance

  TMatrixT<double> jointCovInverted = m_jointCovariance;
  if(m_debug) {
    cout << endl << "Joint covariance matrix : " << endl;
    jointCovInverted.Print();  
  }
  
  TMatrixT<double> jointDiagonal = *RootHelpers::getDiagonalMatrix(&jointCovInverted);
  if(m_debug) {
    cout << "Diagonal covariance elements:" << endl;
    jointDiagonal.Print();
  }
  
  jointDiagonal.Sqrt(); jointDiagonal.Invert();
  if(m_debug) {
    cout << "Inverse uncertainty matrix : " << endl;
    jointDiagonal.Print();
  }
  
  jointCovInverted = jointDiagonal * jointCovInverted * jointDiagonal;
  //  if(m_debug) {
  cout << endl << "Total correlation matrix : " << endl;
  jointCovInverted.Print();
  //  }
  
  cout << endl << endl << " -> Determinant of correlation matrix : " << jointCovInverted.Determinant() << endl;

  //  jointCovInverted.Invert();
  TDecompChol tdc(jointCovInverted);
  TMatrixD jointCovInvChol = tdc.Invert();
  jointCovInverted = jointCovInvChol;

  if(m_debug) {
    cout << "Inverted correlation matrix : " << endl;
    jointCovInverted.Print();
  }
  
  jointCovInverted = jointDiagonal * jointCovInverted * jointDiagonal;  
  if(m_debug) {
    cout << "Inverted covariance matrix : " << endl;
    jointCovInverted.Print();
  }
  
  cout << endl << endl << "Now combined results" << endl;

  m_lsqCovariance.ResizeTo(m_HMatrix.GetNcols(), m_HMatrix.GetNcols());
  if(m_debug) {
    cout << "Initial : " << endl;
    m_lsqCovariance.Print();  
    cout << " H matrix : " << endl;
    m_HMatrix.Print();
    cout << " H matrix Transpose : " << endl;
    HT.Print();
  }
  
  m_lsqCovariance = HT * jointCovInverted * m_HMatrix;
  if(m_debug) {
    cout << "Inverse combined covariance : " << endl;
    m_lsqCovariance.Print();
  }
  
  TMatrixT<double> combinedDiagonal = *RootHelpers::getDiagonalMatrix(&m_lsqCovariance);
  combinedDiagonal.Sqrt(); combinedDiagonal.Invert();
  m_lsqCovariance = combinedDiagonal * m_lsqCovariance * combinedDiagonal;
  m_lsqCovariance.Invert();
  m_lsqCovariance = combinedDiagonal * m_lsqCovariance * combinedDiagonal;
  if(m_debug) {
    cout << "Combined covariance : " << endl;
    m_lsqCovariance.Print();
  }
  
  // combined values
  
  m_lambda.ResizeTo(m_HMatrix.GetNcols(),m_HMatrix.GetNrows());
  m_lambda = m_lsqCovariance * HT * jointCovInverted;
  TMatrixT<double> lambdaT(m_HMatrix.GetNrows(),m_HMatrix.GetNcols());
  lambdaT.Transpose(m_lambda);

  m_lsqValue.ResizeTo(m_HMatrix.GetNcols());
  m_lsqValue = m_lambda * m_jointValue;

  // residuals and chi2

  TVectorT<double> jointLsqVal(m_rank);
  for(int i=0; i<m_nobs; i++)
    for(int j=0; j<m_rank; j++)
      if( m_channels[j].find(m_observables[i])!=string::npos )
	jointLsqVal(j) = m_lsqValue(i);

  m_lsqResiduals.ResizeTo(m_HMatrix.GetNrows());
  m_lsqResiduals = jointLsqVal - m_jointValue;
  TVectorT<double> chi2(1);
  chi2 = m_lsqResiduals * (jointCovInverted * m_lsqResiduals);
  m_lsqChiSquare = chi2(0);
  int ndof = m_nobs * (m_svec.size()-1);

  // summary

  cout << endl << "Results : " << endl;
  cout << endl << "   -> Fitted values : " << endl << endl;
  for(int i=0; i<m_nobs; i++)
    cout << setw(30) << m_observables[i] << setw(15) << m_lsqValue(i) << " +/- " << sqrt(m_lsqCovariance(i,i)) << endl;
  cout << endl << "   -> Chi2 = " << m_lsqChiSquare << " / " << ndof << endl << endl;

  if( m_debug ) {
    cout << endl << "   -> Covariance : " << endl << endl;
    cout << setw(15) << "";
    for(int i=0; i<m_nobs; i++)
      cout << setw(15) << m_observables[i];
    cout << endl << endl;
    for(int i=0; i<m_nobs; i++) {
      cout << setw(15) << m_observables[i];
      for(int j=0; j<m_nobs; j++)
	cout << setw(15) << m_lsqCovariance(i,j);
      cout << endl;
    }  
  }

  // store result

  m_combinedResult = new Result( "combinedResult", m_svec[0]->getObservableName());
  m_combinedResult->setBinning(m_nobs, m_svec[0]->getBinning());
  m_combinedResult->setBinLabels(m_svec[0]->getBinLabels());
  m_combinedResult->setNominalResult(m_lsqValue);
  m_combinedResult->setCategoryList(m_svec[0]->getListOfCategories());

  bool statdata=false, statmc=false;
  for(int i=0; i<(int)m_errorNames.size(); i++) {
    TVectorT<double> vecunc(m_svec[0]->getNbins());
    string errname = m_errorNames[i];
    bool isdiagonal = false;
    double power = 1.;
    if(errname.find("StatData")!=string::npos) {
      errname = "StatData";
      isdiagonal=true;
      power = 2.;
      if(statdata==false)
	statdata=true;
      else
	continue;
    }
    if(errname.find("StatMC")!=string::npos) {
      errname = "StatMC";
      isdiagonal=true;
      power = 2.;
      if(statmc==false)
	statmc=true;
      else
	continue;
    }
    for (int j=0; j<vecunc.GetNrows(); j++) {
      for (int k=0; k<m_svec.size(); k++)
	vecunc(j) += TMath::Power(m_lambda(j,2*k+j)*m_svec[k]->getErrorBySource(errname,Result::Absolute)(j),power);
      vecunc(j) = TMath::Power(vecunc(j),1./power) / m_lsqValue(j);
    }
    m_combinedResult->addUncertainty(vecunc,errname, isdiagonal);
  }

  TMatrixT<double> covStatData(m_svec[0]->getNbins(),m_svec[0]->getNbins());
  TMatrixT<double> covStatMC(m_svec[0]->getNbins(),m_svec[0]->getNbins());
  for(int i=0; i<(int)m_errorNames.size(); i++) {
    if(m_errorNames[i].find("StatData")!=string::npos) {
      cout << m_errorNames[i] << endl;
      covStatData += m_lambda * m_jointCovContrib[i] * lambdaT;
    }
    if(m_errorNames[i].find("StatMC")!=string::npos) {
      cout << m_errorNames[i] << endl;
      covStatMC += m_lambda * m_jointCovContrib[i] * lambdaT;
    }
  }
  m_combinedResult->setUncertaintyCovariance(covStatData,"StatData");
  m_combinedResult->setUncertaintyCovariance(covStatMC,"StatMC");

  m_combinedResult->computeCategories();

  // cout << "covStatData" << endl;
  // covStatData.Print();
  // cout << "covStatMC" << endl;
  // covStatMC.Print();

  // int nbins = m_svec[0]->getNominalResult()->GetXaxis()->GetNbins();
  // cout << "nbins" << nbins << endl;
  // vector<double> binning;
  // for(int ibin=1; ibin<=nbins+1; ibin++)
  //   binning.push_back(m_svec[0]->getNominalResult()->GetXaxis()->GetBinLowEdge(ibin));

  
  // vector<TH2D*> errvec;
  // //  double total = 0;
  // TH2D* h2;

  // for(int i=0; i<m_nsys; i++) {
  //   cout << endl << endl;
  //   cout << i << " " << m_nsys << " " << m_errorNames[i] << endl;
  //   //    m_jointCovContrib[i].Print();
  //   TMatrixT<double> contrib(m_HMatrix.GetNcols(),m_HMatrix.GetNcols());
  //   contrib = m_lambda * m_jointCovContrib[i] * lambdaT;
  //   contrib.Print();
  // }


  // TH1D h1("combinedResult","combinedResult", nbins, &binning[0]);
  // for(int i=0; i<nbins; i++)
  //   h1.SetBinContent(i+1, m_lsqValue[i]);
  
  // m_combinedResult = new Result( "combinedResult", m_svec[0]->getObservableName(), "Combined");
  // m_combinedResult->setNominalResult(&h1, "combinedResult",false);
  // m_combinedResult->setChiSquare( m_lsqChiSquare, ndof );

  // m_combinedResult->addUncertainty(errvec[0], "Stat");
  // for(int i=1; i<(int)errvec.size(); i++)
  //   m_combinedResult->addUncertainty(errvec[i], m_errorNames[i-1]);

  // return;

}



// void Combiner::plotNuisanceParams(int nsd) {

//   if( m_nsys==0 )
//     return;

//   TH2D h2("h2","h2", 2*nsd, -1.*nsd, 1.*nsd, m_nsys, 0, 1.*m_nsys);
//   TGraphErrors nps;
//   for(int i=0; i<m_nsys; i++) {
//     nps.SetPoint(i, m_lsqValue(m_nobs+i), 0.5+i);
//     nps.SetPointError(i, sqrt(m_lsqCovariance(m_nobs+i,m_nobs+i)), 0.);
//     h2.GetYaxis()->SetBinLabel(i+1, m_observables[m_nobs+i].c_str());
//   }

//   TCanvas c;
//   c.SetLeftMargin(.25);
//   h2.GetYaxis()->SetLabelSize(.03);
//   h2.Draw();
//   TLine l1(-1,0,-1,m_nsys); l1.SetLineStyle(2); l1.Draw();
//   TLine l2(1,0,1,m_nsys); l2.SetLineStyle(2); l2.Draw();
//   nps.Draw("p");
//   c.SaveAs("nuisance.pdf");

// }


// void Combiner::plotObservable(string obsname, string plotname, string atitle, string htitle, double xmin, double xmax) {
  
//   TGraphErrors obs;
//   vector<string> labels;
  
//   for(int i=0; i<m_npoi; i++)
//     if( m_observables[i]==obsname ) {
//       obs.SetPoint(0, m_lsqValue(i), 1.5);
//       obs.SetPointError(0, sqrt(m_lsqCovariance(i,i)), 0.);
//       labels.push_back("Combined");
//     }

//   int ndof = -1;
//   for(int i=0; i<m_rank; i++)
//     if( m_channels[i].find(obsname)!=string::npos ) {
//       obs.SetPoint(i+1, m_jointValue(i), 2.5+i);
//       obs.SetPointError(i+1, sqrt(m_jointCovariance(i,i)), 0.);
//       labels.push_back(m_titles[i]);
//       ndof++;
//     }

//   TH2D h2("h2",obsname.c_str(), 10, xmin, xmax, (int)labels.size()+3, 0, 3.+labels.size());
//   h2.SetTitle(htitle.c_str());
//   //  h2.SetTitleOffset(0.);
//   h2.GetXaxis()->SetLabelSize(.035);
//   for(int i=0; i<(int)labels.size(); i++)
//     h2.GetYaxis()->SetBinLabel(i+2, labels[i].c_str());

//   TCanvas c;
//   double lmargin = 0.25;
//   c.SetLeftMargin(lmargin);
//   h2.GetXaxis()->SetTitle(atitle.c_str());
//   h2.GetXaxis()->SetTitleSize(.035);
//   h2.Draw();
//   obs.Draw("p");

//   TLatex* ltx[99];
//   ltx[0] = new TLatex(.6, .88, htitle.c_str());
//   ltx[0]->SetTextAlign(22);
//   ltx[0]->SetTextSize(.05);
//   ltx[0]->SetNDC();
//   ltx[0]->Draw();
//   for(int i=0; i<obs.GetN(); i++) {
//     double y, val, err;
//     obs.GetPoint(i, val, y);
//     err = obs.GetErrorX(i);
//     stringstream value;
//     value.precision(1);
//     value.setf( std::ios::fixed, std:: ios::floatfield);
//     value << val << " #pm " << err;
//     if( i==0 )
//       value << "   #chi^{2}/N = " << m_lsqChiSquare << " / " << ndof;
//     ltx[i+1] = new TLatex(xmin+.03*(xmax-xmin), y, value.str().c_str());
//     ltx[i+1]->SetTextAlign(12);
//     ltx[i+1]->SetTextSize(.035);
//     ltx[i+1]->Draw();
//   }

//   c.SaveAs((plotname+".png").c_str());
//   c.SaveAs((plotname+".pdf").c_str());
//   c.SaveAs((plotname+".C").c_str());

// }



// void Combiner::printLatex(int wid, int ibin, int detail, string filename, string caption) {

//   if(filename=="")
//     return;

//   ofstream outfile;
//   outfile.open((filename+"detail.tex").c_str());
//   outfile.precision(1);
//   outfile.setf( std::ios::fixed, std:: ios::floatfield);

//   stringstream tabular;
//   tabular << "  \\begin{tabular}{c";
//   for(int i=0; i<(int)m_svec.size(); i++) 
//     tabular << "c";
//   tabular << "c}";

//   outfile << "\\begin{table}" << endl;
//   outfile << "  \\centering" << endl;
//   outfile << tabular.str() << endl;
//   outfile << "    \\hline\\hline" << endl;

//   outfile << "Channel & ";
//   for(int i=0; i<(int)m_svec.size(); i++) {    
//     TString tmp = "$" + m_titles[i] + "$";
//     tmp.ReplaceAll("#","\\");
//     outfile << tmp << " & ";
//   }
//   outfile << "Combined \\\\" << endl;
  
//   double totw = 0.;
//   vector<double> weights;

//   if( detail==2 ) {
    
//     outfile << setw(3*wid) << "Value &" << setw(wid) << "&";
//     for(int i=0; i<(int)m_svec.size(); i++) 
//       outfile << setw(wid) << m_svec[i]->getNominalResult()->GetBinContent(ibin) << " &";
//     outfile << setw(wid) << m_combinedResult->getNominalResult()->GetBinContent(ibin) << " \\\\" << endl;
    
//     vector<double> total;
//     total.resize(m_svec.size());
//     double totalCmb = 0.;
    
//     for(int j=0; j<(int)m_combinedResult->getErrorValueVector().size(); j++) {
//       outfile << setw(3*wid) << (m_combinedResult->getErrorNameVector()[j]+" &") << setw(wid) << (m_combinedResult->getErrorCategoryVector()[j]+" &");
//       for(int i=0; i<(int)m_svec.size(); i++) {
// 	double errvalue = 0.;
// 	if( m_svec[i]->getUncertainty(m_combinedResult->getErrorNameVector()[j]) )
// 	  errvalue = m_svec[i]->getUncertainty(m_combinedResult->getErrorNameVector()[j])->GetBinContent(ibin);
// 	outfile << setw(wid) << errvalue << " &";
// 	total[i] += errvalue*errvalue;
//       }
//       outfile << setw(wid) << m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin) << " \\\\" << endl;
//       totalCmb += m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin)*m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin);
//     }
    
//     outfile << "    \\hline" << endl;
//     outfile << setw(3*wid) << "Total &" << setw(wid) << "All &";
//     for(int i=0; i<(int)m_svec.size(); i++) 
//       outfile << setw(wid) << sqrt(total[i]) << " &";
//     outfile << setw(wid) << sqrt(totalCmb) << " \\\\" << endl;
//     outfile << "    \\hline\\hline" << endl;
    
//   } else if( detail==1 ) {

//     outfile << setw(wid) << "Value &";
//     for(int i=0; i<(int)m_svec.size(); i++) 
//       outfile << setw(wid) << m_svec[i]->getNominalResult()->GetBinContent(ibin) << " &";
//     outfile << setw(wid) << m_combinedResult->getNominalResult()->GetBinContent(ibin) << " \\\\" << endl;
    
//     vector<double> total;
//     total.resize(m_svec.size());
//     double totalCmb = 0.;

    
//     for(int j=0; j<(int)m_combinedResult->getErrorValueVector().size(); j++)
//       if( m_combinedResult->getErrorNameVector()[j]=="Stat" ) {
// 	outfile << setw(wid) << "Stat &";
// 	for(int i=0; i<(int)m_svec.size(); i++) {
// 	  double errvalue = 0.;
// 	  if( m_svec[i]->getErrorValueVector()[j] )
// 	    errvalue = m_svec[i]->getErrorValueVector()[j]->GetBinContent(ibin);
// 	  outfile << setw(wid) << errvalue << " &";
// 	  total[i] += errvalue*errvalue;
// 	}	
// 	outfile << setw(wid) << m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin) << " \\\\" << endl;
// 	totalCmb += m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin)*m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin);
//       }
    
//     for(int k=0; k<(int)m_combinedResult->getCategoryList().size(); k++) {
//       outfile << setw(wid) << (m_combinedResult->getCategoryList()[k]+" &");
//       vector<double> totalCat;
//       totalCat.resize(m_svec.size());
//       double totalCatCmb = 0.;
//       for(int j=0; j<(int)m_combinedResult->getErrorValueVector().size(); j++)
// 	if( m_combinedResult->getErrorNameVector()[j].find(m_combinedResult->getCategoryList()[k])!=string::npos ) {
// 	  for(int i=0; i<(int)m_svec.size(); i++) {
// 	    double errvalue = 0.;
// 	    if( m_svec[i]->getUncertainty(m_combinedResult->getErrorNameVector()[j]) )
// 	      errvalue = m_svec[i]->getUncertainty(m_combinedResult->getErrorNameVector()[j])->GetBinContent(ibin);
// 	    totalCat[i] += errvalue*errvalue;
// 	    total[i] += errvalue*errvalue;
// 	  }
// 	  totalCatCmb += m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin)*m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin);
// 	  totalCmb += m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin)*m_combinedResult->getErrorValueVector()[j]->GetBinContent(ibin);
// 	}
//       for(int i=0; i<(int)m_svec.size(); i++)
// 	outfile << setw(wid) << sqrt(totalCat[i]) << " &";
//       outfile << setw(wid) << sqrt(totalCatCmb) << " \\\\" << endl;
//     }

//     outfile << "    \\hline" << endl;
//     outfile << setw(wid) << "Total &";
//     for(int i=0; i<(int)m_svec.size(); i++) 
//       outfile << setw(wid) << sqrt(total[i]) << " &";
//     outfile << setw(wid) << sqrt(totalCmb) << " \\\\" << endl;

//     for(int i=0; i<(int)m_svec.size(); i++) {
//       weights.push_back( fabs(m_lambda(ibin-1,i)) );
//       totw += fabs(m_lambda(ibin-1,i));
//     }

//     outfile.precision(3);
//     outfile << setw(wid) << "Weight &";
//     double totw2 = 0.;
//     for(int i=0; i<(int)m_svec.size(); i++) {
//       outfile << setw(wid) << weights[i]/totw << " &";
//       totw2 += weights[i]/totw;
//     }
//     outfile << setw(wid) << totw2 << " \\\\" << endl;
//     outfile << "    \\hline\\hline" << endl;



    
//   }
  
//   outfile << "  \\end{tabular}" << endl;
//   outfile << "  \\caption{Combination : " << caption << "}" << endl;
//   outfile << "\\end{table}" << endl;




//   ofstream outfile2;
//   outfile2.open((filename+"_weights.tex").c_str());
//   outfile2.precision(3);
//   outfile2.setf( std::ios::fixed, std:: ios::floatfield);

//   stringstream tabular2;
//   tabular2 << "  \\begin{tabular}{cc}";

//   outfile2 << "\\begin{table}" << endl;
//   outfile2 << "  \\centering" << endl;
//   outfile2 << tabular2.str() << endl;
//   outfile2 << "    \\hline\\hline" << endl;
//   outfile2 << "Channel & Weight \\\\" << endl;
//   for(int i=0; i<(int)m_svec.size(); i++) {    
//     TString tmp = "$" + m_titles[i] + "$";
//     tmp.ReplaceAll("#","\\");
//     outfile2 << tmp << " & " << weights[i]/totw << "\\\\" << endl;
//   }
//   outfile2 << "    \\hline\\hline" << endl;
//   outfile2 << "  \\end{tabular}" << endl;
//   outfile2 << "  \\caption{Combination : " << caption << "}" << endl;
//   outfile2 << "\\end{table}" << endl;

// }

