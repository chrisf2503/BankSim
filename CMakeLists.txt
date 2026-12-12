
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

# Find ncurses
find_package(Curses REQUIRED)

# Executable
add_executable(BankSimulator

    src/main.cpp

    # Banking classes
    src/BankAccount.cpp
    src/CheckingAccount.cpp
    src/Customer.cpp
    # User interface
    src/Menu.cpp
)

# Header directories
target_include_directories(BankSimulator
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${CURSES_INCLUDE_DIRS}
)

# Link ncurses
target_link_libraries(BankSimulator
    PRIVATE
        ${CURSES_LIBRARIES}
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
