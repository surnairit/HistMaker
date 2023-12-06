add_library(UserAnalysis UserBase UserAnalysis Example RecoilCalibHistos MicroTreeMaker TruthAnalysis)
target_link_libraries(UserAnalysis PUBLIC ROOT::Core)

