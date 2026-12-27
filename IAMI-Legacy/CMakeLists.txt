cmake_minimum_required(VERSION 4.1)

project(IAMI LANGUAGES C CXX
    VERSION 1.3.10.1
    DESCRIPTION "InterAction Mod Installer"
    HOMEPAGE_URL "https://github.com/VerMishelb/UVEMT/tree/master/src/IAMI-Legacy"
)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(IAMI_OPT_STATIC_MSVCRT "Use static Visual C++ Runtime library." ON)
option(IAMI_OPT_DEBUG_OUTPUT "Use debugging stuff." OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${IAMI_OPT_STATIC_MSVCRT}>>:DLL>")
set(BUILD_SHARED_LIBS FALSE)
# file(GENERATE OUTPUT genex_result.txt CONTENT "MultiThreaded$<$<CONFIG:Debug>:Debug>$<$<NOT:$<BOOL:${IAMI_OPT_STATIC_MSVCRT}>>:DLL>")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED TRUE)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

set(TGNAME UVEMI-Legacy)
string(TIMESTAMP IAMI_RC_YEAR "%Y")
string(TIMESTAMP IAMI_DATE "%d.%m.%Y, %H:%M")

if($<CONFIG:Debug>)
    set(IAMI_RC_DEBUG "MD")
else()
    set(IAMI_RC_DEBUG "MT")
endif()

if(NOT IAMI_OPT_STATIC_MSVCRT)
    set(IAMI_RC_STATIC "d")
endif()

configure_file(src/CIModInstaller.rc.in "${CMAKE_CURRENT_SOURCE_DIR}/src/CIModInstaller.rc")
configure_file(src/IAMI.exe.manifest.in "${CMAKE_CURRENT_SOURCE_DIR}/src/IAMI.exe.manifest" @ONLY)
add_executable(${TGNAME})
target_include_directories(${TGNAME} PRIVATE src)
target_compile_options(${TGNAME}
    PUBLIC
    "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>"
)
# Winmm is only necessary for the desert click sounds.
target_link_libraries(${TGNAME} PRIVATE Winmm)
# target_compile_features(${TGNAME} PRIVATE cxx_std_17 c_std_17) # this breaks the build.
target_compile_definitions(${TGNAME} PRIVATE
    IAMI_VERSION="${IAMI_VERSION}$<IF:$<BOOL:${IAMI_OPT_STATIC_MSVCRT}>,, \(MTd\)>"
    IAMI_DATE="${IAMI_DATE}"
    $<$<BOOL:${IAMI_OPT_DEBUG_OUTPUT}>:DEBUG_OUTPUT>
)
target_sources(${TGNAME} PRIVATE
src/main.cpp
src/OpenDialogues.cpp
src/CIModInstaller.rc # Is there a risk of it being outdated?
src/IAMI.exe.manifest
src/Desert.cpp
)

# install(TARGETS ${TGNAME} RUNTIME DESTINATION bin)
# include(CPack)