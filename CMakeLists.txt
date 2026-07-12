# CMake Settings
cmake_minimum_required(VERSION 4.3.1)
project(kalt)

# C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include Files
include_directories(include)

# Source Files
set(KALT_SRC
    Kalt.cpp
    Scanner.cpp
    ErrorReporter.cpp
    Parser.cpp
)
list(TRANSFORM KALT_SRC PREPEND "src/")

# Target Files
add_library(libkalt STATIC ${KALT_SRC})
add_executable(kalt src/Main.cpp)
add_executable(test test/Test.cpp)
target_link_libraries(kalt libkalt)
target_link_libraries(test libkalt)

# Auto-run
add_custom_target(
    run 
    ALL 
    COMMAND ./kalt 
    VERBATIM
    COMMENT "Running KALT ʕ·ᴥʔ:"
)