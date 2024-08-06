add_library(Yaml aliascontent emitter emitterutils iterator node ostream parserstate scalar scanscalar scantoken simplekey tag conversion emitterstate exp map null parser regex scanner scantag sequence stream)
target_compile_options(Yaml PUBLIC -Werror -Wall -Wextra)
