# CMake Settings
cmake_minimum_required(VERSION 4.3.1)
project(kalt)

# C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include Files
include_directories(include)

# Source Files
set(SOURCE_EXE 
    main.cpp
    Kalt.cpp
    Scanner.cpp
    ErrorReporter.cpp
)
list(TRANSFORM SOURCE_EXE PREPEND "src/")

# Target Files
add_executable(kalt ${SOURCE_EXE})

# Auto-run
add_custom_target(
    run 
    ALL 
    COMMAND ./kalt 
    VERBATIM
    COMMENT "Running KALT ʕ·ᴥʔ:"
)