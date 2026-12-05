cmake_minimum_required(VERSION 3.16)
project(csMath LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CSARITHMETIC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../csArithmetic/opt/csArithmeticOpt-13"
    CACHE PATH "Opt-13 directory of csArithmetic (csArithmetic.h and csArithmeticOpt13.cpp)")

if(NOT EXISTS "${CSARITHMETIC_DIR}/csArithmeticOpt13.cpp")
  message(FATAL_ERROR
    "csArithmetic Opt-13 was not found at:\n  ${CSARITHMETIC_DIR}\n"
    "Clone https://github.com/Phil467/csArithmetic next to this repository, "
    "or pass -DCSARITHMETIC_DIR=<path-to-opt/csArithmeticOpt-13>.")
endif()

add_library(csArithmeticOpt13 STATIC "${CSARITHMETIC_DIR}/csArithmeticOpt13.cpp")
target_include_directories(csArithmeticOpt13 PUBLIC "${CSARITHMETIC_DIR}")
target_compile_definitions(csArithmeticOpt13
    PUBLIC CSARITHMETIC_STATIC
    PRIVATE CS_STATIC_LIB)

add_library(csMath STATIC csMath.cpp)
target_include_directories(csMath PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(csMath PUBLIC csArithmeticOpt13)
target_compile_definitions(csMath PUBLIC CSMATH_STATIC)

find_package(Threads REQUIRED)

add_executable(sqrt2 examples/sqrt2.cpp)
target_link_libraries(sqrt2 PRIVATE csMath)

add_executable(csMathSmoke tests/csMathSmoke.cpp)
target_link_libraries(csMathSmoke PRIVATE csMath Threads::Threads)
