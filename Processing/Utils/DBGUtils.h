#ifndef DBGUtils_h
#define DBGUtils_h

#define WHEREAMI()                                                          \
    std::cout << std::endl                                                  \
              << "DEBUG: " << __FUNCTION__ << " (" << __FILE__ << ", line " \
              << __LINE__ << ")" << std::endl

#define WHEREAMI_INFO()                                                    \
    std::cout << std::endl                                                 \
              << "INFO: " << __FUNCTION__ << " (" << __FILE__ << ", line " \
              << __LINE__ << ")" << std::endl

#endif
