add_library(UserAnalysis UserBase UserAnalysis Example RecoilCalibHistos MicroTreeMaker TruthAnalysis IsolationEfficiencyAnalysis TestUserAnalysis)
target_link_libraries(UserAnalysis PUBLIC ROOT::Core)
target_compile_options(UserAnalysis PUBLIC -Werror -Wall -Wextra)

