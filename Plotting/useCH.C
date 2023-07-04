#include "ChannelHistos.cxx"

using namespace std; 


int useCH () {

//string tag = "_0122";
//TFile *output = new TFile(Form("DataMChistos_%s.root", tag.c_str()),"recreate");

vector <std::string > observables;

//std::ofstream outfile("file.txt");
//Tee output(std::cout, outfile);

//freopen( "plotting_log.txt", "w", stdout );
//for (int k = 1; k < 7; k++) observables.push_back(Form("SETUE_uT%i_cut7",k));

//  cout << "observables[0]" << observables[0] << endl;
/*
  observables.push_back("lPt_cut7");
  observables.push_back("SET_cut7");

  observables.push_back("SETUE_cut7");
  
  observables.push_back("lEta_cut7");

  observables.push_back("mT_cut7");
  observables.push_back("met_cut7");
*/
  observables.push_back("WpT_Reco_cut7");
 

//ChannelHistos wpmu13 ("minusenu", 5, "WpT_Reco_cut7", "/sps/atlas/k/khandoga/v20190927_mykhando_pTWvariations_Ai_rew/", "test" );	
//wpmu13.printStuff();

//ChannelHistos wpmu13 ("plusenu", 5, observables[diag], "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/from_Artur/01/", "pT_only_rew" );


std::string channels[4] = {"plusenu", "minusenu", "plusmunu", "minusmunu" };

int energies[2] = {5, 13};

for (int chan = 0; chan < 1; chan++ ) {
    for (int en = 1; en < 2; en++) {
  		for(int diag = 0; diag < observables.size(); diag++) {
	 		ChannelHistos wpmu13 (channels[chan], energies[en], observables[diag] );

	   	wpmu13.makeSysPlots("");
  /*
      wpmu13.makeNoSysPlots("_0122");

      output->cd();
      wpmu13.giveDataMCratio(1)->Write(Form("DataMCratio_%s_W%s_%iTeV",channels[chan].c_str(), observables[diag].c_str(),energies[en]));
      wpmu13.giveMCwithBGs(1)->Write(Form("MC_%s_W%s_%iTeV",channels[chan].c_str(), observables[diag].c_str(),energies[en]));
     wpmu13.giveData()->Write(Form("Data_%s_W%s_%iTeV",channels[chan].c_str(), observables[diag].c_str(),energies[en]));
*/
//	
		}

	}
}



//output->Close();
//delete output;


/*
for(int diag = 0; diag < observables.size(); diag++) {

ChannelHistos minusenu_v02 ("minusenu", 5, observables[diag], "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/wmenu_5TeV/10/v20191007_mykhando_pTWvariations/", "Ai_only_rew_v02" );
minusenu_v02.makeNoSysPlots();
ChannelHistos minusenu_v01 ("minusenu", 5, observables[diag], "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/v20190927_mykhando_pTWvariations_Ai_rew/", "Ai_only_rew" );
minusenu_v01.makeNoSysPlots();

ChannelHistos plusenu_v02 ("plusenu", 5, observables[diag], "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/from_Artur/10_v02/", "Ai_only_rew_v02" );
plusenu_v02.makeNoSysPlots();
ChannelHistos plusenu_v01 ("plusenu", 5, observables[diag], "/eos/atlas/atlascerngroupdisk/phys-sm/LowMu2017WZ/histograms_mykola/from_Artur/10/", "Ai_only_rew" );
plusenu_v01.makeNoSysPlots();

}
*/

return 0;

}



