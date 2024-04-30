
NPERJOB=1000000

# Data 2015

genConfig.sh -c dimuons_data15_stdm12.list -a diMuons/zmumu_DATA_13TeV.config \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.list -v prod_dimuons  -n ${NPERJOB}

genConfig.sh -c dimuons_data15_stdm3.list -a diMuons/zmumu_DATA_13TeV.config \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_dimuons  -n ${NPERJOB}

# Submit

launchConfig.sh -c dimuons_data15_stdm12.list
launchConfig.sh -c dimuons_data15_stdm3.list

