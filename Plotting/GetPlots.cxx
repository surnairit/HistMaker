#include "../Processing/EventLoop/StdArg.hpp"
#include "ChannelHistos.h"
#include "AtlasStyle.h"
#include <vector>
#include <string>
#include <sstream>
#include <iostream>

using namespace std;

vector<string> parceStringVector(string input){
  vector<string> parsed;
  parsed.clear();

  std::stringstream ss(input);
  while( ss.good() ){

    string substr;
    getline( ss, substr, ',' );
    parsed.push_back( substr );
  }
  return parsed;
}


int main(int argc, char **argv) {
cout << "Starting GetPlots ver. 0.1...";

  SetAtlasStyle();


//Setting default values
  string inputpath   = "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms/pTWvariations_2019_v02.7/";
  string outputpath   = "Production/";
  vector <string> observables = {"lPt_cut7","SET_cut7","SETUE_cut7","lEta_cut7","mT_cut7","met_cut7","WpT_Reco_cut7"};
  vector <string> channels = {"plusenu", "minusenu", "plusmunu", "minusmunu"};
  vector <int> energies = {5,13}; 
  bool doNominalCP = 0;
  bool doSystematicCP = 1;
  bool doBackgroundSubtraction = 0;

  // parse the command line                                                                                                                                                                                          
  StdArg arg(argc,argv);

  arg.keys << "--out" << "--in" << "--channel" << "--obs" << "--sqrts" << "--mode" ;;
  arg.Process();


  if ( arg.Key("--out") )    outputpath                    = arg.Get<string>("--out");
  if ( arg.Key("--in") )    inputpath                      = arg.Get<string>("--in");

  if ( arg.Key("--channel") )    channels                 = parceStringVector(arg.Get<string>("--channel"));
  if ( arg.Key("--obs") )    observables                   = parceStringVector(arg.Get<string>("--obs"));
  if ( arg.Key("--sqrts") )    {
    energies.clear();
    energies.push_back(atoi(arg.Get<string>("--sqrts").c_str()));
  }
  if ( arg.Key("--mode") )    {
    if (arg.Get<string>("--mode") == "dobkg") {doBackgroundSubtraction =1;doSystematicCP = 0;}
      else if (arg.Get<string>("--mode") == "donom") { doNominalCP = 1; doSystematicCP = 0;}
        else if (arg.Get<string>("--mode") == "dosyst") doSystematicCP = 1;
    }

  // summarize 

  cout << " - Path to input files: " << inputpath << endl;
  cout << " - Path to output: " << outputpath << endl;

  if (doNominalCP) cout << " - Producing nominal control plots. " <<  endl;
  if (doSystematicCP) cout << " - Producing control plots with systematics. " << endl;
  if (doBackgroundSubtraction) cout << " - Producing background-subtracted data histos. "  << endl;
  cout << " - Channels: " ;
  for (int i = 0; i < channels.size(); i++) cout << "W"<<channels[i] << " ";
  cout << endl;
  cout << " - Observables: " ;
  for (int i = 0; i < observables.size(); i++) cout << observables[i] << " ";
  cout << endl;
  cout << " - Energies: ";
  for (int i = 0; i < energies.size(); i++) cout << energies[i] << " ";
  cout << endl;	



  for (int chan = 0; chan < channels.size(); chan++ ) {
    for (int en = 0; en < energies.size(); en++) {
      for(int diag = 0; diag < observables.size(); diag++) {
        ChannelHistos wpmu13 (channels[chan], energies[en], observables[diag], inputpath, outputpath);
        if (doSystematicCP) wpmu13.makeSysPlots();
        if (doNominalCP) wpmu13.makeNoSysPlots();
        if (doBackgroundSubtraction) wpmu13.printStuff();
      }
    }
  }  

  
  return 0;

}
