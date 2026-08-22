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
    Environment.cpp
    Function.cpp
)
list(TRANSFORM LOX_SRC PREPEND "src/")

# Target Files
add_library(liblox STATIC ${LOX_SRC})
add_executable(lox src/Main.cpp)
add_executable(test test/Test.cpp)
target_link_libraries(lox liblox)
target_link_libraries(test liblox)

# Make lib name not stupid
set_target_properties(liblox PROPERTIES
    OUTPUT_NAME "lox"
)

# Debug Options
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -fsanitize=address
        -fsanitize=undefined
        -fno-omit-frame-pointer
        -g
        -O0
    )

    add_link_options(
        -fsanitize=address
        -fsanitize=undefined
    )
endif()

# Auto-run
add_custom_target(
    run 
    ALL 
    COMMAND ./lox 
    VERBATIM
    COMMENT "Running LOX ʕ·ᴥʔ:"
)