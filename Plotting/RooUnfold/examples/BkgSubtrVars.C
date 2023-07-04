#if !(defined(__CINT__) || defined(__CLING__)) || defined(__ACLIC__)

#include <iostream>
using std::cout;
using std::endl;

#include "TRandom.h"
#include "TH1D.h"


#include "TH2F.h"
#include "TH1F.h"
#include <TCanvas.h>

#include "RooUnfoldResponse.h"
#include "RooUnfoldBayes.h"


#endif


#include "../AnalysisMacros.cxx"

using namespace std;

TH1D* getEfficiencyCorr(TH1D* hdata, TH1D* hreco, TH2D* migMatrix) {

  TH1D* hreco_noFakes = migMatrix->ProjectionX();
  TH1D* efficiency_hist = (TH1D*) hreco->Clone("Efficiency");
  efficiency_hist->Reset();
  TH1D* data_corr = (TH1D*) hdata->Clone("data_corr");

  for (int i = 1; i <=  hreco->GetNbinsX(); i++ ) {
    if (hreco->GetBinContent(i)!=0) efficiency_hist->SetBinContent(i, (hreco_noFakes->GetBinContent(i))/hreco->GetBinContent(i));
    else efficiency_hist->SetBinContent(i,1);
    data_corr->SetBinContent(i,hdata->GetBinContent(i)*efficiency_hist->GetBinContent(i));
  }

  return data_corr;
}

TH1* getAverageVar(TH1* upVar, TH1* downVar,TH1* nomVar) {

TH1* averageVar;


  if (upVar->GetNbinsX() != downVar->GetNbinsX()) {
    cout << "Up and Down histos" << " have different number of bins! Skipping." << endl;
    return averageVar;
  }
  averageVar = (TH1D*) upVar->Clone();
  averageVar->Reset();
  //cout << "name: " << averageVar->GetName() << endl;
  //      cout << "Up integral: " << upVar->Integral() << " down: " << downVar->Integral() << "difference: " << upVar->Integral() - downVar->Integral() << endl;
    //    cout << "name: " << upVar->GetName ()<< endl;

  for (int bin = 0; bin <= upVar->GetNbinsX(); bin ++  ){
     //   cout << "bin: " << bin << " Up: " << upVar->GetBinContent(bin) << " down: " << downVar->GetBinContent(bin) << "difference: " << upVar->GetBinContent(bin) - downVar->GetBinContent(bin) << endl;

        averageVar->SetBinContent(bin,(upVar->GetBinContent(bin) - downVar->GetBinContent(bin))/2 );
     // averageVar->SetBinContent(bin,(upVar->GetBinContent(bin) - downVar->GetBinContent(bin))/(2*nomVar->GetBinContent(bin)) );

  }

return averageVar;
}

