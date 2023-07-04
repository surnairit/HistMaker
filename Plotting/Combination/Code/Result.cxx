#include "Result.h"

using namespace RootHelpers;

Result::Result(string channelName, string observableName, bool debug) {

  m_debug = debug;
  m_channelName = channelName;
  m_observableName = observableName;

  m_nbins = 0;
  m_chisquare = 0;
  m_ndof = 0;

  m_binningSet = m_nominalSet = false;

  m_etype = Relative; // Default value, as uncertainties are stored internally.
                      // This is needed for potential conversions when reading or writing

  m_categoryList.push_back("Undefined");
  
}


Result::~Result() {

}


void Result::setBinning(int nbins, TVectorT<double> binning) {

  m_nbins = nbins;
  m_binning.ResizeTo(m_nbins+1);
  m_binning = binning;
  m_binningSet = true;
  
}


bool Result::setNominalResult(TVectorT<double> vec) {

  if( !m_binningSet || vec.GetNrows()!=m_nbins ) {
    cout << "Inconsistent binning! Nominal not set" << endl;
    return false;
  }
  
  m_nominal.ResizeTo(m_nbins);
  m_nominal = vec;
  m_nominalSet = true;
  
  return true;

}


bool Result::addUncertainty(TVectorT<double> vec, string name, bool isDiagonal) {

  if( !m_binningSet || !m_nominalSet || (vec.GetNrows()!=m_nbins && vec.GetNrows()!=m_nbins*m_nbins) ) {
    cout << "Inconsistent binning! Uncertainty " << name << " not set" << endl;
    return false;
  }

  // first, special case of statistical correlation data.
  // If so, update "StatData" and "StatMC" entries if present

  if( name=="StatCorrData" || name=="StatCorrMC" ) {
    name.erase(name.find("Corr"),4);
    int ifound = -1;
    for(int i=0; i<(int)m_errorNames.size(); i++) 
      if( m_errorNames[i]==name ) {
	ifound = i;
	break;
      }
    if(ifound>=0) {
      if(vec.GetNrows()==m_nbins*m_nbins)
	for(int i=0; i<vec.GetNrows(); i++) {
	  int n1 = (int) i/m_errorValues[ifound].GetNrows();
	  int n2 = i-n1*m_nbins;
	  m_errorCorrelation[ifound](n1,n2) = vec(i);
	  m_errorCovariance[ifound](n1,n2) = vec(i)*m_errorValues[ifound](n1)*m_errorValues[ifound](n2);
	}
      else
	cout << "Parsing StatCorr[Data/MC], but wrong number of values -- ignored" << endl;	
    } else
      cout << "Parsing StatCorr[Data/MC], but Stat[Data/MC] not defined -- ignored" << endl;

    if(m_debug) {
      cout << "Covariance for source " << name << ", updated : " << endl;
      m_errorCovariance[ifound].Print();
    }
    
    return true;
  }
  
  // update error to relative, depending on how it is defined in input file

  if(m_etype==Percent) {
    for(int i=0; i<vec.GetNrows(); i++)
      vec(i) /= 100.;
  } else if(m_etype==Absolute) {
    for(int i=0; i<vec.GetNrows(); i++)
      vec(i) /= m_nominal(i);
  }
    
  // store error name and value

  m_errorNames.push_back(name);
  m_errorValues.push_back(vec);

  // compute and store covariance and correlation
  
  TMatrixT<double> cov(m_nbins,m_nbins);
  TMatrixT<double> corr(m_nbins,m_nbins);
  for(int i=0; i<cov.GetNrows(); i++)
    for(int j=0; j<cov.GetNcols(); j++) {
      if(isDiagonal && i!=j)
	continue;
      cov(i,j) = vec(i)*vec(j);
      if(cov(i,j)!=0.)
	corr(i,j) = cov(i,j)/sqrt(vec(i)*vec(i)*vec(j)*vec(j));
    }	
  m_errorCovariance.push_back(cov);
  m_errorCorrelation.push_back(corr);

  if(m_debug) {
    cout << "Covariance for source " << name << " : " << endl;
    cov.Print();
  }
  
  // define category to which error belongs, if defined
  
  int ifound = -1;
  for(int i=0; i<(int)m_categoryList.size(); i++) 
    if( name.find(m_categoryList[i])!=string::npos ) {
      ifound = i;
      break;
    }
  if(ifound>=0)
    m_errorCategories.push_back(m_categoryList[ifound]);
  else
    m_errorCategories.push_back("Undefined");
  
  return true;

}


