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
 * Last modified for version 1.4.0.0
 */

#include "NativePlatform.h"
#include "VisualStylesHook.h"
#include <cwchar>
#include <cerrno>
#include <climits>
#include <windows.h>
#include <cstring>
#include <dwmapi.h>

/// Optional native Windows version entry point.
using WindowsVersionFunction = LONG(WINAPI*)(OSVERSIONINFOW* version);

/// Run-dialog history lookup state.
struct RunDialogHistorySearch {
    HWND history = nullptr;
    bool found = false;
};

/// Custom-frame classification and bounded native caption queries.
constexpr wchar_t ChromiumWindowClassPrefix[] = L"Chrome_WidgetWin_";
constexpr UINT FrameQueryTimeout = 50;
constexpr int CaptionButtonElements[] = { 2, 3, 4, 5 };
constexpr int CaptionButtonHits[] = { HTMINBUTTON, HTMAXBUTTON, HTHELP, HTCLOSE };
constexpr DWORD HiddenCaptionElement = STATE_SYSTEM_INVISIBLE | STATE_SYSTEM_OFFSCREEN;
constexpr DWORD NoRedirectionBitmapStyle = 0x00200000;
constexpr DWORD UnsupportedFrameStyles = WS_EX_LAYERED
    | WS_EX_TRANSPARENT
    | NoRedirectionBitmapStyle
    | WS_EX_LAYOUTRTL;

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

/// Excludes known custom-frame families and windows that cannot expose a standard caption.
static bool IsNativeFrameCandidate(HWND root) {
    LONG_PTR style = GetWindowLongPtrW(root, GWL_STYLE);
    if (!root
            || root == GetDesktopWindow()
            || root == GetShellWindow()
            || style & WS_CHILD
            || (style & WS_CAPTION) != WS_CAPTION
            || GetWindowLongPtrW(root, GWL_EXSTYLE) & UnsupportedFrameStyles) {
        return false;
    }
    wchar_t className[256] = {};
    int length = GetClassNameW(root, className, ARRAYSIZE(className));
    int prefix = _wcsnicmp(className, ChromiumWindowClassPrefix,
        ARRAYSIZE(ChromiumWindowClassPrefix) - 1);
    if (!length
            || length == ARRAYSIZE(className) - 1
            || prefix == 0) {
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
    return IsThemeProcessAllowed(root, IsExplorerWindow(root)) && !IsShellDialog(root);
}

/// Checks a native caption rectangle without moving the pointer or sending any input.
/// DWM may retain HTCAPTION for native minimize and maximize buttons while rendering is enabled.
static bool HasNativeCaptionHit(HWND window, const RECT& bounds, int expected, bool composited) {
    if (IsRectEmpty(&bounds)) {
        return false;
    }
    LONG x = bounds.left + (bounds.right - bounds.left) / 2;
    LONG y = bounds.top + (bounds.bottom - bounds.top) / 2;
    if (x < SHRT_MIN || x > SHRT_MAX || y < SHRT_MIN || y > SHRT_MAX) {
        return false;
    }
    LPARAM point = MAKELPARAM(static_cast<short>(x), static_cast<short>(y));
    DWORD_PTR result = 0;
    LRESULT sent = SendMessageTimeoutW(window, WM_NCHITTEST, 0, point,
        SMTO_ABORTIFHUNG | SMTO_BLOCK, FrameQueryTimeout, &result);
    bool dwmButton = composited && (expected == HTMINBUTTON || expected == HTMAXBUTTON);
    LRESULT hit = static_cast<LRESULT>(result);
    return sent && (hit == expected || dwmButton && hit == HTCAPTION);
}

/// Requires a native caption outside client content and matching caption-button hit-test rectangles.
static bool HasNativeWindowFrame(HWND window) {
    WINDOWINFO information = {};
    information.cbSize = sizeof(information);
    if (!IsWindowVisible(window) || IsIconic(window) || !GetWindowInfo(window, &information)) {
        return false;
    }
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    if (!threadId || processId == GetCurrentProcessId() && threadId != GetCurrentThreadId()) {
        return false;
    }
    TITLEBARINFOEX title = {};
    title.cbSize = sizeof(title);
    DWORD_PTR result = 0;
    if (!SendMessageTimeoutW(window, WM_GETTITLEBARINFOEX, 0, reinterpret_cast<LPARAM>(&title),
            SMTO_ABORTIFHUNG | SMTO_BLOCK, FrameQueryTimeout, &result)) {
        return false;
    }
    const RECT& bounds = information.rcWindow;
    const RECT& client = information.rcClient;
    RECT caption = title.rcTitleBar;
    if (title.rgstate[0] & (HiddenCaptionElement | STATE_SYSTEM_UNAVAILABLE)
            || IsRectEmpty(&caption)
            || IsRectEmpty(&client)
            || caption.left < bounds.left
            || caption.top < bounds.top
            || caption.right > bounds.right
            || caption.bottom > client.top) {
        return false;
    }
    BOOL composited = FALSE;
    HRESULT rendering = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED,
        &composited, sizeof(composited));
    if (FAILED(rendering)) {
        return false;
    }
    bool buttonFound = false;
    for (size_t index = 0; index < ARRAYSIZE(CaptionButtonElements); ++index) {
        int element = CaptionButtonElements[index];
        if (title.rgstate[element] & HiddenCaptionElement) {
            continue;
        }
        const RECT& button = title.rgrect[element];
        if (IsRectEmpty(&button)
                || button.left < bounds.left
                || button.top < bounds.top
                || button.right > bounds.right
                || button.bottom > client.top) {
            return false;
        }
        if (!(title.rgstate[element] & STATE_SYSTEM_UNAVAILABLE)) {
            if (!HasNativeCaptionHit(window, button, CaptionButtonHits[index], composited != FALSE)) {
                return false;
            }
            buttonFound = true;
        }
        if (button.left < caption.right) {
            caption.right = button.left;
        }
    }
    return buttonFound && HasNativeCaptionHit(window, caption, HTCAPTION, false);
}

