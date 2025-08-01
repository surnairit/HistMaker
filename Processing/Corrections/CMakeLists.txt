include_directories(.)
add_library(Corrections RecoilCalibration ChargeFlip LocalSF SmearingTool ResMuon ResElectron RecoilSmear ZvtxWeight PvLepWeight GeneratorSysRC RecoilDistributionWMassCombine_1GeV ONNXWrapper)
target_link_libraries(Corrections PUBLIC ROOT::Core ROOT::Physics Utils)
target_compile_options(Corrections PUBLIC -Werror -Wall -Wextra)