bool Result::setUncertaintyCovariance(TMatrixT<double> cov, string name) {

  int ifound = -1;
  for(int i=0; i<(int)m_errorNames.size(); i++)
    if( name==m_errorNames[i]) {
      ifound = i;
      continue;
    }

  // cout << endl << "Resetting uncertainty covariance for error name : " << name << endl;
  // cout << "Channel : " << m_channelName << endl;
  // string isok = "All OK";
  // cout << setw(20) << m_errorNames[ifound];
  // for(int i=0; i<m_nbins; i++) {
  //   double ratio = fabs(m_errorValues[ifound](i))/sqrt(cov(i,i));
  //   cout << setw(10) << ratio;
  //   if(ratio!=1)
  //     isok = "Check!!";
  // }
  // cout << setw(10) << isok << endl;

  // actually store correlation first, then recompute covariance in terms of relative uncertainties, to enforce internal consistency
  for(int i=0; i<m_errorCorrelation[ifound].GetNrows(); i++)
    for(int j=0; j<m_errorCorrelation[ifound].GetNcols(); j++){
      m_errorCorrelation[ifound](i,j) = cov(i,j)/sqrt(cov(i,i)*cov(j,j));
      m_errorCovariance[ifound](i,j) = m_errorCorrelation[ifound](i,j)*sqrt(m_errorValues[ifound](i)*m_errorValues[ifound](i)*m_errorValues[ifound](j)*m_errorValues[ifound](j));
    }
  
  return true;

}

 
bool Result::computeCategories() {

  m_categoryValues.clear();
  m_categoryCovariance.clear();
  m_categoryCorrelation.clear();
    
  m_totalError.Clear();
  m_totalCovariance.Clear();
  m_totalCorrelation.Clear();
    
  m_totalError.ResizeTo(m_nbins);
  m_totalCovariance.ResizeTo(m_nbins,m_nbins);
  m_totalCorrelation.ResizeTo(m_nbins,m_nbins);

  for(int i=0; i<(int)m_categoryList.size(); i++) {

    TVectorT<double> value(m_nbins);
    TMatrixT<double> cov(m_nbins,m_nbins), corr(m_nbins,m_nbins);

    for(int j=0; j<(int)m_errorCategories.size(); j++) {

      if(m_errorCategories[j]!=m_categoryList[i])
	continue;

      for(int k=0; k<m_nbins; k++)
	value(k) += m_errorValues[j](k)*m_errorValues[j](k);
      
      for(int k=0; k<m_nbins; k++)
	for(int l=0; l<m_nbins; l++)
	  cov(k,l) += m_errorCovariance[j](k,l);	      
      
    }

    m_totalError += value;
    m_totalCovariance += cov;
    
    for(int k=0; k<m_nbins; k++)
      for(int l=0; l<m_nbins; l++)
	corr(k,l) = cov(k,l)/sqrt(cov(k,k)*cov(l,l));

    m_categoryValues.push_back(value.Sqrt());
    m_categoryCovariance.push_back(cov);
    m_categoryCorrelation.push_back(corr);
	  
  }

  m_totalError.Sqrt();
  for(int k=0; k<m_nbins; k++)
    for(int l=0; l<m_nbins; l++)
      m_totalCorrelation(k,l) = m_totalCovariance(k,l)/sqrt(m_totalCovariance(k,k)*m_totalCovariance(l,l));

  if(m_debug) {
    cout << "Total error" << endl;
    m_totalError.Print();
  }
  
  return true;
  
}


