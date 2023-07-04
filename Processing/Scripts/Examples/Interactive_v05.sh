
# run this from a clean directory, preferable outside of the HistMaker area

# default di-muon analysis on short STDM3, STDM12 files

HistMaker --config $WZDIR/Config/diMuons/zmumu_DATA_13TeV.config --inputs $WZDIR/Inputs/Samples_lyon_xrootd/test_STDM3.txt --outfile output_stdm3.root
HistMaker --config $WZDIR/Config/diMuons/zmumu_DATA_13TeV.config --inputs $WZDIR/Inputs/Samples_lyon_xrootd/test_STDM12.txt --outfile output_stdm12.root

