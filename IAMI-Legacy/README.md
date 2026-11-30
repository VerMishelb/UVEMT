# Building
The project can be built either from the root UVEMT directory or from this directory.
## Windows
MinGW is not supported for legacy IAMI: file paths are stored using wchar_t, overloading for which is not available when POSIX compatibility is on.  
Use Visual Studio for Windows Vista and higher. Note that the `CMAKE_BUILD_TYPE=MinSizeRel` definition is not necessary for Visual Studio generator, but it might be necessary if you use something different, therefore it's left intact.
1. Ensure that you have [CMake 4.1+](https://cmake.org/download/), [VS Build tools](https://aka.ms/vs/stable/vs_BuildTools.exe) and [Windows 10/11 SDK](https://learn.microsoft.com/en-us/windows/apps/windows-sdk/downloads) installed.
Installing Visual Studio works as well, but BuildTools alone takes less space. Windows SDK can also be downloaded using the installer used by VS and BuildTools.
2. Open command prompt in the project directory.
3. Call the commands:
    1. `cmake -B build -S . -A Win32 -D CMAKE_BUILD_TYPE=MinSizeRel`
    2. `cmake --build build --config MinSizeRel -j`
4. The resulting binary will be under `./build/MinSizeRel` directory.

### Build options
Append these the same way you set `CMAKE_BUILD_TYPE`.  
* [`CMAKE_BUILD_TYPE`](https://cmake.org/cmake/help/latest/variable/CMAKE_BUILD_TYPE.html) — compiler optimisation strategy.
* `IAMI_OPT_STATIC_MSVCRT`: `ON`/`OFF` — if set, the app will use static VC++ runtime (MT instead of MTd).
* `IAMI_OPT_DEBUG_OUTPUT`: `ON`/`OFF` — mostly debug print conditions.

## Troubleshooting
If CMake configuration step fails due to a missing generator:
1. Download [Ninja build system](https://github.com/ninja-build/ninja/releases) (ninja-win.zip).
2. Put the executable somewhere comfy.
3. Press `Win`-`R`, type 'sysdm.cpl' and press Enter to open OS properties.
4. Switch to the 'Advanced' tab and press the 'Environment variables' button at the bottom.
5. Find a variable called 'Path' in any available area, click 'Edit' and add the path to the folder where `ninja.exe` is placed. This will make it possible to call Ninja from anywhere. Restart the PC.
6. Continue from #2 in [#Windows](#windows) and add an extra `-G Ninja` option at the step 3.1.

Copyright © 2020–2026 VerMishelb <vermishelb535@gmail.com>. All rights reserved.
Licensed under the Apache License, Version 2.0. Please refer to the "LICENSE" file or an online copy.

# Credits
Francis - Motivation, idea.  
Jade - Help with the CIU TGA format.  
Partially based on https://aluigi.altervista.org/bms/chicken_invaders_tga.bms  
Full credits can be found in `src/main.cpp` and in the app itself by typing 'C'.
