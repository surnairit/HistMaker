add_library(Reweighters Reweighter TestReweighter BosonMassReweighter LineShapeReweighter PDFReweighter BootstrapReweighter SFReweighter RecoilCalibReweighter ElecCalibReweighter ptweight)
target_link_libraries(Reweighters PUBLIC ROOT::Core)
target_compile_options(Reweighters PUBLIC -Werror -Wall -Wextra)