void Result::checkConsistency() {

  cout << endl << "Comparing uncertainty values and diagonal covariance matrix elements" << endl;
  cout << "Channel : " << m_channelName << endl;
  for(int i=0; i<(int)m_errorNames.size(); i++) {
    string isok = "All OK";
    cout << setw(20) << m_errorNames[i];
    for(int j=0; j<m_nbins; j++) {
      double ratio = fabs(m_errorValues[i](j))/sqrt(m_errorCovariance[i](j,j));
      cout << setw(5) << ratio;
      if(ratio!=1)
	isok = "Check!!";
    }
    cout << setw(10) << isok << endl;
  }
  cout << endl;

}


// Getters

string Result::getSourceCategory(string name) { 

  string category = "Undefined";
  for(int i=0; i<(int)m_errorNames.size(); i++) 
    if(m_errorNames[i]==name)
      category = m_errorCategories[i];

  return category;

}


TVectorT<double> Result::getErrorBySource(string name, errorType type) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_errorNames.size(); i++)
    if( name==m_errorNames[i]) {
      ifound = i;
      continue;
    }      

  TVectorT<double> verr(m_nbins);
  if( ifound<0 )
    return verr;

  verr = m_errorValues[ifound];
  if(type==Absolute)
    for(int i=0; i<m_nbins; i++)
      verr(i) *= m_nominal(i);
  
  return verr;

}


TVectorT<double> Result::getErrorByCategory(string name, errorType type) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_categoryList.size(); i++)
    if( name==m_categoryList[i]) {
      ifound = i;
      continue;
    }      

  TVectorT<double> verr(m_nbins);
  if( ifound<0 )
    return verr;

  verr = m_categoryValues[ifound];
  if(type==Absolute)
    for(int i=0; i<m_nbins; i++)
      verr(i) *= m_nominal(i);
      
  return verr;

}


TMatrixT<double> Result::getCovarianceBySource(string name, errorType type) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_errorNames.size(); i++)
    if( name==m_errorNames[i]) {
      ifound = i;
      continue;
    }      

  TMatrixT<double> mcov(m_nbins,m_nbins);
  if( ifound<0 )
    return mcov;

  mcov = m_errorCovariance[ifound];
  if(type==Absolute)
    for(int i=0; i<m_nbins; i++)
      for(int j=0; j<m_nbins; j++)
	mcov(i,j) *= m_nominal(i)*m_nominal(j);
  
  return mcov;

}


TMatrixT<double> Result::getCovarianceByCategory(string name, errorType type) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_categoryList.size(); i++)
    if( name==m_categoryList[i]) {
      ifound = i;
      continue;
    }      

  TMatrixT<double> mcov(m_nbins,m_nbins);
  if( ifound<0 )
    return mcov;

  mcov = m_categoryCovariance[ifound];
  if(type==Absolute)
    for(int i=0; i<m_nbins; i++)
      for(int j=0; j<m_nbins; j++)
	mcov(i,j) *= m_nominal(i)*m_nominal(j);
      
  return mcov;

}


TMatrixT<double> Result::getCorrelationBySource(string name) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_errorNames.size(); i++)
    if( name==m_errorNames[i]) {
      ifound = i;
      continue;
    }      

  TMatrixT<double> mdummy(m_nbins,m_nbins);
  if( ifound<0 )
    return mdummy;

  return m_errorCorrelation[ifound];

}


TMatrixT<double> Result::getCorrelationByCategory(string name) {
  
  int ifound = -1;
  for(int i=0; i<(int)m_categoryList.size(); i++)
    if( name==m_categoryList[i]) {
      ifound = i;
      continue;
    }      

  TMatrixT<double> mdummy(m_nbins,m_nbins);
  if( ifound<0 )
    return mdummy;

  return m_categoryCorrelation[ifound];

}


// Read in / write out

