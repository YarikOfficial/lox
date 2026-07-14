# CMake Settings
cmake_minimum_required(VERSION 4.3.1)
project(lox)

# C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include Files
include_directories(include)

# Source Files
set(LOX_SRC
    Lox.cpp
    Scanner.cpp
    ErrorReporter.cpp
    Parser.cpp
    Interpreter.cpp
)
list(TRANSFORM LOX_SRC PREPEND "src/")

# Target Files
add_library(liblox STATIC ${LOX_SRC})
add_executable(lox src/Main.cpp)
add_executable(test test/Test.cpp)
target_link_libraries(lox liblox)
target_link_libraries(test liblox)

# Auto-run
add_custom_target(
    run 
    ALL 
    COMMAND ./lox 
    VERBATIM
    COMMENT "Running LOX ʕ·ᴥʔ:"
)