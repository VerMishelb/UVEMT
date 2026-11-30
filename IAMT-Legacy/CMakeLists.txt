cmake_minimum_required(VERSION 4.1)

project(IAMT LANGUAGES C CXX
    VERSION 3.6.6.0
    DESCRIPTION "InterAction Mod Tool"
    HOMEPAGE_URL "https://github.com/VerMishelb/UVEMT/tree/master/src/IAMT-Legacy"
)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(IAMT_OPT_STATIC_MSVCRT "Use static Visual C++ Runtime library." OFF)
option(IAMT_OPT_DEBUG_OUTPUT "Use debugging stuff." OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${IAMT_OPT_STATIC_MSVCRT}>>:DLL>")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(TGNAME IAMT)
string(TIMESTAMP IAMT_RC_YEAR "%Y")
string(TIMESTAMP IAMT_DATE "%d.%m.%Y, %H:%M")

if($<CONFIG:Debug>)
    set(IAMT_RC_DEBUG "MD")
else()
    set(IAMT_RC_DEBUG "MT")
endif()

if(NOT IAMT_OPT_STATIC_MSVCRT)
    set(IAMT_RC_STATIC "d")
endif()

configure_file("src/CIU string decoder encoder.rc.in" "${CMAKE_CURRENT_SOURCE_DIR}/src/CIU string decoder encoder.rc")
# configure_file("src/IAMT.exe.manifest.in" "${CMAKE_CURRENT_SOURCE_DIR}/src/IAMT.exe.manifest" @ONLY)
add_executable(${TGNAME})
target_include_directories(${TGNAME} PRIVATE src)
target_compile_options(${TGNAME}
    PUBLIC
    "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>"
)

target_compile_definitions(${TGNAME} PRIVATE
    IAMT_VERSION="${IAMT_VERSION}$<IF:$<BOOL:${IAMT_OPT_STATIC_MSVCRT}>,, \(MTd\)>"
    IAMT_DATE="${IAMT_DATE}"
    $<$<BOOL:${IAMT_OPT_DEBUG_OUTPUT}>:DEBUG_OUTPUT>
)
target_sources(${TGNAME} PRIVATE
"src/CIU string decoder encoder.rc"
# src/IAMT.exe.manifest.in
src/FileOperations.cpp
src/Functions.cpp
src/main.cpp
)

# install(TARGETS ${TGNAME} RUNTIME DESTINATION bin)
# include(CPack)