bool Result::readIn(string filename, string exclude) {
  
  ifstream infile(filename.c_str());
  cout << endl << "Reading in from : " << filename << endl;

  string line;
  while ( getline(infile, line) ) {
 
    stringstream lstr(line);
    string name;
    vector<string> names;
    double value;
    TVectorT<double> values;
    
    lstr >> name;
    if( exclude!="" && name.find(exclude)!=string::npos )
      continue;
    
    if( name=="ErrorType" ) {
      lstr >> name;
      if(name=="Absolute") m_etype = Absolute;
      if(name=="Percent") m_etype = Percent;
      continue;
    } else if( name=="BinLabels" ) {
      while ( lstr >> name )
	m_binLabels.push_back( name );
      continue;
    } else
      while ( lstr >> value ) {
	values.ResizeTo(values.GetNrows()+1);
	values(values.GetNrows()-1) = value;
      }

    if( name=="Binning" ) {
      setBinning(values.GetNrows()-1, values);
      cout << "Binning set -- " << m_nbins << endl;
    } else if( name=="Nominal" ) {
      if(!m_binningSet)
	continue;
      setNominalResult(values);
    } else {
      if(!m_binningSet)
	continue;
      bool isdiagonal=false;
      if(name=="StatData"||name=="StatMC")
	isdiagonal=true;
      if(name=="StatCorrData"||name=="StatCorrMC") {
	if(values.GetNrows()!=1 || values[0]!= m_nbins)
	  continue;
	values.Clear();
	for(int i=0; i<m_nbins; i++) {
	  getline(infile, line);
	  stringstream lstr2(line);
	  int j = 0;
	  while ( lstr2 >> value ) {
	    values.ResizeTo(values.GetNrows()+1);
	    values(values.GetNrows()-1) = value;
	    j++;
	  }
	}
      }
      addUncertainty(values, name, isdiagonal);
    }
    
  }
  
  computeCategories();
  
  return true;

}


bool Result::writeText(string filename, errorBreakdown brkdn, errorType type) {
  
  ofstream outfile(filename.c_str());
  
  outfile << setw(20) << "BinLabels";
  for(int i=0; i<(int)m_binLabels.size(); i++)
    outfile << setw(15) << m_binLabels[i];
  outfile << endl;
  
  outfile << setw(20) << "Binning";
  for(int i=0; i<m_binning.GetNrows(); i++)
    outfile << setw(15) << m_binning(i);
  outfile << endl;
  
  outfile << setw(20) << "Nominal";
  for(int i=0; i<m_nbins; i++)
    outfile << setw(15) << m_nominal(i);
  outfile << endl;

  outfile << setw(20) << "ErrorType";
  if(type==Percent) outfile << setw(15) << "Percent" << endl;
  if(type==Absolute) outfile << setw(15) << "Absolute" << endl;
  if(type==Relative) outfile << setw(15) << "Relative" << endl;

  if(brkdn==Full)
    for(int i=0; i<(int)m_errorNames.size(); i++) {
      outfile << setw(20) << m_errorNames[i];
      for(int j=0; j<m_nbins; j++)
	switch(type) {
	case Percent:
	  outfile << setw(15) << m_errorValues[i](j) * 100.; break;
	case Absolute:
	  outfile << setw(15) << m_errorValues[i](j) * m_nominal(j); break;
	case Relative:
	  outfile << setw(15) << m_errorValues[i](j); break;
	}
      outfile << endl;
    }
  else if(brkdn==Categories)
    for(int i=0; i<(int)m_categoryList.size(); i++) {
      outfile << setw(20) << m_categoryList[i];
      for(int j=0; j<m_nbins; j++)
	switch(type) {
	case Percent:
	  outfile << setw(15) << m_categoryValues[i](j) * 100.; break;
	case Absolute:
	  outfile << setw(15) << m_categoryValues[i](j) * m_nominal(j); break;
	case Relative:
	  outfile << setw(15) << m_categoryValues[i](j); break;
	}
      outfile << endl;
    }

  outfile << setw(20) << "Total";
  for(int i=0; i<m_nbins; i++)
    switch(type) {
    case Percent:
      outfile << setw(15) << m_totalError(i) * 100.; break;
    case Absolute:
      outfile << setw(15) << m_totalError(i) * m_nominal(i); break;
    case Relative:
      outfile << setw(15) << m_totalError(i); break;
    }
  outfile << endl;
  
  outfile.close();  
  return true;

}


