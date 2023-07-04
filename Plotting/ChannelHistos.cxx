#include "ChannelHistos.h"
#include "../Processing/Utils/ParamMC.cxx"

 ChannelHistos::ChannelHistos(string input_channel, int input_sqrts, string input_histoName) {

 channel = input_channel;
 sqrts = input_sqrts;
 histoName = input_histoName;
 if (histoName == "lPt_cut7" && (input_channel == "plusenu" || input_channel == "minusenu" ) ) histoName = "elPt_cut7" ;
 if (histoName == "lEta_cut7" && (input_channel == "plusenu" || input_channel == "minusenu" ) ) histoName = "elEta_cut7" ;
 if (histoName == "lPt_cut7" && (input_channel == "plusmunu" || input_channel == "minusmunu" ) ) histoName = "muPt_cut7" ;
 if (histoName == "lEta_cut7" && (input_channel == "plusmunu" || input_channel == "minusmunu" ) ) histoName = "muEtaSF_cut7" ;


 pathToSampleDir = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/pTWvariations_2019_v02.7/";
// pathToSampleDir = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/v20200121_fballi_pTWvariations/";

 m_prodpath = "Production/";
 
 mcFileName = getFileName(channel, sqrts);
 string listBGSamples = Form("RooUnfold/Lists_BG/listBG_w%s_%iTeV.txt", channel.c_str(),sqrts);  //filenames of root files containing BGs
 m_bg_filenames = getListofFiles(Form("%s",listBGSamples.c_str()));

 multiJetFileName = getMJFileName(channel, sqrts);
 multiJetHistoName = getMJHistoName(histoName);
}

TH1* ChannelHistos::giveMCwithBGs (bool normalise) {
  TH1* mcToReturn = (TH1*) m_MC_withBG->Clone();
  if (normalise) mcToReturn->Scale(m_Data->Integral()/m_MC_withBG->Integral());
  return mcToReturn;
}

TH1* ChannelHistos::giveData() {
  return m_Data;
}

TH1* ChannelHistos::giveDataMCratio(bool normalise) {

  TH1* dataMCratio = (TH1*) m_Data->Clone();
  TH1* mcToReturn = (TH1*) m_MC_withBG->Clone();
  if (normalise) mcToReturn->Scale(m_Data->Integral()/m_MC_withBG->Integral());
  dataMCratio->Divide(mcToReturn);
  return dataMCratio;
}

 ChannelHistos::ChannelHistos(string input_channel, int input_sqrts, string input_histoName, string overridePath, string prodpath) {

 channel = input_channel;
 sqrts = input_sqrts;
 histoName = input_histoName;

 if (histoName == "lPt_cut7" && (input_channel == "plusenu" || input_channel == "minusenu" ) ) histoName = "elPt_cut7" ;
 if (histoName == "lEta_cut7" && (input_channel == "plusenu" || input_channel == "minusenu" ) ) histoName = "elEta_cut7" ;
 if (histoName == "lPt_cut7" && (input_channel == "plusmunu" || input_channel == "minusmunu" ) ) histoName = "muPt_cut7" ;
 if (histoName == "lEta_cut7" && (input_channel == "plusmunu" || input_channel == "minusmunu" ) ) histoName = "muEtaSF_cut7" ;

 m_prodpath = prodpath;
 pathToSampleDir = overridePath;
 mcFileName = getFileName(channel, sqrts);
 string listBGSamples = Form("RooUnfold/Lists_BG/listBG_w%s_%iTeV.txt", channel.c_str(),sqrts);  //filenames of root files containing BGs
 m_bg_filenames = getListofFiles(Form("%s",listBGSamples.c_str()));

 multiJetFileName = getMJFileName(channel, sqrts);
 multiJetHistoName = getMJHistoName(histoName);
}

void ChannelHistos::retrieveNomHistos(){
//gROOT->SetBatch(kTRUE);
cout << channel << " " << sqrts << " " << histoName << endl;
this->readMCSignal();
this->readData();
this->readMCBackgroundsNom();

}

void ChannelHistos::printStuff(string tag){
gROOT->SetBatch(kTRUE);
plot_suffix = tag;

cout << channel << " " << sqrts << " " << histoName << endl;
this->readMCSignal();
this->readData();
this->readMCBackgroundsNom();
this->computeBackgroundSysError();
this->WriteOutBGVars(m_prodpath);

}


void ChannelHistos::makeNoSysPlots(string tag ) { 
string prodpath = m_prodpath;
  gROOT->SetBatch(kTRUE);
plot_suffix = tag;
cout << "plot_suffix: " << plot_suffix << " tag: " << tag << endl;
this->readMCSignal();
this->readData();
this->readMCBackgroundsNom();
this->computeTotalError();

//this->calcAverageSETandSigma();
//this->makePlot(0);
//  this->makePlot(1, 1);
this->makePlot(1, 1, prodpath);
//this->stackErrors(prodpath);

//this->makePlot(1, 1);
//this->WriteOutNom();
//this->WriteOutBGVars();

//this->getBkgPercentage();
}

void ChannelHistos::makeSysPlots(string tag ) { 
  gROOT->SetBatch(kTRUE);
plot_suffix = tag;
cout << "plot_suffix: " << plot_suffix << " tag: " << tag << endl;
if (doNorm) plot_suffix.append("_NormErr");
this->readMCSignal();
this->readData();
this->readMCBackgroundsNom();
this->computeBackgroundSysError();
this->getRecoilSystematics();
this->getScaleFactorSystVars();
this->getLeptonCalibSystVars();
//this->checkSysVars();
this->computeTotalError();
//this->calcAverageSETandSigma();
//this->makePlot(0);
//this->makePlot(1, 1,m_prodpath);
//this->makePlot(1, 0);
this->makePlot(1, 1, m_prodpath);
//this->WriteOutNom();
this->stackErrors(m_prodpath);
this->WriteOutBGVars(m_prodpath);
this->WriteOutErBands(m_prodpath);
//this->getBkgPercentage();
}

void ChannelHistos::readMCSignal(){

//string pathToSampleDirA = "/sps/atlas/k/khandoga/UnfoldedSignal";

//TFile* mcFile = new TFile (Form("%s/%s.root", pathToSampleDirA.c_str(), mcFileName.c_str()) );
//cout << "Opening signal file: "  <<Form("%spTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,mcFileName.c_str())  << endl;


//TFile* mcFile = new TFile (Form("%s%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), plot_suffix.c_str(), channel.c_str(), sqrts,mcFileName.c_str()) );
//cout << "Opening signal file: "  <<Form("%s%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), plot_suffix.c_str(), channel.c_str(), sqrts,mcFileName.c_str())  << endl;

TFile* mcFile = new TFile (Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,mcFileName.c_str()) );
cout << "Opening signal file: "  <<Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,mcFileName.c_str())  << endl;



TH1D* WpT_Reco_MC = (TH1D*) mcFile->Get(Form("W%sSelection/%s", channel.c_str(),histoName.c_str()));

m_MCSignal = (TH1D*) WpT_Reco_MC->Clone();
m_MC_withBG = (TH1D*) WpT_Reco_MC->Clone();
cout << "Signal histo ok" << endl;

}

void ChannelHistos::calcAverageSETandSigma(){

double meanSET_Data = GetMean(m_Data)/1000 ;
double meanSET_MC = GetMean(m_MC_withBG)/1000 ;


  ofstream myfile;

cout << "mean SET value for Data: " << meanSET_Data<< " sigma: "<<0.5 *sqrt(meanSET_Data) << " integral: "<<  m_Data->Integral()<<  " altaverage: " << GetMean(m_Data) <<  endl;
cout << "mean SET value for MC + BG: " << meanSET_MC << " sigma: "<<0.5 *sqrt(meanSET_MC) << " integral: "<<  m_MC_withBG->Integral()<<  " altaverage: " << GetMean(m_MC_withBG) << endl;
cout << "mean SET value for MC signal: " << m_MCSignal->GetMean() << " sigma: "<<0.5 *sqrt( m_MCSignal->GetMean()) << " integral: "<<  m_MCSignal->Integral()<<  " altaverage: " << GetMean(m_MCSignal) << endl;
cout << "mean SET value for MC bg: " << m_MCBackground_Nom->GetMean() << " sigma: "<<0.5 *sqrt( m_MCBackground_Nom->GetMean()) << " integral: "<<  m_MCBackground_Nom->Integral()<<   " altaverage: " << GetMean(m_MCBackground_Nom) <<endl;
cout << "mean SET value for MJ bg: " << m_MJBackground_Nom->GetMean() << " sigma: "<<0.5 *sqrt( m_MJBackground_Nom->GetMean()) << " integral: "<<  m_MJBackground_Nom->Integral()<<   " altaverage: " << GetMean(m_MJBackground_Nom) <<endl;


//m_MCBackground_Nom->Draw();


/*
m_MCBackground_Nom->Scale(1/m_MCBackground_Nom->Integral());
m_MCBackground_Nom->SetLineColor(3);


m_MCSignal->Scale(1/m_MCSignal->Integral());
m_MCSignal->SetLineColor(2);

m_MCSignal->Draw("same");
m_Data->Scale(1/m_Data->Integral());
m_Data->Draw("same");
*/
for (int bg =0; bg < m_backgrounds_nominal.size(); bg++ ) cout << "bg: " << bg << " mean: " <<   m_backgrounds_nominal[bg]->GetMean() << " integral: " << m_backgrounds_nominal[bg]->Integral() <<  " altaverage: " << GetMean(m_backgrounds_nominal[bg]) << endl;


cout << "W" << channel << "_" << sqrts << "TeV" << ", <SETUE> Data: " << meanSET_Data << ", <SETUE> MC: " << meanSET_MC << ", sigma Data: " << 0.5 *sqrt(meanSET_Data) << ", sigma MC: " << 0.5 *sqrt(meanSET_MC) << ", ratio: " <<  sqrt(meanSET_Data/meanSET_MC) << endl;
 myfile.open("sigma_comparison.txt", fstream::app);
 myfile << "W" << channel << "_" << sqrts << "TeV" << ", <SETUE> Data: " << meanSET_Data << ", <SETUE> MC: " << meanSET_MC << ", sigma Data: " << 0.5 *sqrt(meanSET_Data) << ", sigma MC: " << 0.5 *sqrt(meanSET_MC) << ", ratio: " <<  sqrt(meanSET_Data/meanSET_MC) << endl;
myfile.close();

}

std::string ChannelHistos::getMJFileName(std::string channel, int sqrts) {

std::string processus = "ep";

if (channel == "minusenu") processus = "em";
if (channel == "plusmunu") processus = "mup";
if (channel == "minusmunu") processus = "mum";

std::string mcMJFileName = Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/MultiJet/MJbkg_W%s_%iTeV.root", processus.c_str(), sqrts);

std::cout << "mcMJFileName: " << mcMJFileName << std::endl;
  return mcMJFileName;
}


double ChannelHistos::GetMean (TH1* histo) {
  int nbins = histo->GetNbinsX();
  double sum = 0;
  double average = 0;
  for (int b = 0; b < nbins; b++ ) {
   sum += histo->GetBinCenter(b+1)*histo->GetBinContent(b+1);
  } 

  average = sum / histo->Integral();
 // cout << "sum: " << sum << " average: " << nbins << endl;
  return average;
}


