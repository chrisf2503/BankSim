
# Minimum CMake version
cmake_minimum_required(VERSION 3.20)

# Project information
project(
    BankSimulator
    VERSION 1.0
    DESCRIPTION "C++ Banking Management Simulator"
    LANGUAGES CXX
)

# C++ configuration
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Executable
add_executable(BankSimulator

    src/main.cpp

    # Banking classes
    src/BankAccount.cpp
    src/
)

# Header directory
target_include_directories(BankSimulator
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# Compiler warnings
if(MSVC)
    target_compile_options(BankSimulator PRIVATE /W4)
else()
    target_compile_options(BankSimulator PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()
