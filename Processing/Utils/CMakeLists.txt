add_library(Utils TLVUtils AiMoments ParamMC ValidTuple)
target_link_libraries(Utils PUBLIC ROOT::Core)
target_compile_options(Utils PUBLIC -Werror -Wall -Wextra)

