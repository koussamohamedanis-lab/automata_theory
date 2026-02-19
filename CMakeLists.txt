cmake_minimum_required(VERSION 3.10)
project(AutomataTheory)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)

# Source files
set(SOURCES
    src/main.cpp
    src/alphabet.cpp
    src/grammar.cpp
    src/automaton.cpp
)

# Create executable
add_executable(automata_theory ${SOURCES})

# Optional: Enable compiler warnings
if(MSVC)
    target_compile_options(automata_theory PRIVATE /W4)
else()
    target_compile_options(automata_theory PRIVATE -Wall -Wextra -Wpedantic)
endif()
