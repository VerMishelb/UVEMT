/**
 @file OpenDialogues.cpp
 @author VerMishelb (vermishelb535@gmail.com)
 @brief Windows Vista+ WinAPI implementation of Open/Save file dialogues and native codepage
 conversion, tuned for UTF-8.
 @version 0.2
 @date 2026-12-14

 @copyright Copyright © 2026 VerMishelb

*/

#define print_error(code)                                                                          \
    {                                                                                              \
        std::println(stderr,                                                                       \
                     "{}:{} failed with code {:X}: {}",                                            \
                     __func__,                                                                     \
                     __LINE__,                                                                     \
                     code,                                                                         \
                     GetWinAPIErrorString(code));                                                  \
    }

#include "OpenDialogues.hpp"
#include <print>

/**
 @brief OS Filesystem namespace
*/
namespace osfs {

class FileFormatFilterWArray {
  public:
    FileFormatFilterWArray(FileFormatFilter const(filter)[], size_t filter_size)
        : data_size(filter_size), data_(new _COMDLG_FILTERSPEC[filter_size])
    {
        for (size_t i = 0; i < data_size; i++) {
            auto   sn = UTF8ToWide(filter[i].name);
            WCHAR *pszName_v = new wchar_t[sn.size() + 1];
            std::memcpy(pszName_v, sn.data(), (sn.size() + 1) * sizeof(sn[0]));

            auto   sf = UTF8ToWide(filter[i].formats);
            WCHAR *pszSpec_v = new wchar_t[sf.size() + 1];
            std::memcpy(pszSpec_v, sf.data(), (sf.size() + 1) * sizeof(sf[0]));

            data_[i] = {pszName_v, pszSpec_v};
        }
    }
    ~FileFormatFilterWArray()
    {
        for (size_t i = 0; i < data_size; i++) {
            delete[] data_[i].pszName;
            delete[] data_[i].pszSpec;
        }
        delete[] data_;
    }
    const _COMDLG_FILTERSPEC *data() { return data_; }

  private:
    size_t              data_size;
    _COMDLG_FILTERSPEC *data_;
};

std::string GetWinAPIErrorString(DWORD err_code)
{
    LPVOID      lpMsgBuf = nullptr;
    std::string out;
    DWORD fm_err = FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                                      FORMAT_MESSAGE_IGNORE_INSERTS,
                                  NULL,
                                  err_code,
                                  MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                                  (LPWSTR)&lpMsgBuf,
                                  0,
                                  NULL);
    if (fm_err == 0) {
        print_error(fm_err);
        std::print(stderr,
                   "Error {}:{} - FormatMessageW() failed with code {:X}.",
                   __func__,
                   __LINE__,
                   fm_err);
        out = std::string{};
    }
    else {
        // If WideToUTF8 hits there, we are super dead.
        // fm_err = characters of resulting wide string

        // std::wstring wide_out(fm_err, '\0');
        std::wstring wide_out((LPWSTR)lpMsgBuf);
        // wcscpy_s(wide_out.data(), wide_out.size(), lpMsgBuf);
        while ((wide_out.back() == L'\r' || wide_out.back() == L'\n') && !wide_out.empty())
            wide_out.pop_back();
        out = WideToUTF8(wide_out);
    }
    LocalFree(lpMsgBuf);
    return out;
}

/**
 @brief Returns the result of codepage conversion to UTF-8.

 @param str The source string.
 @return The resulting UTF-8 std::string or empty string on failure.
*/
std::string WideToUTF8(std::wstring_view const &wstr)
{
    if (wstr.empty()) { return std::string{}; }

    size_t size_needed{0};
    auto   u8loc = _create_locale(LC_CTYPE, ".UTF8");
    // NumOfCharConverted and DstSize include null terminator. MaxCountInBytes does NOT include null
    // terminator.
    auto status = _wcstombs_s_l(&size_needed, nullptr, 0, wstr.data(), 0, u8loc);
    if (size_needed == 0 || status != 0) { // add status check
        print_error(GetLastError());
        _free_locale(u8loc);
        return std::string{};
    }
    std::string strTo(size_needed - 1, '\0');
    status = _wcstombs_s_l(
        &size_needed, strTo.data(), strTo.size() + 1, wstr.data(), size_needed - 1, u8loc);
    if (status != 0) {
        print_error(GetLastError());
        _free_locale(u8loc);
        return std::string{};
    }
    _free_locale(u8loc);
    return strTo;
}