void ChannelHistos::readData(){

//plot_suffix = "_MuCalibOFf";

//string pathToSampleDirA = "/sps/atlas/groups/WMass/histograms/v20191020_maarten_pTWvariations_MuCalibOFf";

string dataFilePath = Form("pTWanalysis_ptw%s_DATA_%iTeV/Nominal/", channel.c_str(),sqrts);
string dataFileName = Form("data17_WZ_lowMu_repro_%iTeV.root",sqrts);
cout << (pathToSampleDir+"/"+dataFilePath + dataFileName).c_str() << endl;
TFile* dataFile = new TFile ((pathToSampleDir+"/"+dataFilePath + dataFileName).c_str() );

TH1D* WpT_Reco_Data = (TH1D*) dataFile->Get(Form("W%sSelection/%s", channel.c_str(), histoName.c_str()));
WpT_Reco_Data->SetDirectory(0);
if (debug) cout << "data17 integral: " << WpT_Reco_Data->Integral() << endl;

if (sqrts == 13) {
string data18FileName = Form("data18_WZ_lowMu_%iTeV.root",sqrts);
TFile* data18File = new TFile ((pathToSampleDir+"/"+dataFilePath + data18FileName).c_str() );
TH1D* WpT_Reco_Data18 = (TH1D*) data18File->Get(Form("W%sSelection/%s", channel.c_str(), histoName.c_str()));
WpT_Reco_Data18->SetDirectory(0);

if (debug) cout << "data18 integral: " << WpT_Reco_Data18->Integral() << endl;

WpT_Reco_Data->Add(WpT_Reco_Data18);
data18File->~TFile();

}
if (debug) cout << "data total integral: " << WpT_Reco_Data->Integral() << endl;

m_Data = (TH1D*) WpT_Reco_Data->Clone();
m_Data->SetDirectory(0);
dataFile->~TFile();

}


std::string ChannelHistos::getMJHistoName(std::string hName) {
    std::string mjName = hName;
    if (hName == "elPt_cut7") mjName = "elPt";
    if (hName == "muPt_cut7") mjName = "muPt";
    if (hName == "elEta_cut7") mjName = "elEta";
    if (hName == "muEta_cut7") mjName = "muEta";
    if (hName == "muEtaSF_cut7") mjName = "muEta";

    if (hName == "met_cut7") mjName = "met";
    if (hName == "mT_cut7") mjName = "mT";
    if (hName == "recopT_cut7") mjName = "boson_pT";
    if (hName == "SET_cut7") mjName = "SET";
    if (hName == "SETUE_cut7") mjName = "SETUE";
    if (hName == "WpT_Reco_cut7") mjName = "WpT_Reco_cut7";


return mjName;

}

std::string ChannelHistos::getShortName(std::string fileName) {
    std::string shortName;
    std::string mcID;
    std::string token;

    vector <string> tokens;
	
    istringstream iss(fileName);

    while (std::getline(iss, token, '.')) {
      if (!token.empty())  {
        tokens.push_back(token);
        }
      }
      mcID = tokens[1];

    shortName = mcID;

    if (mcID == "361100") shortName = "Wplusenu";
    if (mcID == "361101") shortName = "Wplusmunu";
    if (mcID == "361102") shortName = "Wplustaunu";
    if (mcID == "361103") shortName = "Wminusenu";
    if (mcID == "361104") shortName = "Wminusmunu";
    if (mcID == "361105") shortName = "Wminustaunu";
    if (mcID == "361106") shortName = "Zee";
    if (mcID == "361107") shortName = "Zmumu";
    if (mcID == "361108") shortName = "Ztautau";
    if (mcID == "361063"|| mcID == "364250") shortName = "llll";
    if (mcID == "361064") shortName = "lllvSFMinus";
    if (mcID == "361065") shortName = "lllvOFMinus";
    if (mcID == "361066") shortName = "lllvSFPlus";
    if (mcID == "361067") shortName = "lllvOFPlus";
    if (mcID == "361068"|| mcID == "364254") shortName = "llvv";
    if (mcID == "361091"|| mcID == "363359") shortName = "WplvWmqq";
    if (mcID == "361092"|| mcID == "363360") shortName = "WpqqWmlv";
    if (mcID == "361093"|| mcID == "363489") shortName = "WlvZqq";
    if (mcID == "361094" || mcID == "363358") shortName = "WqqZll";
    if (mcID == "361096" || mcID == "363356") shortName = "ZqqZll";
    if (mcID == "410644"|| mcID == "410644") shortName = "Single_top";
    if (mcID == "410645"|| mcID == "410645") shortName = "Single_tbar";
    if (mcID == "410646"|| mcID == "410013") shortName = "W_top";
    if (mcID == "410647"|| mcID == "410014") shortName = "W_tbar";
    if (mcID == "410658"|| mcID == "410642") shortName = "Lepton_top";
    if (mcID == "410659"|| mcID == "410643") shortName = "Lepton_tbar";
    if (mcID == "410470") shortName = "ttbar";
    if (mcID == "364253") shortName = "lllv";
    if (mcID == "364255") shortName = "lvvv";


return shortName;

}


std::string ChannelHistos::getFileName(std::string channel, int sqrts) {

int processus = 361100;

if (channel == "minusenu") processus = 361103;
if (channel == "plusmunu") processus = 361101;
if (channel == "minusmunu") processus = 361104;

std::string mcFileName = Form("mc16_%iTeV.%i.PowhegPythia8EvtGen_AZNLOCTEQ6L1_W%s.e4916_s3238_r10243_r10210_p3665", sqrts, processus, channel.c_str());
if (sqrts == 13) mcFileName = Form("mc16_%iTeV.%i.PowhegPythia8EvtGen_AZNLOCTEQ6L1_W%s.e3601_s3126_r10244+r11165_p3665", sqrts, processus, channel.c_str());
std::cout << "mcFileName: " << mcFileName << std::endl;
  return mcFileName;
} 

vector <string> ChannelHistos::getListofFiles(string input_file) {

      cout << "input file: " << input_file << endl;

    vector <string> fileNames;
    std::string inString;

    ifstream in;
    in.open(input_file.c_str());

     if (!in) {
        std::cerr << "Unable to get list of backgrounds file" << endl;
        return fileNames;
    }

    while(!in.eof()){
      std::getline(in, inString);
      if(inString.size()==0)
      continue;
      fileNames.push_back(inString);
     // cout << "file name: " << inString << endl;
    }
    
    return fileNames;

 }
void ChannelHistos::WriteOutNom (TString prodpath ) {

TFile *f2D = new TFile(Form("SubtrBg/subtr_data1718_W%s_%iTeV_%s.root", channel.c_str(), sqrts, histoName.c_str()),"recreate");

TH1* Data_noBG = (TH1*) m_Data->Clone("Data_withoutBG");
//Data_noBG->Add(m_MC_withBG,-1);
Data_noBG->Add(m_MCBackground_Nom,-1);

Data_noBG->Write("Data_withoutBG");
f2D->Close();
delete f2D;

}

