cmake_minimum_required(VERSION 3.23)
project(vecteur)
set(CMAKE_CXX_STANDARD 20)

set(Executable_name projet)

message("Generating project in directory:" "${CMAKE_BINARY_DIR}")

# We search for all the source files
# ----------------------------------
set(Src_root_path "${PROJECT_SOURCE_DIR}/src")
file(GLOB_RECURSE Src_files ${Src_root_path}/*.cpp)
file(GLOB_RECURSE Header_files ${Src_root_path}/*.h)

# We create the executable file
# -----------------------------
add_executable(${Executable_name} "${Src_files};${Header_files}")

# We add the project include paths
# --------------------------------
target_include_directories(${Executable_name}  PUBLIC "${Src_root_path};~/usr/include;/opt/homebrew/include")

target_link_directories(${Executable_name} PUBLIC "~/usr/lib;~/usr/lib64;/opt/homebrew/lib")
target_link_libraries(${Executable_name} PUBLIC "SDL2;SDL2_gfx")

# We configure the compiler options
# ----------------------------------
set(Compiler_options "-g")
target_compile_options(${Executable_name}  PUBLIC "${Compiler_options}")