bool Result::writeRoot(string filename, errorBreakdown brkdn, errorType type) {
  
  TFile fout(filename.c_str(), "recreate");
  
  TH1D hnom("Nominal", "Nominal", m_nbins, &m_binning[0]);
  for(int i=0; i<m_nbins; i++)
    hnom.SetBinContent(i+1, m_nominal[i]);
  hnom.Write();

  if(brkdn==Full) {
    for(int i=0; i<(int)m_errorNames.size(); i++) {
      TH1D hvar(m_errorNames[i].c_str(), m_errorNames[i].c_str(), m_nbins, &m_binning[0]);
      TH2D hcor((m_errorNames[i]+"_corr").c_str(), (m_errorNames[i]+"_corr").c_str(), m_nbins, &m_binning[0], m_nbins, &m_binning[0]);
      for(int j=0; j<m_nbins; j++) {
	switch(type) {
	case Percent:
	  hvar.SetBinContent(j+1, m_errorValues[i](j)*100.); break;
	case Absolute:
	  hvar.SetBinContent(j+1, m_errorValues[i](j)*m_nominal(j)); break;
	case Relative:
	  hvar.SetBinContent(j+1, m_errorValues[i](j)); break;
	}
	for(int k=0; k<m_nbins; k++)
	  hcor.SetBinContent(j+1, k+1, m_errorCorrelation[i](j,k));
      }	    
      hvar.Write();
      hcor.Write();
    }
  } else if(brkdn==Categories) {
    for(int i=0; i<(int)m_categoryList.size(); i++) {
      TH1D hvar(m_categoryList[i].c_str(), m_categoryList[i].c_str(),  m_nbins, &m_binning[0]);
      TH2D hcor((m_categoryList[i]+"_corr").c_str(), (m_categoryList[i]+"_corr").c_str(), m_nbins, &m_binning[0], m_nbins, &m_binning[0]);
      for(int j=0; j<m_nbins; j++) {
	switch(type) {
	case Percent:
	  hvar.SetBinContent(j+1, m_categoryValues[i](j)*100.); break;
	case Absolute:
	  hvar.SetBinContent(j+1, m_categoryValues[i](j)*m_nominal(j)); break;
	case Relative:
	  hvar.SetBinContent(j+1, m_categoryValues[i](j)); break;
	}
	for(int k=0; k<m_nbins; k++)
	  hcor.SetBinContent(j+1, k+1, m_categoryCorrelation[i](j,k));
      }
      hvar.Write();
      hcor.Write();
    }
  }
  
  TH1D htot("Total", "Total",  m_nbins, &m_binning[0]);
  TH2D hcor("Total_corr", "Total_corr", m_nbins, &m_binning[0], m_nbins, &m_binning[0]);
  for(int i=0; i<m_nbins; i++) {
    switch(type) {
    case Percent:
      htot.SetBinContent(i+1, m_totalError(i)*100.); break;
    case Absolute:
      htot.SetBinContent(i+1, m_totalError(i)*m_nominal(i)); break;
    case Relative:
      htot.SetBinContent(i+1, m_totalError(i)); break;
    }
    for(int k=0; k<m_nbins; k++)
      hcor.SetBinContent(i+1, k+1, m_totalCorrelation(i,k));
  }
  htot.Write();
  hcor.Write();

  fout.Close();  
  return true;

}



// Manipulations
  
