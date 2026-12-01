/**
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 **
 * Last modified for version 1.0.0.0
 */

#include "NativePlatform.h"
#include <cwchar>
#include <cerrno>
#include <climits>
#include <windows.h>
#include <cstring>
#include <uxtheme.h>

/// Optional native Windows version entry point.
using WindowsVersionFunction = LONG(WINAPI*)(OSVERSIONINFOW* version);

/// Run-dialog history lookup state.
struct RunDialogHistorySearch {
    HWND history = nullptr;
    bool found = false;
};

/// Run-dialog controls and shell window-class filters.
constexpr int RunDialogCommandId = 12298;
constexpr int RunDialogButtonIds[]{ IDOK, IDCANCEL, 12288 };
constexpr const wchar_t* BasicExcludedClasses[]{
    L"SimpleWindowSwitcher_{BEA057BB-66C7-4758-A610-FAE6013E9F98}",
    L"CabinetWClass",
    L"ExploreWClass",
    L"ConsoleWindowClass",
    L"CASCADIA_HOSTING_WINDOW_CLASS",
    L"ApplicationFrameWindow",
    L"Windows.UI.Core.CoreWindow",
    L"WinUIDesktopWin32WindowClass"
};

constexpr const wchar_t* ShellWindowClasses[]{
    L"Progman",
    L"WorkerW",
    L"Shell_TrayWnd",
    L"Shell_SecondaryTrayWnd",
    L"XamlExplorerHostIslandWindow",
    L"Xaml_WindowedPopupClass",
    L"TopLevelWindowForOverflowXamlIsland",
    L"ControlCenterWindow"
};

/// Offsets of names and attributes in native directory-information records.
constexpr size_t DirectoryAttributesOffset = 56;
constexpr size_t DirectoryNameLengthOffset = 60;
constexpr size_t DirectoryNameOffset = 64;
constexpr size_t FullDirectoryNameOffset = 68;
constexpr size_t BothDirectoryNameOffset = 94;
constexpr size_t IdBothDirectoryNameOffset = 104;
constexpr size_t IdFullDirectoryNameOffset = 80;
constexpr size_t ExtendedDirectoryNameOffset = 88;
constexpr size_t ExtendedBothDirectoryNameOffset = 114;
constexpr size_t Extended64BothDirectoryNameOffset = 106;
constexpr size_t ExtendedAllDirectoryNameOffset = 96;
constexpr size_t ExtendedAllBothDirectoryNameOffset = 122;

/// Reads the actual Windows version through the native version-query entry point.
static bool ReadWindowsVersion(OSVERSIONINFOW& version) {
    HMODULE module = GetModuleHandleW(L"ntdll.dll");
    WindowsVersionFunction readVersion = module
        ? reinterpret_cast<WindowsVersionFunction>(GetProcAddress(module, "RtlGetVersion"))
        : nullptr;
    version.dwOSVersionInfoSize = sizeof(version);
    return readVersion && readVersion(&version) >= 0;
}

/// Checks the actual Windows build against the Windows 11 minimum build.
bool IsWindows11() {
    OSVERSIONINFOW version = {};
    return ReadWindowsVersion(version) && version.dwMajorVersion >= 10 && version.dwBuildNumber >= 22000;
}

/// Checks the actual Windows version against Windows 8 and Windows Server 2012.
bool IsWindows8OrLater() {
    OSVERSIONINFOW version = {};
    return ReadWindowsVersion(version)
        && (version.dwMajorVersion > 6 || version.dwMajorVersion == 6 && version.dwMinorVersion >= 2);
}

/// Recognizes the native Run dialog's top-level frame.
static bool IsRunDialogFrame(HWND window) {
    HWND root = GetAncestor(window, GA_ROOT);
    wchar_t className[64]{};
    if (!GetClassNameW(root, className, ARRAYSIZE(className))) {
        return false;
    }
    if (lstrcmpiW(className, L"#32770") != 0) {
        return false;
    }
    HWND command = GetDlgItem(root, RunDialogCommandId);
    if (!GetClassNameW(command, className, ARRAYSIZE(className)) || lstrcmpiW(className, L"ComboBox") != 0) {
        return false;
    }
    for (int id : RunDialogButtonIds) {
        if (!GetClassNameW(GetDlgItem(root, id), className, ARRAYSIZE(className))
                || lstrcmpiW(className, L"Button") != 0) {
            return false;
        }
    }
    return true;
}

