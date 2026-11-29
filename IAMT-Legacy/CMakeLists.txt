cmake_minimum_required(VERSION 4.1)

project(IAMT LANGUAGES C CXX
    VERSION 1.3.9.0
    DESCRIPTION "InterAction Mod Tool"
    HOMEPAGE_URL "https://github.com/VerMishelb/UVEMT/tree/master/src/IAMT-Legacy"
)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(STATIC_MSVCRT "Use static Visual C++ Runtime library." OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${STATIC_MSVCRT}>>:DLL>")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

set(TGNAME IAMT)
add_executable(${TGNAME})
target_include_directories(${TGNAME} PRIVATE src)
target_compile_options(${TGNAME}
    PUBLIC
    "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>"
)
target_sources(${TGNAME} PRIVATE
"src/CIU string decoder encoder.rc"
src/FileOperations.cpp
src/Functions.cpp
src/main.cpp
)

# install(TARGETS ${TGNAME} RUNTIME DESTINATION bin)
# include(CPack)