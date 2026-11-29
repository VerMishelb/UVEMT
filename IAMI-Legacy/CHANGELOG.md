InterAction Mod Installer by VerMishelb
Installs IAMT .???Mod files.
Do not use this for cheating or the chicken will be mad.

Special thanks to Reggyxt for breaking the tool in every possible and impossible way.
And the entire Slob God server.
Also please check the 'C' option to see a much bigger credits screen with way more people.

1.3.9.1 [29.11.2026]
+ Migrated to CMake.
    + File properties (.rc) are now in sync with project properties.
	+ Builds dynamically linked to msvcrt now have an (MTd) suffix.
    - No manifest file for now, so the blurry high DPI is back until 1.3.9.2.
+ Resource file uses UTF-8 from now on.

1.3.9.0 [17.05.2026]
* File buffer can no longer be changed manually and is now hardcoded to 32 KB (was previously 10 MB by default).
* File buffer is also no longer allocated in the heap.
* Removed unnecessary write operations when copying files and calculating CRCs which only slowed things down.
* Corrected credits a bit.
* Added summer WADs to the open file dialog filter.
* Reduced the file size by stripping unnecessary info from the final executable.
* ~~The file dialogs should not be blurry on high DPI monitors, I hope.~~ 1.3.9.1 reverts that because I've yet to return the manifest file to the build system.
* Changed the file description in resources to prevent it being long in the task scheduler. And bumped up the version there, as I forgot it's defined there since 1.3.6.3.
* Reworked the progress bar to reduce redraws.
* When a missing file is found, you can now type "all" instead of "y" to skip all missing files. Works until IAMI is closed.

1.3.8.1 [01.01.2024]
* Fixed the WAD file corruption if no files were found during the mod installation (the '0 byte hq2x' bug).

1.3.8.0 [29.12.2023]
* Added -wad &lt;path&gt; command line argument for setting the WAD (222x) file (use if the file selection dialog has issues).
* Now prints out the path it searches for CIU.iami and config.cfg files.

1.3.7.0 [16.11.2023]
???? I lost the change log.

1.3.6.3
* Administrator privileges are no longer forced
* Fixed "Open with..." action (bug introduced in 1.3.6). Now you can assign IAMI for .ciumod files and the like to make installation easier.
* Fixed completion percentage output (on Windows 10 for sure, idk whether Win7's command line treats \\r escape sequence).

1.3.6.2
* The changelog in main.cpp says 'a'.

v1.3.6.1 [23.12.2022]
* A fix to filter options for DAT files to make 222x visible.
* Added version resource.

v1.3.6 [17.04.2022]
* Removed pause call in credits list because it was kind of useless.
* No longer quits after successful installation to let user install mods one after another.
* Fixed (maybe) a minor IShellItem memory leak.
* Added (a bit broken?) ability to choose more than one mod file. Requires testing, use with caution.
* Added file completion percentage.

v1.3.5 [03.03.2022]
* modded_file_path is now cleared correctly upon skipping a file for non-CIU games.

v1.3.4 [30.01.2022]
* Applied encoding fix for tool_path and for argv[] use. Fixes "Open with..." issues and hopefully .iami issues too.
* Path logging now saves more paths (debug change).

v1.3.3 [01.12.2021]
* Fixed a rare occasion of open file dialog returning corrupted path making it impossible to do anything.
* Debug output is now correctly coloured (but nobody will see haha).
* Fixed one typo with doubled space.

v1.3.2 [14.11.2021]
* Fixed installation of mods without name and/or description.

v1.3.1 [01.11.2021]
* Fixed grammar here and there.
* Temporary files no longer eat a solid 4GB * 2 in case something went wrong,
	and if something goes wrong anyway, removes them at the launch.

v1.3 [31.10.2021]
* Removed IAMI v1.0 warning about the speed.
* Now correctly displays ~~Unicode~~ native paths (at least it should).
* Config file is no longer kept opened for the whole installation.
* Reduced RAM usage (you can use "buffer_size_kb" property in config file to override the default value of 10MB).
* Removed unnecessary calculations.
* Installation is now way faster.  
(!) Antiviruses still detect is as a virus for no reason. _(mish from 2026: it was static msvcrt)_

v1.2 [12.09.2021]
* "Open File" windows now use CommonItemDialog instead of OPENFILEDIALOG.
	(May cause issues, please let me know if it crashes whenever it asks you to select a file).  
{full changelog lost, found by accident.}

v1.1(int64) [21.04.2021]
* Changed pause function in order to save the app from antiviruses.
* Version intended to fix huge mods installation (or not).

v1.0 [16.09.2020]
* Initial release.