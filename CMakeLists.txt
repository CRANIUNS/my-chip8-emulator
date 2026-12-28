cmake_minimum_required(VERSION 3.14)

project(Chip8
        VERSION 1.0.0
        DESCRIPTION "A CHIP8 EMULATOR"
        LANGUAGES CXX)

# Define que qualquer executável gerado vai direto para build/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
file(GLOB CHIP8_SOURCES "src/*.cpp")
add_executable(chip8 ${CHIP8_SOURCES})

target_compile_features(chip8 PRIVATE cxx_std_20)
target_include_directories(chip8 PRIVATE include)
find_package(raylib REQUIRED)
target_link_libraries(chip8 PRIVATE raylib)
target_compile_options(chip8 PRIVATE -Wall -Wextra -Wpedantic)
