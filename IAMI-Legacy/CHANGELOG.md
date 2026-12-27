UVE (InterAction) Mod Installer by VerMishelb
Installs IAMT/UVEMT .???Mod files.
Do not use this for cheating or the chicken will be mad.

Special thanks to Reggyxt for breaking the tool in every possible and impossible way.
And the entire Slob God server.
Also please check the 'C' option to see a much bigger credits screen with way more people.

## v1.3.10.1 [27.12.2026]
SHA256: `4914dd70da7799d276ad314201e75f838b102df308281b9a636b6088e780b106`  
+ Added desert.
+ Incorrect mod files (corrupted files, mods for other tools, not a mod file) no longer terminate the app but proceed with other mods in the list (or let you choose other files).
+ Fixed that one bug when there a visual space (or '?' in some cases) before the " when a path is displayed.
+ Removed a lot of unused code that appeared with the switch to the new file dialogue system.
+ Fixed a few missed occurences with UTF-8 text being printed using UTF-8-incompatible functions.
+ Fixed a case where a missing path in WAD would actually trigger an error about a missing mod file...
+ Reworded some informational messages to be clearer.
+ Missing CIU.iami warning is now hidden by default. You can still turn it back on using the same config option.
+ Default config printout is now slightly easier to read, and the options which are interpreted differently by default are commented out.
+ Detection for other mod formats: CIUMODv4 (Neonova's CIUMI), UVEMod (future CIUMod replacement which is not implemented anywhere yet).
+ Now links back to the forum and github for getting updates and stuff.

### 1.3.9.2 [17.12.2026]
SHA256: `2e2a980977d8de715670d41ff95d16a3959435495fdf7de438bb10abfb4b7298` (MT)  
MTd is no longer provided but you can compile it yourself if you REALLY need it for some reason.  
+ CIU.iami (CIU.uvemi) is now optional. Set the config value `shut_up_about_my_ciu_iami=1` to hide the warnings.
+ Dynamically linked build is no longer provided to prevent confusion about the difference between the builds.
+ A new option to print out the default config.cfg structure.

### 1.3.9.1 [14.12.2026]  
SHA256: `a91b43c68612dee02b181b9b218173785089bbb60cf27eeddae9f34dce0f1f5c` (MT)  
SHA256: `2dca3057e2839951a6d81440700f0c022bc0725df10749af585d631f920bffce` (MTd)  
+ IAMI is now UVEMI. IAMT will be UVEMT starting from the next update. This change is made to avoid hypothetical headache for InterAction studios from bug reports about IAMT/I. Conceptually, and in terms of compatibility, nothing is changed (apart from .uvemi as an alternative table extension).
+ Migrated to CMake and C++23
    + File properties (.rc) are now in sync with project properties.
        + Builds dynamically linked to msvcrt now have an (MTd) suffix in version string to avoid
        confusion.
+ Resource file is now UTF-8.
+ Reworked OS interactions. This should fix "Open With" and file selection in general when you try to select a file from a folder that has characters not from your locale.
+ Correct unicode print outs (this time for sure).
    + Windows 7: if the console font was never changed from the standard bitmap one, IAMI forces Consolas 16 semibold for its console screen buffer to prevent crashes and fix unicode output.
        + Do note that Windows 7 will only work correctly on static runtime builds (MT). The same builds trigger antivirus protection approximately _always_ which is why there are two.
+ Reworked file comparison to be quicker.
+ New config flags `default_folder_hq2x` to make related open/save file dialogues open in the correct place automatically.
+ Now also tries to find a CIU location and open it for hq2x by default.

### 1.3.9.0 [17.05.2026]  
SHA256: `60cf9e143255505ffae3dc8c7abf285831a4e5642dd5905509a997a3b7fe46b7` (MTd, 23.05)
SHA256: `05ae7fc02b7c8ddc3948e448a8932eb4398ac34b76197604457593cb21ed1473` (MT)  
* File buffer can no longer be changed manually and is now hardcoded to 32 KB (was previously 10 MB by default).
* File buffer is also no longer allocated in the heap.
* Removed unnecessary write operations when copying files and calculating CRCs which only slowed things down.
* Corrected credits a bit.
* Added summer WADs to the open file dialog filter.
* Reduced the file size by stripping unnecessary info from the final executable.
* The file dialogs should not be blurry on high DPI monitors.
* Changed the file description in resources to prevent it being long in the task scheduler. And bumped up the version there, as I forgot it's defined there since 1.3.6.3.
* Reworked the progress bar to reduce redraws.
* When a missing file is found, you can now type "all" instead of "y" to skip all missing files. Works until IAMI is closed.

### 1.3.8.1 [01.01.2024]  
SHA256: `e599a6caf2468d8060c9d7da71053e71ec39b61f02de9db5e06e2a7e75fc1249`  
SHA256: `0bcbd6990cc8108bf236afd371a539ba164c182d9ccb19155620e3cf64adffd6` (1.3.8.1d)
* Fixed the WAD file corruption if no files were found during the mod installation (the '0 byte hq2x' bug).

### 1.3.8.0 [22.12.2023]  
SHA256: `ca5c95efe9878d6f1f0c97f69d7e834606605d8cc484e0525b497e017d832484` "Debug output issue"  
SHA256: `cde38c640bb5d20f8f7eb164d4acb731b51c2e098cb338e844cdeab9aef6d57d` (1.3.8.0 29.12)
* Added -wad &lt;path&gt; command line argument for setting the WAD (222x) file (use if the file selection dialog has issues).
* Now prints out the path it searches for CIU.iami and config.cfg files.

### 1.3.7.0 [16.11.2023]  
SHA256: `c2d67aae61c1e664b59d9fed89e1b9ba3e0cfdd6d86ac6cfffa341a1e727a0c6`
???? I lost the change log.

### 1.3.6.3 [16.06.2023]  
SHA256: `dfc65ca7ce9148704248900a65734f6e1d5c757fe75d4ef90fe7a0abce9ac454`
* Administrator privileges are no longer forced
* Fixed "Open with..." action (bug introduced in 1.3.6). Now you can assign IAMI for .ciumod files and the like to make installation easier.
* Fixed completion percentage output (on Windows 10 for sure, idk whether Win7's command line treats \\r escape sequence).

### 1.3.6.2 [21.05.2023]  
SHA256: `7c921ef9037ed40dfaccba3b6fe7622e0797b238472bdb7eae0ecc8ec20c26f1`
* The changelog in main.cpp says 'a'.

### 1.3.6.1 [23.12.2022]  
SHA256: `131d1484c809117f44a1ad8fbe3014ea5e33d4448c785696b012d13e4483d56f`
* A fix to filter options for DAT files to make 222x visible.
* Added version resource.

### 1.3.6 [17.04.2022]  
SHA256: `a40c37925ccdfc9bfce6b4f5b05d06286f9eb38c4c1bab61654c11cffa5855ff`
* Removed pause call in credits list because it was kind of useless.
* No longer quits after successful installation to let user install mods one after another.
* Fixed (maybe) a minor IShellItem memory leak.
* Added (a bit broken?) ability to choose more than one mod file. Requires testing, use with caution.
* Added file completion percentage.

### 1.3.5 [03.03.2022]  
SHA256: `5c83a398c205e10a4bda442e112dba8221fb35d5d0119c76ba095a3333002997`
* modded_file_path is now cleared correctly upon skipping a file for non-CIU games.

### 1.3.4 [30.01.2022]  
SHA256: `5de840a2d41223e36aeb0acee921247466b67f06ecce5c61b22d40787c6fdf4c`  
SHA256: `8b9fccd5e23f75af5494002fe433283709091576d226c62a8341572b138bc4d3` (1.3.4d)  
* Applied encoding fix for tool_path and for argv[] use. Fixes "Open with..." issues and hopefully .iami issues too.
* Path logging now saves more paths (debug change).

### 1.3.3 [01.12.2021]  
SHA256: `6c629ad7bfb83aa74aa8e221659e852a42fb435671a9135f36d2f2184d87e999` (CIModInstaller_nodebug.exe)  
SHA256: `8cf24e30b64b49ca3effc7c5de70e8eb6bb3c8b8307d6559eb35aa0c826eda4b` (1.3.3)  
SHA256: `696c55530e707aec600494aad6f8ad0c2d482c5ddd08d4a12a9d64d1d8e4dddd` (1.3.3d)  
* Fixed a rare occasion of open file dialog returning corrupted path making it impossible to do anything.
* Debug output is now correctly coloured (but nobody will see haha).
* Fixed one typo with doubled space.

### 1.3.2 [14.11.2021]  
SHA256: `90c44b7bae8046553eaee360c06d728bf0b24aab7a146c4b6dc9b4b74c479610`
* Fixed installation of mods without name and/or description.

### 1.3.1 [01.11.2021]  
SHA256: `3d98957a26fbd9b8207d86eab08b17c4668064cfc69d7e0e05dc52604e5b9d8d`
* Fixed grammar here and there.
* Temporary files no longer eat a solid 4GB * 2 in case something went wrong,
	and if something goes wrong anyway, removes them at the launch.

### 1.3 [31.10.2021]  
SHA256: `81a8e68dd10138ff675263afdc5227c99332748b1036729b67aa4c67b98a5ab1`
* Removed IAMI v1.0 warning about the speed.
* Now correctly displays ~~Unicode~~ native paths (at least it should).
* Config file is no longer kept opened for the whole installation.
* Reduced RAM usage (you can use "buffer_size_kb" property in config file to override the default value of 10MB).
* Removed unnecessary calculations.
* Installation is now way faster.  
(!) Antiviruses still detect is as a virus for no reason. _(mish from 2026: it was static msvcrt)_

### 1.2 [12.09.2021]  
SHA256: `ae406eff88d7448b54142218d7bda68c2ae37d391c2ad558c322c15114168689`
* "Open File" windows now use CommonItemDialog instead of OPENFILEDIALOG.
	(May cause issues, please let me know if it crashes whenever it asks you to select a file).  
{full changelog lost, found by accident.}

### 1.1(int64) [21.04.2021]  
SHA256: `16a19f21278ffe524ac08a5c011b42e1009eb5ca9e32ba47f15282fecb349f01`
* Changed pause function in order to save the app from antiviruses.
* Version intended to fix huge mods installation (or not).

### 1.0 [16.09.2020]  
SHA256: `2d5b7886bf7a9e55d58269ab8d78ad9d1ce792bb04b0f2990800865836f94a2e`
* Initial release.