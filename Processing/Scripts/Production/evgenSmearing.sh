
genConfig.sh -c commands_smearing_wlnu_LHC.list -a EvgenSmearing/wenuanalysis_smearing_Atlas7TeV.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/evgen_combi_7TeV_W.list -m "--isMC 1 --sqrts 7"
launchConfig.sh -c commands_smearing_wlnu_LHC.list

genConfig.sh -c commands_pty_wlnu_LHC.list -a EvgenSmearing/wenuanalysis_pty.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/evgen_combi_7TeV_W.list -m "--isMC 1 --sqrts 7"
launchConfig.sh -c commands_pty_wlnu_LHC.list

genConfig.sh -c commands_pty_zll_LHC.list -a EvgenSmearing/zeeanalysis_pty.config -s ${WZDIR}/Inputs/Lists_${HMSITE}/evgen_combi_7TeV_Z.list -m "--isMC 1 --sqrts 7"
launchConfig.sh -c commands_pty_zll_LHC.list
