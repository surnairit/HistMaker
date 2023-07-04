
genConfig.sh -c commands_smearing_wlnu_D0mode2.list -a EvgenSmearing/wenuanalysis_smearing_D02TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/evgen_combi_2TeV_W.list -m "--isMC 1 --sqrts 2"
launchConfig.sh -c commands_smearing_wlnu_D0mode2.list

genConfig.sh -c commands_smearing_wlnu_D0mode3.list -a EvgenSmearing/wenuanalysis_smearing_D02TeV_mode3.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/evgen_combi_2TeV_W.list -m "--isMC 1 --sqrts 2"
launchConfig.sh -c commands_smearing_wlnu_D0mode3.list