/**
 @brief Returns the result of codepage conversion to UTF-16.

 @param str The source string.
 @return The resulting std::wstring or empty wstring on failure.
*/
std::wstring UTF8ToWide(std::string_view const &str)
{
    if (str.empty()) { return std::wstring(); }
    size_t size_needed{0};
    auto   u8loc = _create_locale(LC_CTYPE, ".UTF8");
    // NumOfCharConverted and DstSize include null terminator. MaxCountInBytes does NOT include null
    // terminator.
    auto status = _mbstowcs_s_l(&size_needed, nullptr, 0, str.data(), 0, u8loc);
    if (size_needed == 0 || status != 0) {
        print_error(GetLastError());
        _free_locale(u8loc);
        return std::wstring{};
    }
    std::wstring wstrTo(size_needed - 1, 0);
    status = _mbstowcs_s_l(
        &size_needed, wstrTo.data(), wstrTo.size() + 1, str.data(), size_needed - 1, u8loc);
    if (status != 0) {
        print_error(GetLastError());
        _free_locale(u8loc);
        return std::wstring{};
    }
    _free_locale(u8loc);
    return wstrTo;
}

/**
 @brief Spawns a Vista single file selection dialogue.

 If you call like 200 of these in a row, for some reason you'll leak ~60 MB of data. This should not
 happen. This is not a WideToUTF leak.

 @warning Holds the calling thread hostage until the user actually selects something.
 @param title Dialogue window title.
 @param filter An array of filter structures (see FileFormatFilter).
 @param filter_size Array size.
 @param folders If true, file selection turns into folder selection.
 @return std::string UTF-8 encoded path of selected item on success, empty std::string on
 'Cancel' or error.
*/

std::string ShowOpenFileDialogue(char const            *title,
                                 FileFormatFilter const filter[],
                                 unsigned int           filter_size,
                                 bool                   folders)
{
    std::string out;
    HRESULT     hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (hr != S_OK) std::print(stderr, "[Error] CoInitializeEx() failed: {}\n", (uint32_t)hr);

    IFileOpenDialog       *pFileOpenDialog = nullptr;
    FileFormatFilterWArray filter_w(filter, filter_size);
    hr = CoCreateInstance(
        CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pFileOpenDialog));
    if (SUCCEEDED(hr)) {
        // Flags and commands
        // https://docs.microsoft.com/en-us/windows/win32/api/shobjidl_core/ne-shobjidl_core-_fileopendialogoptions
        // https://docs.microsoft.com/en-us/windows/win32/api/shobjidl_core/nn-shobjidl_core-ifiledialog
        // NOCHANGEDIR prevents changing the working directory (!)
        unsigned long opts = FOS_NOCHANGEDIR | FOS_FORCEFILESYSTEM;
        if (folders) opts |= FOS_PICKFOLDERS;
        hr = pFileOpenDialog->SetOptions(opts);
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetOptions", (uint32_t)hr);
        hr = pFileOpenDialog->SetTitle(UTF8ToWide(title).c_str());
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetTitle", (uint32_t)hr);
        hr = pFileOpenDialog->SetFileTypes(filter_size, filter_w.data());
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetFileTypes", (uint32_t)hr);

        hr = pFileOpenDialog->Show(NULL);
        if (!SUCCEEDED(hr)) {
            // std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "Show", (uint32_t)hr);
        }
        if (SUCCEEDED(hr)) {
            IShellItem *pShellItem = nullptr;
            hr = pFileOpenDialog->GetResult(&pShellItem);
            if (!SUCCEEDED(hr)) std::println("{}:{} - hr = {:X}", __func__, __LINE__, (uint32_t)hr);
            LPWSTR fullpath = nullptr;
            pShellItem->GetDisplayName(SIGDN_FILESYSPATH, &fullpath);

#ifdef USE_PATH_LOGGING
            FILE *path_output_test = nullptr;
            fopen_s(&path_output_test, "path_output_test_UTF16.txt", "ab");
            if (path_output_test != nullptr) {
                for (int i = 0; fullpath[i] != L'\0'; ++i) {
                    fwrite(fullpath + i, sizeof(WCHAR), 1, path_output_test);
                }
                fputwc(L'\n', path_output_test);
                fclose(path_output_test);
            }
#endif
            out = WideToUTF8(fullpath);
            CoTaskMemFree(fullpath);
            pShellItem->Release();
        }
        else {
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "<combined>", (uint32_t)hr);
        }
        pFileOpenDialog->Release();
    }
    else {
        std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "CoCreateInstance", (uint32_t)hr);
    }
    CoUninitialize();
    return out;
}