Result* Result::add(Result& other, double coef) {

  Result* res = new Result();
  res->setBinning(m_nbins, m_binning);
  res->setBinLabels(m_binLabels);
  res->setNominalResult(m_nominal + coef*other.getNominalResult());
  res->setCategoryList(m_categoryList);
  vector<string> errornames = mergeSourceNames(other);

  for(int i=0; i<(int)errornames.size(); i++) {

    TVectorT<double> vec(m_nbins);
    bool isdiagonal=false;
    if(errornames[i]=="StatData" || errornames[i]=="StatMC")
      isdiagonal = true;

    for(int j=0; j<m_nbins; j++) {
      double err1 = m_nominal(j)*getErrorBySource(errornames[i])(j);
      double err2 = coef*other.getNominalResult()(j)*other.getErrorBySource(errornames[i])(j);
      if(errornames[i]=="StatData" || errornames[i]=="StatMC")
	vec(j) = sqrt(err1*err1+err2*err2)/res->getNominalResult()(j);
      else
	vec(j) = (err1+err2)/res->getNominalResult()(j);
    }
    
    res->addUncertainty(vec, errornames[i], isdiagonal);

  }

  res->computeCategories();
  return res;
    
}


Result* Result::divide(Result& other) {

  Result* res = new Result();
  res->setBinning(m_nbins, m_binning);
  res->setBinLabels(m_binLabels);
  res->setCategoryList(m_categoryList);
  vector<string> errornames = mergeSourceNames(other);

  TVectorT<double> ratio(m_nbins);
  for(int i=0; i<m_nbins; i++)
    ratio(i) = m_nominal(i)/other.getNominalResult()(i);
  res->setNominalResult(ratio);

  for(int i=0; i<(int)errornames.size(); i++) {

    TVectorT<double> vec(m_nbins);
    bool isdiagonal=false;
    if(errornames[i]=="StatData" || errornames[i]=="StatMC")
      isdiagonal = true;

    for(int j=0; j<m_nbins; j++) {
      double err1 = getErrorBySource(errornames[i])(j);
      double err2 = other.getErrorBySource(errornames[i])(j);
      if(errornames[i]=="StatData" || errornames[i]=="StatMC")
	vec(j) = sqrt(err1*err1+err2*err2);
      else
	vec(j) = (1.+err1)/(1.+err2) - 1.;
    }
    
    res->addUncertainty(vec, errornames[i], isdiagonal);

  }

  res->computeCategories();
  return res;

}


Result* Result::normalize() {

  Result* res = new Result();
  res->setBinning(m_nbins, m_binning);
  res->setBinLabels(m_binLabels);
  res->setCategoryList(m_categoryList);

  Result* rInt = this->integrate();
  
  TVectorT<double> ratio(m_nbins);
  for(int i=0; i<m_nbins; i++)
    ratio(i) = m_nominal(i)/rInt->getNominalResult()[0];
  res->setNominalResult(ratio);

  for(int i=0; i<(int)m_errorNames.size(); i++) {

    TVectorT<double> vec(m_nbins);
    bool isdiagonal=false;
    if(m_errorNames[i]=="StatData" || m_errorNames[i]=="StatMC")
      isdiagonal = true;

    for(int j=0; j<m_nbins; j++) {
      double val1 = m_nominal(j);
      double err1 = val1*getErrorBySource(m_errorNames[i])(j);
      double val2 = rInt->getNominalResult()[0];
      double err2 = val2*rInt->getErrorBySource(m_errorNames[i])[0];
      if(m_errorNames[i]=="StatData" || m_errorNames[i]=="StatMC") {
	err2 = sqrt(err2*err2 - err1*err1);
	val2 = val2 - val1;
	vec(j) = sqrt(err1*err1*val2*val2 + err2*err2*val1*val1)/val1/(val1 + val2);
      } else
	vec(j) = (1.+err1/val1)/(1.+err2/val2) - 1.;
    }
    
    res->addUncertainty(vec, m_errorNames[i], isdiagonal);

  }

  delete rInt;
  res->computeCategories();
  return res;

}


