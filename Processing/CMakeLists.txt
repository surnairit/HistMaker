cmake_minimum_required(VERSION 3.10)

project(HistMaker
   VERSION 0.1
   LANGUAGES CXX)

# specify the C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Locate the ROOT package and define a number of useful targets and variables.
find_package(ROOT 6.18 CONFIG REQUIRED)
include_directories(${CMAKE_CURRENT_SOURCE_DIR} ${ROOT_INCLUDE_DIRS})
include(${ROOT_USE_FILE})

# set optimisation level
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3")

# debug
set(CMAKE_CXX_FLAGS_DEBUG "-g")

# for having access to the latest commit hash inside the code
# Get the current working branch
execute_process(
   COMMAND git rev-parse --abbrev-ref HEAD
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_BRANCH
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# Get the latest commit hash
execute_process(
   COMMAND git rev-parse HEAD
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_COMMIT_HASH
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# Get the latest tag
execute_process(
   COMMAND git describe --tags --abbrev=0 --always
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_TAG
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# for having access to the latest commit hash inside the code
# Get the current working branch
execute_process(
   COMMAND git rev-parse --abbrev-ref HEAD
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_BRANCH
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# Get the latest commit hash
execute_process(
   COMMAND git rev-parse HEAD
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_COMMIT_HASH
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# Get the latest tag
execute_process(
   COMMAND git describe --tags --abbrev=0 --always
   WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
   OUTPUT_VARIABLE GIT_TAG
   OUTPUT_STRIP_TRAILING_WHITESPACE)

# main executable
add_executable(HistMaker EventLoop/HistMaker)
target_link_libraries(HistMaker PUBLIC Common Corrections EventLoop Reweighters ReweightingTools UserAnalysis Utils Yaml ${CMAKE_CURRENT_SOURCE_DIR}/Corrections/onnx/lib/libonnxruntime.so)
target_compile_definitions(HistMaker PRIVATE "-DGIT_COMMIT_HASH=\"${GIT_COMMIT_HASH}\"")
target_compile_definitions(HistMaker PRIVATE "-DGIT_BRANCH=\"${GIT_BRANCH}\"")
target_compile_definitions(HistMaker PRIVATE "-DGIT_TAG=\"${GIT_TAG}\"")
set_target_properties(HistMaker PROPERTIES LINKER_LANGUAGE CXX)
target_compile_options(HistMaker PUBLIC -Werror -Wall -Wextra)

# additional binaries
add_executable(skim Utils/skim)
target_link_libraries(skim PUBLIC ROOT::RIO ROOT::ROOTDataFrame)
set_target_properties(skim PROPERTIES LINKER_LANGUAGE CXX)
target_compile_options(skim PUBLIC -Werror -Wall -Wextra)

# add the individual libraries
add_subdirectory(Common)
add_subdirectory(Corrections)
add_subdirectory(EventLoop)
add_subdirectory(Reweighters)
add_subdirectory(ReweightingTools)
add_subdirectory(UserAnalysis)
add_subdirectory(Utils)
add_subdirectory(Yaml)

target_include_directories(HistMaker PUBLIC
   "${PROJECT_BINARY_DIR}"
   "${PROJECT_SOURCE_DIR}/Common"
   "${PROJECT_SOURCE_DIR}/Corrections"
   "${PROJECT_SOURCE_DIR}/EventLoop"
   "${PROJECT_SOURCE_DIR}/Reweighters"
   "${PROJECT_SOURCE_DIR}/ReweightingTools"
   "${PROJECT_SOURCE_DIR}/UserAnalysis"
   "${PROJECT_SOURCE_DIR}/Utils"
   "${PROJECT_SOURCE_DIR}/Yaml"
   )
target_include_directories(skim PUBLIC
   "${PROJECT_SOURCE_DIR}/Utils"
   )

# ROOT dictionary
ROOT_GENERATE_DICTIONARY(HistMaker_dict TLorentzVector.h TCut.h map.h MODULE HistMaker LINKDEF EventLoop/LinkDef.h)
ROOT_GENERATE_DICTIONARY(skim_dict skim.h MODULE skim LINKDEF EventLoop/LinkDef.h)

#  # profiling with gprof
#  SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pg")
#  SET(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")
#  SET(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -pg")

# install
install(TARGETS HistMaker skim DESTINATION .)