/// Finds the Run dialog while enumerating the candidate window hierarchy.
static BOOL CALLBACK FindRunDialogHistory(HWND window, LPARAM parameter) {
    RunDialogHistorySearch* search = reinterpret_cast<RunDialogHistorySearch*>(parameter);
    if (IsRunDialogFrame(window)) {
        COMBOBOXINFO information{ sizeof(information) };
        if (GetComboBoxInfo(GetDlgItem(window, RunDialogCommandId), &information)
                && information.hwndList == search->history) {
            search->found = true;
            return FALSE;
        }
    }
    return TRUE;
}

/// Recognizes a Run-dialog frame or a window belonging to its hierarchy.
bool IsRunDialog(HWND window) {
    HWND root = GetAncestor(window, GA_ROOT);
    if (IsRunDialogFrame(root)) {
        return true;
    }
    wchar_t className[64]{};
    if (!GetClassNameW(root, className, ARRAYSIZE(className)) || lstrcmpiW(className, L"ComboLBox") != 0) {
        return false;
    }
    RunDialogHistorySearch search{ root, false };
    EnumThreadWindows(GetWindowThreadProcessId(root, nullptr), FindRunDialogHistory,
        reinterpret_cast<LPARAM>(&search));
    return search.found;
}

/// Excludes Explorer theme changes except for the supported Run-dialog hierarchy.
bool IsThemeProcessAllowed(HWND window, bool explorerProcess) {
    return !explorerProcess || IsRunDialog(window);
}

/// Finds shell-specific child content during dialog classification.
static BOOL CALLBACK FindShellDialogContent(HWND window, LPARAM parameter) {
    wchar_t className[64]{};
    GetClassNameW(window, className, ARRAYSIZE(className));
    if (lstrcmpiW(className, L"DUIViewWndClassName") == 0 || lstrcmpiW(className, L"DirectUIHWND") == 0) {
        *reinterpret_cast<bool*>(parameter) = true;
        return FALSE;
    }
    return TRUE;
}

/// Recognizes shell dialogs excluded from legacy frame changes.
static bool IsShellDialog(HWND window) {
    wchar_t className[64]{};
    GetClassNameW(window, className, ARRAYSIZE(className));
    if (lstrcmpiW(className, L"#32770") != 0) {
        return false;
    }
    bool shellContent = false;
    EnumChildWindows(window, FindShellDialogContent, reinterpret_cast<LPARAM>(&shellContent));
    return shellContent;
}

/// Recognizes the native top-level Explorer folder-window classes.
bool IsExplorerFolderWindow(HWND window) {
    HWND root = GetAncestor(window, GA_ROOT);
    wchar_t className[64]{};
    GetClassNameW(root, className, ARRAYSIZE(className));
    return lstrcmpiW(className, L"CabinetWClass") == 0 || lstrcmpiW(className, L"ExploreWClass") == 0;
}

/// Checks whether the window belongs to explorer.exe.
bool IsExplorerWindow(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    wchar_t executable[MAX_PATH]{};
    DWORD length = ARRAYSIZE(executable);
    bool found = QueryFullProcessImageNameW(process, 0, executable, &length) != FALSE;
    CloseHandle(process);
    if (!found) {
        return false;
    }
    const wchar_t* name = wcsrchr(executable, L'\\');
    return lstrcmpiW(name ? name + 1 : executable, L"explorer.exe") == 0;
}

/// Filters candidate top-level windows for the Windows Basic frame feature.
bool IsBasicWindowAllowed(HWND window) {
    HWND root = GetAncestor(window, GA_ROOT);
    if (!root || root != window || (GetWindowLongPtrW(root, GWL_STYLE) & WS_CAPTION) != WS_CAPTION) {
        return false;
    }
    wchar_t className[64]{};
    if (!GetClassNameW(root, className, ARRAYSIZE(className))) {
        return false;
    }
    for (const wchar_t* excluded : BasicExcludedClasses) {
        if (lstrcmpiW(className, excluded) == 0) {
            return false;
        }
    }
    return IsThemeProcessAllowed(root, IsExplorerWindow(root)) && !IsShellDialog(root);
}

/// Filters candidate windows for legacy caption and visual-style changes.
bool IsClassicWindowAllowed(HWND window) {
    HWND root = GetAncestor(window, GA_ROOT);
    if (!root
            || root == GetDesktopWindow()
            || root == GetShellWindow()
            || IsExplorerFolderWindow(root)
            || !IsThemeProcessAllowed(root, IsExplorerWindow(root))) {
        return false;
    }
    wchar_t className[64]{};
    if (!GetClassNameW(root, className, ARRAYSIZE(className))) {
        return false;
    }
    for (const wchar_t* excluded : BasicExcludedClasses) {
        if (lstrcmpiW(className, excluded) == 0) {
            return false;
        }
    }
    for (const wchar_t* excluded : ShellWindowClasses) {
        if (lstrcmpiW(className, excluded) == 0) {
            return false;
        }
    }
    return !IsShellDialog(root);
}