/**
 @brief Spawns a Vista file save dialogue.

 @warning Holds the calling thread hostage until the user actually selects something.
 @param title Dialogue window title.
 @param file_name The line that's filled in automatically to the file name text box.
 @param filter An array of filter structures (see FileFormatFilter).
 @param filter_size Array size.
 @return std::string UTF-8 encoded path of selected item on success, empty std::string on
 'Cancel' or error.
*/
std::string ShowSaveFileDialogue(char const             *title,
                                 char const             *file_name,
                                 FileFormatFilter const *filter,
                                 unsigned int            filter_size)
{
    std::string out;

    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (hr != S_OK) std::print(stderr, "[Error] CoInitializeEx() failed: {}\n", (uint32_t)hr);

    IFileSaveDialog       *pFileSaveDialog = nullptr;
    FileFormatFilterWArray filter_w(filter, filter_size);
    hr = CoCreateInstance(
        CLSID_FileSaveDialog, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pFileSaveDialog));
    if (SUCCEEDED(hr)) {
        // Flags and commands
        // https://docs.microsoft.com/en-us/windows/win32/api/shobjidl_core/ne-shobjidl_core-_fileopendialogoptions
        // https://docs.microsoft.com/en-us/windows/win32/api/shobjidl_core/nn-shobjidl_core-ifiledialog
        // NOCHANGEDIR prevents changing the working directory (!)
        hr = pFileSaveDialog->SetOptions(FOS_NOCHANGEDIR | FOS_FORCEFILESYSTEM);
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetOptions", (uint32_t)hr);
        hr = pFileSaveDialog->SetTitle(UTF8ToWide(title).c_str());
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetTitle", (uint32_t)hr);
        hr = pFileSaveDialog->SetFileTypes(filter_size, filter_w.data());
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetFileTypes", (uint32_t)hr);
        hr = pFileSaveDialog->SetFileName(UTF8ToWide(file_name).c_str());
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "SetFileName", (uint32_t)hr);
        hr = pFileSaveDialog->Show(NULL);
        if (!SUCCEEDED(hr))
            std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "Show", (uint32_t)hr);

        if (SUCCEEDED(hr)) {
            IShellItem *pShellItem = nullptr;
            hr = pFileSaveDialog->GetResult(&pShellItem);
            if (!SUCCEEDED(hr)) { std::println(stderr, "GetResult() failed. hr = {}", hr); }
            LPWSTR fullpath = nullptr;
            pShellItem->GetDisplayName(SIGDN_FILESYSPATH, &fullpath);

#ifdef USE_PATH_LOGGING
            FILE *path_output_test = nullptr;
            fopen_s(&path_output_test, "path_output_test_UTF16.txt", "ab");
            if (path_output_test != nullptr) {
                for (int i = 0; fullpath[i] != L'\0'; ++i) {
                    fwrite(fullpath + i, sizeof(WCHAR), 1, path_output_test);
                }
                fputwc(L'\n', path_output_test);
                fclose(path_output_test);
            }
#endif
            out = WideToUTF8(fullpath);
            CoTaskMemFree(fullpath);
            pShellItem->Release();
        }
        else {
            std::println(
                "{}:{} - {} hr = {} ({:X})", __func__, __LINE__, "<combined>", hr, (uint32_t)hr);
        }
        pFileSaveDialog->Release();
    }
    else {
        std::println("{}:{} - {} hr = {:X}", __func__, __LINE__, "CoCreateInstance", (uint32_t)hr);
    }
    CoUninitialize();
    return out;
}