std::vector<TH1*> getRecoilSystematics(std::string channel, int sqrts, bool upOrDown, string hName) {

string mcFileName = getFileName(channel, sqrts);

string DirID = Form("W%sSelection", channel.c_str()) ;
int nReponseBins = 20;
if (sqrts == 5)  nReponseBins = 20;
else nReponseBins = 15;
int const nResolutionBins = 12;
int const nStatTypes = 2;
string upOrDownVar;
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

for (int statType = 0; statType < 2; statType++ ) {
  for (int stvar = 0; stvar < nReponseBins; stvar++) {



    curFile = new TFile(Form("%s/%s_varRESPONSE_%s_%sbin%i.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));    
      cout << "sysvar filename:"<<Form("%s/%s_varRESPONSE_%s_%sbin%i.root", recoilDirPath.c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1)<< endl;

    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
   // if (!curHist) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;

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

    curFile = new TFile(Form("%s/%s_varRESOLUTION_%s_%sbin%i.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));    
    cout << "sysvar filename:"<< Form("%s/%s_varRESOLUTION_%s_%sbin%i.root", recoilDirPath.c_str(), mcFileName.c_str(), recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) << endl;
    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
    curHist->SetDirectory(0);
    curHist->SetName(Form("Recoil_RESOLUTION_%s_%sbin%i", recoilStatTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1));
  //  cout << "histname: " << curHist->GetName() << endl;
    vector_to_return.push_back(curHist);
    curFile->~TFile();

  }
}

/*
for (int statType = 0; statType < 2; statType++ ) {

    curFile = new TFile(Form("%s/%s_var%s_SYS_%sbin1.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), recoilSystTypes[statType].c_str(), upOrDownVar.c_str()));    
    cout << "sysvar filename:"<< Form("%s/%s_var%s_SYS_%sbin1.root", recoilDirPath.c_str(), mcFileName.c_str(), recoilSystTypes[statType].c_str(), upOrDownVar.c_str())<< endl;

    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
    curHist->SetDirectory(0);
    curHist->SetName(Form("Recoil_SYS_%s_%s", recoilSystTypes[statType].c_str(), upOrDownVar.c_str()));
  //  cout << "histname: " << curHist->GetName() << endl;
    vector_to_return.push_back(curHist);
    curFile->~TFile();
  
}
*/


    curFile = new TFile(Form("%s/%s_varSET_SYSbin1.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str()));    
    cout << "sysvar filename:"<< Form("%s/%s_varSET_SYSbin1.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str())<< endl;

    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
    curHist->SetDirectory(0);
    curHist->SetName(Form("Recoil_SET_SYS"));
  //  cout << "histname: " << curHist->GetName() << endl;
    vector_to_return.push_back(curHist);
    curFile->~TFile();
  



cout << "There are " << vector_to_return.size() << " recoil variations." << endl;

//curFile->~TFile();
return vector_to_return;

}


std::vector<TH1*> getSFSystematics(std::string channel, int sqrts, bool upOrDown, string hName) {

string mcFileName = getFileName(channel, sqrts);
string pathToSampleDir = getPathToSampleDir ( channel,  sqrts);

string ud;

bool ifElectrons = 1;

if (channel == "plusmunu" || channel == "minusmunu") ifElectrons = 0;

if (upOrDown) ud = "up";
else ud = "down";

 string DirIDName = Form("W%sSelection_WeightVariations", channel.c_str()) ;


  string H1IDname   = Form ("%s_ElIDSys", hName.c_str()) ;
  string H1Isoname   = Form ("%s_ElIsoSys", hName.c_str()) ;
  string H1Reconame   = Form ("%s_ElRecoSys", hName.c_str()) ;
  string H1Trigname   = Form ("%s_ElTrigSys", hName.c_str()) ;
  string dirPrefix = "Elec";
  
  if (!ifElectrons) {
  string H1IDname   = Form ("%s_MuIDSys", hName.c_str()) ;
  string H1Isoname   = Form ("%s_MuIsoSys", hName.c_str()) ;
  string H1Reconame   = Form ("%s_MuRecoSys", hName.c_str()) ;
  string H1Trigname   = Form ("%s_MuTrigSys", hName.c_str()) ;
  dirPrefix = "Muon";
  }

  vector<TH1*> vector_to_return;

  cout << "input file: " << Form("%spTWanalysis_ptw%s_MC_%iTeV/%sSF_iso/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) << endl;
  TFile* fiso = TFile::Open( Form("%spTWanalysis_ptw%s_MC_%iTeV/%sSF_iso/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> isosf_down = getSysVariations(fiso, DirIDName, H1Isoname, ud.c_str());

  cout << "isosf_down size: " << isosf_down.size() << endl;

  for (int var = 0; var < isosf_down.size(); var++) vector_to_return.push_back(isosf_down[var]);

  TFile* freco = TFile::Open( Form("%spTWanalysis_ptw%s_MC_%iTeV/%sSF_reco/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> recosf_down = getSysVariations(freco, DirIDName, H1Reconame, ud.c_str());

  cout << "recosf_down size: " << recosf_down.size() << endl;

  for (int var = 0; var < recosf_down.size(); var++) vector_to_return.push_back(recosf_down[var]);

  TFile* ftrig = TFile::Open( Form("%spTWanalysis_ptw%s_MC_%iTeV/%sSF_trig/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,dirPrefix.c_str(),mcFileName.c_str()) );
  vector<TH1*> trigsf_down = getSysVariations(ftrig, DirIDName, H1Trigname, ud.c_str());

  cout << "trigsf_down size: " << trigsf_down.size() << endl;

  for (int var = 0; var < trigsf_down.size(); var++) vector_to_return.push_back(trigsf_down[var]);


if (ifElectrons) {
  TFile* fid = TFile::Open( Form("%spTWanalysis_ptw%s_MC_%iTeV/%sSF_id/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts, dirPrefix.c_str(), mcFileName.c_str()) );
  TH1D* hnomid = (TH1D*) fid->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));  
  vector<TH1*> idsf_down = getSysVariations(fid, DirIDName, H1IDname, ud.c_str());
  cout << "idsf_down size: " << idsf_down.size() << endl;
  for (int var = 0; var < idsf_down.size(); var++) vector_to_return.push_back(idsf_down[var]);
  fid->~TFile();

}

  cout << "total size: " << vector_to_return.size() << endl;

  fiso->~TFile();
  freco->~TFile();
  ftrig->~TFile();

return vector_to_return;

}

std::vector<TH1*> getLeptonCalibSyst(std::string channel, int sqrts, bool upOrDown, string hName) {

string mcFileName = getFileName(channel, sqrts);
string pathToSampleDir = getPathToSampleDir ( channel,  sqrts);


bool ifElectrons = 1;
if (channel == "plusmunu" || channel == "minusmunu") ifElectrons = 0;

string DirID = Form("W%sSelection", channel.c_str()) ;
int nReponseBins = 24;
int const nSystTypes = 2;
string upOrDownVar;
if (upOrDown) upOrDownVar = "Up";
else upOrDownVar = "Down";
string calibSystTypes[nSystTypes] = {"varc", "varscale" };

string recoilDirPath =  Form("pTWanalysis_ptw%s_MC_%iTeV/ElCalibVar/",  channel.c_str(), sqrts);
if (!ifElectrons) string recoilDirPath =  Form("pTWanalysis_ptw%s_MC_%iTeV/MuCalibVar/",  channel.c_str(), sqrts);

std::vector<TH1*> vector_to_return;

TFile* curFile;
TH1* curHist;


for (int statType = 0; statType < 2; statType++ ) {
  for (int stvar = 0; stvar < nReponseBins; stvar++) {



    curFile = new TFile( Form("%s/%s_%s%sbin%i.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) );    
      cout << "sysvar filename:"<<Form("%s/%s_%s_%sbin%i.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1)<< endl;

    curHist = (TH1*) curFile->Get(Form("W%sSelection/%s", channel.c_str(), hName.c_str()));
   // if (!curHist) cout << "Histo for bg: " << bg << " var " << var << " does not exist :( " << endl;

    curHist->SetDirectory(0);

    curHist->SetName( Form("%s/%s_%s_%sbin%i.root", (pathToSampleDir+recoilDirPath).c_str(), mcFileName.c_str(), calibSystTypes[statType].c_str(), upOrDownVar.c_str(), stvar+1) );
    cout << "histname: " << curHist->GetName() << endl;

    vector_to_return.push_back(curHist);
    curFile->~TFile();
  }
}
cout << "vector_to_return size: " << vector_to_return.size() << endl;


return vector_to_return;

}


void BkgSubtrVars (std::string channel = "minusenu", int sqrts = 5, string hDistr = "WpT_Reco_cut7") {

//string hDistr = "WpT_Reco_cut7";

bool doSystematics = true;
bool doPlotBook = true;

string pathToSampleDir = getPathToSampleDir ( channel,  sqrts);


string mcFileName = getFileName(channel, sqrts);
string multiJetFileName = getMJFileName(channel, sqrts);

vector<TH1D*> bkgSysVars;
vector<TH1D*> bkgSysVarsUp;
vector<TH1D*> bkgSysVarsDown;

vector<TH1D*> bkgSysVarsUpAddSignal;
vector<TH1D*> bkgSysVarsDownAddSignal;

vector <std::string> listBG;

TFile* mcFile = new TFile (Form("%spTWanalysis_ptw%s_MC_%iTeV/Nominal/%s.root", pathToSampleDir.c_str(), channel.c_str(), sqrts,mcFileName.c_str()) );
TH1D* WpT_Reco_MC = (TH1D*) mcFile->Get(Form("W%sSelection/%s", channel.c_str(),hDistr.c_str()));


TH1D* bkgSumNom;

string bkGroundFilesPath =  Form("%spTWanalysis_ptw%s_MC_%iTeV/Normalization/",pathToSampleDir.c_str(), channel.c_str(), sqrts);
string listBGSamples = Form("Lists_BG/listBG_w%s_%iTeV.txt", channel.c_str(),sqrts);  //filenames of root files containing BGs
string varDirName = Form("W%sSelection_NormVariations", channel.c_str()); //folder within root file
string bgVarHistName = hDistr; //histo name
string bgNomHistName = Form("%s_Nom", hDistr.c_str()); //histo name

string mjHistName = getMJHistoName( hDistr); //histo name

bkgSysVarsUp = getBkgSysVars ( bkGroundFilesPath.c_str(),  varDirName.c_str(),  bgVarHistName.c_str(), listBGSamples.c_str(), multiJetFileName.c_str(),  1); 
bkgSysVarsDown = getBkgSysVars ( bkGroundFilesPath.c_str(),  varDirName.c_str(),  bgVarHistName.c_str(),  listBGSamples.c_str(), multiJetFileName.c_str(), 0); 
bkgSumNom = getSumBkgNom ( bkGroundFilesPath.c_str(),  varDirName.c_str(),  bgVarHistName.c_str(),  listBGSamples.c_str(), multiJetFileName.c_str(), mjHistName.c_str()); 




for (int var = 0; var < bkgSysVarsUp.size(); var++) {
bkgSysVarsUpAddSignal.push_back((TH1D*) bkgSysVarsUp[var]->Clone());
bkgSysVarsDownAddSignal.push_back((TH1D*) bkgSysVarsDown[var]->Clone());
bkgSysVarsUpAddSignal[var]->Add(WpT_Reco_MC);
bkgSysVarsDownAddSignal[var]->Add(WpT_Reco_MC);


}



listBG = getListofFiles(listBGSamples.c_str());




for (int bg = 4; bg < 5; bg++ ) {
  cout << "bg: " << bg << "down: " << bkgSysVarsDown[bg]->Integral() << " bkgSysVarsDown[0]: " << bkgSysVarsDown[0]->Integral() << " up: " <<  bkgSysVarsUp[bg]->Integral() << endl;
  cout << "bg: " << bg << "down: " << bkgSysVarsDown[bg]->Integral() << " nom: " << bkgSumNom->Integral() << " up: " <<  bkgSysVarsUp[bg]->Integral() << endl;
  cout << "bg: " << bg << "down/bkgSysVarsDown[0]: " << bkgSysVarsDown[bg]->Integral()/ bkgSumNom->Integral()  << " nom: " << bkgSumNom->Integral() << " up/bkgSysVarsDown[0]: " <<  bkgSysVarsUp[bg]->Integral()/ bkgSysVarsDown[0]->Integral()  << endl;


//writeUpDownVars(bkgSysVarsDown[0], bkgSysVarsUp[bg], bkgSysVarsDown[bg], Form("W%s_%iTeV/BG_subtr_Vars/", channel.c_str(), sqrts) , Form("%s", bkgSysVarsUp[bg]->GetName()), 100, bkgSysVarsDown[bg]->Integral()/ bkgSysVarsDown[0]->Integral(), bkgSysVarsUp[bg]->Integral()/bkgSysVarsUp[0]->Integral());
  cout << "bg: " << bg << "down/bkgSysVarsDown[0]: " << bkgSysVarsDown[bg]->Integral()/bkgSysVarsDown[0]->Integral()  << " nom: " << bkgSumNom->Integral() << " up/bkgSysVarsDown[0]: " <<  bkgSysVarsUp[bg]->Integral()/ bkgSysVarsUp[0]->Integral()  << endl;


}



for (int i = 0; i <bkgSysVarsUp.size(); i++ ) bkgSysVars.push_back(bkgSysVarsUp[i]);
for (int i = 1; i <bkgSysVarsDown.size(); i++ ) bkgSysVars.push_back(bkgSysVarsDown[i]);
//for (int i = 0; i <bkgSysVars.size(); i++ ) cout << "var number: " <<  i <<  " bin 5 value: " << bkgSysVars[i]->GetBinContent(5) << endl;


string dataFilePath = Form("pTWanalysis_ptw%s_DATA_%iTeV/Nominal/", channel.c_str(),sqrts);
string dataFileName = Form("data17_WZ_lowMu_%iTeV.root",sqrts);

TFile* dataFile = new TFile ((pathToSampleDir+dataFilePath + dataFileName).c_str() );

TH1D* WpT_Reco_Data = (TH1D*) dataFile->Get(Form("W%sSelection/%s", channel.c_str(), hDistr.c_str()));





if (sqrts == 13) {

string data18FileName = Form("data18_WZ_lowMu_%iTeV.root",sqrts);
TFile* data18File = new TFile ((pathToSampleDir+dataFilePath + data18FileName).c_str() );
TH1D* WpT_Reco_Data18 = (TH1D*) data18File->Get(Form("W%sSelection/%s", channel.c_str(), hDistr.c_str()));
WpT_Reco_Data->Add(WpT_Reco_Data18);


}

getBkgPercentage (  Form("bg_perc_W%s_%iTeV.txt", channel.c_str(), sqrts), WpT_Reco_Data, bkGroundFilesPath.c_str(),  varDirName.c_str(),  bgNomHistName.c_str(),  listBGSamples.c_str(), multiJetFileName.c_str(), mjHistName.c_str()); 


TH2D* mig_hist = (TH2D*) mcFile->Get(Form("W%sSelection/WpT_Reco_v_Truth_%iTeV_cut7", channel.c_str(), sqrts));
TH1D* WpT_Truth_MC = (TH1D*) mcFile->Get(Form("TruthSelection/WpT_Truth_%iTeV_cut4", sqrts));

//write2HistosRatio(WpT_Reco_Data, WpT_Reco_MC, Form("Wpt_Data_MC_%s_%iTeV_noBG", channel.c_str(), sqrts), "Data - BG", "MC signal", 0, 0);

double fractionBG = 0;

fractionBG = (bkgSumNom->Integral()/WpT_Reco_Data->Integral())*100;
TH1D* WpT_Reco_Data_wBG;
WpT_Reco_Data_wBG = (TH1D*) (WpT_Reco_Data)->Clone();
cout << "BG fraction is: " << fractionBG << "%" << endl;
WpT_Reco_Data->Add(bkgSysVarsDown[0],-1);

vector<TH1*> bkgVarsDeltasUp;
vector<TH1*> bkgVarsDeltasDown;
vector<TH1*> bkgVarsAverage;
vector<TH1*> DataMinusbkgUp;
vector<TH1*> DataMinusbkgDown;


for(unsigned int i=0; i<bkgSysVarsUp.size()-1; i++) {    
  bkgVarsDeltasUp.push_back( (TH1*) bkgSysVarsUp[i+1]->Clone()); 
  bkgVarsDeltasUp[i]->Add((TH1*) bkgSumNom, -1.); 

  bkgVarsDeltasDown.push_back((TH1*) bkgSysVarsDown[i+1]->Clone()); 
  bkgVarsDeltasDown[i]->Add((TH1*) bkgSumNom, -1.); 

  bkgVarsAverage.push_back( getAverageVar(bkgVarsDeltasUp[i], bkgVarsDeltasDown[i], bkgSumNom) );

}



for(unsigned int i=0; i<bkgSysVarsUp.size(); i++) {    

  DataMinusbkgUp.push_back((TH1*) WpT_Reco_Data_wBG->Clone());
  DataMinusbkgDown.push_back((TH1*) WpT_Reco_Data_wBG->Clone());
  DataMinusbkgUp[i]->SetName(bkgSysVarsUp[i]->GetName());
  DataMinusbkgUp[i]->Add(bkgSysVarsUp[i],-1);
  DataMinusbkgDown[i]->SetName(bkgSysVarsDown[i]->GetName());
  DataMinusbkgDown[i]->Add(bkgSysVarsDown[i],-1);

}

TH1* err_BackgroundDown = GetQuadSum (bkgSumNom, bkgVarsDeltasDown, 1, 0); 
TH1* err_BackgroundUp = GetQuadSum (bkgSumNom, bkgVarsDeltasUp, 1, 0); 
TH1* err_BackgroundAverage = GetQuadSum (bkgSumNom, bkgVarsAverage, 1, 0); 



for (int i = 0; i < listBG.size(); i++ ) cout << "BG #: " << i << " " << listBG[i] << endl;


string data_name = WpT_Reco_Data->GetName();
string mc_name = bkgSysVarsUpAddSignal[4+3]->GetName();
//cout << "data histo name: " << WpT_Reco_Data->GetName() << " delete last 4 chars: " << data_name.erase(data_name.length()-4) << endl;
//cout << "data histo name: " << bkgSysVarsUpAddSignal[4+3]->GetName() << " delete last 4 chars: " << mc_name.erase(mc_name.length()-13) << endl;
WpT_Reco_Data->SetName((mc_name+"_Data").c_str());
//cout << "new data histo name: " << WpT_Reco_Data->GetName() << endl;
vector <TH1*> err_vector;
err_vector.push_back(err_BackgroundAverage);



//cout << " down integral ratio " << bkgSysVarsDownAddSignal[4+3]->Integral()/ bkgSysVarsDownAddSignal[0]->Integral() << " ratio - 1 "  <<  bkgSysVarsDownAddSignal[4+3]->Integral()/ bkgSysVarsDownAddSignal[0]->Integral() -1 << " 5* (ratio -1 )  " << 5* (bkgSysVarsDownAddSignal[4+3]->Integral()/ bkgSysVarsDownAddSignal[0]->Integral() - 1) << " 1 + all before " << 1 + 5* ( bkgSysVarsDownAddSignal[4+3]->Integral()/ bkgSysVarsDownAddSignal[0]->Integral() - 1) << endl;



//for(unsigned int bg=0; bg<listBG.size(); bg++) {    
//************************************************** Plotbook generation for the background uncertainties *****************************************************************


for(unsigned int bg=0; bg<1; bg++) {    

//vector <TH1D*> curBG = getXSecVars_OneBkg(bkGroundFilesPath, listBG[bg] , varDirName.c_str(), bgVarHistName.c_str() );
//TCanvas* varFraction = getUpDownVarsCanvas(curBG[0], curBG[1], curBG[2], 100, 0.9, 1.09 );
//TCanvas* covar = getUpDownCovCorrCanvas(curBG[0], curBG[1], curBG[2] );
//TCanvas* mcVar = getUpDownVarsCanvas(bkgSysVarsUpAddSignal[0], bkgSysVarsUpAddSignal[bg+3], bkgSysVarsDownAddSignal[bg+3], 100, 1 + 3*(  bkgSysVarsDownAddSignal[bg+3]->Integral()/ bkgSysVarsDownAddSignal[0]->Integral() - 1 ), 1 + 3*(bkgSysVarsUpAddSignal[bg+3]->Integral()/bkgSysVarsUpAddSignal[0]->Integral() - 1) );
//string mc_name = bkgSysVarsUpAddSignal[bg+3]->GetName();
//bkgSysVarsUpAddSignal[bg+3]->SetName((mc_name+"_Control_vs_Data").c_str());
///TCanvas* dataMC = getUpDownVarsCanvas(WpT_Reco_Data, bkgSysVarsUpAddSignal[bg+3], bkgSysVarsDownAddSignal[bg+3], 100, 1 - 0.5*(  bkgSysVarsDownAddSignal[bg+3]->Integral()/ WpT_Reco_Data->Integral() - 1 ), 1 + 2*(bkgSysVarsUpAddSignal[bg+3]->Integral()/WpT_Reco_Data->Integral() - 1) );

//TString filename = Form("plotBook_BG_%s_%iTeV.pdf", channel.c_str(), sqrts); 
//varFraction->Print(filename, "pdf");
//covar->Print(filename, "pdf");
//if (bg == 0 ) varFraction->Print(filename+"(", "pdf");
//else varFraction->Print(filename, "pdf");
//mcVar->Print(filename, "pdf");
//dataMC->Print(filename, "pdf");
//if (bg == listBG.size() - 1) covar->Print(filename+")", "pdf");
//if (bg == 2 - 1) covar->Print(filename+")", "pdf");
//else covar->Print(filename, "pdf");


//delete covar;
//delete varFraction;
//delete mcVar;
//delete dataMC;


}

//err_BackgroundUp->Print("all");

//************************************************** UNFOLDING *****************************************************************


RooUnfoldResponse *responseM_data;
responseM_data = new RooUnfoldResponse(WpT_Reco_MC, WpT_Truth_MC, mig_hist,"WpT_UNFOLD","WpT_UNFOLD");

RooUnfoldBayes unfoldDATA (responseM_data,   WpT_Reco_Data, 6);
TH1D* unfolded_data = (TH1D*) unfoldDATA.Hreco();

//TH1D* unfolded_data_noBG = (TH1D*) unfoldDATA_noBG.Hreco();


/*
 

//write2HistosRatio(WpT_Reco_Data, WpT_Reco_MC, Form("Wpt_Data_vs_MCtruth_%s_%iTeV", channel.c_str(), sqrts), "Unfolded Data", "MC truth", 0, 0);

write2HistosRatio(unfolded_data, WpT_Truth_MC, Form("Wpt_Data_unfold_vs_MCtruth_%s_%iTeV", channel.c_str(), sqrts), "Unfolded Data", "MC truth", 0, 0);
write2HistosRatio(unfolded_data_noBG, WpT_Truth_MC, Form("Wpt_Data_noBG_vs_MCtruth_%s_%iTeV", channel.c_str(), sqrts), "Unfolded Data", "MC truth", 0, 0);

*/
//************************************************** End of UNFOLDING *****************************************************************

//************************************************** Recoil uncertainties *****************************************************************



//cout << "channel:   " <<channel << endl;
string Hname   = hDistr ;
string DirID = Form("W%sSelection", channel.c_str()) ;

//string recoilSystVarsPath = pathToSampleDir + Form("pTWanalysis_ptw%s_MC_%iTeV/RecoilVar/", channel.c_str(), sqrts);

vector<TH1*> recoil_VarsUp;
vector<TH1*> recoil_VarsDown;
vector <TH1*> recoil_VarsAverage, recoil_StatAverage, recoil_SystAverage;
vector<TH1*> recoil_StatUp, recoil_StatDown, recoil_SET, recoil_SystUp, recoil_SystDown;
double bin5quad =0;
string hup, hdown;
//vector<TH1*> getSysVarFromFiles(string path, string fileList, string dirname, string hname) {

recoil_VarsUp = getRecoilSystematics(channel.c_str(), sqrts, 1, hDistr);
recoil_VarsDown = getRecoilSystematics(channel.c_str(), sqrts, 0, hDistr);

if (recoil_VarsUp.size() != recoil_VarsDown.size()) cout << "Something's wrong. Up and Down arrays have different length." << endl;
for (int var = 0; var < recoil_VarsUp.size(); var ++) {
  recoil_VarsUp[var]->Add(WpT_Reco_MC, -1.); 
  recoil_VarsDown[var]->Add(WpT_Reco_MC, -1.); 
  recoil_VarsAverage.push_back( getAverageVar(recoil_VarsUp[var], recoil_VarsDown[var], WpT_Reco_MC) );

//sort categories 
  
hup = recoil_VarsUp[var]->GetName();
hdown = recoil_VarsDown[var]->GetName();
if (( (hup).find("Recoil_RESPONSE")!= std::string::npos) || (hup.find("Recoil_RESOLUTION")!= std::string::npos) )  recoil_StatUp.push_back(recoil_VarsUp[var]);
if (((hdown).find("Recoil_RESPONSE")!= std::string::npos) || (hdown.find("Recoil_RESOLUTION")!= std::string::npos) )  recoil_StatDown.push_back(recoil_VarsDown[var]);


if (((hup).find("SET_SYS")!= std::string::npos) )  recoil_SET.push_back(recoil_VarsUp[var]);

if (((hup).find("Recoil_SYS")!= std::string::npos) )  recoil_SystUp.push_back(recoil_VarsUp[var]);
if (((hdown).find("Recoil_SYS")!= std::string::npos) )  recoil_SystDown.push_back(recoil_VarsDown[var]);

}

for (int var = 0; var < recoil_StatUp.size(); var ++) recoil_StatAverage.push_back( getAverageVar(recoil_StatUp[var], recoil_StatDown[var], WpT_Reco_MC) );
for (int var = 0; var < recoil_SystUp.size(); var ++) recoil_SystAverage.push_back( getAverageVar(recoil_SystUp[var], recoil_SystDown[var], WpT_Reco_MC) );




TH1* err_recoilAverage = GetQuadSum (WpT_Reco_MC, recoil_VarsAverage, 1, 0); 
TH1* err_recoilDown = GetQuadSum (WpT_Reco_MC, recoil_VarsDown, 1, 0); 
TH1* err_recoilUp = GetQuadSum (WpT_Reco_MC, recoil_VarsUp, 1, 0); 

TH1* err_recoilSET = GetQuadSum (WpT_Reco_MC, recoil_SET, 1, 0); 

TH1* err_StatAverage = GetQuadSum (WpT_Reco_MC, recoil_StatAverage, 1, 0); 
TH1* err_recoilStatDown = GetQuadSum (WpT_Reco_MC, recoil_StatDown,1, 0); 
TH1* err_recoilStatUp = GetQuadSum (WpT_Reco_MC, recoil_StatUp, 1, 0); 




///WpT_Reco_MC->Print("range");
//err_recoilDown->Print("range");
//err_recoilAverage->Print("range");
err_vector.push_back(err_recoilDown);


//err_recoilStatTot->Add(err_recoilStatUp);
//for (int n; n < err_recoilStatTot->GetNbinsX(); n++) err_recoilStatTot->SetBinContent(n, (err_recoilStatTot->GetBinContent(n) )/2);


string mcDownSystVarsFileName = Form("/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/v20190321_fballi_pTWvariations/pTWanalysis_ptw%s_MC_%iTeV/RecoilVar/%s_varRESOLUTION_SYS_DOWNbin1.root", channel.c_str(), sqrts, mcFileName.c_str());
TFile* mcDownSystVarsFile = new TFile(mcDownSystVarsFileName.c_str());
TH1D* hDownSystVars = (TH1D*) mcDownSystVarsFile->Get(Form("W%sSelection/%s", channel.c_str(), hDistr.c_str()));


//err_recoilStatTot->Print("all");
//hDownSystVars->Print("all");

//************************************************** Plotbook generation for the recoil uncertainties *****************************************************************
/*
for(unsigned int var=0; var<2; var++) {    

TCanvas* covar = getUpDownCovCorrCanvas(WpT_Reco_MC, recoil_StatUp[var], recoil_StatDown[var] );
//TCanvas* mcVar = getUpDownVarsCanvas(WpT_Reco_MC, recoil_StatUp[var],recoil_StatDown[var], 100, 1 + 3*(  recoil_StatUp[var]->Integral()/ WpT_Reco_MC->Integral() - 1 ), 1 + 3*(recoil_StatUp[var]->Integral()/WpT_Reco_MC->Integral() - 1) );
string mc_name = recoil_StatUp[var]->GetName();
bkgSysVarsUpAddSignal[var]->SetName((mc_name+"_Control_vs_Data").c_str());
//TCanvas* dataMC = getUpDownVarsCanvas(WpT_Reco_Data, recoil_StatUp[var], recoil_StatDown[var], 100, 1 - 0.5*( recoil_StatUp[var]->Integral()/ WpT_Reco_Data->Integral() - 1 ), 1 + 2*(recoil_StatUp[var]->Integral()/WpT_Reco_Data->Integral() - 1) );

TString filename = Form("plotBook_Recoil_%s_%iTeV.pdf", channel.c_str(), sqrts); 


if (var == 0 ) mcVar->Print(filename+"(", "pdf");
else mcVar->Print(filename, "pdf");
dataMC->Print(filename, "pdf");
//if (bg == listBG.size() - 1) covar->Print(filename+")", "pdf");
if (var == 2 - 1) covar->Print(filename+")", "pdf");
else covar->Print(filename, "pdf");


//delete covar;
//delete mcVar;
//delete dataMC;


}
*/

//************************************************** End of recoil uncertainties *****************************************************************

//************************************************** leptonCalyb Systematics *****************************************************************

TH1* err_lCaliblAverage;
TH1* err_lCalibDown;
TH1* err_lCalibUp;
vector<TH1*> lCalib_Syst_Up;
vector<TH1*> lCalib_Syst_Down;
vector <TH1*> lCalib_Syst_Average;

if (channel == "minusenu" || channel == "plusenu") {
 lCalib_Syst_Up = getLeptonCalibSyst(channel.c_str(), sqrts, 1, hDistr);
 lCalib_Syst_Down = getLeptonCalibSyst(channel.c_str(), sqrts, 0, hDistr);
 lCalib_Syst_Average;

for (int var = 0; var < lCalib_Syst_Up.size(); var ++ ) lCalib_Syst_Average.push_back( getAverageVar(lCalib_Syst_Up[var], lCalib_Syst_Down[var],WpT_Reco_MC));

cout << "lCalib_Syst_Average.size(): " << lCalib_Syst_Average.size() << endl;


err_lCaliblAverage = GetQuadSum (WpT_Reco_MC, lCalib_Syst_Average, 1, 0); 
err_lCalibDown = GetQuadSum (WpT_Reco_MC, lCalib_Syst_Down, 1, 0); 
err_lCalibUp = GetQuadSum (WpT_Reco_MC, lCalib_Syst_Up, 1, 0); 

err_vector.push_back(err_lCaliblAverage);
}


//************************************************** End of ECalyb Systematics *****************************************************************
//************************************************** SF Systematics *****************************************************************

TH1* err_sfAverage;
TH1* err_sfDown;
TH1* err_sfUp;

vector<TH1*> sf_Syst_Up = getSFSystematics(channel.c_str(), sqrts, 1, hDistr);
vector<TH1*> sf_Syst_Down = getSFSystematics(channel.c_str(), sqrts, 0, hDistr);
vector <TH1*> sf_Syst_Average;
for (int var = 0; var < sf_Syst_Up.size(); var ++ ) sf_Syst_Average.push_back( getAverageVar(sf_Syst_Up[var], sf_Syst_Down[var],WpT_Reco_MC) );
cout << "sf_Syst_Average.size(): " << sf_Syst_Average.size() << endl;


err_sfAverage = GetQuadSum (WpT_Reco_MC, sf_Syst_Average, 1, 0); 
err_sfDown = GetQuadSum (WpT_Reco_MC, sf_Syst_Down, 1, 0); 
err_sfUp = GetQuadSum (WpT_Reco_MC, sf_Syst_Up, 1, 0); 

err_vector.push_back(err_sfAverage);

//************************************************** End of SF Systematics *****************************************************************




//**************************************************            Chi2       *****************************************************************

//std::vector<TH2D*> covMatrices;

//covMatrices.push_back(getStatCovariance(WpT_Reco_Data,0));
//covMatrices.push_back(getStatCovariance(WpT_Reco_MC,0));
//covMatrices.push_back(getSystCovariance((TH1D*) err_Tot));
//covMatrices.push_back(getSystCovariance((TH1D*) err_BackgroundDown));
//double chi2 = getChi2(WpT_Reco_Data, WpT_Reco_MC, getTotCovariance(covMatrices));
//cout << "chi2 = " << chi2 << endl;
//**************************************************          End of  Chi2       *****************************************************************
//**************************************************            Writing into file       *****************************************************************



TH1D* err_Tot = GetQuadSum(WpT_Reco_MC, err_vector, 1, 0);
err_Tot->Print();

TH1D* bg_fraction = (TH1D*) bkgSumNom->Clone("bg_fraction");
bg_fraction->Divide(err_BackgroundAverage);

//TFile *f2D = new TFile(Form("subtr_data1718_WZ_lowMu_W%s_%iTeV.root", channel.c_str(), sqrts),"recreate");
TFile *f2D = new TFile(Form("subtr_data1718_WZ_lowMu_W%s_%iTeV_%s.root", channel.c_str(), sqrts, hDistr.c_str()),"recreate");


bg_fraction->Write();
WpT_Reco_Data_wBG->Write(Form("%s_Data_withBG",Hname.c_str()));
WpT_Reco_Data->Write(Hname.c_str());




unfolded_data->Write("unfolded_Data");
WpT_Truth_MC->Write("WpT_Truth_MC");
WpT_Reco_MC->Write(hDistr.c_str());

err_BackgroundUp->Write("err_BackgroundUp");
err_BackgroundDown->Write("err_BackgroundDown");
err_BackgroundAverage->Write("err_BackgroundAverage");



err_sfAverage->Write("err_sfAverage");
err_sfDown->Write("err_sfDown");
err_sfUp->Write("err_sfUp");

err_recoilUp->Write("err_recoilUp");
err_recoilDown->Write("err_recoilDown");
err_recoilAverage->Write("err_recoilAverage");

err_recoilSET->Write("err_recoilSET");

err_recoilStatDown->Write("err_recoilStatDown");
err_recoilStatUp->Write("err_recoilStatUp");
err_StatAverage->Write("err_recoilStatAverage");

err_Tot->Write("err_Tot");

  TDirectory *BG = f2D->mkdir("BackGroundVars");
  BG->cd();
  gDirectory->pwd();



for (int var = 0; var < bkgSysVarsUp.size() ; var++) {
   bkgSysVarsUp[var]->Write();
   bkgSysVarsDown[var]->Write();
  cout << "histo " <<   bkgSysVarsDown[var]->GetName() << " written" << endl;
  delete bkgSysVarsUp[var];
  delete bkgSysVarsDown[var];

}

  TDirectory *BGsub = f2D->mkdir("DataSubtrBackrounds");
  BGsub->cd();
  gDirectory->pwd();

for (int var = 0; var < bkgSysVarsUp.size() ; var++) {
   DataMinusbkgUp[var]->Write();
   DataMinusbkgDown[var]->Write();
  cout << "histo " <<   DataMinusbkgDown[var]->GetName() << " written" << endl;
  delete DataMinusbkgUp[var];
  delete DataMinusbkgDown[var];

}

  TDirectory *BGu = f2D->mkdir("BackGroundUncertainties");
  BGu->cd();
  gDirectory->pwd();
  
  for (int var = 0; var < bkgVarsAverage.size() ; var++) {
   bkgVarsAverage[var]->Write();
  cout << "histo " <<   bkgVarsAverage[var]->GetName() << " written" << endl;
  delete bkgVarsAverage[var];

}

  TDirectory *recoil = f2D->mkdir("HRecoilVars");
  recoil->cd();
  gDirectory->pwd();

for (int var = 0; var < recoil_VarsUp.size() ; var++) {
   recoil_VarsUp[var]->Write();
   recoil_VarsDown[var]->Write();
  cout << "histo " <<   recoil_VarsUp[var]->GetName() << " written" << endl;
  delete recoil_VarsUp[var];
  delete recoil_VarsDown[var];

}

  TDirectory *sfvars = f2D->mkdir("SFVars");
  sfvars->cd();
  gDirectory->pwd();

for (int var = 0; var < sf_Syst_Up.size() ; var++) {
   sf_Syst_Up[var]->Write();
   sf_Syst_Down[var]->Write();
  cout << "histo " <<   sf_Syst_Up[var]->GetName() << " written" << endl;
  delete sf_Syst_Up[var];
  delete sf_Syst_Down[var];

}

  TDirectory *lepRecoil = f2D->mkdir("LeptonCalibVars");
  lepRecoil->cd();
  gDirectory->pwd();


if (channel == "minusenu" || channel == "plusenu") {
err_lCaliblAverage->Write("err_eCaliblAverage");
err_lCalibDown->Write("err_eCalibDown");
err_lCalibUp->Write("err_eCalibUp");

for (int var = 0; var < lCalib_Syst_Up.size() ; var++) {
   lCalib_Syst_Up[var]->Write();
   lCalib_Syst_Down[var]->Write();
  cout << "histo " <<   lCalib_Syst_Up[var]->GetName() << " written!!" << endl;
  delete lCalib_Syst_Up[var];
  delete lCalib_Syst_Down[var];

}

}

//for (int i; i < bkgSysVars.size(); i ++) bkgSysVars[i]->Write();

f2D->Close();
mcFile->~TFile();
dataFile->~TFile();

//delete f2D;
//write2HistosRatio(WpT_Reco_Data, WpT_Reco_MC, Form("Wpt_Data_MC_%s_%iTeV", channel.c_str(), sqrts), "Data - BG", "MC signal", 0, 0);
//write2HistosRatio(WpT_Reco_Data_noBG, WpT_Reco_MC, Form("Wpt_Data_MC_%s_%iTeV_noBG", channel.c_str(), sqrts), "Data - BG", "MC signal", 0, 0);
//write2HistosRatio((TH1D*) err_recoilDown, (TH1D*) err_recoilUp, Form("Sys_err_%s_%iTeV", channel.c_str(), sqrts), "Up", "Down", 0, 0);


}
