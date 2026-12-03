#include "Elevation.h"
#include <shellapi.h>
#include <cwchar>

namespace {
constexpr wchar_t kChildFlag[] = L"--elevated";
}

namespace Elevation {

bool IsElevated() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return false;
    TOKEN_ELEVATION info{};
    DWORD size = 0;
    const bool elevated = GetTokenInformation(token, TokenElevation, &info, sizeof(info), &size) && info.TokenIsElevated != 0;
    CloseHandle(token);
    return elevated;
}

bool IsElevatedChild() { return wcsstr(GetCommandLineW(), kChildFlag) != nullptr; }

Result RelaunchElevated() {
    wchar_t path[MAX_PATH * 2]{};
    const DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (n == 0 || n >= ARRAYSIZE(path)) return Result::Failed;

    SHELLEXECUTEINFOW sei{sizeof(sei)};
    sei.fMask = SEE_MASK_NOCLOSEPROCESS | SEE_MASK_NOASYNC;
    sei.lpVerb = L"runas";  // the standard "Run as administrator"; Windows asks the user
    sei.lpFile = path;
    sei.lpParameters = kChildFlag;
    sei.nShow = SW_SHOWNORMAL;
    if (ShellExecuteExW(&sei)) {
        if (sei.hProcess) CloseHandle(sei.hProcess);
        return Result::Started;
    }
    return GetLastError() == ERROR_CANCELLED ? Result::Cancelled : Result::Failed;
}

}  // namespace Elevation