void ChannelHistos::WriteOutErBands (TString prodpath ) {
  
  TFile *erband = new TFile(Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/for_Artur/errorband_W%s_%iTeV_%s_%s.root", channel.c_str(), sqrts, histoName.c_str(),plot_suffix.c_str()),"recreate");

  TH1D* mc_Nom = (TH1D*) m_MCBackground_Nom->Clone(); 
  mc_Nom->Add(m_MCSignal);
  TH1D* unc_Data = (TH1D*) m_Data->Clone("Data_stat");
  TH1D* total_uncert_wData = (TH1D*) m_Data->Clone("Total_wDataStat");
  vector <TH1*> errors;
  int databins = m_Data->GetNbinsX();

  for (int bin = 1; bin < databins; bin++) {
    unc_Data->SetBinContent(bin,unc_Data->GetBinError(bin));
//      if (unc_Data->GetBinContent(bin)) unc_Data->SetBinContent(bin,unc_Data->GetBinError(bin)/unc_Data->GetBinContent(bin));
//      else unc_Data->SetBinContent(bin,0);
//      cout << "bin: " << bin << " data_stat: " << unc_Data->GetBinContent(bin) << " total_mc: " << m_total_error->GetBinContent(bin) << " quadsum: " << total_uncert_wData->GetBinContent(bin) << endl;
//      total_uncert_wData->SetBinContent(bin, sqrt(unc_Data->GetBinContent(bin)*unc_Data->GetBinContent(bin)+m_total_error->GetBinContent(bin)*m_total_error->GetBinContent(bin)));
//      cout << "bin: " << bin << " data_stat: " << unc_Data->GetBinContent(bin) << " total_mc: " << m_total_error->GetBinContent(bin) << " quadsum: " << total_uncert_wData->GetBinContent(bin) << endl;

  }
//  errors.push_back(unc_Data);
 // errors.push_back((TH1*) m_total_error->Clone());

  m_err_vector.push_back(unc_Data);
  total_uncert_wData = GetQuadSum(mc_Nom, m_err_vector, 0, 0);
  total_uncert_wData->Scale(100);
  m_total_error->Scale(100);

  for (int er = 0; er < m_err_vector.size(); er++){
    m_err_vector[er]->Divide(mc_Nom);    
    m_err_vector[er]->Scale(100);
    m_err_vector[er]->Write();
    
  }
//  total_uncert_wData = GetQuadSum(mc_Nom, errors, 0,0);
  m_total_error->Write("Total_MC");
  unc_Data->Write();
  total_uncert_wData->Write("Total_error");
  mc_Nom->Write("hist_MC_Nominal");
  m_Data->Write("hist_Data");
  TH2D* tot_Covariance = getTotCovariance(covMatrices);
  tot_Covariance->SetName("TotalCovariance");
  
  for (int cov = 0; cov < covMatrices.size(); cov ++ ){
    covMatrices[cov]->Write();
  }
  tot_Covariance->Write();
  erband->Close();
  delete erband;



}

void ChannelHistos::WriteOutBGVars (TString prodpath ) {

  TFile *f2D = new TFile(Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/for_Nancy/subtr_data1718_W%s_%iTeV_%s_%s.root", channel.c_str(), sqrts, histoName.c_str(),plot_suffix.c_str()),"recreate");

 
  TH1* Data_noBG = (TH1*) m_Data->Clone();

  for (int var = 0; var < m_backgroundVars_Up.size();var++ ){
    Data_noBG = (TH1*) m_Data->Clone();
    Data_noBG->Add(m_backgroundVars_Up[var],-1);
    Data_noBG->Write(m_backgroundVars_Up[var]->GetName());
    Data_noBG = (TH1*) m_Data->Clone();
    Data_noBG->Add(m_backgroundVars_Down[var],-1);
    Data_noBG->Write(m_backgroundVars_Down[var]->GetName());

  }
  
/*
TH1D* mc_Nom = (TH1D*) m_MCBackground_Nom->Clone();
mc_Nom->Add(m_MCSignal);
m_total_error->Write();
for (int er = 0; er < m_err_vector.size();er++ ){
m_err_vector[er]->Divide(mc_Nom);
m_err_vector[er]->Scale(100);
cout << m_err_vector[er]->GetBinContent(20) << "    " <<m_err_vector[er]->GetName()<<  endl;
m_err_vector[er]->Write();
}
cout << m_total_error->GetBinContent(20) << endl;
*/


  f2D->Close();
  delete f2D; 

}





void ChannelHistos::getBkgPercentage () {

float totalBkg = 0;
  ofstream myfile;
  myfile.open (Form("bg_frac_%s_w%s_%iTeV.txt", histoName.c_str(), channel.c_str(), sqrts ));
for (int bg = 0; bg < m_bg_filenames.size(); bg++ ) {
myfile << getShortName (m_bg_filenames[bg]) << " fraction: " <<  (m_backgrounds_nominal[bg]->Integral()/(m_MCBackground_Nom->Integral()+m_MCSignal->Integral() ))*100 << "%" << endl;
totalBkg+=(m_backgrounds_nominal[bg]->Integral()/(m_MCBackground_Nom->Integral()+m_MCSignal->Integral() ))*100 ;
}
myfile << "Multijet BG" << " fraction: " <<  (m_MJBackground_Nom->Integral()/(m_MCBackground_Nom->Integral()+m_MCSignal->Integral() ))*100 << "%" << endl;
totalBkg+=(m_MJBackground_Nom->Integral()/(m_MCBackground_Nom->Integral()+m_MCSignal->Integral() ))*100 ;
myfile << "TOTAL: "  << totalBkg << "%" << endl;

  myfile.close();

}

void ChannelHistos::readMJBackgroundVars () {
cout << "Reading multijet background vars... " <<  endl;

TFile* mjFile = new TFile (this->multiJetFileName.c_str());
string dirname[3] = {"hist/", "uphist/","downhist/"};

string varNames[3] = {"Nom", "Up_var","Down_var"};
string mjHistName = getMJHistoName(this->histoName);
TH1* curhist;

for (int var = 0; var < 3; var ++){
	curhist = (TH1*) mjFile->Get((dirname[var]+this->multiJetHistoName).c_str());
  cout << "path:" << dirname[var]+this->multiJetHistoName << endl;
  if (histoName == "SET_cut7" || histoName == "SETUE_cut7" )  curhist = scaleXaxis( (TH1D*)  curhist);
  curhist->SetDirectory(0);
TString hname = histoName;

////////

/////////////////////
//if (hname.Contains("Eta")) {
int nOldMJbins = curhist->GetNbinsX();
TH1D* multiJetHistoRebinned = (TH1D*) m_MCSignal->Clone();
multiJetHistoRebinned->Reset();
double curBinCenter = 0;
int rebinnedBinNumber = 0;

  for (int bin = 0; bin <= nOldMJbins; bin ++ ) {
    curBinCenter = curhist->GetBinCenter(bin);
    rebinnedBinNumber = multiJetHistoRebinned->FindBin(curBinCenter);
    multiJetHistoRebinned->SetBinContent(rebinnedBinNumber, multiJetHistoRebinned->GetBinContent(rebinnedBinNumber) +  curhist->GetBinContent(bin));
  }
    cout << "Multijet rebinned integral: " <<  multiJetHistoRebinned->Integral() << endl;
//}

	m_MJBkg_vars.push_back( (TH1*) multiJetHistoRebinned->Clone( Form("Multijet_%s",varNames[var].c_str()) ) );
	if (var == 0) m_MJBackground_Nom = (TH1*) multiJetHistoRebinned->Clone( "Multijet_Nom");
	cout << "integral for MJ var: " << varNames[var] << " is: " << m_MJBkg_vars[var]->Integral()<<endl;
 
cout << "Multijets read. " << endl;
}
//delete mjFile;
}

void ChannelHistos::makeBackgroundVarCombination () {

cout << "Combining background vars... " << endl;
this->readMJBackgroundVars();
this->readMCBackgroundVars();


TH1* blank = (TH1*) m_backgrounds_vars[0][0]->Clone();
blank->Reset();

int nBGs = m_bg_filenames.size();
int nBgSumVarHistos = nBGs + 3; // total number of elements in the combined background vector

cout << "number of backgrounds: " << nBGs << endl;
for (int bg = 0; bg < nBgSumVarHistos; bg ++) {
m_backgroundVars_Up.push_back((TH1*) blank->Clone());
m_backgroundVars_Down.push_back((TH1*) blank->Clone());

}

for (int bg = 0; bg < nBGs; bg ++) {

m_backgroundVars_Up[0]->Add(m_backgrounds_vars[0][bg]);  //nominal vars added, bgSumVars variation number 0
m_backgroundVars_Up[1]->Add(m_backgrounds_vars[0][bg]);  //nominal vars added, will be used for MJ variation
m_backgroundVars_Up[2]->Add(m_backgrounds_vars[3][bg]); // All Up Lumi vars added

m_backgroundVars_Down[0]->Add(m_backgrounds_vars[0][bg]);  //nominal vars added, bgSumVars variation number 0
m_backgroundVars_Down[1]->Add(m_backgrounds_vars[0][bg]);  //nominal vars added, will be used for MJ variation
m_backgroundVars_Down[2]->Add(m_backgrounds_vars[4][bg]); // All Down Lumi vars added

}
cout << "Lumi up integral: " << m_backgroundVars_Up[2]->Integral() << endl;
cout << "Lumi down integral: " << m_backgroundVars_Down[2]->Integral() << endl;




m_backgroundVars_Up[0]->SetName("SumBG_Nominal");
m_backgroundVars_Up[1]->SetName("SumBG_Multijet_up");
m_backgroundVars_Up[2]->SetName("SumBG_Lumi_up");

m_backgroundVars_Down[0]->SetName("SumBG_Nominal");
m_backgroundVars_Down[1]->SetName("SumBG_Multijet_down");
m_backgroundVars_Down[2]->SetName("SumBG_Lumi_down");


for (int bg = 0; bg < nBgSumVarHistos; bg++ ) {
  if (bg == 1) {
  m_backgroundVars_Up[1]->Add(m_MJBkg_vars[1]);  // Up MJ variation is added here
  m_backgroundVars_Down[1]->Add(m_MJBkg_vars[2]);  // Down MJ variation is added here
  }
  else {
  m_backgroundVars_Up[bg]->Add(m_MJBkg_vars[0]);  // adding MJ nominal
  m_backgroundVars_Down[bg]->Add(m_MJBkg_vars[0]);  // adding MJ nominal
  }
}



//adding BG samples one by one from the list of bgSumVars vars;
for (int bg = 3; bg < nBgSumVarHistos; bg++ ) { //the first two variations are already filled
 //  cout << "subtracting BG sample: " <<  bg-2 << "; sample file: " << m_bg_filenames[bg-2]<< endl;
    for (int mcIndex = 0; mcIndex < nBGs; mcIndex++ ) {
        if (bg -3 == mcIndex) { 
        m_backgroundVars_Up[bg]->Add(m_backgrounds_vars[1][mcIndex]); // Up XSec variation added from bgSumVars variation of corresponding number
	    m_backgroundVars_Up[bg]->SetName(m_backgrounds_vars[1][mcIndex]->GetName());
	    m_backgroundVars_Down[bg]->Add(m_backgrounds_vars[2][mcIndex]); // Down XSec variation added from bgSumVars variation of corresponding number
	   	m_backgroundVars_Down[bg]->SetName(m_backgrounds_vars[2][mcIndex]->GetName());

	//    cout << "using XSec variation of BG for bgSumVars variation number: " << bg << endl; 
        }
        else {
        m_backgroundVars_Up[bg]->Add(m_backgrounds_vars[0][mcIndex]); // Nominal variation added from bgSumVars variation 
        m_backgroundVars_Down[bg]->Add(m_backgrounds_vars[0][mcIndex]); // Nominal variation added from bgSumVars variation 

        }
    }
}


for (int bg = 0; bg < nBgSumVarHistos; bg++ ) {
cout << "m_backgroundVar: " << bg << endl;
cout << "Up histo name: " << m_backgroundVars_Up[bg]->GetName() << " integral: " << m_backgroundVars_Up[bg]->Integral() << endl;
cout << "Down histo name: " << m_backgroundVars_Down[bg]->GetName() << " integral: " << m_backgroundVars_Down[bg]->Integral() << endl;

}
cout << "Making combination done" << endl;

}

void ChannelHistos::getLeptonCalibSystVars(){

bool ifElectrons = 1;
if (channel == "plusmunu" || channel == "minusmunu") ifElectrons = 0;

string DirID = Form("W%sSelection", channel.c_str()) ;
int nReponseBins = 24;
string upOrDownVar;
vector<string> calibSystTypes;
calibSystTypes.push_back("varc");
calibSystTypes.push_back("varscale");

string recoilDirPath =  Form("pTWanalysis_ptw%s_MC_%iTeV/ElCalibVar/",  channel.c_str(), sqrts);
if (!ifElectrons) {
  recoilDirPath =  Form("pTWanalysis_ptw%s_MC_%iTeV/MuCalibVar/",  channel.c_str(), sqrts);
  calibSystTypes.clear();
  calibSystTypes.push_back("MUON_ID__");
  calibSystTypes.push_back("MUON_MS__");
  calibSystTypes.push_back("MUON_SCALE__");
  nReponseBins = 1;
}

std::vector<TH1*> vector_to_return;
std::vector<TH1*> lCalib_Syst_Up;
std::vector<TH1*> lCalib_Syst_Down;

TFile* curFile;
TH1* curHist;

for (int uOd = 0; uOd < 2; uOd++ ) {
if (uOd) upOrDownVar = "Up";
else upOrDownVar = "Down";
vector_to_return.clear();
for (int statType = 0; statType < calibSystTypes.size(); statType++ ) {
  for (int stvar = 0; stvar < nReponseBins; stvar++) {

    if (ifElectrons) {
      curFile = new TFile( Form("%s/%s_%s%sbin%i.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) );    
      cout << "Electrons, sysvar filename:"<<Form("%s/%s_%s_%sbin%i.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1)<< endl;
    }
    else {
      if (uOd) upOrDownVar = "up";
      else upOrDownVar = "down";
      curFile = new TFile( Form("%s/%s_var%s%i%s.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), stvar+1,upOrDownVar.c_str() ) );    
      cout << "Muons, sysvar filename:"<<Form("%s/%svar%s%i%s.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), stvar+1,upOrDownVar.c_str())<< endl;

      }


    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), histoName.c_str()));
    cout << "Integral:" << curHist->Integral() << endl;
   // if (!curHist) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;

    curHist->SetDirectory(0);
    curHist->SetName(Form("%svar%s%i%s.root", mcFileName.c_str(), calibSystTypes[statType].c_str(), stvar+1,upOrDownVar.c_str()));

//    curHist->SetName( Form("%s/%s_%s_%sbin%i.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) );
//    cout << "histname: " << curHist->GetName() << endl;

    vector_to_return.push_back(curHist);
    curFile->~TFile();
  }
}

cout << "vector_to_return size: " << vector_to_return.size() << endl;
if (uOd) for (int i = 0; i < vector_to_return.size(); i++ ) lCalib_Syst_Up.push_back(vector_to_return[i]);
else for (int i = 0; i < vector_to_return.size(); i++ ) lCalib_Syst_Down.push_back(vector_to_return[i]);
}



  cout << "lepton calib vars up size: " << lCalib_Syst_Up.size() << endl;
  cout << "lepton calib vars down size: " << lCalib_Syst_Down.size() << endl;

std::vector<TH1*> calibSystVars_average;
TH2D* leptonCalib_systCov;

for(unsigned int i=0; i<lCalib_Syst_Up.size(); i++) {    

  lCalib_Syst_Up[i]->Add((TH1*) m_MCSignal,-1); 

  lCalib_Syst_Down[i]->Add((TH1*) m_MCSignal,-1); 
  if (i == 3 and channel == "minusenu") calibSystVars_average.push_back(lCalib_Syst_Down[i]);
  else calibSystVars_average.push_back(getAverageVar(lCalib_Syst_Up[i], lCalib_Syst_Down[i]));
}

for(unsigned int i=0; i<calibSystVars_average.size(); i++)  cout << "average Calib var no. " << i << " integral: " << calibSystVars_average[i]->Integral() << endl;

m_err_CalibAverage = GetQuadSum ((TH1D*)m_MCSignal, calibSystVars_average, 1, 0); 
m_err_CalibAverage->SetName("Calibration_systError");
leptonCalib_systCov = getSystCovariance((TH1D*) m_err_CalibAverage);
leptonCalib_systCov->SetName("LeptonCalibCovariance");
this->covMatrices.push_back(leptonCalib_systCov);

cout << " Lepton calib error integral: " << m_err_CalibAverage->Integral() << endl;

m_err_vector.push_back(m_err_CalibAverage);



}

void ChannelHistos::getScaleFactorSystVars() {


bool ifElectrons = 1;

if (channel == "plusmunu" || channel == "minusmunu") ifElectrons = 0;

 string DirIDName = Form("W%sSelection_WeightVariations", channel.c_str()) ;

  string H1IDname   = Form ("%s_ElIDSys", histoName.c_str()) ;
  string H1Isoname   = Form ("%s_ElIsoSys", histoName.c_str()) ;
  string H1Reconame   = Form ("%s_ElRecoSys", histoName.c_str()) ;
  string H1Trigname   = Form ("%s_ElTrigSys", histoName.c_str()) ;
  string dirPrefix = "Elec";
  
  if (!ifElectrons) {
   H1IDname   = Form ("%s_MuIDSys", histoName.c_str()) ;
   H1Isoname   = Form ("%s_MuIsoSys", histoName.c_str()) ;
   H1Reconame   = Form ("%s_MuRecoSys", histoName.c_str()) ;
   H1Trigname   = Form ("%s_MuTrigSys", histoName.c_str()) ;
   dirPrefix = "Muon";
  }

  vector<TH1*> vector_to_return;

  cout << "input file: " << Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_iso/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) << endl;
  TFile* fiso = TFile::Open( Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_iso/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> isosf_down = getSysVariations(fiso, DirIDName, H1Isoname, "down");
  vector<TH1*> isosf_up = getSysVariations(fiso, DirIDName, H1Isoname, "up");
  cout << "isosf_down size: " << isosf_down.size() << endl;

  for (int var = 0; var < isosf_up.size(); var++) m_SFVars_Up.push_back((TH1*) isosf_up[var]->Clone(Form("IsoSF_Up_%i",var)));
  for (int var = 0; var < isosf_down.size(); var++) m_SFVars_Down.push_back((TH1*) isosf_down[var]->Clone(Form("IsoSF_Down_%i",var)));

  TFile* freco = TFile::Open( Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_reco/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> recosf_down = getSysVariations(freco, DirIDName, H1Reconame, "up");
  vector<TH1*> recosf_up = getSysVariations(freco, DirIDName, H1Reconame, "down");

  cout << "recosf_down size: " << recosf_down.size() << endl;


  for (int var = 0; var < recosf_up.size(); var++) m_SFVars_Up.push_back((TH1*) recosf_up[var]->Clone(Form("RecoSF_Up_%i",var)));
  for (int var = 0; var < recosf_down.size(); var++) m_SFVars_Down.push_back((TH1*) recosf_down[var]->Clone(Form("RecoSF_Down_%i",var)));


  TFile* ftrig = TFile::Open( Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_trig/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> trigsf_down = getSysVariations(ftrig, DirIDName, H1Trigname, "down");
  vector<TH1*> trigsf_up = getSysVariations(ftrig, DirIDName, H1Trigname, "up");

  cout << "trigsf_down size: " << trigsf_down.size() << endl;

  for (int var = 0; var < trigsf_up.size(); var++) m_SFVars_Up.push_back((TH1*) trigsf_up[var]->Clone(Form("TrigSF_Up_%i",var)));
  for (int var = 0; var < trigsf_down.size(); var++) m_SFVars_Down.push_back((TH1*) trigsf_down[var]->Clone(Form("TrigSF_Down_%i",var)));


 if (ifElectrons) {
  TFile* fid = TFile::Open( Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_id/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts, dirPrefix.c_str(), mcFileName.c_str()) );
  TH1D* hnomid = (TH1D*) fid->Get(Form("W%sSelection/%s", channel.c_str(), histoName.c_str()));  
  vector<TH1*> idsf_down = getSysVariations(fid, DirIDName, H1IDname, "down");
  vector<TH1*> idsf_up = getSysVariations(fid, DirIDName, H1IDname, "up");
  cout << "idsf_down size: " << idsf_down.size() << endl;

  for (int var = 0; var < idsf_up.size(); var++) m_SFVars_Up.push_back((TH1*) idsf_up[var]->Clone(Form("IdSF_Up_%i",var)));
  for (int var = 0; var < idsf_down.size(); var++) m_SFVars_Down.push_back((TH1*) idsf_down[var]->Clone(Form("IdSF_Down_%i",var)));
	
  //delete fid;

 }
else {
  TFile* fid = TFile::Open( Form("%s/pTWanalysis_ptw%s_MC_%iTeV/%sSF_ttva/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts, dirPrefix.c_str(), mcFileName.c_str()) );
  TH1D* hnomid = (TH1D*) fid->Get(Form("W%sSelection/%s", channel.c_str(), histoName.c_str()));  
  vector<TH1*> idsf_down = getSysVariations(fid, DirIDName, H1IDname, "down");
  vector<TH1*> idsf_up = getSysVariations(fid, DirIDName, H1IDname, "up");
  cout << "idsf_down size: " << idsf_down.size() << endl;

  for (int var = 0; var < idsf_up.size(); var++) m_SFVars_Up.push_back((TH1*) idsf_up[var]->Clone(Form("IdSF_Up_%i",var)));
  for (int var = 0; var < idsf_down.size(); var++) m_SFVars_Down.push_back((TH1*) idsf_down[var]->Clone(Form("IdSF_Down_%i",var)));
  
  //delete fid;

 }

  cout << "SF vars up size: " << m_SFVars_Up.size() << endl;
  cout << "SF vars down size: " << m_SFVars_Down.size() << endl;

//  delete fiso;
//  delete freco;  


  std::vector<TH1*> sfSystVars_average;

  TH2D* sf_systCov;

for(unsigned int i=0; i<m_SFVars_Up.size(); i++) {    

  sfSystVars_average.push_back( getAverageVar(m_SFVars_Up[i], m_SFVars_Down[i]));
}

//for(unsigned int i=0; i<sfSystVars_average.size(); i++)  cout << "average SF var no. " << i << " integral: " << sfSystVars_average[i]->Integral() << endl;

m_err_SFAverage = GetQuadSum ((TH1D*)m_MCSignal, sfSystVars_average, 1, 0); 
m_err_SFAverage->SetName("SF_systError");
sf_systCov = getSystCovariance((TH1D*) m_err_SFAverage);
sf_systCov->SetName("SF_Covariance");
this->covMatrices.push_back(sf_systCov);

cout << " SFactors error integral: " << m_err_SFAverage->Integral() << endl;

m_err_vector.push_back(m_err_SFAverage);

}



void ChannelHistos::readMCBackgroundVars () {
	cout << "Reading all the background variations from files... "  << endl;

	string bkGroundFilesPath =  Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Normalization/",this->pathToSampleDir.c_str(), this->channel.c_str(), this->sqrts);
	string varDirName = Form("W%sSelection_NormVariations", this->channel.c_str()); //folder within root file

	int const nBGvars = 5;

	string varNames[nBGvars]  = {"Nom", "Xsec_up","Xsec_down","Lumi_up", "Lumi_down"};

	TFile* curFile;
	TH1* curHist;
	//loading all the vars
	for (int bg = 0; bg < m_bg_filenames.size(); bg++ ) {
		cout << "considering file: " << m_bg_filenames[bg] << endl;
		curFile = new TFile ((bkGroundFilesPath + m_bg_filenames[bg]).c_str());
	    for ( int var = 0; var < nBGvars; var++) {
	    	cout<< "looking for histo: " << Form("%s/%s_%s",varDirName.c_str(),this->histoName.c_str(),varNames[var].c_str()) << endl;
	    curHist =  getSysVariations(curFile, varDirName.c_str(), histoName.c_str(), varNames[var].c_str())[0]; 
      cout << "integral for curhist: " << curHist->Integral() << endl;

	    m_backgrounds_vars[var].push_back((TH1*) curHist->Clone(Form("SumBG_%s_%s",(getShortName(m_bg_filenames[bg])).c_str(), varNames[var].c_str())));
	    if (var == 0) m_backgrounds_nominal.push_back((TH1*) curHist->Clone(Form("SumBG_%s",(getShortName(m_bg_filenames[bg])).c_str())));
	   // if (!WpT_Reco_BG_Var[bg][var]) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;
	    m_backgrounds_vars[var][bg]->SetDirectory(0);
      cout << "integral for bg: " << bg << " var: " << varNames[var] << " is: " << m_backgrounds_vars[var][bg]->Integral()<<endl;
	    cout << "histo name: " << m_backgrounds_vars[var][bg]->GetName()<<endl;

	    }
      curFile->~TFile();

	} 

	cout << "Background variations read. " << endl;

}

TH1* ChannelHistos::getAverageVar(TH1* upVar, TH1* downVar) {

TH1* averageVar;


  if (upVar->GetNbinsX() != downVar->GetNbinsX()) {
    cout << "Up and Down histos" << " have different number of bins! Skipping." << endl;
    return averageVar;
  }
  averageVar = (TH1D*) upVar->Clone();
  averageVar->Reset();
  cout << "name: " << averageVar->GetName() << endl;
        cout << "Up integral: " << upVar->Integral() << " down: " << downVar->Integral() << " difference: " << upVar->Integral() - downVar->Integral() << endl;
        //cout << "name: " << upVar->GetName ()<< endl;

  for (int bin = 0; bin <= upVar->GetNbinsX(); bin ++  ){
  //      cout << "bin: " << bin << " Up: " << upVar->GetBinContent(bin) << " down: " << downVar->GetBinContent(bin) << " difference: " << upVar->GetBinContent(bin) - downVar->GetBinContent(bin) << endl;

        averageVar->SetBinContent(bin, (upVar->GetBinContent(bin) - downVar->GetBinContent(bin))/2 );
     // averageVar->SetBinContent(bin,(upVar->GetBinContent(bin) - downVar->GetBinContent(bin))/(2*nomVar->GetBinContent(bin)) );

  }

return averageVar;
}


TH1D* ChannelHistos::GetQuadSum( TH1D* Nom_hist, vector<TH1*> Var_hist, bool doabs=false, bool dopercent=true){

  int size_var = Var_hist.size();
  int size_bin = Nom_hist->GetNbinsX();
  TH1* curhist;
  TH1* nomClone;

  TH1D* hist_diff = (TH1D*) Nom_hist->Clone("hist_diff");
  hist_diff->Reset();
  if (size_var == 0) {
    return hist_diff;
  }
  for (int i=1; i<=size_bin;i++) {
    double err = 0.;
    for (unsigned int n=0; n <size_var; n++) {


      if(!doabs){
        if(Nom_hist->GetBinContent(i)!=0)
          {err += Var_hist[n]->GetBinContent(i)/Nom_hist->GetBinContent(i)*Var_hist[n]->GetBinContent(i)/Nom_hist->GetBinContent(i);           }}
      else {
          nomClone = (TH1*) Nom_hist->Clone();
          curhist = (TH1*) Var_hist[n]->Clone();
        if (doNorm) {
          curhist->Add(nomClone,1);
         // cout << "Before scaling, var: " << curhist->Integral() << " Nom: "<< nomClone->Integral() << endl;
          curhist->Scale(m_Data->Integral()/curhist->Integral());
          nomClone->Scale(m_Data->Integral()/nomClone->Integral());
          curhist->Add(nomClone,-1);
          //cout << "After scaling, var: " << curhist->Integral() << " Nom: "<< nomClone->Integral() << endl;

        }
        
          err += curhist->GetBinContent(i)*curhist->GetBinContent(i);
      
      }


    }
    err = sqrt(err);
    if(dopercent) err *= 100;
    hist_diff->SetBinContent(i, err);
    hist_diff->SetBinError(i,0.);
  }
  return hist_diff;
}


void ChannelHistos::computeBackgroundSysError(){
cout << "huy " << endl;
this->makeBackgroundVarCombination();
cout << "zero " << endl;

vector<TH1*> bkgVarsDeltasUp;
vector<TH1*> bkgVarsDeltasDown;
vector<TH1*> bkgVarsAverage;

TH1D* bkgSumNom = (TH1D*) m_MCSignal->Clone();
bkgSumNom->Add(m_MCBackground_Nom);
for(unsigned int i=0; i<m_backgroundVars_Up.size(); i++) {    
  bkgVarsDeltasUp.push_back( (TH1*) m_backgroundVars_Up[i]->Clone()); 
  bkgVarsDeltasUp[i]->Add((TH1*) bkgSumNom); 

  bkgVarsDeltasDown.push_back((TH1*) m_backgroundVars_Down[i]->Clone()); 
  bkgVarsDeltasDown[i]->Add((TH1*) bkgSumNom); 

  bkgVarsAverage.push_back( getAverageVar(bkgVarsDeltasUp[i], bkgVarsDeltasDown[i]) );

}

//TH1* err_BackgroundDown = GetQuadSum (bkgSumNom, bkgVarsDeltasDown, 1, 0); 
//TH1* err_BackgroundUp = GetQuadSum (bkgSumNom, bkgVarsDeltasUp, 1, 0); 
TH1* err_BackgroundAverage = GetQuadSum (bkgSumNom, bkgVarsAverage, 1, 0); 
err_BackgroundAverage->SetName("Background_systError");
TH2D* backGround_systCov = getSystCovariance((TH1D*) err_BackgroundAverage);
backGround_systCov->SetName("BG_Covariance");
covMatrices.push_back(backGround_systCov);
//for (int bin = 0; bin <= err_BackgroundAverage->GetNbinsX(); bin ++  ) cout << " background error, bin: " << bin << " value: " <<  err_BackgroundAverage->GetBinContent(bin) <<endl;
  cout << " background error integral: " << err_BackgroundAverage->Integral() << endl;


m_err_vector.push_back(err_BackgroundAverage);



}


void ChannelHistos::readMCBackgroundsNom () {
cout << "Reading nominal backgrounds from files... "  << endl;

string bkGroundFilesPath =  Form("%s/pTWanalysis_ptw%s_MC_%iTeV/Nominal/",this->pathToSampleDir.c_str(), this->channel.c_str(), this->sqrts);
string varDirName = Form("W%sSelection/", channel.c_str()); //folder within root file
string bgHistName = this->histoName;

vector <TH1*> WpT_Reco_BG;
vector <TFile*> bkGroundFile;
TFile* multiJetFile;
string mjDirname = "hist";
//string bgNomHistName = Form("%s_Nom", bgHistName.c_str()); //histo name
string bgNomHistName = bgHistName; //histo name

string mjHistName = getMJHistoName(bgHistName);
cout << "bgHistName: " << bgHistName <<  " mjHistName: " << mjHistName << endl;

TH1D* multiJetHisto;
TH1D* multiJetHistoRebinned ;


//loading all the backgrounds
for (int bg = 0; bg < m_bg_filenames.size(); bg++ ) {
  bkGroundFile.push_back(new TFile ((bkGroundFilesPath + m_bg_filenames[bg]).c_str()));
  WpT_Reco_BG.push_back((TH1D*) bkGroundFile[bg]->Get(Form("%s/%s",varDirName.c_str(), bgNomHistName.c_str())));  
  cout << "bg: " << bg << " mean: " <<   WpT_Reco_BG[bg]->GetMean() << " integral: " << WpT_Reco_BG[bg]->Integral() << endl;
 
}

TH1D* summedBGs = (TH1D*) WpT_Reco_BG[0]->Clone();
summedBGs->SetDirectory(0);
WpT_Reco_BG[0]->SetDirectory(0);

m_backgrounds_nominal.push_back((TH1D*) WpT_Reco_BG[0]->Clone());

for (int bg = 1; bg < WpT_Reco_BG.size(); bg++ ) {
m_backgrounds_nominal.push_back((TH1D*) WpT_Reco_BG[bg]->Clone());
summedBGs->Add(WpT_Reco_BG[bg]); 
}

multiJetFile = new TFile(multiJetFileName.c_str());

if (!no_multijets) {
	multiJetHisto = (TH1D*) multiJetFile->Get(Form("%s/%s", mjDirname.c_str(), mjHistName.c_str()));
	multiJetHisto->SetDirectory(0);

  cout << "Multijet integral: " <<  multiJetHisto->Integral() << endl;

  if (histoName == "SET_cut7" || histoName == "SETUE_cut7" )  multiJetHisto = scaleXaxis( (TH1D*)  multiJetHisto);


int nOldMJbins = multiJetHisto->GetNbinsX();
multiJetHistoRebinned = (TH1D*) WpT_Reco_BG[0]->Clone();
multiJetHistoRebinned->SetDirectory(0);

multiJetHistoRebinned->Reset();
double curBinCenter = 0;
int rebinnedBinNumber = 0;

  for (int bin = 0; bin <= nOldMJbins; bin ++ ) {
    curBinCenter = multiJetHisto->GetBinCenter(bin);
    rebinnedBinNumber = multiJetHistoRebinned->FindBin(curBinCenter);
    multiJetHistoRebinned->SetBinContent(rebinnedBinNumber, multiJetHistoRebinned->GetBinContent(rebinnedBinNumber) +  multiJetHisto->GetBinContent(bin));
  }
    cout << "Multijet rebinned integral: " <<  multiJetHistoRebinned->Integral() << endl;


  summedBGs->Add(multiJetHistoRebinned);  // adding MJ nominal
m_MJBackground_Nom = (TH1*) multiJetHistoRebinned->Clone();
}
m_MCBackground_Nom = (TH1D* ) summedBGs->Clone();
m_MC_withBG->Add(summedBGs);

//m_backgrounds_nominal.push_back((TH1D*) multiJetHisto->Clone());
for (int bg = 0; bg < m_backgrounds_nominal.size(); bg++ )  m_backgrounds_nominal[bg]->SetDirectory(0);

for (int bg = 0; bg < bkGroundFile.size(); bg++ )  delete bkGroundFile[bg];

//delete multiJetFile;
cout << "Nominal backgrounds read. " << endl;


}



string ChannelHistos::getPathToSampleDir (string channel, int sqrts){

    string input_file = "RooUnfold/outputPaths.txt";
    string path;
    string channel_TeV;
    ifstream in;
    std::string rawString;

    in.open(input_file);
    if (!in) {
        std::cerr << "Unable to open file " << input_file << endl;
        exit(0);
    }

    string lookfor = Form("%s_%iTeV", channel.c_str(), sqrts);

  while(!in.eof()){
  std::getline(in, rawString);
  if(rawString.size()==0)
  continue;  
  std::stringstream line(rawString);
  line >> channel_TeV;
  if (!channel_TeV.compare(lookfor) ) {
  cout << "channel_TeV: " << channel_TeV << endl;
  line >> path;
  break;
  }
  else continue;
  }
  cout << "Path to sample: " << path << endl;

  return path;
}



void ChannelHistos::computeTotalError() {
	TH1D* MC_Nom = (TH1D*) this->m_MCSignal->Clone();
	MC_Nom->Add(this->m_MCBackground_Nom);
  TH1D* stat_Err_MC = (TH1D*) m_MCSignal->Clone();
  stat_Err_MC->Reset();

  cout << "There are " << m_err_vector.size() << " systematic components" << endl;
  for (int syst = 0; syst < m_err_vector.size(); syst++) cout << "Systematic number: " << syst << " name: " << m_err_vector[syst]->GetName()<<" Integral: "<< m_err_vector[syst]->Integral() << endl;


  for (int bin = 1; bin < MC_Nom->GetNbinsX(); bin++) {
    stat_Err_MC->SetBinContent(bin, MC_Nom->GetBinError(bin));
  } 
  stat_Err_MC->SetName("Statistical_error");
  cout << "setting stat error" << endl;

  m_total_syst_error = GetQuadSum(MC_Nom, m_err_vector, 0, 0);
  
  m_err_vector.push_back(stat_Err_MC);

  cout << "Stat error integral: "<< stat_Err_MC->Integral() << endl;

	m_total_error = GetQuadSum(MC_Nom, m_err_vector, 0, 0);
  TH2D* covMatrix_MC = getStatCovariance((TH1D*) MC_Nom);
  covMatrix_MC->SetName("MC_StatCovariance");
  TH2D* covMatrix_Data = getStatCovariance((TH1D*) m_Data);
  covMatrix_Data->SetName("Data_StatCovariance");

  cout <<" getting total syst error" << endl;

  covMatrices.push_back(covMatrix_MC);
  covMatrices.push_back(covMatrix_Data);
 


  m_chi2= getChi2((TH1D*) m_Data, MC_Nom, getTotCovariance(covMatrices));

  cout << "Chi2 is: " << m_chi2 << endl;


  for (int bin = 0; bin <= m_total_error->GetNbinsX(); bin ++  ) cout << " total error, bin: " << bin << " value: " <<  m_total_error->GetBinContent(bin) <<endl;
  cout << " total error integral: " << m_total_error->Integral();


}


void ChannelHistos::makePlot(bool logScale, bool normalise, TString prodpath) {


  THStack * stack = this->makeBackgorundStack();
  TString name = this->histoName;
  TH1D* hstack = (TH1D* ) (this->m_MCSignal)->Clone();
  hstack->Add(this->m_MCBackground_Nom);
  //hstack->Add(this->m_MJBackground_Nom);



  TH1D* error = (TH1D* ) (this->m_MCSignal)->Clone();
  error->Reset();
  TH1D* data = (TH1D*) (this->m_Data)->Clone();
  error = (TH1D*) m_total_error->Clone();
  TH1D* error_syst = (TH1D*) m_total_syst_error->Clone();

  cout << " total error integral: " << m_total_error->Integral();
  cout << " total syst error integral: " << m_total_syst_error->Integral() << endl;

 //   error->Scale(1);

  //error->Divide(hstack);

  if (normalise) {
    hstack->Scale(data->Integral()/hstack->Integral());
  }

  TCanvas * c = new TCanvas(name,name, 850, 650); 
  c->cd();


  TString dataLegend;
  TString signalLegend;
  TString luminosity;
  if (sqrts == 13) {
    dataLegend = "Data17+Data18, low #mu";
    luminosity = "#sqrt{s} = 13TeV, 339.8 pb^{-1}";
  }
  else {
    dataLegend = "Data17, low #mu";
    luminosity = "#sqrt{s} = 5.02TeV, 258.4 pb^{-1}";

  }


  if (channel.find("minus") != std::string::npos) {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{-} #rightarrow e^{-} #nu";
    else signalLegend = "W^{-} #rightarrow #mu^{-} #nu"; 
  }
  else {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{+} #rightarrow e^{+} #nu";
    else signalLegend = "W^{+} #rightarrow #mu^{+} #nu";
  }


  double xmin = 0;
  double xmax = 100000;
  double ymin = 0;
  double ymax = 1.3*data->GetMaximum();
  if (logScale) ymax = 4E6;

  double textShift = 5000;

  double fraction = 0.18;
  TPad* p1 = new TPad("pad1","pad1", 0.0, 2*fraction, 1.0, 1.0);
  TPad* p2 = new TPad("pad2","pad2", 0.0, 0.0, 1.0, 2*fraction);
  p1->Draw("9");
  p2->Draw("9");

  p1->SetTopMargin(0.05); p1->SetBottomMargin(0.02); p1->SetLeftMargin(0.15);
  p2->SetTopMargin(0.00); p2->SetBottomMargin(0.28); p2->SetLeftMargin(0.15);
  p1->cd();

 TString xTitle;
  if (name.Contains("elPt")) xTitle = "Electron p_{T} [MeV]";
  if (name.Contains("elEta")) xTitle = "Electron #eta";
  if (name.Contains("muPt")) xTitle = "Muon p_{T} [MeV]";
  if (name.Contains("muEta")) xTitle = "Muon #eta";
  if (name.Contains("met")) xTitle = "E_{T}^{miss} [MeV]";
  if (name.Contains("mT")) xTitle = "m_{T} [MeV]";
  if (name.Contains("recopT")) xTitle = "p_{T}^{W} [MeV]";
  if (name == "SET_cut7") xTitle = "#scale[0.8]{#sum} E_{T} [MeV]";
  if (name == "SETUE_cut7") xTitle = "#scale[0.8]{#sum} E_{T} - u_{T} [MeV]";
  if (name == "WpT_Reco_cut7") xTitle = "u_{T} [GeV]";

  if (name.Contains("Pt")) xmin = 20000;
  if (name.Contains("Eta")) {xmin = -2.5; xmax = 2.5; ymax = 4E7; textShift = 0.5;}

  if (name.Contains("met")) xmin = 20000;
  if (name.Contains("mT")) {xmin = 50000; xmax = 120000;}
  if (name.Contains("SET")) {xmin = 0; xmax = 500000;}
  if (name.Contains("SETUE")) {xmin = 0; xmax = 500000;}

  if(name == "WpT_Reco_cut7") {xmax = 100; textShift = 5;}



//  if (name.Contains("Pt")) data->GetYaxis()->SetRangeUser(70, 4E6);



  data->GetXaxis()->SetRangeUser(xmin, xmax);
  data->GetYaxis()->SetRangeUser(1, ymax);

  data->GetYaxis()->SetTitle("Events");
  data->GetYaxis()->SetTitleSize(0.065);
  data->GetYaxis()->SetTitleOffset(0.95);
  data->GetXaxis()->SetTitle(xTitle);
  data->GetXaxis()->SetLabelOffset(2);

  data->Draw("pe");
  stack->Draw("histsame");



  if (logScale) p1->SetLogy();

  data->Draw("sameaxis");

  TH1D * auxWen = new TH1D("auxWen","auxWen",100,0,100);
  TH1D * auxWtn = new TH1D("auxWtn","auxWtn",100,0,100);
  TH1D * auxZll = new TH1D("auxZll","auxZll",100,0,100);
  TH1D * auxDib = new TH1D("auxDib","auxDib",100,0,100);
  TH1D * auxTop = new TH1D("auxTop","auxTop",100,0,100);
  TH1D * auxMJB = new TH1D("auxMJB","auxMJB",100,0,100);
  TH1D * chi = new TH1D("chi2","chi2",100,0,100);

  auxWen->SetFillColor(0);
  auxWtn->SetFillColor(kRed);
  auxZll->SetFillColor(kGreen+3);
  auxDib->SetFillColor(kBlue);
  auxTop->SetFillColor(kOrange);
  auxMJB->SetFillColor(kViolet+4);
  chi->SetFillColor(0);
  chi->SetLineColor(0);
  chi->SetMarkerColor(0);

  TLegend * leg = new TLegend(0.60, 0.55, 0.85, 0.90);
  if (name.Contains("Eta")) leg = new TLegend(0.60, 0.58, 0.85, 0.91);

  leg->SetTextFont(42);
  leg->SetTextSize(0.05);
  leg->AddEntry(data, dataLegend,"LP");
  leg->AddEntry(auxWen, signalLegend,"F");
  leg->AddEntry(auxTop, "Top","F");
  leg->AddEntry(auxMJB, "Multijet","F");
  leg->AddEntry(auxWtn, "W^{#pm} #rightarrow l^{#pm} #nu, BG","F");
  leg->AddEntry(auxZll, "Z #rightarrow l^{+} l^{-}","F");
  leg->AddEntry(auxDib, "Diboson","F");
  leg->AddEntry(chi, Form("#chi^{2}/dof = %.2f/%i", m_chi2, ndfs));

  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);
  leg->Draw("same");


  TLatex ATLAS ;
  ATLAS.SetTextColor(1) ;
  ATLAS.SetTextSize(0.07) ;
   TLatex chan;
  chan.SetTextColor(1) ;
  chan.SetTextSize(0.06) ;
   TLatex sq ;
  sq.SetTextColor(1) ;
  sq.SetTextSize(0.06) ;

  TLatex chi2 ;
  chi2.SetTextColor(1) ;
  chi2.SetTextSize(0.06) ;

  bool putptbin;
  TString binname;
  TLatex pTbin ;
  pTbin.SetTextColor(1) ;
  pTbin.SetTextSize(0.06) ;
  if (name.Contains("SETUE_uT")) putptbin = true;
  if (name == "SETUE_uT1_cut7") binname = "pT = [0..8] GeV";
  if (name == "SETUE_uT2_cut7") binname = "pT = [8..16] GeV";
  if (name == "SETUE_uT3_cut7") binname = "pT = [16..24] GeV";
  if (name == "SETUE_uT4_cut7") binname = "pT = [24..32] GeV";
  if (name == "SETUE_uT5_cut7") binname = "pT = [32..48] GeV";
  if (name == "SETUE_uT6_cut7") binname = "pT = [48..60] GeV";


  if (logScale){
  ATLAS.DrawLatex(xmin+textShift, ymax/4, "ATLAS Internal");
  chan.DrawLatex(xmin+textShift, ymax/12, signalLegend);
  sq.DrawLatex(xmin+textShift, ymax/45, luminosity);
  if (name.Contains("SETUE") || name.Contains("SET")) textShift = 3*textShift;
  //if (m_chi2) chi2.DrawLatex(xmax - 11*textShift, ymax/550, Form("#chi^{2} = %.2f", m_chi2));
  if (putptbin) pTbin.DrawLatex(xmax - 11*textShift, ymax/1300, binname);
  }

  else {
  
  ATLAS.DrawLatex(xmin+textShift, ymax*0.9, "ATLAS Internal");
  chan.DrawLatex(xmin+textShift, ymax*0.8, signalLegend);
  sq.DrawLatex(xmin+textShift, ymax/4, luminosity);
  if (name.Contains("SETUE") || name.Contains("SET")) textShift = 3*textShift;
//  if (m_chi2) chi2.DrawLatex(xmax - 11*textShift, ymax/550, Form("#chi^{2} = %.2f", m_chi2));
  if (putptbin) pTbin.DrawLatex(xmax - 11*textShift, ymax/1300, binname);

  }
 


  p2->cd();
  TH1D * h_ratio = (TH1D*) data->Clone();
  //h_ratio->Divide(hstack);
  
  for (int i = 0; i < h_ratio->GetNbinsX(); ++i){
    error->SetBinError(i, error->GetBinContent(i));
    error->SetBinContent(i, 1);
    error_syst->SetBinError(i, error_syst->GetBinContent(i));
    error_syst->SetBinContent(i, 1);
    double rat = 0.0; double r1 = 0.0; double r2 = 0.0;
    if (data->GetBinContent(i+1) != 0){
      r1 = data->GetBinError(i+1)/data->GetBinContent(i+1);
    }

    if (hstack->GetBinContent(i+1) != 0){
      r2 = hstack->GetBinError(i+1)/hstack->GetBinContent(i+1);
      rat = data->GetBinContent(i+1)/hstack->GetBinContent(i+1);

    }

    double err = rat*sqrt(pow(r1,2)+pow(r2,2));

//    cout << rat << endl;

    h_ratio->SetBinContent(i+1, rat);
    h_ratio->SetBinError(i+1, err);
  }
  
  h_ratio->GetXaxis()->SetTitle(xTitle);
  h_ratio->GetYaxis()->SetTitle("Data/MC");

  h_ratio->GetXaxis()->SetTitleSize(0.11); h_ratio->GetXaxis()->SetTitleOffset(1.2);
  h_ratio->GetXaxis()->SetLabelSize(0.09); h_ratio->GetXaxis()->SetLabelOffset(0.02);

  h_ratio->GetYaxis()->CenterTitle(); h_ratio->GetYaxis()->SetNdivisions(505);
  h_ratio->GetYaxis()->SetTitleSize(0.11); h_ratio->GetYaxis()->SetTitleOffset(0.6);

  h_ratio->GetYaxis()->SetLabelSize(0.09);
  h_ratio->GetYaxis()->SetRangeUser(0.90, 1.1);
  //h_ratio->SetMarkerSize(0.01);
  h_ratio->Draw("pe");

  int nBins = data->GetNbinsX();
  double xMin = data->GetXaxis()->GetBinLowEdge(1);
  double xMax = data->GetXaxis()->GetBinUpEdge(nBins);

  if (name.Contains("elPt") || name.Contains("met")) xMin = 20000;
  if (name.Contains("mT")) xMin = 40000;


  TLine * l1 = new TLine(xmin, 1.05, xmax, 1.05);
  l1->SetLineStyle(2);
  l1->SetLineWidth(2);
  l1->Draw("same");

  TLine * l2 = new TLine(xmin, .95, xmax, .95);
  l2->SetLineStyle(2);
  l2->SetLineWidth(2);
  l2->Draw("same");

  TLine * l3 = new TLine(xmin, 1, xmax, 1);
  l3->SetLineStyle(10);
  l3->SetLineWidth(2);
  l3->Draw("same");
 
  error_syst->SetFillColor(34);
  error_syst->SetLineColor(0);
  error_syst->SetLineStyle(9);
  error_syst->SetMarkerSize(0);
  error_syst->SetLineWidth(1);


  error->SetFillColor(20);
  error->SetLineColor(0);
  error->SetLineStyle(10);
  error->SetMarkerSize(0);
  error->SetLineWidth(1);

  error->Draw("same,L, e2, LF2");
  error->Draw("hist L e2 same");

  if (m_total_syst_error->Integral()) {
  error_syst->Draw("same,L, e2, LF2");
  error_syst->Draw("hist L e2 same");
  }


  h_ratio->Draw("pesame");

  string linlog = "linear";
  string norm = "";

  if (logScale) linlog = "log";
  if (normalise) norm = "_norm";

  cout << "plotname: " << prodpath+name+Form("_%s_%iTeV_%s%s%s.pdf",channel.c_str(), sqrts, linlog.c_str(), norm.c_str(), plot_suffix.c_str()) << endl;
  c->SaveAs(prodpath+name+Form("_%s_%iTeV_%s%s%s.pdf",channel.c_str(), sqrts, linlog.c_str(), norm.c_str(), plot_suffix.c_str()));

  delete c;
  delete auxWen;
  delete auxWtn;
  delete auxZll;
  delete auxDib;
  delete auxTop;
  delete auxMJB;
  delete chi;

}


 THStack * ChannelHistos::makeBackgorundStack(){

  vector <string> id_BG = this->identifyBackgrounds();
  vector <TH1*> histosWlnu;
  vector <TH1*> histosDib;
  vector <TH1*> histosTop;
  vector <TH1*> histosZll;
  
  for (int bg = 0; bg < m_bg_filenames.size(); bg++){  

    if (id_BG[bg] == "WZ" || id_BG[bg] == "WW" || id_BG[bg] == "ZZ") histosDib.push_back((TH1*) m_backgrounds_nominal[bg]->Clone() );
      else if  (id_BG[bg] == "Wplusmunu" || id_BG[bg] == "Wplustaunu" || id_BG[bg] == "Wminusenu" ||  id_BG[bg] == "Wminusmunu" ||  id_BG[bg] == "Wminustaunu" || id_BG[bg] == "Wplusenu") histosWlnu.push_back((TH1*) m_backgrounds_nominal[bg]->Clone());
      else if  (id_BG[bg] == "Wtop" || id_BG[bg] == "ttbar" || id_BG[bg] == "singletop" ) histosTop.push_back((TH1*) m_backgrounds_nominal[bg]->Clone());
      else if  (id_BG[bg] == "Zee" || id_BG[bg] == "Ztautau" || id_BG[bg] == "Zmumu" ) histosZll.push_back((TH1*) m_backgrounds_nominal[bg]->Clone());
  }

    TH1 * h_mjb; 
  	if (!no_multijets) h_mjb = (TH1D*) m_MJBackground_Nom->Clone();
    TH1 * h_Wen = (TH1*) m_MCSignal->Clone();
    TH1 * h_data = (TH1D*) m_Data->Clone();
    TH1 * h_dib = addHistos(histosDib, "dib_"+histoName);
    TH1 * h_top = addHistos(histosTop, "top_"+histoName);
    TH1 * h_Wlnu = addHistos(histosWlnu, "Wlnu_"+histoName);
    TH1 * h_Zll = addHistos(histosZll, "Zll_"+histoName);


    if (1) {
    	cout << "histosWlnu.size(): " << histosWlnu.size()<<endl;
    	cout << "histosZll.size(): " << histosZll.size()<<endl;
    	cout << "histosDib.size(): " << histosDib.size()<<endl;
    	cout << "histosTop.size(): " << histosTop.size()<<endl;
   	 	if (!no_multijets) cout << "h_mjb bins: " << h_mjb->GetNbinsX()<< endl;
      if (!no_multijets) cout << "h_mjb xmax: " << h_mjb->GetXaxis()->GetXmax()<< endl;
    	cout << "h_Zll bins: " << h_Zll->GetNbinsX()<< endl;
    	cout << "h_Zll xmax: " << h_Zll->GetXaxis()->GetXmax()<< endl;
    	cout << "h_data integral: " << h_data->Integral()<< endl;
      cout << "h_data integral: " << h_data->Integral()<< endl;
 
      cout << "h_Zll integral: " << h_Zll->Integral()<< endl;
      cout << "h_Wlnu integral: " << h_Wlnu->Integral()<< endl; 
      if (!no_multijets) cout << "h_mjb integral: " << h_mjb->Integral()<< endl;
      cout << "h_top integral: " << h_top->Integral()<< endl;
    	cout << "h_dib integral: " << h_dib->Integral()<< endl;
      if (!no_multijets) cout << "TOTAL Integral: " << m_MCBackground_Nom->Integral() << " or " << h_Zll->Integral()+ h_Wlnu->Integral()+ h_mjb->Integral()+ h_top->Integral()+ h_dib->Integral()<< endl;

      cout << "h_Zll fraction: " << round (h_Zll->Integral()/h_data->Integral() * 10000)/100 << "%" << endl;
      cout << "h_Wlnu fraction: " << round(h_Wlnu->Integral()/h_data->Integral() * 10000)/100 << "%"<< endl;
      if (!no_multijets) cout << "h_mjb fraction: " << round(h_mjb->Integral()/h_data->Integral() * 10000)/100 << "%"<< endl;
      cout << "h_top fraction: " << round(h_top->Integral()/h_data->Integral() * 10000)/100 << "%"<< endl;
      cout << "h_dib fraction: " << round(h_dib->Integral()/h_data->Integral() * 10000)/100 << "%"<< endl;
      if (!no_multijets) cout << "TOTAL: " << round (h_Zll->Integral()/h_data->Integral() * 10000)/100 + round(h_mjb->Integral()/h_data->Integral() * 10000)/100 + round(h_dib->Integral()/h_data->Integral() * 10000)/100 + round(h_top->Integral()/h_data->Integral() * 10000)/100 + round(h_Wlnu->Integral()/h_data->Integral() * 10000)/100 << endl;

	}

//  plot_suffix = "_MJfactor_2";
 // h_mjb->Scale(0);
/*
  m_MCBackground_Nom = (TH1*) h_dib->Clone();
  m_MCBackground_Nom->Add(h_top);
  m_MCBackground_Nom->Add(h_Wlnu);
  m_MCBackground_Nom->Add(h_Zll);
  m_MCBackground_Nom->Add(h_mjb);
*/


    h_Wen->SetFillColor(0);
    h_Wlnu->SetFillColor(kRed);
    h_Zll->SetFillColor(kGreen+3);
    h_dib->SetFillColor(kBlue);
    h_top->SetFillColor(kOrange);
	 if (!no_multijets)  h_mjb->SetFillColor(kViolet+4);


    THStack * stack = new THStack(histoName.c_str(),histoName.c_str());
    stack->Add(h_dib);
    stack->Add(h_top);
	  if (!no_multijets) stack->Add(h_mjb); 
    stack->Add(h_Wlnu);
    stack->Add(h_Zll); 
    stack->Add(h_Wen);

  return stack;

}

bool ChannelHistos::checkDiff(TH1* nominal, TH1* variation, float threshold){
if (abs(nominal->Integral()/variation->Integral() - 1) > threshold) {
    cout << "Too much of a variation! Nominal int:" << nominal->Integral() << " whereas var int: "<< variation->Integral() << " ratio: " << nominal->Integral()/variation->Integral() << endl;
    cout << "Variation name:" << variation->GetName();
  return true;
}
return false;
}


void ChannelHistos::checkSysVars(){
  cout << "Checking systematic variations..." << endl;

  cout << "Checking Recoil variations..." << endl;
  for (int var = 0; var < m_RecoilVars_Up.size(); var ++) {
    checkDiff(m_MCSignal,m_RecoilVars_Up[var],0.05) ;
    checkDiff(m_MCSignal,m_RecoilVars_Down[var],0.05); 
    }

  cout << "Checking Lepton calib variations..." << endl;
  for (int var = 0; var < m_LeptonCalibVars_Up.size(); var ++) {
    checkDiff(m_MCSignal,m_LeptonCalibVars_Up[var],0.05); 
    checkDiff(m_MCSignal,m_LeptonCalibVars_Down[var],0.05); 
    }


  cout << "Checking Background variations..." << endl;
  for (int var = 0; var <   m_backgroundVars_Down.size(); var ++) {
    checkDiff(m_MCBackground_Nom,  m_backgroundVars_Up[var],0.05) ;
    checkDiff(m_MCBackground_Nom,  m_backgroundVars_Down[var],0.05); 
    }


}



TH1D * ChannelHistos::scaleXaxis(TH1D * hist0){

  int nBins = hist0->GetNbinsX();
  double xMin = hist0->GetXaxis()->GetBinLowEdge(1);
  double xMax = hist0->GetXaxis()->GetBinUpEdge(nBins)*1000;

  TH1D * hist = new TH1D(hist0->GetName(), hist0->GetTitle(), nBins, xMin, xMax);
  for (int k = 0; k < nBins; ++k){
    hist->SetBinContent(k+1, hist0->GetBinContent(k+1));
    hist->SetBinError(k+1, hist0->GetBinError(k+1));
  }

  return hist;
}



vector <string>  ChannelHistos::identifyBackgrounds(){

std::string token;
vector <string> tokens;
vector <string> mcIDs;
vector <string> bgIDs;

ParamsMC* m_mcpar;
m_mcpar = new ParamsMC("../Processing/Utils/list_data.txt");

  for (int bg = 0; bg < m_bg_filenames.size(); bg++) {
     istringstream iss(m_bg_filenames[bg]);
     tokens.clear();
    while (std::getline(iss, token, '.')) {
      if (!token.empty())  {
        tokens.push_back(token);
        }
      }
      mcIDs.push_back(tokens[1]);

  }

for (int i = 0; i < mcIDs.size(); i++ ) {
  bgIDs.push_back(m_mcpar->getProcessTypeByMCID(atoi(mcIDs[i].c_str())));
}

return bgIDs;

}


vector<TH1*> ChannelHistos::getSysVariations(TFile* f, string dirname, string hname, string suffix){

  f->cd((dirname).c_str());
  
  TDirectory *current_dir = gDirectory;
  TList* list = current_dir->GetListOfKeys() ;
  if (!list) { printf("<getHistVar> No keys found in file\n") ; exit(1) ; }
  TIter next(list) ;
  TKey* key ;
  vector<TH1*> vTemp;

  while ( (key = (TKey*)next()) ) {

    string keyname  = key->GetName();
    string keyclass = key->GetClassName();

    if (keyname.find((hname).c_str())!= std::string::npos) {
       if (keyname.find((suffix).c_str())!= std::string::npos) {  
         vTemp.push_back( (TH1*)key->ReadObj());
        
        }
    }
  }

  for (int i = 0; i < vTemp.size(); i++) vTemp[i]->SetDirectory(0);

  return vTemp;
}




TH1 * ChannelHistos::addHistos(vector<TH1*> histos, TString name){
  TH1 * h_sum = (TH1D*) histos[0]->Clone();
  for (int i = 1; i < histos.size(); ++i) h_sum->Add(histos[i]);
  h_sum->SetNameTitle(name, name);

  return h_sum;
}



TH2D* ChannelHistos::getStatCovariance(TH1D* histo, bool errorHist) { // errorHist = 1 if the supplied hist contains bin errors

int nbins = histo->GetNbinsX();
TAxis *xaxis = histo->GetXaxis();

TH2D*  covMatrixStat = new TH2D(Form("Histo_StatCov_%s_%s_%i",histoName.c_str(), channel.c_str(),sqrts), Form("Histo_StatCov_%s_%s_%i",histoName.c_str(), channel.c_str(),sqrts) ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

if (errorHist) { 
  for (int bin= 0; bin <= nbins; bin++) {
      covMatrixStat->SetBinContent(bin,bin, histo->GetBinContent(bin)*histo->GetBinContent(bin));

  }
}

else { 
  for (int bin = 0; bin <= nbins; bin++) {
      covMatrixStat->SetBinContent(bin,bin, histo->GetBinError(bin)*histo->GetBinError(bin)) ; 
  }
}

return covMatrixStat;
} 

TH2D* ChannelHistos::getSystCovariance(TH1D* histo) { // this function works if the hist contains variation deltas

int nbins = histo->GetNbinsX();
TAxis *xaxis = histo->GetXaxis();

TH2D*  covMatrixSyst = new TH2D("Histo_SystCov", "Histo_SystCov" ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

  for (int bincol = 0; bincol <= nbins; bincol++) {
      for (int binrow= 0; binrow <= nbins; binrow++) {

        covMatrixSyst->SetBinContent(bincol,binrow, histo->GetBinContent(bincol)*histo->GetBinContent(binrow));
      }
  }

return covMatrixSyst;

} 



TH2D* ChannelHistos::getSystCovariance(TH1D* histo1, TH1D* histo2 ) { // this function works if you provide nominal and varied hist

int nbins = histo1->GetNbinsX();
TAxis *xaxis = histo1->GetXaxis();

TH2D*  covMatrixSyst = new TH2D("Histo_SystCov", "Histo_SystCov" ,nbins, xaxis->GetXbins()->GetArray(), nbins, xaxis->GetXbins()->GetArray());

  for (int bincol = 0; bincol <= nbins; bincol++) {
      for (int binrow= 0; binrow <= nbins; binrow++) {

        covMatrixSyst->SetBinContent(bincol,binrow, (histo1->GetBinContent(bincol)-histo2->GetBinContent(bincol))*(histo1->GetBinContent(binrow) - histo2->GetBinContent(binrow)));
      }
  }


return covMatrixSyst;
} 

TH2D* ChannelHistos::getTotCovariance(std::vector<TH2D*>  covMatrixSet) { 


if (!covMatrixSet.size()) {
  std::cout << "Input covariance matrices vector is empty!" << std::endl;
  return 0;
}

int nMat = covMatrixSet.size();

TH2D*  covMatrixTot = (TH2D*) covMatrixSet[0]->Clone(); 

for (int mat = 1; mat < nMat; mat++) {
covMatrixTot->Add(covMatrixSet[mat]);
}


return covMatrixTot;
}




double ChannelHistos::getChi2(TH1D* histoData, TH1D* histoMC, TH2D* covMatrix ) {

float Chi2Test = 0;
double chi2;
int ntbins = histoMC->GetNbinsX();
int max_liveBin = ntbins;
int min_liveBin = 1;
int liveBins = 0;


TAxis *xaxis = histoData->GetXaxis();

if  (histoData->GetNbinsX() != histoMC->GetNbinsX() ) {
    cout << " getCovarianceHisto:: different binning for the two histograms" << endl;
  return 0 ;
}

cout << "Determining live bins..." << endl;

for (int bin = 0; bin < ntbins; bin++) {
if (bin == min_liveBin){
  if ( (histoData->GetBinContent(bin+1) == 0) || (histoMC->GetBinContent(bin+1)==0) ) {
    cout << " Data bin: " << bin << " content " << histoData->GetBinContent(bin+1) <<  " MC bin: " << bin << " content " << histoMC->GetBinContent(bin+1) << endl;    
  min_liveBin++;
  }
}
if (bin > min_liveBin)
  if ( (histoData->GetBinContent(bin+1) == 0) || (histoMC->GetBinContent(bin+1)==0) ) {
   cout << " Data bin: " << bin << " content " << histoData->GetBinContent(bin+1) <<  " MC bin: " << bin << " content " << histoMC->GetBinContent(bin+1) << endl;    
  max_liveBin = bin-2;
  break;
}

}

cout << "minlivebin: " << min_liveBin << " maxlivebin: " << max_liveBin << endl;
//liveBins = 3;
liveBins = max_liveBin - min_liveBin +1;
cout << " liveBins: " << liveBins  << endl;


TVectorT<double> delta(liveBins);

for (int bin = min_liveBin; bin <= max_liveBin; bin++) {

  delta[bin - min_liveBin] = (histoData->GetBinContent(bin) - histoMC->GetBinContent(bin));
  cout << "delta bin:" << delta[bin - min_liveBin] << endl;
}

                                                        
  TMatrixT<double> covMatrixTot (liveBins,liveBins);                                                            
                                                     


  for (int row = 0; row < liveBins; row++) {
    for (int col = 0; col < liveBins; col++) {
          covMatrixTot(row,col) = covMatrix->GetBinContent(row+min_liveBin,col+min_liveBin);
            cout << "covMatrixTot row:" << row << " column: " << col << " value: " << covMatrixTot(row,col)  << endl;
            if (!covMatrixTot(row,col)) cout << "ZERO VALUE!!! " << endl;
    }
  }

 TMatrixT<double>  unity(liveBins,liveBins);
double det;
  cout << "inverting matrix" << endl;
 TMatrixT<double>  invCovMatrix(liveBins,liveBins);
invCovMatrix = covMatrixTot;
invCovMatrix = invCovMatrix.Invert(&det);
unity = invCovMatrix * covMatrixTot;

TVectorT<double> deltaXinvCovMatrix(liveBins);
deltaXinvCovMatrix = invCovMatrix*delta;

covMatrixTot.Print();
invCovMatrix.Print();
unity.Print();



for (int bin = 0; bin < liveBins; bin++) {

cout << "bin: " << bin  << endl;
cout << "data: " << histoData->GetBinContent(bin+1) << endl;
cout << "mc: " << histoMC->GetBinContent(bin+1) << endl;
cout << "delta: " << delta[bin] << endl;

cout << "covMatrix: " << covMatrixTot[bin][bin] << endl;
cout << "InvcovMatrix: " << invCovMatrix[bin][bin] << endl;

chi2 +=  delta[bin] * deltaXinvCovMatrix[bin]  ;

}

  cout << "chi2: " << chi2 << endl;
  cout << "NDFs: " << liveBins  << endl;
  ndfs = liveBins;

  return chi2;
}


void ChannelHistos::getRecoilSystematics() {
string hName = histoName;
bool upOrDown = 1;
string upOrDownVar;
string mcFileName = getFileName(channel, sqrts);

string DirID = Form("W%sSelection", channel.c_str()) ;
int nReponseBins = 20;
if (sqrts == 5)  nReponseBins = 20;
else nReponseBins = 15;
int const nResolutionBins = 12;
int const nStatTypes = 2;
if (upOrDown) upOrDownVar = "UP";
else upOrDownVar = "DOWN";
string recoilStatTypes[nStatTypes] = {"STAT0", "STAT1" };
string recoilSystTypes[nStatTypes] = {"RESPONSE", "RESOLUTION" };

string recoilDirPath =  Form("pTWanalysis_ptw%s_MC_%iTeV/RecoilVar/",  channel.c_str(), sqrts);
string pathToSampleDir = getPathToSampleDir ( channel,  sqrts);

std::vector<TH1*> vector_to_return;

TFile* curFile;
TH1* curHist;

//Response
for (int uOd = 0; uOd < 2; uOd++ ) {
if (uOd) upOrDownVar = "UP";
else upOrDownVar = "DOWN";
vector_to_return.clear();
  for (int statType = 0; statType < 2; statType++ ) {
    for (int stvar = 0; stvar < nReponseBins; stvar++) {

      curFile = new TFile(Form("%s/%s_varRESPONSE_%s_%sbin%i.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));    
        cout << "sysvar filename:"<<Form("%s/%s_varRESPONSE_%s_%sbin%i.root", recoilDirPath.c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1)<< endl;

      curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
     // if (!curHist) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;
        cout << "curent HRsyst hist integral: "<< curHist->Integral() << endl;

      curHist->SetDirectory(0);

      curHist->SetName(Form("Recoil_RESPONSE_%s_%sbin%i", recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));
    //  cout << "histname: " << curHist->GetName() << endl;
      vector_to_return.push_back(curHist);
      curFile->~TFile();
    }
  }

  //Resolution

  for (int statType = 0; statType < 2; statType++ ) {
    for (int stvar = 0; stvar < nResolutionBins; stvar++) {

      curFile = new TFile(Form("%s/%s_varRESOLUTION_%s_%sbin%i.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));    
      cout << "sysvar filename:"<< Form("%s/%s_varRESOLUTION_%s_%sbin%i.root", recoilDirPath.c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) << endl;
      curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
        cout << "curent HRsyst hist integral: "<< curHist->Integral() << endl;


      curHist->SetDirectory(0);
      curHist->SetName(Form("Recoil_RESOLUTION_%s_%sbin%i", recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));
    //  cout << "histname: " << curHist->GetName() << endl;
      vector_to_return.push_back(curHist);
      curFile->~TFile();

    }
  }
if (uOd) for (int i = 0; i < vector_to_return.size(); i++ ) m_RecoilVars_Up.push_back(vector_to_return[i]);
else for (int i = 0; i < vector_to_return.size(); i++ ) m_RecoilVars_Down.push_back(vector_to_return[i]);
}



//SYSBin1

    curFile = new TFile(Form("%s/%s_varSET_SYSbin1.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str()));    
    cout << "sysvar filename:"<< Form("%s/%s_varSET_SYSbin1.root", (pathToSampleDir+"/"+recoilDirPath).c_str(), mcFileName.c_str())<< endl;

    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
    cout << "curent HRsyst hist integral: "<< curHist->Integral() << endl;

    curHist->SetDirectory(0);
    curHist->SetName(Form("Recoil_SET_SYS"));
  //  cout << "histname: " << curHist->GetName() << endl;
    TH1* m_RecoilVars_SysBin1 = curHist;
   // vector_to_return.push_back(curHist);
    curFile->~TFile();
  



cout << "There are " << m_RecoilVars_Up.size() << " up recoil variations."<< endl;
cout << "There are " << m_RecoilVars_Down.size() << " down recoil variations."<< endl;
cout << "and SysBin1" << endl;

std::vector<TH1*> recoil_average;

TH2D* recoil_systCov;

for(unsigned int i=0; i<m_RecoilVars_Up.size(); i++) {    
  m_RecoilVars_Up[i]->Add((TH1*) m_MCSignal,-1); 

  m_RecoilVars_Down[i]->Add((TH1*) m_MCSignal,-1); 

  recoil_average.push_back( getAverageVar(m_RecoilVars_Up[i], m_RecoilVars_Down[i]));
}
m_RecoilVars_SysBin1->Add((TH1*) m_MCSignal,-1); 
recoil_average.push_back(m_RecoilVars_SysBin1);

for(unsigned int i=0; i<recoil_average.size(); i++)  cout << "average recoil var no. " << i << " integral: " << recoil_average[i]->Integral() << endl;

m_err_RecoilAverage = GetQuadSum ((TH1D*)m_MCSignal, recoil_average, 1, 0); 
m_err_RecoilAverage->SetName("Recoil_systError");
recoil_systCov = getSystCovariance((TH1D*) m_err_RecoilAverage);
recoil_systCov->SetName("HRecoilCovariance");
this->covMatrices.push_back(recoil_systCov);

cout << " Recoil error integral: " << m_err_RecoilAverage->Integral() << endl;

m_err_vector.push_back(m_err_RecoilAverage);

}

void ChannelHistos::stackErrors(TString prodpath){
  int colors[6] = {8,2,9,41,4,3};
  std::vector<TH1D*> aux;
  TString name = histoName;
  THStack * stackErrors = new THStack(histoName.c_str(),histoName.c_str());
  TCanvas * c = new TCanvas(name,name, 1000, 650); 
  TLegend * leg = new TLegend(0.17, 0.52, 0.55, 0.90);
  float xmin = 0; 
  float xmax = 100000;


  TH1D* dummy = (TH1D*)m_MCSignal->Clone();
  dummy->Reset();

  if (name.Contains("Pt")) {xmin = 20000; xmax = 100000;}
  if (name.Contains("Eta")) {xmin = -2.5; xmax = 2.5; }
  if (name.Contains("met")) {xmin = 20000; xmax = 100000;}
  if (name.Contains("mT")) {xmin = 50000; xmax = 120000;}
  if (name.Contains("SET")) {xmin = 0; xmax = 500000; dummy->GetXaxis()->SetTitle("#scale[0.8]{#sum} E_{T} [MeV]");}
  if (name.Contains("SETUE")) {xmin = 0; xmax = 500000; dummy->GetXaxis()->SetTitle("#scale[0.8]{#sum} E_{T} - u_{T} [MeV]");}
  if (name == "WpT_Reco_cut7") {xmax = 100; dummy->GetXaxis()->SetTitle("u_{T} [GeV]");}

  dummy->GetYaxis()->SetTitle("uncertainty [%]");

  TString signalLegend;
  TString luminosity;
  if (sqrts == 13) {
    luminosity = "#sqrt{s} = 13 TeV";
  }
  else {
    luminosity = "#sqrt{s} = 5.02 TeV";
  }
  if (channel.find("minus") != std::string::npos) {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{-} #rightarrow e^{-} #nu";
    else signalLegend = "W^{-} #rightarrow #mu^{-} #nu"; 
  }
  else {
    if (channel.find("e") != std::string::npos) signalLegend = "W^{+} #rightarrow e^{+} #nu";
    else signalLegend = "W^{+} #rightarrow #mu^{+} #nu";
  }

  TLatex chan ;
  chan.SetTextColor(1) ;
  chan.SetTextSize(0.05) ;
  static vector<TH1D*> stacked_histos;
  TLatex ATLAS ;
  ATLAS.SetTextColor(1) ;
  ATLAS.SetTextSize(0.05) ;

  TH1D* mc_Nom = (TH1D*) m_MCBackground_Nom->Clone();
  mc_Nom->Add(m_MCSignal);
  TH1* total_error = (TH1*) m_total_error->Clone("Total_error ");
  total_error->Scale(100);
  //m_err_vector.push_back(m_total_error);
  for (int er = 0; er < m_err_vector.size(); er++){
    stacked_histos.push_back( (TH1D*) m_err_vector[er]->Clone(Form("%s ",m_err_vector[er]->GetName())));
    stacked_histos[er]->Divide(mc_Nom);
    stacked_histos[er]->Scale(100);
    cout << stacked_histos[er]->GetBinContent(20) << "    " <<stacked_histos[er]->GetName() <<  endl;
    cout << m_err_vector[er]->GetBinContent(20) << "    " <<m_err_vector[er]->GetName() <<  endl;

  //  stacked_histos[er]->SetFillColor(colors[er]);
    stacked_histos[er]->SetMarkerColor(colors[er]);
    stacked_histos[er]->SetLineColor(colors[er]);
    //stacked_histos[er]->SetMarkerSize(0);

    stackErrors->Add(stacked_histos[er],"hist c");
    aux.push_back(new TH1D(Form("%s_dummy",m_err_vector[er]->GetName()),Form("%s_dummy",m_err_vector[er]->GetName()),100,0,100));
    aux[er]->SetFillColor(colors[er]);
    leg->AddEntry(aux[er], stacked_histos[er]->GetName(),"F");

  }
  aux.push_back(new TH1D("Total","Total",100,0,100));

  leg->AddEntry(aux[aux.size()-1], "Total");
  stackErrors->Add(total_error,"C");

  leg->SetTextFont(42);
  leg->SetTextSize(0.04);
  leg->SetLineColor(0);
  leg->SetFillColor(0);
  leg->SetLineWidth(15);

  c->cd();
  float ymax = 10;
  dummy->Draw();
  dummy->SetMaximum(ymax);
  dummy->GetXaxis()->SetRangeUser(xmin,xmax);

  leg->Draw("same");
  stackErrors->Draw("same nostack");
  chan.DrawLatex((xmin+xmax)/2, ymax*0.8, signalLegend + ", " + luminosity);
  ATLAS.DrawLatex((xmin+xmax)/2, ymax*0.9, "ATLAS Infernal");

  c->SaveAs(prodpath+"errors_"+name+Form("_%s_%iTeV_%s.pdf",channel.c_str(), sqrts, plot_suffix.c_str()));
  stacked_histos.clear();
  aux.clear();
}
