
NPERJOB=1000000

# Data 2015

# ... run with default config (MUON_KINTYPE : CMB by default)

genConfig.sh -c dimuons_data15_stdm12_cmb.list -a diMuons/zmumu_DATA_13TeV.config \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.list -v prod_dimuons_cmb  -n ${NPERJOB}

genConfig.sh -c dimuons_data15_stdm3_cmb.list -a diMuons/zmumu_DATA_13TeV.config \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_dimuons_cmb -n ${NPERJOB}

# ... run with MUON_KINTYPE : ID

genConfig.sh -c dimuons_data15_stdm12_id.list -a diMuons/zmumu_DATA_13TeV.config \
    -r "MUON_KINTYPE : ID" \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.list -v prod_dimuons_id  -n ${NPERJOB}

genConfig.sh -c dimuons_data15_stdm3_id.list -a diMuons/zmumu_DATA_13TeV.config \
    -r "MUON_KINTYPE : ID" \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_dimuons_id  -n ${NPERJOB}

# ... run with MUON_KINTYPE : MS

genConfig.sh -c dimuons_data15_stdm12_ms.list -a diMuons/zmumu_DATA_13TeV.config \
    -r "MUON_KINTYPE : MS" \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM12_BphysLS_v06.list -v prod_dimuons_ms  -n ${NPERJOB}

genConfig.sh -c dimuons_data15_stdm3_ms.list -a diMuons/zmumu_DATA_13TeV.config \
    -r "MUON_KINTYPE : MS" \
    -s $WZDIR/Inputs/Lists_LYON_xrootd/data15_13TeV.AllYear.STDM3_PhysicsMain_v06.list -v prod_dimuons_ms  -n ${NPERJOB}

# Submit

launchConfig.sh -c dimuons_data15_stdm12_cmb.list
launchConfig.sh -c dimuons_data15_stdm3_cmb.list

launchConfig.sh -c dimuons_data15_stdm12_id.list
launchConfig.sh -c dimuons_data15_stdm3_id.list

launchConfig.sh -c dimuons_data15_stdm12_ms.list
launchConfig.sh -c dimuons_data15_stdm3_ms.list