Result* Result::asymmetry(Result& other) {

  Result* res = new Result();
  res->setBinning(m_nbins, m_binning);
  res->setBinLabels(m_binLabels);
  res->setCategoryList(m_categoryList);
  vector<string> errornames = mergeSourceNames(other);

  TVectorT<double> asymm(m_nbins);
  for(int i=0; i<m_nbins; i++)
    asymm(i) = (m_nominal(i)-other.getNominalResult()(i))/(m_nominal(i)+other.getNominalResult()(i));
  res->setNominalResult(asymm);

  for(int i=0; i<(int)errornames.size(); i++) {

    TVectorT<double> vec(m_nbins);
    bool isdiagonal=false;
    if(errornames[i]=="StatData" || errornames[i]=="StatMC")
      isdiagonal = true;

    for(int j=0; j<m_nbins; j++) {
      double val1 = m_nominal(j);
      double err1 = val1*getErrorBySource(errornames[i])(j);
      double val2 = other.getNominalResult()(j);
      double err2 = val2*other.getErrorBySource(errornames[i])(j);

      //      cout << val1 << " " << err1 << " " << val2 << " " << err2 << endl;
      //      cout <<  2*sqrt(err1*err1*val2*val2+err2*err2*val1*val1)/fabs(val1-val2)/(val1+val2) << endl;
      if(errornames[i]=="StatData" || errornames[i]=="StatMC")
	vec(j) = 2*sqrt(err1*err1*val2*val2+err2*err2*val1*val1)/fabs(val1-val2)/(val1+val2);
      else
	vec(j) = (1. + (err1-err2)/(val1-val2)) / (1. + (err1+err2)/(val1+val2)) - 1.;
    }
    
    res->addUncertainty(vec, errornames[i], isdiagonal);
    
  }

  res->computeCategories();
  return res;

}


Result* Result::scale(double coef) {

  Result* res = new Result();
  res->setBinning(m_nbins, m_binning);
  res->setBinLabels(m_binLabels);
  res->setNominalResult(m_nominal*coef);
  res->setCategoryList(m_categoryList);

  for(int i=0; i<(int)m_errorValues.size(); i++) {
    bool isdiagonal=false;
    if(m_errorNames[i]=="StatData" || m_errorNames[i]=="StatMC")
      isdiagonal = true;
    res->addUncertainty(m_errorValues[i], m_errorNames[i], isdiagonal);
  }
    
  res->computeCategories();
  return res;

}


Result* Result::integrate() {

  Result* res = new Result();
  TVectorT<double> bins(2);
  bins[0] = m_binning[0]; bins[1] = m_binning[m_nbins];
  res->setBinning(1, bins);
  res->setBinLabels({"Integral"});
  res->setCategoryList(m_categoryList);
			    
  TVectorT<double> sum(1);
  for(int i=0; i<m_nbins; i++)
    sum[0] += m_nominal(i)*(m_binning[i+1]-m_binning(i));
  res->setNominalResult(sum);

  for(int i=0; i<(int)m_errorValues.size(); i++) {
    TVectorT<double> error(1);
    for(int j=0; j<m_nbins; j++) {
      double err = m_errorValues[i](j)*m_nominal(j)*(m_binning[j+1]-m_binning(j));
      if(m_errorNames[i]=="StatData" || m_errorNames[i]=="StatMC")
	error[0] += err*err;
      else
	error[0] += err;
    }
    if(m_errorNames[i]=="StatData" || m_errorNames[i]=="StatMC")
      error.Sqrt();
    error[0] /= sum[0];
    res->addUncertainty(error, m_errorNames[i]);
  }
    
  res->computeCategories();
  return res;

}


void Result::mergeSources(Result& other) {

  TVectorT<double> vec(m_nbins);
  vector<string> newnames = other.getAllSourceNames();
  for(int i=0; i<(int)newnames.size(); i++)
    if(std::find(m_errorNames.begin(), m_errorNames.end(), newnames[i]) == m_errorNames.end())
      addUncertainty(vec, newnames[i]);

}

vector<string> Result::mergeSourceNames(Result& other) {

  vector<string> merged = m_errorNames;
  vector<string> othernames = other.getAllSourceNames();
  for(int i=0; i<(int)othernames.size(); i++)
    if(std::find(merged.begin(), merged.end(), othernames[i]) == merged.end())
      merged.push_back(othernames[i]);

  return merged;
  
}