/// Checks the properties that record this owner's window changes, including parent-only color subclasses.
bool HasWindowAppearance(HWND window, HWND owner) {
    return owner && (GetPropW(window, VisualStylesAppliedProperty) == owner
        || GetPropW(window, VisualStylesWindowOverrideProperty) == owner
        || GetPropW(window, VisualStylesFrameOverrideProperty) == owner
        || GetPropW(window, WindowHeaderAppliedProperty) == owner
        || GetPropW(window, ControlColorsAttachedProperty) == owner);
}

/// Allows Basic only after native-frame verification or recognition of its existing tracked state.
bool IsBasicWindowAllowed(HWND window, bool verified) {
    HWND root = GetAncestor(window, GA_ROOT);
    return root == window && IsNativeFrameCandidate(root) && (verified || HasNativeWindowFrame(root));
}

/// Applies the same frame policy to a root and every control in its client hierarchy.
bool IsClassicWindowAllowed(HWND window, HWND owner) {
    HWND root = GetAncestor(window, GA_ROOT);
    return IsNativeFrameCandidate(root)
        && (HasWindowAppearance(root, owner) || HasNativeWindowFrame(root));
}

/// Filters native windows eligible for the experimental visual-style change.
bool IsNativeThemeTarget(HWND window) {
    if (GetAncestor(window, GA_ROOT) == window) {
        return true;
    }
    constexpr const wchar_t* classes[]{
        L"Button",
        L"Edit",
        L"Static",
        L"ListBox",
        L"ComboBox",
        L"ComboLBox",
        L"ScrollBar",
        L"SysListView32",
        L"SysTreeView32",
        L"SysHeader32",
        L"msctls_trackbar32",
        L"msctls_updown32",
        L"msctls_progress32",
        L"SysDateTimePick32",
        L"SysMonthCal32",
        L"SysLink"
    };
    wchar_t className[64]{};
    if (!GetClassNameW(window, className, ARRAYSIZE(className))) {
        return false;
    }
    for (const wchar_t* nativeClass : classes) {
        if (lstrcmpiW(className, nativeClass) == 0) {
            return true;
        }
    }
    return false;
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
    int width;
    if (value < 0) {
        width = MulDiv(-value, dpi, 1440);
    } else {
        width = MulDiv(value, dpi, 96);
    }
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
