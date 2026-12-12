cmake_minimum_required(VERSION 3.16)

project(greet
    VERSION 1.0
    DESCRIPTION "greet #1 -- A program that greets the user whose name is `username`"
    LANGUAGES C
)

# Require C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_EXTENSIONS ON)

# Executable
add_executable(greet
    src/main.c
    src/opts.c
    src/greet.c
)

# Header directory
target_include_directories(greet
    PRIVATE
        ${PROJECT_SOURCE_DIR}/headers
)

# Compiler warnings
target_compile_options(greet
    PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)

# target properties: where the executable shall reside
set_target_properties(greet PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin")