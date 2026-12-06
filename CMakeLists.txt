cmake_minimum_required(VERSION 3.16)
project(csMath LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CSARITHMETIC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../csArithmetic/opt/csArithmeticOpt-15"
    CACHE PATH "Opt-15 directory of csArithmetic (csArithmetic.h and csArithmeticOpt15.cpp)")

if(NOT EXISTS "${CSARITHMETIC_DIR}/csArithmeticOpt15.cpp")
  message(FATAL_ERROR
    "csArithmetic Opt-15 was not found at:\n  ${CSARITHMETIC_DIR}\n"
    "Clone https://github.com/Phil467/csArithmetic next to this repository, "
    "or pass -DCSARITHMETIC_DIR=<path-to-opt/csArithmeticOpt-15>.")
endif()

add_library(csArithmeticOpt15 STATIC "${CSARITHMETIC_DIR}/csArithmeticOpt15.cpp")
target_include_directories(csArithmeticOpt15 PUBLIC "${CSARITHMETIC_DIR}")
target_compile_definitions(csArithmeticOpt15
    PUBLIC CSARITHMETIC_STATIC
    PRIVATE CS_STATIC_LIB)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64|amd64")
    target_compile_options(csArithmeticOpt15 PRIVATE -mavx2 -mfma)
  endif()
endif()

add_library(csMath STATIC csMath.cpp)
target_include_directories(csMath PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(csMath PUBLIC csArithmeticOpt15)
target_compile_definitions(csMath PUBLIC CSMATH_STATIC)

find_package(Threads REQUIRED)

add_executable(sqrt2 examples/sqrt2.cpp)
target_link_libraries(sqrt2 PRIVATE csMath)

add_executable(csMathSmoke tests/csMathSmoke.cpp)
target_link_libraries(csMathSmoke PRIVATE csMath Threads::Threads)
