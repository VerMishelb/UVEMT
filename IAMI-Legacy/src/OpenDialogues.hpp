#pragma once

#ifdef WIN32
    #define NOMINMAX
    #include <ShlObj.h>
    #include <windows.h>
#endif // WIN32

#if !defined(__PRETTY_FUNCTION__) && !defined(__GNUC__)
    #define __PRETTY_FUNCTION__ __FUNCSIG__
#endif

#include <vector>
#include <string>
#include <string_view>
#include <filesystem>

namespace osfs {

/**
 @brief A UTF-8 version of file filters from Windows.

*/
typedef struct FileFormatFilter {
    const std::string_view name;    //< "All Files"
    const std::string_view formats; //< "\*.\*"
} FileFormatFilter;

std::vector<std::string> argv(int argc);

std::string WideToUTF8(std::wstring_view const &wstr);
std::string getenv(std::string const &envvar);
std::wstring UTF8ToWide(std::string_view const &str);
std::filesystem::path
ShowOpenFileDialogue(char const *title, FileFormatFilter const filter[], unsigned int filter_size,
                     bool folders = false,
                     std::filesystem::path default_folder = std::filesystem::path(),
                     bool force_folder_change = false);

std::vector<std::filesystem::path>
ShowOpenFileDialogueMulti(char const *title, FileFormatFilter const filter[],
                          unsigned int filter_size, bool folders = false,
                          std::filesystem::path default_folder = std::filesystem::path(),
                          bool force_folder_change = false);

std::filesystem::path
ShowSaveFileDialogue(char const *title, char const *file_name, FileFormatFilter const filter[],
                     unsigned int filter_size,
                     std::filesystem::path default_folder = std::filesystem::path(),
                     bool force_folder_change = false);
std::string GetWinAPIErrorString(DWORD err_code);
std::string GetRegistryKey(char const *key);

bool OverrideCmdFont(std::string_view const &face_name = "Consolas", short size_y = 16,
                     short size_x = 0, bool semibold = true);
bool FontCrashTest();

} // namespace osfs