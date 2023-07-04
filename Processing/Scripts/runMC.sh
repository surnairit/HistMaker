
./bin/HistMaker --config allChannels.config --inputs mc_Wpmunu_lowMu_5TeV.txt --isMC false --outfile mcWpmunu.root
./bin/HistMaker --config allChannels.config --inputs mc_Wmmunu_lowMu_5TeV.txt --isMC false --outfile mcWmmunu.root
./bin/HistMaker --config allChannels.config --inputs mc_Wmenu_lowMu_5TeV.txt --isMC false --outfile mcWmenu.root

./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV.txt --isMC false --outfile mcZmumu.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV_TC0.txt --isMC false --outfile mcZmumu_TCmu0.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV_TC1.txt --isMC false --outfile mcZmumu_TCmu1.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV_TC2.txt --isMC false --outfile mcZmumu_TCmu2.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV_TC3.txt --isMC false --outfile mcZmumu_TCmu3.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_5TeV_TC4.txt --isMC false --outfile mcZmumu_TCmu4.root

mc16_13TeV.361106.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zee.Tree2017lowmu.e3601_e5984_s3126_r10244_r10210.root
mc16_13TeV.361107.PowhegPythia8EvtGen_AZNLOCTEQ6L1_Zmumu.Tree2017lowmu.e3601_e5984_s3126_r10244_r10210.root

./bin/HistMaker --config allChannels.config --inputs mc_Zee_lowMu_13TeV.txt --isMC false --outfile mcZee_13TeV.root
./bin/HistMaker --config allChannels.config --inputs mc_Zmumu_lowMu_13TeV.txt --isMC false --outfile mcZmumu_13TeV.root
