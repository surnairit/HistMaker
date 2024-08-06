add_library(ReweightingTools LineShapeTool LineShape GaugeBoson Constants PtYMReweightingTool AiReweightingTool genericweight)
target_link_libraries(ReweightingTools PUBLIC ROOT::Core)
target_compile_options(ReweightingTools PUBLIC -Werror -Wall -Wextra)

