include_directories(../Corrections)
add_library(EventLoop EventLoop CutManager ConfigTool Selector ElectronSelector MuonSelector EventSelector HistManager TransientTree TruthSelector MultiJetModules MiniTreeSysNameGetter JetSelector)
target_link_libraries(EventLoop PUBLIC ROOT::Core ROOT::Hist ROOT::Tree ROOT::TreePlayer Common Corrections Utils Yaml)
target_compile_options(EventLoop PUBLIC -Werror -Wall -Wextra)

# ROOT dictionary
# ROOT_GENERATE_DICTIONARY(EventLoop_dict TLorentzVector.h TCut.h MODULE EventLoop LINKDEF LinkDef.h)
