#include "examples/BkgSubtrVars.C"
#include "../scripts/plot_WpT.C"


int plotChannels() {


  std::vector<std::string> observables;
  
/*  observables.push_back("elPt_cut7");
  observables.push_back("elEta_cut7");
  observables.push_back("muPt_cut7");
  observables.push_back("muEta_cut7");
  observables.push_back("met_cut7");
  observables.push_back("mT_cut7");
  observables.push_back("SET_cut7");
  observables.push_back("SETUE_cut7");
  */
  observables.push_back("WpT_Reco_cut7");

///  observables.push_back("WpT_Reco_cut7");


std::string channels[4] = {"plusenu", "minusenu", "plusmunu", "minusmunu" };

int energies[2] = {5, 13};

for (int chan = 0; chan < 2; chan++ ) {
    for (int en = 0; en < 1; en++) {
        for (int distr = 0; distr < observables.size(); distr ++ ) {
        if ( ( channels[chan] == "minusmunu" || channels[chan] == "plusmunu" ) && (observables[distr] == "elPt_cut7" || observables[distr] ==  "elEta_cut7") ) continue;
        if ( ( channels[chan] == "minusenu" || channels[chan] == "plusenu" ) && (observables[distr] == "muPt_cut7" ||observables[distr] == "muEta_cut7") ) continue;

       //    BkgSubtrVars(Form("%s", channels[chan].c_str()), energies[en], observables[distr]);
           plot_WpT (Form("%s", channels[chan].c_str()), energies[en],observables[distr]);
        }
    }
}

//getPathToSampleDir("plusmunu", 13);
//getSFSystematics("plusmunu", 5, 1);
//getLeptonCalibSyst("plusenu", 5, 1);
//getElecCalibSyst("minusenu", 5, 0);

//BkgSubtrVars("plusmunu", 13, "muPt_cut7");
//plot_WpT ("plusenu", 13 );



    return 0;
}
