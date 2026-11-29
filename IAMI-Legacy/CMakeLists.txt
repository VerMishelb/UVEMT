cmake_minimum_required(VERSION 4.1)

project(IAMI LANGUAGES C CXX
    VERSION 1.3.9.1
    DESCRIPTION "InterAction Mod Installer"
    HOMEPAGE_URL "https://github.com/VerMishelb/UVEMT/tree/master/src/IAMI-Legacy"
)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(STATIC_MSVCRT "Use static Visual C++ Runtime library." OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${STATIC_MSVCRT}>>:DLL>")
# file(GENERATE OUTPUT genex_result.txt CONTENT "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${STATIC_MSVCRT}>>:DLL>")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# include(CMakePrintHelpers)
set(TGNAME IAMI)
string(TIMESTAMP IAMI_RC_YEAR "%Y")
string(TIMESTAMP IAMI_DATE "%d.%m.%Y, %H:%M")
# set(CACHE{IAMI_RC_DEBUG} TYPE STRING FORCE VALUE "$<IF:$<CONFIG:Debug>,MD,MT>")
if($<CONFIG:Debug>)
    set(IAMI_RC_DEBUG "MD")
else()
    set(IAMI_RC_DEBUG "MT")
endif()
# set(IAMI_RC_STATIC $<IF:$<BOOL:${STATIC_MSVCRT}>,"","d">)
if(NOT STATIC_MSVCRT)
    set(IAMI_RC_STATIC "d")
endif()
# cmake_print_variables(IAMI_RC_DEBUG IAMI_RC_STATIC)
configure_file(src/CIModInstaller.rc.in ${CMAKE_CURRENT_SOURCE_DIR}/src/CIModInstaller.rc)
configure_file(src/IAMI.exe.manifest.in ${CMAKE_CURRENT_SOURCE_DIR}/src/IAMI.exe.manifest @ONLY)
add_executable(${TGNAME})
target_include_directories(${TGNAME} PRIVATE src)
target_compile_options(${TGNAME}
    PUBLIC
    "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>"
)
target_compile_definitions(${TGNAME} PRIVATE
IAMI_VERSION="${IAMI_VERSION}$<IF:$<BOOL:${STATIC_MSVCRT}>,, \(MTd\)>"
IAMI_DATE="${IAMI_DATE}"
)
target_sources(${TGNAME} PRIVATE
src/main.cpp
src/CIModInstaller.rc # Is there a risk of it being outdated?
src/IAMI.exe.manifest
)

# install(TARGETS ${TGNAME} RUNTIME DESTINATION bin)
# include(CPack)