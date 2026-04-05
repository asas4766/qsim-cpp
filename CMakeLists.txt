cmake_minimum_required(VERSION 3.16)
project(qsim-cpp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /O2)
else()
    add_compile_options(-Wall -Wextra -O2 -march=native)
endif()

include_directories(include)

# ---- Examples -------------------------------------------------------

add_executable(bell_state       examples/bell_state.cpp)
add_executable(teleportation    examples/teleportation.cpp)
add_executable(grover_demo      examples/grover_demo.cpp)
add_executable(dj_demo          examples/deutsch_jozsa_demo.cpp)
add_executable(spin_qubit_noise examples/spin_qubit_noise.cpp)

# ---- Tests ----------------------------------------------------------

add_executable(test_gates tests/test_gates.cpp)

enable_testing()
add_test(NAME gates COMMAND test_gates)

# ---- Build info -----------------------------------------------------

message(STATUS "qsim-cpp build:")
message(STATUS "  Compiler:  ${CMAKE_CXX_COMPILER}")
message(STATUS "  Standard:  C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Build:     ${CMAKE_BUILD_TYPE}")
