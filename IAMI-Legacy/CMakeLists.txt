cmake_minimum_required(VERSION 4.1)

project(IAMI LANGUAGES C CXX
    VERSION 1.3.9.0
    DESCRIPTION "InterAction Mod Installer"
    HOMEPAGE_URL "https://github.com/VerMishelb/UVEMT/tree/master/src/IAMI-Legacy"
)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Static linking of vcruntime
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_executable(IAMI)
target_include_directories(IAMI PRIVATE src)
target_compile_options(IAMI
    PUBLIC
    "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>"
)
target_sources(IAMI PRIVATE
src/main.cpp
src/CIModInstaller.rc
)

# install(TARGETS IAMI RUNTIME DESTINATION bin)
# include(CPack)