/// Reads native nonclient metrics and applies the requested caption-width handling.
HRESULT ReadSystemWindowMetrics(NONCLIENTMETRICSW& metrics) {
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    wchar_t captionWidth[32]{};
    DWORD size = sizeof(captionWidth);
    LSTATUS status = RegGetValueW(HKEY_CURRENT_USER, L"Control Panel\\Desktop\\WindowMetrics",
        L"CaptionWidth", RRF_RT_REG_SZ, nullptr, captionWidth, &size);
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    wchar_t* end = nullptr;
    errno = 0;
    long value = wcstol(captionWidth, &end, 10);
    if (errno == ERANGE || end == captionWidth || *end || value == LONG_MIN) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    HDC context = GetDC(nullptr);
    if (!context) {
        return E_FAIL;
    }
    int dpi = GetDeviceCaps(context, LOGPIXELSX);
    ReleaseDC(nullptr, context);
    int width = value < 0 ? MulDiv(-value, dpi, 1440) : MulDiv(value, dpi, 96);
    if (width <= 0) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    metrics.iCaptionWidth = width;
    return S_OK;
}

/// Marks supported directory records whose names begin with a dot as hidden in the returned listing.
void HideDotFileEntries(void* buffer, size_t length, unsigned long informationClass) {
    size_t nameOffset = 0;
    switch (informationClass) {
        case 1:
            nameOffset = DirectoryNameOffset;
            break;
        case 2:
            nameOffset = FullDirectoryNameOffset;
            break;
        case 3:
            nameOffset = BothDirectoryNameOffset;
            break;
        case 37:
            nameOffset = IdBothDirectoryNameOffset;
            break;
        case 38:
        case 78:
            nameOffset = IdFullDirectoryNameOffset;
            break;
        case 60:
            nameOffset = ExtendedDirectoryNameOffset;
            break;
        case 63:
            nameOffset = ExtendedBothDirectoryNameOffset;
            break;
        case 79:
            nameOffset = Extended64BothDirectoryNameOffset;
            break;
        case 80:
            nameOffset = ExtendedAllDirectoryNameOffset;
            break;
        case 81:
            nameOffset = ExtendedAllBothDirectoryNameOffset;
            break;
        default:
            return;
    }
    BYTE* entry = static_cast<BYTE*>(buffer);
    while (entry && length >= nameOffset) {
        ULONG nameLength = 0;
        ULONG nextOffset = 0;
        memcpy(&nameLength, entry + DirectoryNameLengthOffset, sizeof(nameLength));
        memcpy(&nextOffset, entry, sizeof(nextOffset));
        if (nameLength % sizeof(wchar_t) || nameLength > length - nameOffset) {
            return;
        }
        if (nameLength >= 2 * sizeof(wchar_t)) {
            wchar_t firstCharacters[2]{};
            memcpy(firstCharacters, entry + nameOffset, sizeof(firstCharacters));
            if (firstCharacters[0] == L'.'
                    && (firstCharacters[1] != L'.' || nameLength > sizeof(firstCharacters))) {
                ULONG attributes = 0;
                memcpy(&attributes, entry + DirectoryAttributesOffset, sizeof(attributes));
                attributes |= FILE_ATTRIBUTE_HIDDEN;
                memcpy(entry + DirectoryAttributesOffset, &attributes, sizeof(attributes));
            }
        }
        if (!nextOffset || nextOffset < nameOffset + nameLength || nextOffset > length) {
            return;
        }
        entry += nextOffset;
        length -= nextOffset;
    }
}

/// Updates the process theme flags under the state lock and reports whether they changed.
bool ProcessThemeState::Apply(bool enabled) {
    AcquireSRWLockExclusive(&lock);
    DWORD current = GetThemeAppProperties();
    DWORD desired = current;
    if (enabled) {
        if (!overridden) {
            previousFlags = current;
            overridden = true;
        }
        desired = 0;
        appliedFlags = desired;
    } else if (overridden) {
        if (current == appliedFlags) {
            desired = previousFlags;
        }
        overridden = false;
    }
    if (current != desired) {
        SetThemeAppProperties(desired);
    }
    ReleaseSRWLockExclusive(&lock);
    return current != desired;
}