/**
 @brief Force the Windows CMD font change to prevent it from crashing.

 The console of Windows 7 may crash the application if you change the output codepage to UTF-8 and
 try to print some non-ASCII data while the font is still bitmap. This can be avoided either by
 manually changing the font of the specific terminal window linked to the executable you launch, or
 by doing this programmatically and saving the user on the fly.
 The default parameters are hand-picked to keep the readability of the default bitmap font of
 Windows 7. Most articles suggest Lucida instead, but it's worse than Consolas which wasn't
 available in XP. XP also doesn't have SetCurrentConsoleFontEx and XP users are probably already
 aware of its issues anyway.
 @param face_name Font name, UTF-8.
 @param size_y Font vertical size.
 @param size_x Font horizontal size. If 0, calculated automatically by OS.
 @param semibold Whether the font is semibold.
 @return true on success.
 @return false on error.
*/
bool OverrideCmdFont(std::string_view const &face_name, short size_y, short size_x, bool semibold)
{
    HANDLE hcsb = CreateFileW(L"CONOUT$",
                              GENERIC_WRITE | GENERIC_READ,
                              FILE_SHARE_WRITE,
                              NULL,
                              OPEN_EXISTING,
                              FILE_ATTRIBUTE_NORMAL,
                              NULL);
    // hcsb = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hcsb == INVALID_HANDLE_VALUE) {
        std::println("{}: {} ({})",
                     __func__,
                     "Invalid handle value.",
                     GetWinAPIErrorString(GetLastError()).c_str());
        return false;
    }

    CONSOLE_FONT_INFOEX cfi = {sizeof(cfi), 0, {0, 0}, 0, 0, {0}};
    cfi.nFont = 0;
    cfi.dwFontSize.X = size_x;
    cfi.dwFontSize.Y = size_y;
    cfi.FontFamily = FF_DONTCARE;                      // 54 // What "54"? -- mish 08.12.2026
    cfi.FontWeight = (semibold) ? FW_BOLD : FW_NORMAL; // 400 regular, 700 Semibold (closer to what
                                                       // 8x12 bitmap is, visually)
    memset(cfi.FaceName, 0, sizeof(cfi.FaceName));
    std::wstring face_name_w{UTF8ToWide(face_name)};
    wcscpy_s(cfi.FaceName, face_name_w.data());
    if (!SetCurrentConsoleFontEx(hcsb, FALSE, &cfi)) {
        std::println(stderr, "{}:{} Font change failed.", __func__, __LINE__);
        print_error(GetLastError());
        return false;
    }
    return true;
}

/**
 @brief Construct an array of UTF-8 launch arguments.

 @param argc Same as argc in int main(). Total amount of arguments.
 @return std::vector<std::string> arguments.
*/
std::vector<std::string> argv(int argc)
{
    LPWSTR  cmd_line_w = GetCommandLineW(); // Doesn't need to be freed.
    LPWSTR *argvw = CommandLineToArgvW(cmd_line_w, &argc);
    auto    u8loc = _create_locale(LC_CTYPE, ".UTF8");

    std::vector<std::string> argvu{(size_t)argc};
    for (int i = 0; i < argc; i++) {
        argvu[i] = WideToUTF8(argvw[i]);
    }
    LocalFree(argvw);
    _free_locale(u8loc);
    return argvu;
}

/**
 @brief An implementation of getenv using GetEnvironmentVariableW.

 The difference between this and real getenv is that this apparently sees changes easier. E.g.
 SetEnvironmentVariable will not change getenv, but will affect this one.
 @param envvar Name of the variable to query (no %).
 @return std::string Envvar value, or empty on failure.
*/
std::string getenv(std::string const &envvar)
{
    size_t required_size =
        0x7FFF; // GetEnvironmentVariableW(UTF8ToWide(envvar).c_str(), nullptr, 0) - 1;
    std::wstring result(required_size, L'\0');
    required_size =
        GetEnvironmentVariableW(UTF8ToWide(envvar).c_str(), result.data(), required_size + 1);
    if (required_size == 0) {
        print_error(GetLastError());
        return std::string{};
    }
    result.resize(required_size);
    std::string res_u = WideToUTF8(result);
    return res_u;
}

/**
 @brief Tries to print a Cyrillic line. Temporarily overrides the locale for itself.

 @return true if everything is fine.
 @return false if an exception was thrown.
*/
bool FontCrashTest()
{
    bool result = true;
    auto old_codepage = GetConsoleOutputCP();
    auto current_locale = _wsetlocale(LC_CTYPE, nullptr);
    try {
        std::setlocale(LC_CTYPE, ".UTF8");
        SetConsoleOutputCP(65001);
        std::print("{}", "tệửệmжё¶§°ðѦѢѣѬѮ֍₽①⓭┗╉╢╳"); // Crash it
        std::print("{}", std::string(24, '\b'));      // Back to the beginning of what we printed
        std::print("{}", std::string(24, ' '));       // Erase test line if it didn't crash
        std::print("{}", std::string(24, '\b'));      // Back to the beginning of what we printed
    }
    catch (...) {
        result = false;
    }
    // This changes the console state, so I assume it's not rolled back on throw.
    _wsetlocale(LC_CTYPE, current_locale);
    SetConsoleOutputCP(old_codepage);
    return result;
}

} // namespace osfs