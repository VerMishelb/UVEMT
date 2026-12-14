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

namespace osfs {

/**
 @brief A UTF-8 version of file filters from Windows.

*/
typedef struct FileFormatFilter {
    std::string_view name;    //< "All Files"
    std::string_view formats; //< "\*.\*"
} FileFormatFilter;

std::vector<std::string> argv(int argc);

std::string  WideToUTF8(std::wstring_view const &wstr);
std::string  getenv(std::string const &envvar);
std::wstring UTF8ToWide(std::string_view const &str);
std::string  ShowOpenFileDialogue(char const            *title,
                                  FileFormatFilter const filter[],
                                  unsigned int           filter_size,
                                  bool                   folders = false);
std::string  ShowSaveFileDialogue(char const            *title,
                                  char const            *file_name,
                                  FileFormatFilter const filter[],
                                  unsigned int           filter_size);
std::string  GetWinAPIErrorString(DWORD err_code);

bool OverrideCmdFont(std::string_view const &face_name = "Consolas",
                     short                   size_y = 16,
                     short                   size_x = 0,
                     bool                    semibold = true);
bool FontCrashTest();

} // namespace osfs