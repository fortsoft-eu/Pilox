/**
 * Modifications for Pilox.
 * Original source: Simple Window Switcher (see README.md).
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2 of the GNU General Public License
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. See license.txt.
 **
 * Last modified for version 1.0.0.0
 */

#include "WindowSwitcher.h"

/// Resources and frame values shared by the switcher paint stages.
typedef struct sws_PaintState {
    HDC dc;
    void* graphics;
    sws_WindowSwitcherLayoutWindow* windows;
    RGBQUAD background;
    RGBQUAD color;
    BOOL visible;
    DWORD flags;
} sws_PaintState;

static void _sws_WindowSwitcher_UpdateAccessibleText(sws_WindowSwitcher* _this);
static void WINAPI _sws_WindowSwitcher_Calculate(sws_WindowSwitcher* _this, HWND* pOldHWNDs,
    DWORD cntOldHWNDs, DWORD dwOldIndex);
static sws_error_t _sws_WindowSwitcher_GetCloseButtonRectFromIndex(sws_WindowSwitcher* _this, DWORD dwIndex,
    LPRECT lpRect);
static LRESULT _sws_WindowsSwitcher_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static sws_error_t _sws_WindowSwitcher_RegisterWindowClass(sws_WindowSwitcher* _this);
static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_QueryInterface(
    sws_IInputSwitchCallback* _this, REFIID riid, void** ppvObject);
static ULONG STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_AddRefRelease(
    sws_IInputSwitchCallback* _this);
static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_OnUpdateProfile(
    sws_IInputSwitchCallback* _this, IInputSwitchCallbackUpdateData* ud);
static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_Stub(
    sws_IInputSwitchCallback* _this);
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ProfileCountStub(sws_IInputSwitchCallback* value,
    int first, int second);
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ShowHideStub(sws_IInputSwitchCallback* value,
    int status);
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ImeStub(sws_IInputSwitchCallback* value, void* ime);
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ContextStub(sws_IInputSwitchCallback* value, char flags);
static const sws_IInputSwitchCallbackVtbl _sws_WindowSwitcher_InputSwitchCallbackVtbl = {
    _sws_WindowsSwitcher_IInputSwitchCallback_QueryInterface,
    _sws_WindowsSwitcher_IInputSwitchCallback_AddRefRelease,
    _sws_WindowsSwitcher_IInputSwitchCallback_AddRefRelease,
    _sws_WindowsSwitcher_IInputSwitchCallback_OnUpdateProfile,
    _sws_WindowsSwitcher_IInputSwitchCallback_Stub,
    _sws_WindowSwitcher_ProfileCountStub,
    _sws_WindowSwitcher_ShowHideStub,
    _sws_WindowSwitcher_ImeStub,
    _sws_WindowsSwitcher_IInputSwitchCallback_Stub,
    _sws_WindowSwitcher_ContextStub,
    _sws_WindowsSwitcher_IInputSwitchCallback_Stub
};

/// Reads an application display name while retaining the original shell-item lifetime.
static BOOL _sws_WindowSwitcher_AumidTitle(sws_WindowSwitcherLayoutWindow* window, WCHAR* title,
        DWORD prefix) {
    if (!window->wszAUMID) {
        return FALSE;
    }
    IShellItem2* item = NULL;
    HRESULT result = SHCreateItemInKnownFolder(&FOLDERID_AppsFolder, KF_FLAG_DONT_VERIFY,
        window->wszAUMID, &IID_IShellItem2, &item);
    if (FAILED(result) || !item) {
        return FALSE;
    }
    LPWSTR name = NULL;
    result = item->lpVtbl->GetDisplayName(item, SIGDN_NORMALDISPLAY, &name);
    BOOL loaded = SUCCEEDED(result) && name;
    if (loaded) {
        wcscpy_s(title + prefix, MAX_PATH - prefix, name);
        CoTaskMemFree(name);
    }
    item->lpVtbl->Release(item);
    return loaded;
}

/// Applies the existing file-description and product-name choices to an application title.
static void _sws_WindowSwitcher_ItemTitle(IShellItem2* item, HWND window, WCHAR* title, DWORD prefix) {
    LPWSTR value = NULL;
    HRESULT result = item->lpVtbl->GetString(item, &PKEY_FileDescription, &value);
    if (FAILED(result)) {
        sws_WindowHelpers_GetWindowText(window, title + prefix, MAX_PATH - prefix);
        return;
    }
    size_t length = wcslen(value);
    BOOL executable = length >= 4
        && value[length - 1] == L'e'
        && value[length - 2] == L'x'
        && value[length - 3] == L'e'
        && value[length - 4] == L'.';
    if (!executable) {
        wcscpy_s(title + prefix, MAX_PATH - prefix, value);
        CoTaskMemFree(value);
        return;
    }
    CoTaskMemFree(value);
    result = item->lpVtbl->GetString(item, &PKEY_Software_ProductName, &value);
    if (SUCCEEDED(result)) {
        wcscpy_s(title + prefix, MAX_PATH - prefix, value);
        CoTaskMemFree(value);
    } else {
        sws_WindowHelpers_GetWindowText(window, title + prefix, MAX_PATH - prefix);
    }
}

/// Combines AppUserModelID and executable metadata using the original title-source order.
static void _sws_WindowSwitcher_ApplicationTitle(sws_WindowSwitcherLayoutWindow* window, WCHAR* title,
        DWORD prefix) {
    if (_sws_WindowSwitcher_AumidTitle(window, title, prefix)) {
        return;
    }
    IShellItem2* item = NULL;
    HRESULT result = SHCreateItemFromParsingName(window->wszPath, NULL, &IID_IShellItem2, &item);
    if (SUCCEEDED(result)) {
        _sws_WindowSwitcher_ItemTitle(item, window->hWnd, title, prefix);
        item->lpVtbl->Release(item);
    }
}

/// Formats the grouped-window count for the existing accessibility announcement.
static void _sws_WindowSwitcher_AccessibleCount(sws_WindowSwitcherLayoutWindow* window, WCHAR* wszTitle) {
    WCHAR wszTitle2[MAX_PATH];
    wszTitle[MAX_PATH - 1] = L'\0';
    wcscpy_s(wszTitle2, MAX_PATH, wszTitle);
    WCHAR wszFormat[MAX_PATH];
    HANDLE hExplorer = GetModuleHandleW(NULL);
    if (hExplorer) {
        if (window[0].dwCount) {
            LoadStringW(hExplorer, 11115, wszFormat, MAX_PATH);
        } else {
            LoadStringW(hExplorer, 11114, wszFormat, MAX_PATH);
        }
    }
    if (!hExplorer || !wszFormat) {
        if (window[0].dwCount) {
            wcscat_s(wszFormat, MAX_PATH, L"%s - %d running windows");
        } else {
            wcscat_s(wszFormat, MAX_PATH, L"%s - 1 running window");
        }
    }
    if (window[0].dwCount) {
        swprintf_s(wszTitle, MAX_PATH, wszFormat, wszTitle2,
            window[0].dwCount);
    } else {
        swprintf_s(wszTitle, MAX_PATH, wszFormat, wszTitle2);
    }
}

/// Selects desktop, window or grouped-application text for drawing and accessibility.
static void _sws_WindowSwitcher_WindowTitle(sws_WindowSwitcher* _this,
        sws_WindowSwitcherLayoutWindow* window, WCHAR* title, BOOL accessible) {
    if (_this->layout.bIncludeWallpaper && window->hWnd == _this->layout.hWndWallpaper) {
        sws_WindowHelpers_GetDesktopText(title);
        return;
    }
    WCHAR rundll32[MAX_PATH];
    GetSystemDirectoryW(rundll32, MAX_PATH);
    wcscat_s(rundll32, MAX_PATH, L"\\rundll32.exe");
    BOOL ordinary = _this->bAlwaysUseWindowTitleAndIcon
        || _this->mode != SWS_WINDOWSWITCHER_LAYOUTMODE_FULL
        || !_this->bSwitcherIsPerApplication
        || !window->wszPath
        || window->wszPath && !_wcsicmp(window->wszPath, rundll32);
    if (ordinary || window->dwCount <= 1) {
        sws_WindowHelpers_GetWindowText(window->hWnd, title, MAX_PATH);
        return;
    }
    DWORD prefix = 0;
    if (!accessible) {
        swprintf_s(title, MAX_PATH, L"(%d) ", window->dwCount);
        prefix = (DWORD)wcslen(title);
    }
    _sws_WindowSwitcher_ApplicationTitle(window, title, prefix);
    if (accessible) {
        _sws_WindowSwitcher_AccessibleCount(window, title);
    }
}

/// Updates the existing accessibility text after selecting a window.
static void _sws_WindowSwitcher_UpdateAccessibleText(sws_WindowSwitcher* _this) {
    sws_WindowSwitcherLayoutWindow* windows = _this->layout.pWindowList.pList;
    if (!windows) {
        return;
    }
    if (!_this->layout.pWindowList.cbSize) {
        SetWindowTextW(_this->hWndAccessible, L"");
        return;
    }
    WCHAR accessible[MAX_PATH * 2] = { 0 };
    WCHAR title[MAX_PATH] = { 0 };
    _sws_WindowSwitcher_WindowTitle(_this, &windows[_this->layout.iIndex], title, TRUE);
    swprintf_s(accessible, MAX_PATH * 2, L"%s: %d of %d", title,
        _this->layout.pWindowList.cbSize - _this->layout.iIndex, _this->layout.pWindowList.cbSize);
    SetWindowTextW(_this->hWndAccessible, accessible);
    NotifyWinEvent(EVENT_OBJECT_LIVEREGIONCHANGED, _this->hWndAccessible, OBJID_CLIENT, CHILDID_SELF);
}

// This enables correct reporting of DPAs being freed in Debug builds
static int _sws_WindowSwitcher_free_stub(void* p, void* pData) {
    UNREFERENCED_PARAMETER(pData);
#if defined(DEBUG) | defined(_DEBUG)
    printf("[sws] tshwnd::free: destroy [[ %p ]]\n", p);
#endif
    free(p);
    return 1;
}

static BOOL _sws_WindowSwitcher_MatchKeyboardLayout(HKEY key, DWORD index, const wchar_t* language,
        const wchar_t* device) {
    wchar_t name[9] = { 0 };
    DWORD length = 9;
    RegEnumKeyExW(key, index, name, &length, NULL, NULL, NULL, NULL);
    if (!name[0] || length != 8 || wcsncmp(name + 4, language, 4)) {
        return FALSE;
    }
    wchar_t layout[5] = { 0 };
    DWORD size = sizeof(layout);
    RegGetValueW(key, name, L"Layout Id", RRF_RT_REG_SZ, NULL, layout, &size);
    if (!layout[0] || size != sizeof(layout) || wcsncmp(layout, device, 4)) {
        return FALSE;
    }
    PostMessageW(FindWindowW(_T(SWS_WINDOWSWITCHER_CLASSNAME), NULL), WM_INPUTLANGCHANGE,
        0, (LPARAM)LoadKeyboardLayoutW(name, KLF_ACTIVATE));
    return TRUE;
}

/// Applies the notified input profile while preserving keyboard-layout lookup order.
/// Looks up and applies a keyboard device while retaining its registry-key lifetime.
static void _sws_WindowSwitcher_SelectKeyboardDevice(uint16_t language, uint16_t device) {
    wchar_t pwszLanguage[5];
    swprintf_s(pwszLanguage, 5, L"%04x", language);
    wchar_t pwszDevice[5];
    swprintf_s(pwszDevice, 5, L"%04x", device);
    HKEY hKey = NULL;
    RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SYSTEM\\CurrentControlSet\\Control\\Keyboard Layouts",
        0, KEY_READ, &hKey);
    if (!hKey) {
        return;
    }
    DWORD cSubKeys = 0;
    RegQueryInfoKeyW(hKey, NULL, NULL, NULL, &cSubKeys, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
    for (DWORD index = 0; index < cSubKeys; ++index) {
        if (_sws_WindowSwitcher_MatchKeyboardLayout(hKey, index, pwszLanguage, pwszDevice)) {
            break;
        }
    }
    RegCloseKey(hKey);
}

static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_OnUpdateProfile(
        sws_IInputSwitchCallback* _this, IInputSwitchCallbackUpdateData* ud) {
    UNREFERENCED_PARAMETER(_this);
    wchar_t pwszKLID[9];
    uint16_t language = ud->dwID & 0xFFFF;
    uint16_t device = ud->dwID >> 16 & 0x0FFF;
    if (device == language) {
        swprintf_s(pwszKLID, 9, L"%08x", language);
        PostMessageW(FindWindowW(_T(SWS_WINDOWSWITCHER_CLASSNAME), NULL), WM_INPUTLANGCHANGE,
            0, (LPARAM)LoadKeyboardLayoutW(pwszKLID, KLF_ACTIVATE));
    } else {
        _sws_WindowSwitcher_SelectKeyboardDevice(language, device);
    }
    return S_OK;
}

static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_QueryInterface(
        sws_IInputSwitchCallback* _this, REFIID riid, void** ppvObject) {
    if (!IsEqualIID(riid, &sws_IID_IInputSwitchCallback) && !IsEqualIID(riid, &IID_IUnknown)) {
        *ppvObject = NULL;
        return E_NOINTERFACE;
    }
    *ppvObject = _this;
    return S_OK;
}

static ULONG STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_AddRefRelease(
        sws_IInputSwitchCallback* _this) {
    UNREFERENCED_PARAMETER(_this);
    return 1;
}

static HRESULT STDMETHODCALLTYPE _sws_WindowsSwitcher_IInputSwitchCallback_Stub(
        sws_IInputSwitchCallback* _this) {
    UNREFERENCED_PARAMETER(_this);
    return S_OK;
}

/// Accepts profile-count notifications without changing the switcher state.
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ProfileCountStub(sws_IInputSwitchCallback* value,
        int first, int second) {
    UNREFERENCED_PARAMETER(value);
    UNREFERENCED_PARAMETER(first);
    UNREFERENCED_PARAMETER(second);
    return S_OK;
}

/// Accepts visibility notifications without changing the switcher state.
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ShowHideStub(sws_IInputSwitchCallback* value,
        int status) {
    UNREFERENCED_PARAMETER(value);
    UNREFERENCED_PARAMETER(status);
    return S_OK;
}

/// Accepts input-method notifications without changing the switcher state.
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ImeStub(sws_IInputSwitchCallback* value, void* ime) {
    UNREFERENCED_PARAMETER(value);
    UNREFERENCED_PARAMETER(ime);
    return S_OK;
}

/// Accepts context-flag notifications without changing the switcher state.
static HRESULT STDMETHODCALLTYPE _sws_WindowSwitcher_ContextStub(sws_IInputSwitchCallback* value,
        char flags) {
    UNREFERENCED_PARAMETER(value);
    UNREFERENCED_PARAMETER(flags);
    return S_OK;
}

static void _sws_WindowSwitcher_Wineventproc(HWINEVENTHOOK hWinEventHook, DWORD event, HWND hwnd,
        LONG idObject, LONG idChild, DWORD idEventThread, DWORD dwmsEventTime) {
    UNREFERENCED_PARAMETER(hWinEventHook);
    UNREFERENCED_PARAMETER(idChild);
    UNREFERENCED_PARAMETER(idEventThread);
    UNREFERENCED_PARAMETER(dwmsEventTime);
    if (event == EVENT_OBJECT_CREATE && hwnd && idObject == OBJID_WINDOW) {
        PostMessageW(FindWindowW(_T(SWS_WINDOWSWITCHER_CLASSNAME), NULL),
            RegisterWindowMessageW(L"SHELLHOOK"), HSHELL_WINDOWCREATED, (LPARAM)hwnd);
    } else if (event == EVENT_OBJECT_DESTROY && hwnd && idObject == OBJID_WINDOW) {
        PostMessageW(FindWindowW(_T(SWS_WINDOWSWITCHER_CLASSNAME), NULL),
            RegisterWindowMessageW(L"SHELLHOOK"), HSHELL_WINDOWDESTROYED, (LPARAM)hwnd);
    } else if (event == EVENT_SYSTEM_FOREGROUND
            && hwnd
            && idObject == OBJID_WINDOW
            && _sws_IsTopLevelWindow(hwnd)) {
        PostMessageW(FindWindowW(_T(SWS_WINDOWSWITCHER_CLASSNAME), NULL),
            RegisterWindowMessageW(L"SHELLHOOK"), HSHELL_RUDEAPPACTIVATED, (LPARAM)hwnd);
    }
}

/// Finds the retained record for a native window without changing list order.
static sws_window* _sws_WindowSwitcher_FindWindow(sws_WindowSwitcher* _this, HWND target) {
    sws_window* windows = _this->pHWNDList.pList;
    if (!windows) {
        return NULL;
    }
    for (UINT i = 0; i < (UINT)_this->pHWNDList.cbSize; ++i) {
        if (windows[i].hWnd == target) {
            return &windows[i];
        }
    }
    return NULL;
}

/// Finds a native window in the currently computed layout.
static int _sws_WindowSwitcher_LayoutIndex(sws_WindowSwitcher* _this, HWND target) {
    sws_WindowSwitcherLayoutWindow* windows = _this->layout.pWindowList.pList;
    for (UINT i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
        if (windows[i].hWnd == target) {
            return i;
        }
    }
    return -1;
}

/// Restores a selection through the existing linked application-window groups.
static int _sws_WindowSwitcher_GroupedSelection(sws_WindowSwitcher* _this, HWND target) {
    sws_WindowSwitcherLayoutWindow* windows = _this->layout.pWindowList.pList;
    for (UINT i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
        sws_window* current = _sws_WindowSwitcher_FindWindow(_this, windows[i].hWnd);
        for (; current != NULL; current = current->pNextWindow) {
            if (current->hWnd == target) {
                return i;
            }
        }
    }
    return -1;
}

/// Restores exact, preceding and grouped selections in their original priority order.
static int _sws_WindowSwitcher_RestoreSelection(sws_WindowSwitcher* _this, HWND* previous, DWORD count,
        DWORD index) {
    if (!IsWindowVisible(_this->hWnd) || index > count - 1) {
        return -1;
    }
    int selected = _sws_WindowSwitcher_LayoutIndex(_this, previous[index]);
    for (int j = index - 1; selected < 0 && j >= 0; j--) {
        selected = _sws_WindowSwitcher_LayoutIndex(_this, previous[j]);
    }
    if (selected < 0) {
        selected = _sws_WindowSwitcher_GroupedSelection(_this, previous[index]);
    }
    if (selected != -1) {
        _this->layout.iIndex = selected;
        if (_this->layout.iIndex > _this->layout.pWindowList.cbSize - 1) {
            _this->layout.iIndex = _this->layout.pWindowList.cbSize - 1;
        }
    }
    return selected;
}

/// Retains the existing desktop-toggle selection rules for a newly shown layout.
static void _sws_WindowSwitcher_DefaultSelection(sws_WindowSwitcher* _this, HWND initial) {
    if (_this->layout.pWindowList.cbSize == 1) {
        _this->layout.iIndex = 0;
    } else {
        _this->layout.iIndex = _this->layout.iIndex - 1 - _this->layout.numTopMost;
    }
    if (initial != _this->layout.hWndWallpaper) {
        return;
    }
    if (_this->layout.bWallpaperAlwaysLast) {
        if (!_this->layout.bWallpaperToggleBehavior) {
            _this->layout.iIndex = _this->layout.pWindowList.cbSize - 1;
        } else {
            _this->layout.iIndex = 0;
        }
    } else if (_this->layout.bWallpaperToggleBehavior) {
        _this->layout.iIndex = _this->layout.pWindowList.cbSize - 1;
    }
}

/// Rebuilds thumbnail pages and restores the previous window selection.
static void WINAPI _sws_WindowSwitcher_Calculate(sws_WindowSwitcher* _this, HWND* pOldHWNDs,
        DWORD cntOldHWNDs, DWORD dwOldIndex) {
    HWND hWndInitial;
    if (_this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_FULL
            && _this->layout.bIncludeWallpaper
            && _this->layout.bWallpaperAlwaysLast
            && _sws_WindowHelpers_IsDesktopRaised()
            && !IsWindowVisible(_this->hWnd)) {
        hWndInitial = _this->layout.hWndWallpaper;
    } else {
        hWndInitial = NULL;
    }
    while (true) {
        long long start = sws_milliseconds_now();
        if (!_this->lastMiniModehWnd) {
            HWND hFw = GetForegroundWindow();
            HWND hOwner = GetWindow(hFw, GW_OWNER);
            _this->lastMiniModehWnd = hOwner && IsWindowVisible(hOwner) ? hOwner : hFw;
        }
        sws_WindowSwitcherLayout_Initialize(&_this->layout, _this->hMonitor, _this->hWnd,
            &_this->dwRowHeight, &_this->pHWNDList, _this->mode ? _this->lastMiniModehWnd : NULL,
            _this->hWndWallpaper);
        long long init = sws_milliseconds_now();
        sws_WindowSwitcherLayout_ComputeLayout(&_this->layout,
            SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_INITIAL, hWndInitial);
        long long fin = sws_milliseconds_now();
        printf("[sws] CalculateHelper %d [[ %lld + %lld = %lld ]].\n", _this->mode, init - start,
            fin - init, fin - start);
        sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
        int selectionIndex = _sws_WindowSwitcher_RestoreSelection(_this, pOldHWNDs, cntOldHWNDs, dwOldIndex);
        if (selectionIndex == -1) {
            _sws_WindowSwitcher_DefaultSelection(_this, hWndInitial);
        }
        if (_this->layout.iIndex < 0) {
            _this->layout.iIndex = 0;
        }
        _this->cwIndex = -1;
        _this->cwMask = 0;
        _this->bPartialRedraw = FALSE;
        if (_this->layout.pWindowList.cbSize == 0 || pWindowList[_this->layout.iIndex].hThumbnail) {
            break;
        } else {
            hWndInitial = pWindowList[_this->layout.iIndex].hWnd;
            sws_WindowSwitcherLayout_Clear(&_this->layout);
        }
    }
}

static void _sws_WindowsSwitcher_DecideThumbnails(sws_WindowSwitcher* _this, DWORD dwMode) {
    UNREFERENCED_PARAMETER(dwMode);
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (pWindowList) {
        for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
            if (pWindowList[i].hThumbnail) {
                DWM_THUMBNAIL_PROPERTIES dskThumbProps;
                ZeroMemory(&dskThumbProps, sizeof(DWM_THUMBNAIL_PROPERTIES));
                dskThumbProps.dwFlags = DWM_TNP_VISIBLE;
                dskThumbProps.fVisible = TRUE;
                DwmUpdateThumbnailProperties(pWindowList[i].hThumbnail, &dskThumbProps);
            }
        }
    }
}

static sws_error_t _sws_WindowSwitcher_GetCloseButtonRectFromIndex(sws_WindowSwitcher* _this, DWORD dwIndex,
        LPRECT lpRect) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (pWindowList) {
        RECT rc = pWindowList[dwIndex].rcWindow;
        lpRect->left = rc.right - _this->layout.cbRowTitleHeight;
        lpRect->top = rc.top + _this->layout.cbTopPadding;
        lpRect->right = rc.right - _this->layout.cbRightPadding;
        lpRect->bottom = rc.top + _this->layout.cbRowTitleHeight;
        return SWS_ERROR_SUCCESS;
    }
    return SWS_ERROR_GENERIC_ERROR;
}

void _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(sws_WindowSwitcher* _this) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (_this->layout.bIncludeWallpaper
            && pWindowList[_this->layout.iIndex].hWnd == _this->layout.hWndWallpaper) {
        _sws_WindowHelpers_ToggleDesktop();
    } else {
        sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
        if (pWindowList) {
            wchar_t tt[MAX_PATH];
            sws_WindowHelpers_GetWindowText(pWindowList[_this->layout.iIndex].hWnd, tt, MAX_PATH);
            wprintf(L"[sws] Chosen window: %s\n", tt);
            sws_WindowHelpers_GetWindowText(
                sws_WindowHelpers_GetLastActivePopup(pWindowList[_this->layout.iIndex].hWnd), tt, MAX_PATH);
            wprintf(L"[sws] Last active popup: %s\n", tt);
            GetClassNameW(GetWindow(pWindowList[_this->layout.iIndex].hWnd, GW_OWNER), tt, MAX_PATH);
            wprintf(L"[sws] Owner of window: %s\n", tt);
            HWND hLastActivePopup =
                sws_WindowHelpers_GetLastActivePopup(pWindowList[_this->layout.iIndex].hWnd);
            HWND targetWindow = IsWindowVisible(hLastActivePopup)
                ? hLastActivePopup
                : pWindowList[_this->layout.iIndex].hWnd;
            SwitchToThisWindow(targetWindow, TRUE);
        }
    }
    ShowWindow(_this->hWnd, SW_HIDE);
}

void sws_WindowSwitcher_RefreshTheme(sws_WindowSwitcher* _this) {
    sws_WindowHelpers_RefreshImmersiveColorPolicyState();
    sws_error_Report(sws_error_GetFromInternalError(sws_WindowHelpers_ShouldSystemUseDarkMode(
        &_this->bIsDarkMode)), NULL);
    if (_this->dwColorScheme) {
        _this->bIsDarkMode = _this->dwColorScheme - 1;
    }
    printf("[sws] Refreshing theme: %d\n", _this->dwTheme);
    INT preference = _this->dwCornerPreference;
    DwmSetWindowAttribute(_this->hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &preference, sizeof(preference));
    MARGINS marGlassInset = { 0, 0, 0, 0 };
    DwmExtendFrameIntoClientArea(_this->hWnd, &marGlassInset);
    sws_WindowHelpers_SetMicaMaterialForThisWindow(_this->hWnd, FALSE);
    int s = 0;
    if (sws_global_rovi.dwBuildNumber < 18985) {
        s = -1;
    }
    DwmSetWindowAttribute(_this->hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE + s, &_this->bIsDarkMode, sizeof(BOOL));
    sws_WindowHelpers_SetWindowBlur(_this->hWnd, 0, 0, 0);
    DWORD dwOpacity = 95;
    DWORD dwSize = sizeof(DWORD);
    sws_SHRegGetValueFromHKCUHKLM(
        L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\MultitaskingView\\AltTabViewHost",
        L"Grid_backgroundPercent", SRRF_RT_REG_DWORD, NULL, &dwOpacity, (LPDWORD)&dwSize);
    _this->opacity = dwOpacity * 255 / 100;
    LONG_PTR exs = GetWindowLongPtrW(_this->hWnd, GWL_EXSTYLE);
    if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
        exs |= WS_EX_LAYERED;
    } else {
        exs &= ~WS_EX_LAYERED;
    }
    SetWindowLongPtrW(_this->hWnd, GWL_EXSTYLE, exs);
    DWORD backgroundColor = _this->bIsDarkMode
        ? SWS_WINDOWSWITCHER_BACKGROUND_COLOR
        : SWS_WINDOWSWITCHER_BACKGROUND_COLOR_LIGHT;
    if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_BACKDROP) {
        DWORD blur = (DWORD)(dwOpacity / 100.0 * 255);
        if (_this->hTheme) {
            sws_WindowHelpers_SetWindowBlur(_this->hWnd, 4, backgroundColor, blur);
        }
    } else if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_MICA) {
        sws_WindowHelpers_PermitDarkMode(_this->hWnd);
        MARGINS marGlassInset = { -1, -1, -1, -1 };
        DwmExtendFrameIntoClientArea(_this->hWnd, &marGlassInset);
        sws_WindowHelpers_SetMicaMaterialForThisWindow(_this->hWnd, TRUE);
    }
    if (_this->hBackgroundBrush) {
        DeleteObject(_this->hBackgroundBrush);
    }
    if (_this->dwTheme) {
        _this->hBackgroundBrush = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
    } else {
        _this->hBackgroundBrush = (HBRUSH)CreateSolidBrush(backgroundColor);
    }
    if (_this->hContourBrush) {
        DeleteObject(_this->hContourBrush);
    }
    DWORD contourColor = _this->bIsDarkMode
        ? SWS_WINDOWSWITCHER_CONTOUR_COLOR
        : SWS_WINDOWSWITCHER_CONTOUR_COLOR_LIGHT;
    _this->hContourBrush = (HBRUSH)CreateSolidBrush(contourColor);
}

static void _sws_WindowSwitcher_DrawContour(sws_WindowSwitcher* _this, HDC hdcPaint, RECT rc, int direction,
        int contour_size, RGBQUAD transparent) {
    UNREFERENCED_PARAMETER(transparent);
    BYTE r = 0, g = 0, b = 0;
    if (_this->bIsDarkMode) {
        r = GetRValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR);
        g = GetGValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR);
        b = GetBValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR);
    } else {
        r = GetRValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR_LIGHT);
        g = GetGValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR_LIGHT);
        b = GetBValue(SWS_WINDOWSWITCHER_CONTOUR_COLOR_LIGHT);
    }
    BITMAPINFO bi;
    ZeroMemory(&bi, sizeof(BITMAPINFO));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = 1;
    bi.bmiHeader.biHeight = 1;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    RGBQUAD desiredColor = { b, g, r, 0xFF };
    int thickness = (int)(direction * (contour_size * (_this->layout.cbDpiX / DEFAULT_DPI_X)));
    if (direction == SWS_CONTOUR_OUTER) {
        StretchDIBits(hdcPaint, rc.left + thickness, rc.top, thickness, rc.bottom - rc.top, 0, 0, 1, 1,
            &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.right, rc.top, thickness, rc.bottom - rc.top, 0, 0, 1, 1, &desiredColor,
            &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.left + thickness, rc.top + thickness, rc.right - rc.left - thickness * 2,
            thickness, 0, 0, 1, 1, &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.left + thickness, rc.bottom, rc.right - rc.left - thickness * 2,
            thickness, 0, 0, 1, 1, &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
    } else {
        StretchDIBits(hdcPaint, rc.left, rc.top, thickness, rc.bottom - rc.top, 0, 0, 1, 1, &desiredColor,
            &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.right - thickness, rc.top, thickness, rc.bottom - rc.top, 0, 0, 1, 1,
            &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.left, rc.top, rc.right - rc.left, thickness, 0, 0, 1, 1, &desiredColor,
            &bi, DIB_RGB_COLORS, SRCCOPY);
        StretchDIBits(hdcPaint, rc.left, rc.bottom - thickness, rc.right - rc.left, thickness, 0, 0, 1, 1,
            &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
    }
}

sws_error_t sws_WindowSwitcher_RegisterHotkeys(sws_WindowSwitcher* _this, HKL hkl) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (hkl) {
        _this->vkTilde = MapVirtualKeyExW(0x29, MAPVK_VSC_TO_VK_EX, hkl);
    } else {
        _this->vkTilde = MapVirtualKeyW(0x29, MAPVK_VSC_TO_VK_EX);
    }
    if (!rv) {
        if (!RegisterHotKey(_this->hWnd, 1, MOD_ALT, VK_TAB)) {
            rv = sws_error_GetFromWin32Error(GetLastError());
        }
    }
    if (!_this->bNoPerApplicationList) {
        if (!rv) {
            if (!RegisterHotKey(_this->hWnd, -1, MOD_ALT, _this->vkTilde)) {
                rv = sws_error_GetFromWin32Error(GetLastError());
            }
        }
    }
    if (!rv) {
        if (!RegisterHotKey(_this->hWnd, 2, MOD_ALT | MOD_SHIFT, VK_TAB)) {
            rv = sws_error_GetFromWin32Error(GetLastError());
        }
    }
    if (!_this->bNoPerApplicationList) {
        if (!rv) {
            if (!RegisterHotKey(_this->hWnd, -2, MOD_ALT | MOD_SHIFT, _this->vkTilde)) {
                rv = sws_error_GetFromWin32Error(GetLastError());
            }
        }
    }
    if (!rv) {
        if (!RegisterHotKey(_this->hWnd, 3, MOD_ALT | MOD_CONTROL, VK_TAB)) {
            rv = sws_error_GetFromWin32Error(GetLastError());
        }
    }
    if (!_this->bNoPerApplicationList) {
        if (!rv) {
            if (!RegisterHotKey(_this->hWnd, -3, MOD_ALT | MOD_CONTROL, _this->vkTilde)) {
                rv = sws_error_GetFromWin32Error(GetLastError());
            }
        }
    }
    if (!rv) {
        if (!RegisterHotKey(_this->hWnd, 4, MOD_ALT | MOD_SHIFT | MOD_CONTROL, VK_TAB)) {
            rv = sws_error_GetFromWin32Error(GetLastError());
        }
    }
    if (!_this->bNoPerApplicationList) {
        if (!rv) {
            if (!RegisterHotKey(_this->hWnd, -4, MOD_ALT | MOD_SHIFT | MOD_CONTROL, _this->vkTilde)) {
                rv = sws_error_GetFromWin32Error(GetLastError());
            }
        }
    }
    _this->bNoPerApplicationListPrevious = _this->bNoPerApplicationList;
    return rv;
}

void sws_WindowSwitcher_UnregisterHotkeys(sws_WindowSwitcher* _this) {
    UnregisterHotKey(_this->hWnd, 1);
    UnregisterHotKey(_this->hWnd, 2);
    UnregisterHotKey(_this->hWnd, 3);
    UnregisterHotKey(_this->hWnd, 4);
    if (!_this->bNoPerApplicationListPrevious) {
        UnregisterHotKey(_this->hWnd, -1);
        UnregisterHotKey(_this->hWnd, -2);
        UnregisterHotKey(_this->hWnd, -3);
        UnregisterHotKey(_this->hWnd, -4);
    }
}

/// Selects the current flashing window from the retained application group.
static sws_tshwnd* _sws_WindowSwitcher_FlashingWindow(sws_WindowSwitcher* _this,
        sws_WindowSwitcherLayoutWindow* window) {
    if (!_this->bSwitcherIsPerApplication || _this->mode != SWS_WINDOWSWITCHER_LAYOUTMODE_FULL) {
        return window->tshWnd;
    }
    sws_tshwnd* flashing = window->last_flashing_tshwnd;
    sws_window* current = _sws_WindowSwitcher_FindWindow(_this, window->hWnd);
    for (; current != NULL; current = current->pNextWindow) {
        if (current->tshWnd && sws_tshwnd_GetFlashState(current->tshWnd)) {
            flashing = current->tshWnd;
            window->last_flashing_tshwnd = flashing;
            break;
        }
    }
    return flashing;
}

/// Interpolates the existing flash colors without changing animation arithmetic.
static RGBQUAD _sws_WindowSwitcher_FlashColor(sws_tshwnd* tshWnd, RGBQUAD rgbStart, RGBQUAD rgbEnd) {
    if (!tshWnd) {
        return rgbStart;
    }
    RGBQUAD rgbFinal;
    if (sws_WindowHelpers_AreAnimationsAllowed()) {
        rgbFinal.rgbRed = (BYTE)sws_linear(sws_easing_easeOutQuad(tshWnd->cbFlashAnimationState),
            rgbStart.rgbRed, rgbEnd.rgbRed);
        rgbFinal.rgbGreen = (BYTE)sws_linear(sws_easing_easeOutQuad(tshWnd->cbFlashAnimationState),
            rgbStart.rgbGreen, rgbEnd.rgbGreen);
        rgbFinal.rgbBlue = (BYTE)sws_linear(sws_easing_easeOutQuad(tshWnd->cbFlashAnimationState),
            rgbStart.rgbBlue, rgbEnd.rgbBlue);
        rgbFinal.rgbReserved = (BYTE)sws_linear(sws_easing_easeOutQuad(tshWnd->cbFlashAnimationState),
            rgbStart.rgbReserved, rgbEnd.rgbReserved);
    } else {
        if (!sws_tshwnd_GetFlashState(tshWnd)) {
            rgbFinal = rgbStart;
        } else {
            rgbFinal = rgbEnd;
        }
    }
    return rgbFinal;
}

/// Advances one retained flash animation and reports whether its rectangle needs drawing.
static BOOL _sws_WindowSwitcher_StepFlash(sws_tshwnd* tshWnd, DWORD dwFlags) {
    BOOL bShouldDrawFlashRectangle = FALSE;
    if (!(dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION) || !tshWnd) {
        return FALSE;
    }
    if (sws_tshwnd_GetFlashState(tshWnd)) {
        if (tshWnd->dwFlashAnimationState != SWS_WINDOWSWITCHER_ANIMATOR_FLASH_MAXSTATE) {
            if (!(tshWnd->dwFlashAnimationState % 2)) {
                tshWnd->cbFlashAnimationState += SWS_WINDOWSWITCHER_ANIMATOR_FLASH_STEP;
            } else {
                tshWnd->cbFlashAnimationState -= SWS_WINDOWSWITCHER_ANIMATOR_FLASH_STEP;
            }
            if (tshWnd->cbFlashAnimationState <= 0.0) {
                tshWnd->cbFlashAnimationState = 0.0;
            }
            if (tshWnd->cbFlashAnimationState >= 1.0) {
                tshWnd->cbFlashAnimationState = 1.0;
            }
            bShouldDrawFlashRectangle = TRUE;
        }
        if (tshWnd->cbFlashAnimationState == 1.0
                && tshWnd->dwFlashAnimationState >= SWS_WINDOWSWITCHER_ANIMATOR_FLASH_MAXSTATE) {
        } else if (tshWnd->cbFlashAnimationState == 1.0
                && tshWnd->dwFlashAnimationState == SWS_WINDOWSWITCHER_ANIMATOR_FLASH_MAXSTATE - 1) {
            tshWnd->dwFlashAnimationState = SWS_WINDOWSWITCHER_ANIMATOR_FLASH_MAXSTATE;
        } else if (tshWnd->cbFlashAnimationState == 1.0 && !(tshWnd->dwFlashAnimationState % 2)) {
            tshWnd->dwFlashAnimationState = tshWnd->dwFlashAnimationState + 1;
            tshWnd->cbFlashAnimationState -= SWS_WINDOWSWITCHER_ANIMATOR_FLASH_STEP;
        } else if (tshWnd->cbFlashAnimationState == 0.0 && tshWnd->dwFlashAnimationState % 2) {
            tshWnd->dwFlashAnimationState = tshWnd->dwFlashAnimationState + 1;
            tshWnd->cbFlashAnimationState += SWS_WINDOWSWITCHER_ANIMATOR_FLASH_STEP;
        }
    } else {
        tshWnd->dwFlashAnimationState = 0;
        tshWnd->cbFlashAnimationState -= SWS_WINDOWSWITCHER_ANIMATOR_FLASH_STEP;
        if (tshWnd->cbFlashAnimationState <= 0.0) {
            tshWnd->cbFlashAnimationState = 0.0;
        } else {
            bShouldDrawFlashRectangle = TRUE;
        }
    }
    return bShouldDrawFlashRectangle;
}

/// Owns the temporary bitmap and DC used by the existing unthemed text drawing path.
static void _sws_WindowSwitcher_AlphaText(HDC destination, HFONT font, const WCHAR* title, DWORD flags,
        const RECT* rectangle, COLORREF color) {
    SIZE size;
    size.cx = rectangle->right - rectangle->left;
    size.cy = rectangle->bottom - rectangle->top;
    HBITMAP bitmap = sws_WindowHelpers_CreateAlphaTextBitmap(title, font, flags, size, color);
    if (!bitmap) {
        return;
    }
    HDC memory = CreateCompatibleDC(destination);
    HBITMAP previous = (HBITMAP)SelectObject(memory, bitmap);
    if (previous) {
        BITMAP info;
        GetObjectW(bitmap, sizeof(BITMAP), &info);
        BLENDFUNCTION blend;
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = 0xFF;
        blend.AlphaFormat = AC_SRC_ALPHA;
        GdiAlphaBlend(destination, rectangle->left, rectangle->top, info.bmWidth, info.bmHeight,
            memory, 0, 0, info.bmWidth, info.bmHeight, blend);
        SelectObject(memory, previous);
    }
    DeleteObject(bitmap);
    DeleteDC(memory);
}

/// Draws the existing background layer for one switcher window.
static void _sws_WindowSwitcher_DrawBackground(sws_PaintState* paint, UINT i) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    RGBQUAD rgbFinal = paint->color;
    RECT rc = pWindowList[i].rcWindow;
    rc.left += SWS_WINDOWSWITCHER_CONTOUR_SIZE;
    rc.top += SWS_WINDOWSWITCHER_CONTOUR_SIZE;
    rc.bottom -= SWS_WINDOWSWITCHER_CONTOUR_SIZE;
    rc.right -= SWS_WINDOWSWITCHER_CONTOUR_SIZE;
    BITMAPINFO bi;
    ZeroMemory(&bi, sizeof(BITMAPINFO));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = 1;
    bi.bmiHeader.biHeight = 1;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    StretchDIBits(hdcPaint, rc.left + 1, rc.top + 1, rc.right - rc.left - 2,
        rc.bottom - rc.top - 2, 0, 0, 1, 1, &rgbFinal, &bi, DIB_RGB_COLORS, SRCCOPY);
}

/// Draws the existing selection layer for one switcher window.
static void _sws_WindowSwitcher_DrawSelection(sws_WindowSwitcher* _this, sws_PaintState* paint) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    RGBQUAD rgbFinal = paint->color;
    _sws_WindowSwitcher_DrawContour(_this, hdcPaint, pWindowList[_this->layout.iIndex].rcWindow,
        SWS_CONTOUR_INNER, SWS_WINDOWSWITCHER_CONTOUR_SIZE, rgbFinal);
}

/// Draws the existing hover layer for one switcher window.
static void _sws_WindowSwitcher_DrawHover(sws_WindowSwitcher* _this, sws_PaintState* paint) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    RGBQUAD rgbFinal = paint->color;
    _sws_WindowSwitcher_DrawContour(_this, hdcPaint, pWindowList[_this->cwIndex].rcThumbnail,
        SWS_CONTOUR_OUTER, SWS_WINDOWSWITCHER_HIGHLIGHT_SIZE, rgbFinal);
}

/// Draws the existing emptypreview layer for one switcher window.
static void _sws_WindowSwitcher_DrawEmptyPreview(sws_WindowSwitcher* _this, sws_PaintState* paint, UINT i) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    COLORREF colorUp = SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_GRADIENT_UP;
    COLORREF colorDown = SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_GRADIENT_DOWN;
    int thPad = MulDiv(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_LEFT,
        _this->layout.cbDpiY, (int)DEFAULT_DPI_Y);
    for (int curr_line = SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_TOP;
            curr_line <= pWindowList[i].rcThumbnail.bottom - pWindowList[i].rcThumbnail.top - thPad;
            ++curr_line) {
        double p = (curr_line - SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_TOP) * 1.0
            / (pWindowList[i].rcThumbnail.bottom - pWindowList[i].rcThumbnail.top - thPad
            - SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_TOP);
        double r = GetRValue(colorUp) + p * (GetRValue(colorDown) - GetRValue(colorUp));
        double g = GetGValue(colorUp) + p * (GetGValue(colorDown) - GetGValue(colorUp));
        double b = GetBValue(colorUp) + p * (GetBValue(colorDown) - GetBValue(colorUp));
        BITMAPINFO bi;
        ZeroMemory(&bi, sizeof(BITMAPINFO));
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = 1;
        bi.bmiHeader.biHeight = 1;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;
        RGBQUAD desiredColor = { (BYTE)b, (BYTE)g, (BYTE)r, 0xFF };
        StretchDIBits(hdcPaint, pWindowList[i].rcThumbnail.left + thPad, pWindowList[i].rcThumbnail.top
            + curr_line, pWindowList[i].rcThumbnail.right - pWindowList[i].rcThumbnail.left - 2 * thPad,
            1, 0, 0, 1, 1, &desiredColor, &bi, DIB_RGB_COLORS, SRCCOPY);
    }
}

/// Draws the existing title layer for one switcher window.
static void _sws_WindowSwitcher_DrawTitle(sws_WindowSwitcher* _this, sws_PaintState* paint, UINT i) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    DWORD dwFlags = paint->flags;
    RECT rc;
    rc = pWindowList[i].rcWindow;
    DTTOPTS DttOpts, DttOpts2;
    DttOpts.dwSize = sizeof(DTTOPTS);
    DttOpts.dwFlags = DTT_COMPOSITED | DTT_TEXTCOLOR;
    DttOpts.crText = _this->bIsDarkMode ? SWS_WINDOWSWITCHER_TEXT_COLOR : SWS_WINDOWSWITCHER_TEXT_COLOR_LIGHT;
    DWORD dwTextFlags = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_HIDEPREFIX;
    RECT rcText, rcText2;
    rcText.left = rc.left + _this->layout.cbLeftPadding + pWindowList[i].szIcon
        + _this->layout.cbRightPadding;
    rcText.top = rc.top + _this->layout.cbTopPadding;
    rcText.right = rc.right - _this->layout.cbRowTitleHeight - _this->layout.cbRightPadding;
    rcText.bottom = rc.top + _this->layout.cbRowTitleHeight;
    wchar_t wszTitle[MAX_PATH];
    memset(wszTitle, 0, MAX_PATH * sizeof(wchar_t));
    _sws_WindowSwitcher_WindowTitle(_this, &pWindowList[i], wszTitle, FALSE);
    if (rcText.right - rcText.left > _this->layout.cbDpiX / DEFAULT_DPI_X * 10) {
        if (pWindowList[i].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY) {
            DWORD dwTitleHeight = _this->layout.cbRowTitleHeight;
            BOOL bIsCompositionEnabled = FALSE;
            DwmIsCompositionEnabled(&bIsCompositionEnabled);
            if (bIsCompositionEnabled) {
                RECT rcTitle;
                DwmGetWindowAttribute(pWindowList[i].hWnd, DWMWA_CAPTION_BUTTON_BOUNDS, &rcTitle,
                    sizeof(RECT));
                dwTitleHeight = rcTitle.bottom - rcTitle.top;
            }
            int thPad = MulDiv(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_LEFT,
                _this->layout.cbDpiY, (int)DEFAULT_DPI_Y);
            rcText2.left = pWindowList[i].rcThumbnail.left + 2 * thPad;
            rcText2.top = pWindowList[i].rcThumbnail.top
                + SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAILPADDING_TOP;
            rcText2.right = pWindowList[i].rcThumbnail.right - thPad;
            rcText2.bottom = pWindowList[i].rcThumbnail.top + dwTitleHeight;
            DttOpts2 = DttOpts;
            DttOpts2.crText = SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_TITLECOLOR;
        }
        if (_this->hTheme && IsThemeActive()) {
            DrawThemeTextEx(_this->hTheme, hdcPaint, 0, 0, wszTitle, -1, dwTextFlags, &rcText, &DttOpts);
            if (pWindowList[i].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY) {
                DrawThemeTextEx(_this->hTheme, hdcPaint, 0, 0, wszTitle, -1, dwTextFlags, &rcText2,
                    &DttOpts2);
            }
        } else {
            COLORREF color;
            if (_this->bIsDarkMode) {
                color = SWS_WINDOWSWITCHER_TEXT_COLOR;
            } else {
                color = SWS_WINDOWSWITCHER_TEXT_COLOR_LIGHT;
            }
            _sws_WindowSwitcher_AlphaText(hdcPaint, _this->layout.hFontRegular, wszTitle, dwTextFlags,
                &rcText, color);
            if (pWindowList[i].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY) {
                _sws_WindowSwitcher_AlphaText(hdcPaint, _this->layout.hFontRegular, wszTitle, dwTextFlags,
                    &rcText2, DttOpts2.crText);
            }
        }
    }
}

/// Draws the existing icon layer for one switcher window.
static void _sws_WindowSwitcher_DrawIcon(sws_WindowSwitcher* _this, sws_PaintState* paint, UINT i) {
    HDC hdcPaint = paint->dc;
    void* pGdipGraphics = paint->graphics;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    RGBQUAD rgbFinal = paint->color;
    RECT rc;
    rc = pWindowList[i].rcWindow;
    INT x = (INT)(rc.left + _this->layout.cbLeftPadding
        + (_this->layout.cbRowTitleHeight - pWindowList[i].szIcon) / 4.0
        - pWindowList[i].rcIcon.left);
    INT y = (INT)(rc.top + _this->layout.cbTopPadding
        + (_this->layout.cbRowTitleHeight - pWindowList[i].szIcon) / 4.0
        - pWindowList[i].rcIcon.top);
    INT w = pWindowList[i].rcIcon.right;
    INT h = pWindowList[i].rcIcon.bottom;
    RGBQUAD bkcol2 = rgbFinal;
    if (bkcol2.rgbReserved == 255) {
        bkcol2.rgbReserved = 254;
    }
    HBRUSH backgroundBrush;
    if (pWindowList[i].tshWnd && pWindowList[i].tshWnd->bFlash) {
        backgroundBrush = _this->hFlashBrush;
    } else {
        backgroundBrush = _this->hBackgroundBrush;
    }
    sws_IconPainter_DrawIcon(pWindowList[i].hIcon, hdcPaint, backgroundBrush,
        pGdipGraphics, x, y, w, h, bkcol2, TRUE);
    if (pWindowList[i].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY) {
        ICONINFO ii;
        GetIconInfo(pWindowList[i].hIcon, &ii);
        if (ii.hbmColor) {
            BITMAP bm;
            GetObjectW(ii.hbmColor, sizeof(BITMAP), &bm);
            if (bm.bmWidth && bm.bmHeight) {
                w = bm.bmWidth;
                h = bm.bmHeight;
            }
            DeleteBitmap(ii.hbmColor);
        }
        if (ii.hbmMask) {
            DeleteBitmap(ii.hbmMask);
        }
        sws_IconPainter_DrawIcon(pWindowList[i].hIcon, hdcPaint, NULL, pGdipGraphics,
            pWindowList[i].rcThumbnail.left
            + (pWindowList[i].rcThumbnail.right - pWindowList[i].rcThumbnail.left) / 2
            - w / 2,
            pWindowList[i].rcThumbnail.top
            + (pWindowList[i].rcThumbnail.bottom - pWindowList[i].rcThumbnail.top) / 2,
            w, h, bkcol2, FALSE);
    }
}

/// Draws the existing closebutton layer for one switcher window.
static void _sws_WindowSwitcher_DrawCloseButton(sws_WindowSwitcher* _this, sws_PaintState* paint) {
    HDC hdcPaint = paint->dc;
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    DWORD dwFlags = paint->flags;
    RECT rc;
    rc = pWindowList[_this->cwIndex].rcWindow;
    DTTOPTS DttOpts;
    DttOpts.dwSize = sizeof(DTTOPTS);
    DttOpts.dwFlags = DTT_COMPOSITED | DTT_TEXTCOLOR;
    DWORD dwTextFlags = DT_SINGLELINE | DT_VCENTER | DT_CENTER;
    RECT rcText;
    _sws_WindowSwitcher_GetCloseButtonRectFromIndex(_this, _this->cwIndex, &rcText);
    if (_this->cwMask & SWS_WINDOWFLAG_IS_ON_CLOSE) {
        HFONT hOldFont2 = SelectObject(hdcPaint, _this->layout.hFontRegular2);
        DttOpts.crText = SWS_WINDOWSWITCHER_CLOSE_COLOR;
        if (_this->hTheme && IsThemeActive()) {
            DrawThemeTextEx(_this->hTheme, hdcPaint, 0, 0, L"\u2B1B", -1, dwTextFlags, &rcText, &DttOpts);
        } else {
            _sws_WindowSwitcher_AlphaText(hdcPaint, _this->layout.hFontRegular2, L"\u2B1B", dwTextFlags,
                &rcText, DttOpts.crText);
        }
        SelectObject(hdcPaint, hOldFont2);
    }
    if (!sws_WindowHelpers_IsWindows11()) {
        rcText.top += MulDiv(1, _this->layout.cbDpiY, (int)DEFAULT_DPI_Y);
        rcText.bottom += MulDiv(1, _this->layout.cbDpiY, (int)DEFAULT_DPI_Y);
    }
    if (_this->bIsDarkMode || !_this->bIsDarkMode && _this->cwMask & SWS_WINDOWFLAG_IS_ON_CLOSE) {
        DttOpts.crText = SWS_WINDOWSWITCHER_TEXT_COLOR;
    } else {
        DttOpts.crText = SWS_WINDOWSWITCHER_TEXT_COLOR_LIGHT;
    }
    if (_this->hTheme && IsThemeActive()) {
        DrawThemeTextEx(_this->hTheme, hdcPaint, 0, 0, L"\u2715", -1, dwTextFlags, &rcText, &DttOpts);
    } else {
        _sws_WindowSwitcher_AlphaText(hdcPaint, _this->layout.hFontRegular, L"\u2715", dwTextFlags, &rcText,
            DttOpts.crText);
    }
}

/// Applies flash state and draws one window through the existing layer order.
static void _sws_WindowSwitcher_PaintWindow(sws_WindowSwitcher* _this, sws_PaintState* paint, UINT i) {
    sws_WindowSwitcherLayoutWindow* pWindowList = paint->windows;
    RGBQUAD bkcol = paint->background;
    BOOL bIsWindowVisible = paint->visible;
    DWORD dwFlags = paint->flags;
    RGBQUAD rgbStart = bkcol;
    RGBQUAD rgbEnd = sws_GetFlashRGB(_this->bIsDarkMode);
    RGBQUAD rgbFinal;
    sws_tshwnd* tshWnd = NULL;
    if (pWindowList) {
        tshWnd = _sws_WindowSwitcher_FlashingWindow(_this, &pWindowList[i]);
    }
    rgbFinal = _sws_WindowSwitcher_FlashColor(tshWnd, rgbStart, rgbEnd);
    BOOL bShouldDrawFlashRectangle = FALSE;
    bShouldDrawFlashRectangle = _sws_WindowSwitcher_StepFlash(tshWnd, dwFlags);
    paint->color = rgbFinal;
    if (pWindowList
            && bIsWindowVisible
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED
                    && (i == _this->cwIndex || i == _this->cwOldIndex))) {
        _sws_WindowSwitcher_DrawBackground(paint, i);
    }
    if (pWindowList
            && bIsWindowVisible
            && _this->layout.iIndex == i
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED
                    && (i == _this->cwIndex || i == _this->cwOldIndex))) {
        _sws_WindowSwitcher_DrawSelection(_this, paint);
    }
    if (pWindowList
            && bIsWindowVisible
            && _this->cwIndex == i
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED)
            && _this->cwIndex >= 0 && _this->cwIndex < _this->layout.pWindowList.cbSize
            && _this->cwMask & SWS_WINDOWFLAG_IS_ON_THUMBNAIL) {
        _sws_WindowSwitcher_DrawHover(_this, paint);
    }
    if (pWindowList
            && bIsWindowVisible
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED
                    && (i == _this->cwIndex || i == _this->cwOldIndex))
            && pWindowList[i].iRowMax
            && pWindowList[i].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY) {
        _sws_WindowSwitcher_DrawEmptyPreview(_this, paint, i);
    }
    if (pWindowList
            && bIsWindowVisible
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED
                    && (i == _this->cwIndex || i == _this->cwOldIndex))
            && pWindowList[i].iRowMax) {
        _sws_WindowSwitcher_DrawTitle(_this, paint, i);
    }
    if (pWindowList
            && bIsWindowVisible
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED
                    && (i == _this->cwIndex || i == _this->cwOldIndex))
            && pWindowList[i].hIcon
            && pWindowList[i].iRowMax) {
        _sws_WindowSwitcher_DrawIcon(_this, paint, i);
    }
    if (pWindowList
            && bIsWindowVisible
            && _this->cwIndex == i
            && (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION && bShouldDrawFlashRectangle
                || dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED)
            && _this->cwIndex >= 0
            && _this->cwIndex < _this->layout.pWindowList.cbSize
            && (_this->cwMask & SWS_WINDOWFLAG_IS_ON_CLOSE || _this->cwMask & SWS_WINDOWFLAG_IS_ON_WINDOW)
            && !(_this->layout.bIncludeWallpaper
                && pWindowList[_this->cwIndex].hWnd == _this->layout.hWndWallpaper)) {
        _sws_WindowSwitcher_DrawCloseButton(_this, paint);
    }
}

/// Checks whether one retained animation still needs its timer signal.
static BOOL _sws_WindowSwitcher_NeedsFlashTimer(sws_tshwnd* window) {
    if (!window) {
        return FALSE;
    }
    if (sws_tshwnd_GetFlashState(window)) {
        return window->dwFlashAnimationState != SWS_WINDOWSWITCHER_ANIMATOR_FLASH_MAXSTATE;
    }
    return window->cbFlashAnimationState != 0.0;
}

/// Resets the animation signal after checking all retained windows in the original order.
static void _sws_WindowSwitcher_UpdateFlashTimer(sws_WindowSwitcher* _this,
        sws_WindowSwitcherLayoutWindow* windows) {
    BOOL disable = TRUE;
    for (UINT i = 0; windows && i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
        sws_tshwnd* window = NULL;
        if (_this->bSwitcherIsPerApplication && _this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_FULL) {
            window = windows[i].last_flashing_tshwnd;
        } else {
            window = windows[i].tshWnd;
        }
        if (_sws_WindowSwitcher_NeedsFlashTimer(window)) {
            disable = FALSE;
        }
    }
    if (disable) {
        ResetEvent(_this->hFlashAnimationSignal);
    }
}

/// Owns the paint transaction and delegates the existing per-window rendering stages.
void sws_WindowSwitcher_Paint(sws_WindowSwitcher* _this, DWORD dwFlags) {
    HWND hWnd = _this->hWnd;
    DWORD dwTheme = _this->dwTheme;
    BOOL bIsWindowVisible = IsWindowVisible(_this->hWnd);
    PAINTSTRUCT ps;
    HDC hDC = NULL;
    if (dwTheme != SWS_WINDOWSWITCHER_THEME_NONE) {
        hDC = BeginPaint(hWnd, &ps);
    }
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    RECT rc;
    GetClientRect(hWnd, &rc);
    POINT ptZero = { 0, 0 };
    SIZE siz = { rc.right - rc.left, rc.bottom - rc.top };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    HDC hdcPaint = _this->hdcPaint;
    HFONT hOldFont = NULL;
    if (hdcPaint) {
        long long a0 = sws_milliseconds_now();
        hOldFont = SelectObject(hdcPaint, _this->layout.hFontRegular);
        BYTE r = 0, g = 0, b = 0, a = _this->opacity;
        if (_this->bIsDarkMode) {
            r = GetRValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR) * a / 255;
            g = GetGValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR) * a / 255;
            b = GetBValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR) * a / 255;
        } else {
            r = GetRValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR_LIGHT) * a / 255;
            g = GetGValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR_LIGHT) * a / 255;
            b = GetBValue(SWS_WINDOWSWITCHER_BACKGROUND_COLOR_LIGHT) * a / 255;
        }
        if (_this->dwTheme) {
            r = 0;
            g = 0;
            b = 0;
            a = 0;
        }
        RGBQUAD bkcol = { b, g, r, a };
        if (dwFlags & SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE) {
            BITMAPINFO bi;
            ZeroMemory(&bi, sizeof(BITMAPINFO));
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = 1;
            bi.bmiHeader.biHeight = 1;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            StretchDIBits(hdcPaint, 0, 0, siz.cx, siz.cy, 0, 0, 1, 1, &bkcol, &bi, DIB_RGB_COLORS, SRCCOPY);
        }
        void* pGdipGraphics = NULL;
        GdipCreateFromHDC((HDC)hdcPaint, (void**)&pGdipGraphics);
        sws_PaintState paint = {
            hdcPaint,
            pGdipGraphics,
            pWindowList,
            bkcol,
            { 0, 0, 0, 0 },
            bIsWindowVisible,
            dwFlags
        };
        for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
            _sws_WindowSwitcher_PaintWindow(_this, &paint, i);
        }
        if (pGdipGraphics) {
            GdipDeleteGraphics((void*)pGdipGraphics);
        }
        _sws_WindowSwitcher_UpdateFlashTimer(_this, pWindowList);
        if (bIsWindowVisible) {
            if (dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
                UpdateLayeredWindow(hWnd, NULL, NULL, &siz, hdcPaint, &ptZero, 0, &bf, ULW_ALPHA);
            } else {
                BitBlt(hDC, 0, 0, siz.cx, siz.cy, hdcPaint, 0, 0, SRCCOPY);
            }
        }
        long long a1 = sws_milliseconds_now();
        _this->lastUpdateTime = a1;
    }
    if (dwTheme != SWS_WINDOWSWITCHER_THEME_NONE) {
        EndPaint(hWnd, &ps);
    }
}

/// Owns one asynchronous icon request until it is queued or explicitly released.
static void _sws_WindowSwitcher_RequestIcon(sws_WindowSwitcher* _this,
        sws_WindowSwitcherLayoutWindow* pWindowList, int index, BOOL refresh) {
    sws_IconPainter_CallbackParams* params = malloc(sizeof(sws_IconPainter_CallbackParams));
    if (!params) {
        return;
    }
    WCHAR wszRundll32Path[MAX_PATH];
    GetSystemDirectoryW(wszRundll32Path, MAX_PATH);
    wcscat_s(wszRundll32Path, MAX_PATH, L"\\rundll32.exe");
    params->bUseApplicationIcon = FALSE;
    if (!_this->bAlwaysUseWindowTitleAndIcon
            && !(pWindowList[index].wszPath && !_wcsicmp(pWindowList[index].wszPath, wszRundll32Path))
            && !(pWindowList[index].dwWindowFlags & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISUWP)
            && _this->bSwitcherIsPerApplication
            && _this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_FULL
            && pWindowList[index].dwCount > 1) {
        params->bUseApplicationIcon = TRUE;
    }
    if (refresh && params->bUseApplicationIcon) {
        free(params);
        SendMessageW(_this->hWnd, SWS_WINDOWSWITCHER_PAINT_MSG,
            SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE, 0);
        return;
    }
    params->hWnd = _this->hWnd;
    params->index = index;
    if (!_this->layout.timestamp) {
        _this->layout.timestamp = sws_milliseconds_now();
    }
    params->timestamp = _this->layout.timestamp;
    params->bIsDesktop = _this->layout.bIncludeWallpaper && pWindowList[index].hWnd == _this->hWndWallpaper;
    if (!sws_IconPainter_ExtractAndDrawIconAsync(pWindowList[index].hWnd, params)) {
        pWindowList[index].hIcon = sws_LegacyDefAppIcon;
        free(params);
        if (refresh) {
            SendMessageW(_this->hWnd, SWS_WINDOWSWITCHER_PAINT_MSG,
                SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE, 0);
        }
    }
}

/// Rebuilds, displays and starts icon requests for the existing switcher layout.
static void WINAPI _sws_WindowSwitcher_Show(sws_WindowSwitcher* _this) {
    long long a1 = sws_milliseconds_now();
    if (_this->dwWallpaperSupport == SWS_WALLPAPERSUPPORT_EXPLORER) {
        LONG_PTR atom = 0;
        RECT rc;
        SetRect(&rc, 0, 0, 0, 0);
        BOOL bIsWindowWallpaperWindow = IsWindow(_this->hWndWallpaper);
        if (bIsWindowWallpaperWindow) {
            GetWindowRect(_this->hWndWallpaper, &rc);
            atom = GetClassWord(_this->hWndWallpaper, GCW_ATOM);
        }
        if (!bIsWindowWallpaperWindow
                || rc.right - rc.left == 0
                || rc.bottom - rc.top == 0
                || atom != RegisterWindowMessageW(L"WorkerW")) {
            _this->hWndWallpaper = NULL;
            if (sws_WindowHelpers_EnsureWallpaperHWND()) {
                _this->hWndWallpaper = sws_WindowHelpers_GetWallpaperHWND();
            } else {
                _this->dwWallpaperSupport = SWS_WALLPAPERSUPPORT_NONE;
            }
        }
    }
    if (_this->hLastClosedWnds) {
        DPA_Destroy(_this->hLastClosedWnds);
        _this->hLastClosedWnds = NULL;
    }
    POINT pt;
    if (_this->bPrimaryOnly) {
        pt.x = 0;
        pt.y = 0;
    } else {
        GetCursorPos(&pt);
    }
    BOOL bIsMonitorValid = FALSE;
    if (_this->hMonitor && IsWindowVisible(_this->hWnd)) {
        HMONITOR hSeekedMonitor = _this->hMonitor;
        EnumDisplayMonitors(NULL, NULL, sws_WindowHelpers_IsValidMonitor, (LPARAM)&hSeekedMonitor);
        if (!hSeekedMonitor) {
            bIsMonitorValid = TRUE;
        }
    }
    if (!_this->hMonitor || !bIsMonitorValid) {
        _this->hMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    }
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    DWORD cntOldHWNDSs = _this->layout.pWindowList.cbSize;
    HWND* pOldHWNDs = NULL;
    DWORD dwOldIndex = _this->layout.iIndex;
    if (cntOldHWNDSs && pWindowList) {
        pOldHWNDs = calloc(cntOldHWNDSs, sizeof(HWND));
        if (pOldHWNDs) {
            for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
                pOldHWNDs[i] = pWindowList[i].hWnd;
            }
        }
    }
    sws_WindowSwitcherLayout_Clear(&_this->layout);
    sws_vector_Clear(&_this->pHWNDList);
    sws_vector_Initialize(&_this->pHWNDList, sizeof(sws_window));
    HDPA hdpa = DPA_Create(SWS_VECTOR_CAPACITY);
    EnumWindows(sws_WindowHelpers_AddAltTabWindowsToTimeStampedHWNDList, (LPARAM)hdpa);
    long long a2 = sws_milliseconds_now();
    for (unsigned int i = 0; i < (UINT)DPA_GetPtrCount(hdpa); ++i) {
        sws_tshwnd* tshWnd = DPA_FastGetPtr(hdpa, i);
        int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
        if (rv != -1) {
            sws_tshwnd* found_tshwnd = DPA_FastGetPtr(_this->htshwnds, rv);
            sws_tshwnd_ModifyTimestamp(tshWnd, found_tshwnd->ft);
        } else {
            tshWnd->hWnd = INVALID_HANDLE_VALUE;
        }
    }
    long long a3 = sws_milliseconds_now();
    DPA_Sort(hdpa, sws_tshwnd_CompareTimestamp, SWS_SORT_DESCENDING);
    long long a4 = sws_milliseconds_now();
    for (unsigned int i = 0; i < (UINT)DPA_GetPtrCount(hdpa); ++i) {
        sws_tshwnd* tshWnd = DPA_FastGetPtr(hdpa, i);
        if (tshWnd->hWnd != INVALID_HANDLE_VALUE) {
            sws_window window;
            sws_window_Initialize(&window, tshWnd->hWnd);
            sws_vector_PushBack(&_this->pHWNDList, &window);
        }
    }
    DPA_DestroyCallback(hdpa, _sws_WindowSwitcher_free_stub, 0);
    long long a5 = sws_milliseconds_now();
    printf("[sws] WindowSwitcher::Show %p [[ %lld + %lld + %lld + %lld = %lld ]]\n",
        (void*)_this->hWndWallpaper, a2 - a1, a3 - a2, a4 - a3, a5 - a4, a5 - a1);
    _sws_WindowSwitcher_Calculate(_this, pOldHWNDs, cntOldHWNDSs, dwOldIndex);
    if (pOldHWNDs) {
        free(pOldHWNDs);
    }
    if (_this->layout.pWindowList.cbSize == 0) {
        ShowWindow(_this->hWnd, SW_HIDE);
        return;
    }
    if (_this->hdcWindow) {
        EndBufferedPaint(_this->hBufferedPaint, FALSE);
        ReleaseDC(_this->hWnd, _this->hdcWindow);
        _this->hdcPaint = NULL;
    }
    _this->hdcWindow = GetDC(_this->hWnd);
    if (_this->hdcWindow) {
        BP_PAINTPARAMS params;
        ZeroMemory(&params, sizeof(BP_PAINTPARAMS));
        params.cbSize = sizeof(BP_PAINTPARAMS);
        params.dwFlags = BPPF_NOCLIP | (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE ? 0 : BPPF_ERASE);
        RECT rc;
        SetRect(&rc, 0, 0, _this->layout.iWidth, _this->layout.iHeight);
        _this->hBufferedPaint = BeginBufferedPaint(_this->hdcWindow, &rc, BPBF_TOPDOWNDIB, &params,
            &_this->hdcPaint);
    }
    pWindowList = _this->layout.pWindowList.pList;
    sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
    if (pWindowList && tshWnd) {
        for (int iCurrentWindow = _this->layout.pWindowList.cbSize - 1;
                iCurrentWindow >= 0;
                iCurrentWindow--) {
            sws_tshwnd_Initialize(tshWnd, pWindowList[iCurrentWindow].hWnd);
            int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
            if (rv != -1) {
                pWindowList[iCurrentWindow].tshWnd = DPA_FastGetPtr(_this->htshwnds, rv);
            }
        }
    }
    if (tshWnd) {
        free(tshWnd);
    }
    sws_window* pHWNDList = _this->pHWNDList.pList;
    sws_tshwnd* tshwnd2 = malloc(sizeof(sws_tshwnd));
    if (pHWNDList && tshwnd2) {
        for (unsigned int i = 0; i < (UINT)_this->pHWNDList.cbSize; ++i) {
            sws_tshwnd_Initialize(tshwnd2, pHWNDList[i].hWnd);
            int rv = DPA_Search(_this->htshwnds, tshwnd2, 0, sws_tshwnd_CompareHWND, 0, 0);
            if (rv != -1) {
                pHWNDList[i].tshWnd = DPA_FastGetPtr(_this->htshwnds, rv);
            }
        }
    }
    if (tshwnd2) {
        free(tshwnd2);
    }
    _sws_WindowsSwitcher_DecideThumbnails(_this, _this->mode);
    if (!IsWindowVisible(_this->hWnd) && _this->dwShowDelay) {
        BOOL bCloak = TRUE;
        DwmSetWindowAttribute(_this->hWnd, DWMWA_CLOAK, &bCloak, sizeof(BOOL));
        SetEvent(_this->hShowSignal);
    } else {
        BOOL bCloak = FALSE;
        DwmSetWindowAttribute(_this->hWnd, DWMWA_CLOAK, &bCloak, sizeof(BOOL));
    }
    if (_this->bShouldStartFlashTimerWhenShowing) {
        _this->bShouldStartFlashTimerWhenShowing = FALSE;
        SetEvent(_this->hFlashAnimationSignal);
    }
    SetWindowPos(_this->hWnd, 0, _this->layout.iX, _this->layout.iY, _this->layout.iWidth,
        _this->layout.iHeight, SWP_NOZORDER);
    ShowWindow(_this->hWnd, SW_SHOW);
    SetForegroundWindow(_this->hWnd);
    if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
        sws_WindowSwitcher_Paint(_this, SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE);
    } else {
        _this->dwPaintFlags |= SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE;
        InvalidateRect(_this->hWnd, NULL, TRUE);
    }
    for (int iCurrentWindow = _this->layout.pWindowList.cbSize - 1;
            pWindowList && iCurrentWindow >= 0;
            iCurrentWindow--) {
        if (pWindowList[iCurrentWindow].hIcon == sws_DefAppIcon) {
            _sws_WindowSwitcher_RequestIcon(_this, pWindowList, iCurrentWindow, FALSE);
        }
    }
    if (!_this->bWasControl) {
        SetTimer(_this->hWnd, SWS_WINDOWSWITCHER_TIMER_ASYNCKEYCHECK,
            SWS_WINDOWSWITCHER_TIMER_ASYNCKEYCHECK_DELAY, NULL);
    }
    _sws_WindowSwitcher_UpdateAccessibleText(_this);
}

static DWORD _sws_WindowSwitcher_EndTaskThreadProc(sws_WindowSwitcher_EndTaskThreadParams* params) {
    SetThreadDesktop(params->hDesktop);
    if (IsHungAppWindow(params->hWnd)) {
        sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
        if (tshWnd) {
            sws_tshwnd_Initialize(tshWnd, params->hWnd);
            int rv = DPA_Search(params->sws->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
            if (rv != -1) {
                EndTask(params->hWnd, FALSE, FALSE);
            }
            free(tshWnd);
        }
    } else {
        PostMessageW(params->hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
    free(params);
    return 0;
}

/// Completes one pending close request after its native popup changes.
static void _sws_WindowSwitcher_CheckClosedWindow(sws_WindowSwitcher* _this, sws_tshwnd* probe, UINT index) {
    HWND window = DPA_FastGetPtr(_this->hLastClosedWnds, index);
    if (!window) {
        return;
    }
    sws_tshwnd_Initialize(probe, window);
    int foundIndex = DPA_Search(_this->htshwnds, probe, 0, sws_tshwnd_CompareHWND, 0, 0);
    if (foundIndex == -1) {
        return;
    }
    sws_tshwnd* found = DPA_FastGetPtr(_this->htshwnds, foundIndex);
    if (found->bFlash || sws_WindowHelpers_GetLastActivePopup(window) == window) {
        return;
    }
    if (!_this->layout.pWindowList.pList) {
        return;
    }
    int selected = _sws_WindowSwitcher_LayoutIndex(_this, window);
    if (selected >= 0) {
        _this->layout.iIndex = selected;
        _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(_this);
        DPA_SetPtr(_this->hLastClosedWnds, index, NULL);
    }
}

/// Refreshes matching visible-window icons through the shared request ownership path.
static void _sws_WindowSwitcher_RefreshWindowIcon(sws_WindowSwitcher* _this, HWND target) {
    if (!IsWindowVisible(_this->hWnd)) {
        return;
    }
    sws_WindowSwitcherLayoutWindow* windows = _this->layout.pWindowList.pList;
    if (!windows) {
        return;
    }
    for (UINT index = 0; index < (UINT)_this->layout.pWindowList.cbSize; ++index) {
        if (windows[index].hWnd == target) {
            _sws_WindowSwitcher_RequestIcon(_this, windows, index, TRUE);
        }
    }
}

/// Attaches a newly retained tracking record to both existing window lists.
static void _sws_WindowSwitcher_AttachTrackedWindow(sws_WindowSwitcher* _this, HWND hWnd,
        sws_tshwnd* tshWnd) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (pWindowList) {
        for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
            if (hWnd == pWindowList[i].hWnd) {
                pWindowList[i].tshWnd = tshWnd;
            }
        }
    }
    sws_window* pHWNDList = _this->pHWNDList.pList;
    if (pHWNDList) {
        for (unsigned int i = 0; i < (UINT)_this->pHWNDList.cbSize; ++i) {
            if (hWnd == pHWNDList[i].hWnd) {
                pHWNDList[i].tshWnd = tshWnd;
            }
        }
    }
}

/// Creates or updates one retained native-window tracking record.
static void _sws_WindowSwitcher_TrackWindow(sws_WindowSwitcher* _this, HWND hWnd, WPARAM wParam) {
    sws_tshwnd* tshWnd;
    tshWnd = malloc(sizeof(sws_tshwnd));
    if (tshWnd) {
        sws_tshwnd_Initialize(tshWnd, hWnd);
        int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
        if (rv == -1) {
            if (hWnd != GetForegroundWindow()) {
                sws_tshwnd_ModifyTimestamp(tshWnd, sws_WindowHelpers_GetAncientTime());
            }
            DPA_InsertPtr(_this->htshwnds, 0, tshWnd);
            _sws_WindowSwitcher_AttachTrackedWindow(_this, hWnd, tshWnd);
        } else {
            free(tshWnd);
            if ((wParam == HSHELL_WINDOWCREATED
                || wParam == HSHELL_WINDOWACTIVATED
                || wParam == HSHELL_RUDEAPPACTIVATED)
                    && (hWnd == GetForegroundWindow()
                        || sws_WindowHelpers_GetLastActivePopup(hWnd) == GetForegroundWindow())) {
                sws_tshwnd* found = DPA_FastGetPtr(_this->htshwnds, rv);
                sws_tshwnd_UpdateTimestamp(found);
                sws_tshwnd_SetFlashState(found, FALSE);
                found->dwFlashAnimationState = 0;
                found->cbFlashAnimationState = 0.0;
            }
        }
    }
}

/// Clears all references before the corresponding native tracking record is freed.
static void _sws_WindowSwitcher_ClearTrackedReferences(sws_WindowSwitcher* _this, int rv) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (pWindowList) {
        for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
            if (pWindowList[i].tshWnd == DPA_FastGetPtr(_this->htshwnds, rv)) {
                pWindowList[i].tshWnd = NULL;
            }
            if (pWindowList[i].last_flashing_tshwnd == DPA_FastGetPtr(_this->htshwnds, rv)) {
                pWindowList[i].last_flashing_tshwnd = NULL;
            }
        }
    }
    sws_window* pHWNDList = _this->pHWNDList.pList;
    if (pHWNDList) {
        for (unsigned int i = 0; i < (UINT)_this->pHWNDList.cbSize; ++i) {
            if (pHWNDList[i].tshWnd == DPA_FastGetPtr(_this->htshwnds, rv)) {
                pHWNDList[i].tshWnd = NULL;
            }
        }
    }
}

/// Starts the existing flash state for one retained shell window.
/// Signals the flash animator immediately or schedules it for the next display.
static void _sws_WindowSwitcher_SignalFlash(sws_WindowSwitcher* _this) {
    if (IsWindowVisible(_this->hWnd)) {
        SetEvent(_this->hFlashAnimationSignal);
    } else {
        _this->bShouldStartFlashTimerWhenShowing = TRUE;
    }
}

/// Starts the flash state of a retained native window.
static void _sws_WindowSwitcher_StartWindowFlash(sws_WindowSwitcher* _this, LPARAM lParam) {
    sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
    if (!tshWnd) {
        return;
    }
    sws_tshwnd_Initialize(tshWnd, (HWND)lParam);
    int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
    if (rv != -1) {
        sws_tshwnd* found = DPA_FastGetPtr(_this->htshwnds, rv);
        if (!sws_tshwnd_GetFlashState(found)) {
            sws_tshwnd_SetFlashState(found, TRUE);
            _sws_WindowSwitcher_SignalFlash(_this);

        }
    }
    free(tshWnd);
}

/// Handles the existing discovershellwindows shell notification stage.
/// Marks enumerated candidates already represented by a displayed layout window.
static void _sws_WindowSwitcher_MarkKnownCandidate(HDPA hdpa, HWND window) {
    for (unsigned int j = 0; j < (UINT)DPA_GetPtrCount(hdpa); ++j) {
        sws_tshwnd* tshWnd = DPA_FastGetPtr(hdpa, j);
        if (tshWnd->hWnd == window) {
            tshWnd->hWnd = NULL;
        }
    }
}

/// Releases enumeration records and reports whether an undisplayed window remains.
static BOOL _sws_WindowSwitcher_ReleaseCandidates(HDPA hdpa) {
    BOOL bShouldShow = FALSE;
    for (unsigned j = 0; j < (UINT)DPA_GetPtrCount(hdpa); ++j) {
        sws_tshwnd* tshWnd = DPA_FastGetPtr(hdpa, j);
        if (tshWnd->hWnd) {
            bShouldShow = TRUE;
        }
        free(tshWnd);
    }
    return bShouldShow;
}

/// Rebuilds the visible switcher when enumeration finds a new window.
static void _sws_WindowSwitcher_DiscoverShellWindows(sws_WindowSwitcher* _this, LPARAM lParam) {
    if (IsWindowVisible(_this->hWnd)
            && (HWND)lParam != _this->hWnd
            && sws_WindowHelpers_IsAltTabWindow((HWND)lParam)) {
        HDPA hdpa = DPA_Create(SWS_VECTOR_CAPACITY);
        EnumWindows(sws_WindowHelpers_AddAltTabWindowsToTimeStampedHWNDList, (LPARAM)hdpa);
        sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
        if (pWindowList) {
            for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
                _sws_WindowSwitcher_MarkKnownCandidate(hdpa, pWindowList[i].hWnd);
            }
            BOOL bShouldShow = _sws_WindowSwitcher_ReleaseCandidates(hdpa);
            if (bShouldShow) {
                _sws_WindowSwitcher_Show(_this);
            }
            DPA_Destroy(hdpa);
        }
    }
}

/// Stops the retained flash state before processing a shell redraw notification.
static void _sws_WindowSwitcher_StopWindowFlash(sws_WindowSwitcher* _this, HWND hWnd) {
    sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
    if (!tshWnd) {
        return;
    }
    sws_tshwnd_Initialize(tshWnd, hWnd);
    int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
    if (rv != -1) {
        sws_tshwnd* found = DPA_FastGetPtr(_this->htshwnds, rv);
        if (sws_tshwnd_GetFlashState(found)) {
            sws_tshwnd_SetFlashState(found, FALSE);
            _sws_WindowSwitcher_SignalFlash(_this);
            found->dwFlashAnimationState = 0;
            found->cbFlashAnimationState = 1.0;
        }
    }
    free(tshWnd);
}

/// Handles the existing redrawshellwindow shell notification stage.
/// Updates retained flash state and icon requests after a shell redraw.
static void _sws_WindowSwitcher_RedrawShellWindow(sws_WindowSwitcher* _this, LPARAM lParam) {
    for (unsigned int i = 0; i < 2; ++i) {
        HWND hWnd = (HWND)lParam;
        if (!i) {
            HWND hOwner = GetWindow((HWND)lParam, GW_OWNER);
            if (hOwner) {
                hWnd = hOwner;
            } else {
                continue;
            }
        }
        _sws_WindowSwitcher_StopWindowFlash(_this, hWnd);
        _sws_WindowSwitcher_RefreshWindowIcon(_this, hWnd);
    }
#if defined(DEBUG) | defined(_DEBUG)
    WCHAR wn[200];
    sws_InternalGetWindowText(lParam, wn, 200);
    wprintf(L"[sws] Don't flash [[ %s ]]\n", wn);
#endif
}

/// Activates the native popup corresponding to a pending closed-window record.
static void _sws_WindowSwitcher_ActivateClosedPopup(sws_WindowSwitcher* _this, HWND hWnd) {
    if (!_this->hLastClosedWnds) {
        return;
    }
    for (unsigned int j = 0; j < (UINT)DPA_GetPtrCount(_this->hLastClosedWnds); ++j) {
        HWND hLastClosedWnd = DPA_FastGetPtr(_this->hLastClosedWnds, j);
        if (hLastClosedWnd && hLastClosedWnd == hWnd) {
            ShowWindow(_this->hWnd, SW_HIDE);
            SwitchToThisWindow(sws_WindowHelpers_GetLastActivePopup(hLastClosedWnd), TRUE);
        }
    }
}

/// Handles the existing flashshellwindow shell notification stage.
/// Updates flash state and pending popups after a shell flash event.
static void _sws_WindowSwitcher_FlashShellWindow(sws_WindowSwitcher* _this, LPARAM lParam) {
    _sws_WindowSwitcher_StartWindowFlash(_this, lParam);
    for (unsigned int i = 0; i < 2; ++i) {
        HWND hWnd = (HWND)lParam;
        if (!i) {
            HWND hOwner = GetWindow((HWND)lParam, GW_OWNER);
            if (hOwner) {
                hWnd = hOwner;
            } else {
                continue;
            }
        }
        _sws_WindowSwitcher_ActivateClosedPopup(_this, hWnd);
    }
#if defined(DEBUG) | defined(_DEBUG)
    WCHAR wn[200];
    sws_InternalGetWindowText(lParam, wn, 200);
    wprintf(L"[sws] Flash [[ %s ]]\n", wn);
#endif
}

/// Releases a destroyed window record and refreshes the visible layout.
static void _sws_WindowSwitcher_RemoveShellWindow(sws_WindowSwitcher* _this, LPARAM lParam) {
    sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
    if (tshWnd) {
        sws_tshwnd_Initialize(tshWnd, (HWND)lParam);
        int rv = DPA_Search(_this->htshwnds, tshWnd, 0, sws_tshwnd_CompareHWND, 0, 0);
        if (rv != -1) {
            _sws_WindowSwitcher_ClearTrackedReferences(_this, rv);
            free(DPA_FastGetPtr(_this->htshwnds, rv));
            DPA_DeletePtr(_this->htshwnds, rv);
        }
        free(tshWnd);
    }
    if (IsWindowVisible(_this->hWnd)) {
        sws_window* pHWNDList = _this->pHWNDList.pList;
        int bContains = -1;
        for (int i = 0; i < _this->pHWNDList.cbSize; ++i) {
            if (pHWNDList[i].hWnd == (HWND)lParam) {
                bContains = i;
                break;
            }
        }
        if (bContains != -1) {
            _sws_WindowSwitcher_Show(_this);
        }
    }
#if defined(DEBUG) | defined(_DEBUG)
    printf("[sws] tshwnd::remove: list count: %d\n", DPA_GetPtrCount(_this->htshwnds));
#endif
}

/// Tracks the notified window and its owner in their original order.
static void _sws_WindowSwitcher_TrackShellWindows(sws_WindowSwitcher* _this, WPARAM wParam, LPARAM lParam) {
    for (unsigned int i = 0; i < 2; ++i) {
        HWND hWnd = (HWND)lParam;
        if (!i) {
            HWND hOwner = GetWindow((HWND)lParam, GW_OWNER);
            if (hOwner) {
                hWnd = hOwner;
            } else {
                continue;
            }
        }
        _sws_WindowSwitcher_TrackWindow(_this, hWnd, wParam);
    }
#if defined(DEBUG) | defined(_DEBUG)
    printf("[sws] tshwnd::insert: list count: %d\n", DPA_GetPtrCount(_this->htshwnds));
#endif
}

/// Advances the existing selection loop and retains its vertical-row stopping rules.
static int _sws_WindowSwitcher_MoveBackward(sws_WindowSwitcher* _this, UINT uMsg, WPARAM wParam,
        int indexStart, RECT rcPrev) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    while (true) {
        if (_this->layout.iIndex == _this->layout.pWindowList.cbSize - 1) {
            _this->layout.iIndex = 0;
        } else {
            _this->layout.iIndex++;
        }
        if ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_UP) {
            if (indexStart == _this->layout.iIndex) {
                indexStart = -1;
                break;
            }
            if (pWindowList[_this->layout.iIndex].rcWindow.top != rcPrev.top) {
                break;
            }
        } else {
            break;
        }
    }
    return indexStart;
}

/// Advances the existing selection loop and retains its vertical-row stopping rules.
static int _sws_WindowSwitcher_MoveForward(sws_WindowSwitcher* _this, UINT uMsg, WPARAM wParam,
        int indexStart, RECT rcPrev) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    while (true) {
        if (_this->layout.iIndex == 0) {
            _this->layout.iIndex = _this->layout.pWindowList.cbSize - 1;
        } else {
            _this->layout.iIndex--;
        }
        if ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_DOWN) {
            if (indexStart == _this->layout.iIndex) {
                indexStart = -1;
                break;
            }
            if (pWindowList[_this->layout.iIndex].rcWindow.top != rcPrev.top) {
                break;
            }
        } else {
            break;
        }
    }
    return indexStart;
}

/// Handles navigation inside the visible switcher without changing key or wheel interpretation.
static LRESULT _sws_WindowSwitcher_NavigateVisible(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    int direction = SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_INITIAL;
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    RECT rcPrev = pWindowList[_this->layout.iIndex].rcWindow;
    if (((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == _this->vkTilde
        || uMsg == WM_HOTKEY
            && (int)wParam < 0)
            && _this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_FULL
            && pWindowList[_this->layout.iIndex].hWnd != _this->hWndWallpaper) {
        HWND hFw = pWindowList[_this->layout.iIndex].hWnd;
        HWND hOwner = GetWindow(hFw, GW_OWNER);
        _this->lastMiniModehWnd = hOwner && IsWindowVisible(hOwner) ? hOwner : hFw;
        _this->mode = SWS_WINDOWSWITCHER_LAYOUTMODE_MINI;
        _sws_WindowSwitcher_Show(_this);
        return 0;
    } else if (((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_TAB
        || uMsg == WM_HOTKEY && (int)wParam > 0)
            && _this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_MINI) {
        _this->mode = SWS_WINDOWSWITCHER_LAYOUTMODE_FULL;
        _sws_WindowSwitcher_Show(_this);
        return 0;
    }
    int indexStart = _this->layout.iIndex;
    if ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && GetKeyState(VK_SHIFT) & 0x8000
        || uMsg == WM_HOTKEY && LOWORD(lParam) & MOD_SHIFT
        || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_LEFT
        || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_UP
        || uMsg == WM_MOUSEWHEEL
            && (_this->bScrollWheelInvert
                ? GET_WHEEL_DELTA_WPARAM(wParam) < 0
                : GET_WHEEL_DELTA_WPARAM(wParam) > 0)) {
        direction = SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_BACKWARD;
        indexStart = _sws_WindowSwitcher_MoveBackward(_this, uMsg, wParam, indexStart, rcPrev);
    } else {
        direction = SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_FORWARD;
        indexStart = _sws_WindowSwitcher_MoveForward(_this, uMsg, wParam, indexStart, rcPrev);
    }
    if (!pWindowList[_this->layout.iIndex].hThumbnail) {
        sws_WindowSwitcherLayout_ComputeLayout(&_this->layout, direction, NULL);
        _this->cwIndex = -1;
        _this->cwMask = 0;
    }
    if (indexStart != -1
        && ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_DOWN
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_UP)) {
        RECT rcCurrent = pWindowList[_this->layout.iIndex].rcWindow;

        int i = _this->layout.iIndex;
        int minIndex = _this->layout.iIndex;
        int minDist = INT_MAX;
        int xPrev = rcPrev.left + (rcPrev.right - rcPrev.left) / 2;

        while (pWindowList[i].rcWindow.top == rcCurrent.top) {
            int xCurr = pWindowList[i].rcWindow.left
                + (pWindowList[i].rcWindow.right - pWindowList[i].rcWindow.left) / 2;
            if (abs(xPrev - xCurr) < minDist) {
                minDist = abs(xPrev - xCurr);
                minIndex = i;
            }
            if ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_DOWN) {
                i = i - 1;
            } else {
                i = i + 1;
            }
        }
        _this->layout.iIndex = minIndex;
    }
    if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
        sws_WindowSwitcher_Paint(_this, SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE);
    } else {
        _this->dwPaintFlags |= SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE;
        RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_INTERNALPAINT);
    }
    SetForegroundWindow(_this->hWnd);
    _sws_WindowSwitcher_UpdateAccessibleText(_this);
    return 0;
}

/// Handles keyboard and mouse-wheel navigation messages.
static LRESULT _sws_WindowSwitcher_OnNavigationMessage(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_HOTKEY && LOWORD(lParam) & MOD_CONTROL) {
        _this->bWasControl = TRUE;
    }
    if ((uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == _this->vkTilde
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_TAB
            || uMsg == WM_HOTKEY && LOWORD(lParam) & MOD_ALT
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_LEFT
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_RIGHT
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_UP
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_DOWN
            || uMsg == WM_MOUSEWHEEL) {
        if (!IsWindowVisible(_this->hWnd)) {
            if (uMsg == WM_HOTKEY && (int)wParam < 0) {
                _this->mode = SWS_WINDOWSWITCHER_LAYOUTMODE_MINI;
            } else {
                _this->mode = SWS_WINDOWSWITCHER_LAYOUTMODE_FULL;
            }
            _sws_WindowSwitcher_Show(_this);
            return 0;
        } else {
            return _sws_WindowSwitcher_NavigateVisible(_this, hWnd, uMsg, wParam, lParam);
        }
    }
    return 0;
}

/// Closes a grouped window or queues its existing hung-window termination procedure.
static void _sws_WindowSwitcher_CloseWindow(sws_WindowSwitcher* _this, HWND hWnd) {
    if (IsHungAppWindow(hWnd)) {
        ShowWindow(_this->hWnd, SW_HIDE);
        sws_WindowSwitcher_EndTaskThreadParams* pEndTaskParams =
            malloc(sizeof(sws_WindowSwitcher_EndTaskThreadParams));
        if (pEndTaskParams) {
            pEndTaskParams->hWnd = hWnd;
            pEndTaskParams->sws = _this;
            pEndTaskParams->hDesktop = GetThreadDesktop(GetCurrentThreadId());
            if (!SHCreateThread(_sws_WindowSwitcher_EndTaskThreadProc, pEndTaskParams,
                    CTF_NOADDREFLIB, NULL)) {
                free(pEndTaskParams);
                EndTask(hWnd, FALSE, FALSE);
            }
        }
    } else {
        PostMessageW(hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    }
}

/// Processes the existing mouseaction window-message branch.
/// Handles selecting or closing a window with the mouse or Delete key.
static LRESULT _sws_WindowSwitcher_OnMouseAction(sws_WindowSwitcher* _this, UINT uMsg, LPARAM lParam) {
    if (uMsg == WM_LBUTTONUP || uMsg == WM_MBUTTONUP) {
        if (!_this->bIsMouseClicking) {
            return 0;
        } else {
            _this->bIsMouseClicking = FALSE;
        }
    }
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (!pWindowList) {
        return 0;
    }
    unsigned int i = 0;
    BOOL bShouldClose = FALSE;
    BOOL selected = FALSE;
    if (uMsg == WM_LBUTTONUP || uMsg == WM_MBUTTONUP) {
        i = _this->cwIndex;
        if (uMsg == WM_MBUTTONUP) {
            bShouldClose = 1;
        } else {
            bShouldClose = _this->cwMask & SWS_WINDOWFLAG_IS_ON_CLOSE;
        }
        selected = i >= 0
            && i < (UINT)_this->layout.pWindowList.cbSize
            && GET_X_LPARAM(lParam) > pWindowList[i].rcWindow.left
            && GET_X_LPARAM(lParam) < pWindowList[i].rcWindow.right
            && GET_Y_LPARAM(lParam) > pWindowList[i].rcWindow.top
            && GET_Y_LPARAM(lParam) < pWindowList[i].rcWindow.bottom;
    } else {
        i = _this->layout.iIndex;
        bShouldClose = TRUE;
        selected = i >= 0
            && i < (UINT)_this->layout.pWindowList.cbSize
            && !(_this->layout.bIncludeWallpaper && pWindowList[i].hWnd == _this->layout.hWndWallpaper);
    }
    if (selected) {
        if (!bShouldClose) {
            _this->layout.iIndex = i;
            _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(_this);
            return 0;
        }
        for (unsigned j = 0; j < (UINT)DPA_GetPtrCount(pWindowList[i].dpaGroupedWnds); ++j) {
            HWND hWnd = DPA_FastGetPtr(pWindowList[i].dpaGroupedWnds, j);
            _sws_WindowSwitcher_CloseWindow(_this, hWnd);
        }
    }
    return 0;
}

/// Updates native hover hit testing and requests the corresponding redraw.
static LRESULT _sws_WindowSwitcher_OnMouseMove(sws_WindowSwitcher* _this, HWND hWnd, LPARAM lParam) {
    int x = GET_X_LPARAM(lParam);
    int y = GET_Y_LPARAM(lParam);
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->layout.pWindowList.pList;
    if (pWindowList) {
        INT cwIndex = -1, cwMask = 0;
        for (unsigned int i = 0; i < (UINT)_this->layout.pWindowList.cbSize; ++i) {
            RECT rc;
            rc = pWindowList[i].rcThumbnail;
            if (x > rc.left && x < rc.right && y > rc.top && y < rc.bottom) {
                cwMask |= SWS_WINDOWFLAG_IS_ON_THUMBNAIL;
            }
            rc = pWindowList[i].rcWindow;
            RECT rcText;
            _sws_WindowSwitcher_GetCloseButtonRectFromIndex(_this, i, &rcText);
            if (x > rcText.left && x < rcText.right && y > rcText.top && y < rcText.bottom) {
                cwMask |= SWS_WINDOWFLAG_IS_ON_CLOSE;
            }
            if (x > rc.left && x < rc.right && y > rc.top && y < rc.bottom) {
                cwMask |= SWS_WINDOWFLAG_IS_ON_WINDOW;
                cwIndex = i;
            }
        }
        if (_this->cwMask != cwMask || _this->cwIndex != cwIndex) {
            _this->cwOldIndex = _this->cwIndex;
            _this->cwOldMask = _this->cwOldMask;
            _this->cwMask = cwMask;
            _this->cwIndex = cwIndex;
            if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
                sws_WindowSwitcher_Paint(_this, SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED);
            } else {
                _this->dwPaintFlags |= SWS_WINDOWSWITCHER_PAINTFLAGS_ACTIVEMASKORINDEXCHANGED;
                RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_INTERNALPAINT);
            }
        }
    }
    return 0;
}

/// Processes the existing showmessage window-message branch.
/// Restores the native mouse-wheel routing when the switcher is hidden.
static void _sws_WindowSwitcher_RestoreMouseRouting(sws_WindowSwitcher* _this, HWND hWnd) {
    KillTimer(_this->hWnd, SWS_WINDOWSWITCHER_TIMER_CLOSEHWND);
    KillTimer(hWnd, SWS_WINDOWSWITCHER_TIMER_ASYNCKEYCHECK);
    _this->lastMiniModehWnd = NULL;
    if (_this->dwOriginalScrollWheelBehavior == SWS_SCROLLWHEELBEHAVIOR_EVERYWHERE) {
        if (_this->dwOriginalMouseRouting != -1) {
            SystemParametersInfoW(SPI_SETMOUSEWHEELROUTING, 0, &_this->dwOriginalMouseRouting, 0);
        }
    }
    _this->dwOriginalMouseRouting = -1;
    _this->dwOriginalScrollWheelBehavior = SWS_SCROLLWHEELBEHAVIOR_DISABLED;
}

/// Stores and applies native mouse-wheel routing when the switcher is shown.
static void _sws_WindowSwitcher_SaveMouseRouting(sws_WindowSwitcher* _this) {
    _this->dwOriginalScrollWheelBehavior = _this->dwScrollWheelBehavior;
    if (_this->dwOriginalScrollWheelBehavior == SWS_SCROLLWHEELBEHAVIOR_EVERYWHERE) {
        DWORD dwOriginalMouseRouting = -1;
        if (SystemParametersInfoW(SPI_GETMOUSEWHEELROUTING, 0, &dwOriginalMouseRouting, 0)) {
            _this->dwOriginalMouseRouting = dwOriginalMouseRouting;
        }
        if (dwOriginalMouseRouting != -1 && dwOriginalMouseRouting != MOUSEWHEEL_ROUTING_FOCUS) {
            DWORD mouseRouting = MOUSEWHEEL_ROUTING_FOCUS;
            if (!SystemParametersInfoW(SPI_SETMOUSEWHEELROUTING, 0, &mouseRouting, 0)) {
                _this->dwOriginalMouseRouting = -1;
            }
        } else {
            _this->dwOriginalMouseRouting = -1;
        }
    } else {
        _this->dwOriginalMouseRouting = -1;
    }
}

/// Applies mouse-wheel routing when the switcher visibility changes.
static LRESULT _sws_WindowSwitcher_OnShowMessage(sws_WindowSwitcher* _this, HWND hWnd, WPARAM wParam) {
    if (wParam == FALSE) {
        _sws_WindowSwitcher_RestoreMouseRouting(_this, hWnd);
    } else {
        _sws_WindowSwitcher_SaveMouseRouting(_this);
    }
    return 0;
}

/// Refreshes the theme when the immersive color setting changes.
static LRESULT _sws_WindowSwitcher_OnSettingChange(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    if (lParam
            && CompareStringOrdinal((LPCWCH)lParam, -1, L"ImmersiveColorSet", -1, TRUE) == CSTR_EQUAL) {
        sws_WindowSwitcher_RefreshTheme(_this);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Dispatches shell notifications in their original processing order.
static LRESULT _sws_WindowSwitcher_OnShellMessage(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    if (wParam == HSHELL_WINDOWCREATED
            || wParam == HSHELL_WINDOWACTIVATED
            || wParam == HSHELL_RUDEAPPACTIVATED
            || wParam == HSHELL_FLASH
            || wParam == HSHELL_REDRAW) {
        _sws_WindowSwitcher_TrackShellWindows(_this, wParam, lParam);
    }
    if (wParam == HSHELL_WINDOWDESTROYED) {
        _sws_WindowSwitcher_RemoveShellWindow(_this, lParam);
    }
    if (wParam == HSHELL_FLASH) {
        _sws_WindowSwitcher_FlashShellWindow(_this, lParam);
    }
    if (wParam == HSHELL_REDRAW) {
        _sws_WindowSwitcher_RedrawShellWindow(_this, lParam);
    }
    if (wParam == HSHELL_WINDOWCREATED
            || wParam == HSHELL_WINDOWACTIVATED
            || wParam == HSHELL_RUDEAPPACTIVATED) {
        _sws_WindowSwitcher_DiscoverShellWindows(_this, lParam);
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Routes paint requests to the layered or native window drawing path.
static LRESULT _sws_WindowSwitcher_OnPaintMessage(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    if (_this->dwTheme == SWS_WINDOWSWITCHER_THEME_NONE) {
        sws_WindowSwitcher_Paint(_this, (DWORD)wParam);
    } else {
        _this->dwPaintFlags |= wParam;
        RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_INTERNALPAINT);
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Checks pending closed-window popups and stops the close timer.
static LRESULT _sws_WindowSwitcher_OnCloseTimer(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    sws_tshwnd* tshWnd = malloc(sizeof(sws_tshwnd));
    if (tshWnd) {
        if (_this->hLastClosedWnds) {
            for (unsigned j = 0; j < (UINT)DPA_GetPtrCount(_this->hLastClosedWnds); ++j) {
                _sws_WindowSwitcher_CheckClosedWindow(_this, tshWnd, j);
            }
        }
        free(tshWnd);
    }
    KillTimer(_this->hWnd, SWS_WINDOWSWITCHER_TIMER_CLOSEHWND);
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Requests a complete redraw and stops the icon paint timer.
static LRESULT _sws_WindowSwitcher_OnPaintTimer(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    SendMessageW(_this->hWnd, SWS_WINDOWSWITCHER_PAINT_MSG, SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE, 0);
    KillTimer(_this->hWnd, SWS_WINDOWSWITCHER_TIMER_PAINT);
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Updates the accessibility announcement and stops its timer.
static LRESULT _sws_WindowSwitcher_OnAccessibleTimer(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    _sws_WindowSwitcher_UpdateAccessibleText(_this);
    KillTimer(_this->hWnd, SWS_WINDOWSWITCHER_TIMER_UPDATEACCESSIBLETEXT);

    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Dismisses the switcher when the asynchronous Alt-key check completes.
static LRESULT _sws_WindowSwitcher_OnAltReleaseTimer(sws_WindowSwitcher* _this, HWND hWnd, UINT uMsg,
        WPARAM wParam, LPARAM lParam) {
    if (!_this->bWasControl && !(GetAsyncKeyState(VK_MENU) & 0x8000)) {
        _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(_this);
        KillTimer(hWnd, SWS_WINDOWSWITCHER_TIMER_ASYNCKEYCHECK);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

/// Dispatches native window messages to their existing dedicated handling stages.
static LRESULT _sws_WindowsSwitcher_WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    sws_WindowSwitcher* _this = NULL;
    if (uMsg == WM_CREATE) {
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        _this = (sws_WindowSwitcher*)pCreate->lpCreateParams;
        SetWindowLongPtr(hWnd, GWLP_USERDATA, (LONG_PTR)_this);
        SetTimer(hWnd, SWS_WINDOWSWITCHER_TIMER_STARTUP, SWS_WINDOWSWITCHER_TIMER_STARTUP_DELAY, 0);
    } else {
        LONG_PTR ptr = GetWindowLongPtr(hWnd, GWLP_USERDATA);
        _this = (sws_WindowSwitcher*)ptr;
    }
    if (!_this) {
        return DefWindowProcW(hWnd, uMsg, wParam, lParam);
    }
    if (uMsg == WM_TIMER && wParam == SWS_WINDOWSWITCHER_TIMER_ASYNCKEYCHECK) {
        return _sws_WindowSwitcher_OnAltReleaseTimer(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_TIMER && wParam == SWS_WINDOWSWITCHER_TIMER_UPDATEACCESSIBLETEXT) {
        return _sws_WindowSwitcher_OnAccessibleTimer(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_TIMER && wParam == SWS_WINDOWSWITCHER_TIMER_PAINT) {
        return _sws_WindowSwitcher_OnPaintTimer(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_TIMER && wParam == SWS_WINDOWSWITCHER_TIMER_CLOSEHWND) {
        return _sws_WindowSwitcher_OnCloseTimer(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == SWS_WINDOWSWITCHER_PAINT_MSG) {
        return _sws_WindowSwitcher_OnPaintMessage(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_ERASEBKGND) {
        return 1;
    } else if (_this && uMsg == _this->msgShellHook && lParam) {
        return _sws_WindowSwitcher_OnShellMessage(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_SETTINGCHANGE) {
        return _sws_WindowSwitcher_OnSettingChange(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_CLOSE) {
        DestroyWindow(hWnd);
        return 0;
    } else if (uMsg == WM_DESTROY) {
        PostQuitMessage(0);
        SetEvent(_this->hEvExit);
        return 0;
    } else if (0 && uMsg == WM_NCHITTEST) {
        return HTCAPTION;
    } else if (uMsg == WM_SHOWWINDOW) {
        return _sws_WindowSwitcher_OnShowMessage(_this, hWnd, wParam);
    } else if (uMsg == WM_PAINT && _this->dwTheme != SWS_WINDOWSWITCHER_THEME_NONE) {
        sws_WindowSwitcher_Paint(_this, _this->dwPaintFlags);
        _this->dwPaintFlags = SWS_WINDOWSWITCHER_PAINTFLAGS_NONE;
        return 0;
    } else if (uMsg == WM_MOUSEMOVE) {
        return _sws_WindowSwitcher_OnMouseMove(_this, hWnd, lParam);
    } else if (uMsg == WM_LBUTTONDOWN || uMsg == WM_MBUTTONDOWN) {
        _this->bIsMouseClicking = TRUE;
        return 0;
    } else if (uMsg == WM_LBUTTONUP
            || uMsg == WM_MBUTTONUP
            || (uMsg == WM_KEYDOWN || uMsg == WM_SYSKEYDOWN) && wParam == VK_DELETE) {
        return _sws_WindowSwitcher_OnMouseAction(_this, uMsg, lParam);
    } else if (uMsg == WM_KEYUP && wParam == VK_ESCAPE
            || uMsg == WM_KILLFOCUS
            || uMsg == WM_ACTIVATE && wParam == WA_INACTIVE) {
        _this->bWasControl = FALSE;
        ShowWindow(_this->hWnd, SW_HIDE);
        return 0;
    } else if (uMsg == WM_KEYUP && wParam == VK_MENU && !_this->bWasControl
            || (uMsg == WM_KEYUP || uMsg == WM_SYSKEYUP) && wParam == VK_SPACE
            || (uMsg == WM_KEYUP || uMsg == WM_SYSKEYUP) && wParam == VK_RETURN
            || uMsg == WM_KEYUP
                && wParam == (_this->mode == SWS_WINDOWSWITCHER_LAYOUTMODE_MINI ? _this->vkTilde : VK_TAB)
                && !(GetKeyState(VK_MENU) & 0x8000)
                && !_this->bWasControl) {
        _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(_this);
        return 0;
    } else if (uMsg == WM_HOTKEY
            || uMsg == WM_KEYDOWN
            || uMsg == WM_SYSKEYDOWN
            || uMsg == WM_MOUSEWHEEL
                && _this
                && _this->dwOriginalScrollWheelBehavior != SWS_SCROLLWHEELBEHAVIOR_DISABLED) {
        return _sws_WindowSwitcher_OnNavigationMessage(_this, hWnd, uMsg, wParam, lParam);
    } else if (uMsg == WM_INPUTLANGCHANGE) {
        sws_WindowSwitcher_UnregisterHotkeys(_this);
        sws_WindowSwitcher_RegisterHotkeys(_this, (HKL)lParam);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

static DWORD _sws_WindowSwitcher_FlashAnimationProcedure(sws_WindowSwitcher* _this) {
    if (_this && _this->hFlashAnimationSignal) {
        while (WaitForSingleObject(_this->hFlashAnimationSignal, INFINITE) == WAIT_OBJECT_0) {
            if (!_this->hWnd) {
                break;
            }
            PostMessageW(_this->hWnd, SWS_WINDOWSWITCHER_PAINT_MSG,
                SWS_WINDOWSWITCHER_PAINTFLAGS_ISFLASHANIMATION, 0);
            sws_nanosleep((LONGLONG)SWS_WINDOWSWITCHER_ANIMATOR_FLASH_DELAY * (LONGLONG)10000);
        }
    }
    return 0;
}

static DWORD _sws_WindowSwitcher_ShowAsyncProcedure(sws_WindowSwitcher* _this) {
    if (_this && _this->hShowSignal) {
        while (WaitForSingleObject(_this->hShowSignal, INFINITE) == WAIT_OBJECT_0) {
            if (!_this->hWnd) {
                break;
            }
            long long mulres = (LONGLONG)_this->dwShowDelay * (LONGLONG)10000;
            long long start = sws_milliseconds_now();
            sws_nanosleep(mulres);
            printf("[sws] Delayed showing by %lld ms due to: user configuration.\n",
                sws_milliseconds_now() - start);
            if (IsWindowVisible(_this->hWnd)) {
                BOOL bCloak = FALSE;
                DwmSetWindowAttribute(_this->hWnd, DWMWA_CLOAK, &bCloak, sizeof(BOOL));
            }
        }
    }
    return 0;
}

static sws_error_t _sws_WindowSwitcher_RegisterWindowClass(sws_WindowSwitcher* _this) {
    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = _sws_WindowsSwitcher_WndProc;
    wc.hbrBackground = _this->hBackgroundBrush;
    wc.hInstance = GetModuleHandleW(NULL);
    wc.lpszClassName = _T(SWS_WINDOWSWITCHER_CLASSNAME);
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    ATOM a = RegisterClassExW(&wc);
    if (!a) {
        return sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
    }
    return SWS_ERROR_SUCCESS;
}

__declspec(dllexport) sws_error_t sws_WindowSwitcher_RunMessageQueue(sws_WindowSwitcher* _this) {
    if (_this->bWithRegMon) {
        return sws_RegistryMonitor_Notify(&_this->rm, QS_ALLINPUT);
    } else {
        return SWS_ERROR_NOT_INITIALIZED;
    }
}

void sws_WindowSwitcher_InitializeDefaultSettings(sws_WindowSwitcher* _this) {
    _this->dwShowDelay = SWS_WINDOWSWITCHER_SHOWDELAY;
    _this->dwMaxWP = SWS_WINDOWSWITCHERLAYOUT_PERCENTAGEWIDTH;
    _this->dwMaxHP = SWS_WINDOWSWITCHERLAYOUT_PERCENTAGEHEIGHT;
    _this->bIncludeWallpaper = SWS_WINDOWSWITCHERLAYOUT_INCLUDE_WALLPAPER;
    _this->dwRowHeight = SWS_WINDOWSWITCHERLAYOUT_ROWHEIGHT;
    _this->dwColorScheme = 0;
    _this->dwTheme = SWS_WINDOWSWITCHER_THEME_NONE;
    _this->dwCornerPreference = DWMWCP_ROUND;
    _this->bPrimaryOnly = FALSE;
    _this->bPerMonitor = FALSE;
    _this->dwMaxAbsoluteWP = 0;
    _this->dwMaxAbsoluteHP = 0;
    _this->bNoPerApplicationList = FALSE;
    _this->dwMasterPadding = SWS_WINDOWSWITCHERLAYOUT_MASTER_PADDING_TOP;
    _this->dwWallpaperSupport = SWS_WALLPAPERSUPPORT_NONE;
    _this->bSwitcherIsPerApplication = FALSE;
    _this->bAlwaysUseWindowTitleAndIcon = FALSE;
    _this->dwScrollWheelBehavior = SWS_SCROLLWHEELBEHAVIOR_DISABLED;
    _this->bScrollWheelInvert = FALSE;
}

__declspec(dllexport) void sws_WindowSwitcher_Clear(sws_WindowSwitcher* _this) {
    if (_this) {
        if (_this->pAccPropServices != NULL) {
            MSAAPROPID props[] = { LiveSetting_Property_GUID };
            _this->pAccPropServices->lpVtbl->ClearHwndProps(_this->pAccPropServices, _this->hWndAccessible,
                OBJID_CLIENT, CHILDID_SELF, props, ARRAYSIZE(props));
            _this->pAccPropServices->lpVtbl->Release(_this->pAccPropServices);
            _this->pAccPropServices = NULL;
        }
        DestroyWindow(_this->hWndAccessible);
        CloseHandle(_this->hEvExit);
        if (_this->bWithRegMon) {
            sws_RegistryMonitor_Clear(&_this->rm);
        }
        if (_this->pInputSwitchControl) {
            _this->pInputSwitchControl->lpVtbl->Release(_this->pInputSwitchControl);
        }
        sws_WindowSwitcherLayout_Clear(&_this->layout);
        sws_vector_Clear(&_this->pHWNDList);
#if defined(DEBUG) | defined(_DEBUG)
        printf("[sws] tshwnd::destroy: list count: %d\n", DPA_GetPtrCount(_this->htshwnds));
#endif
        DPA_DestroyCallback(_this->htshwnds, _sws_WindowSwitcher_free_stub, 0);
        sws_WindowSwitcher_UnregisterHotkeys(_this);
        UnhookWinEvent(_this->global_hook);
        DestroyWindow(_this->hWnd);
        _this->hWnd = NULL;
        SetEvent(_this->hShowSignal);
        WaitForSingleObject(_this->hShowThread, INFINITE);
        CloseHandle(_this->hShowSignal);
        CloseHandle(_this->hShowThread);
        SetEvent(_this->hFlashAnimationSignal);
        WaitForSingleObject(_this->hFlashAnimationThread, INFINITE);
        CloseHandle(_this->hFlashAnimationSignal);
        CloseHandle(_this->hFlashAnimationThread);
        BufferedPaintUnInit();
        UnregisterClassW(_T(SWS_WINDOWSWITCHER_CLASSNAME), GetModuleHandle(NULL));
        DeleteObject(_this->hBackgroundBrush);
        DeleteObject(_this->hFlashBrush);
        DeleteObject(_this->hContourBrush);
        DeleteObject(_this->hCloseButtonBrush);
        CloseThemeData(_this->hTheme);
        sws_WindowHelpers_Clear();
        if (_this->hrRo != S_FALSE) {
            RoUninitialize();
        }
        if (_this->hrCo != S_FALSE) {
            CoUninitialize();
        }
        if (_this->bIsDynamic) {
            free(_this);
        } else {
            memset(_this, 0, sizeof(sws_WindowSwitcher));
        }
#if defined(DEBUG) | defined(_DEBUG)
        _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);
        _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDOUT);
        _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
        _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDOUT);
        _CrtDumpMemoryLeaks();
#endif
    }
}

/// Refreshes the switcher theme after a monitored registry value changes.
static void _sws_WindowSwitcher_RegistryChanged(void* context) {
    sws_WindowSwitcher_RefreshTheme((sws_WindowSwitcher*)context);
}

/// Waits for the existing Explorer wallpaper window before refreshing its theme.
static void _sws_WindowSwitcher_InitializeWallpaper(sws_WindowSwitcher* _this) {
    int k = 0;
    while (!sws_WindowHelpers_EnsureWallpaperHWND()) {
        k++;
        if (k == 100) {
            break;
        }
        Sleep(100);
    }
    Sleep(100);
    _this->hWndWallpaper = sws_WindowHelpers_GetWallpaperHWND();
    if (_this->hWndWallpaper) {
        RECT rc;
        GetWindowRect(_this->hWndWallpaper, &rc);
        printf("[sws] Wallpaper RECT %d %d %d %d\n", rc.left, rc.top, rc.right - rc.left,
            rc.bottom - rc.top);
        sws_WindowSwitcher_RefreshTheme(_this);
    } else {
        _this->dwWallpaperSupport = SWS_WALLPAPERSUPPORT_NONE;
    }
}

__declspec(dllexport) sws_error_t sws_WindowSwitcher_Initialize(sws_WindowSwitcher** __this,
        BOOL bWithRegMon) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    sws_WindowSwitcher* _this = NULL;
#if defined(DEBUG) | defined(_DEBUG)
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDOUT);
    _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDOUT);
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDOUT);
    _CrtDumpMemoryLeaks();
#endif
    if (!rv) {
        if (!*__this) {
            *__this = calloc(1, sizeof(sws_WindowSwitcher));
            if (!*__this) {
                rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
            } else {
                (*__this)->bIsDynamic = TRUE;
            }
        } else {
            (*__this)->bIsDynamic = FALSE;
        }
        _this = *__this;
    }
    if (!rv) {
        _this->hrCo = CoInitializeEx(NULL, COINIT_MULTITHREADED);
        if (_this->hrCo != S_OK && _this->hrCo != S_FALSE) {
            rv = sws_error_Report(sws_error_GetFromHRESULT(_this->hrCo), NULL);
        }
    }
    if (!rv) {
        _this->hrRo = RoInitialize(RO_INIT_MULTITHREADED);
        if (_this->hrRo != S_OK && _this->hrRo != S_FALSE) {
            rv = sws_error_Report(sws_error_GetFromHRESULT(_this->hrRo), NULL);
        }
    }
    if (!rv) {
        rv = sws_error_Report(sws_error_GetFromInternalError(sws_WindowHelpers_Initialize()), NULL);
    }
    if (!rv) {
        rv = sws_vector_Initialize(&_this->pHWNDList, sizeof(sws_window));
    }
    if (!rv) {
        _this->hShowSignal = CreateEventW(NULL, FALSE, FALSE, NULL);
        if (!_this->hShowSignal) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->hShowThread = CreateThread(NULL, 0, _sws_WindowSwitcher_ShowAsyncProcedure, _this, 0, NULL);
        if (!_this->hShowThread) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->hFlashAnimationSignal = CreateEventW(NULL, TRUE, FALSE, NULL);
        if (!_this->hFlashAnimationSignal) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->hFlashAnimationThread =
            CreateThread(NULL, 0, _sws_WindowSwitcher_FlashAnimationProcedure, _this, 0, NULL);
        if (!_this->hFlashAnimationThread) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->htshwnds = DPA_Create(SWS_VECTOR_CAPACITY);
        if (!_this->htshwnds) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
        EnumWindows(sws_WindowHelpers_AddAltTabWindowsToTimeStampedHWNDList, (LPARAM)_this->htshwnds);
    }
    if (!rv) {
        sws_error_Report(sws_error_GetFromInternalError(sws_WindowHelpers_ShouldSystemUseDarkMode(
            &_this->bIsDarkMode)), NULL);
        _this->hBackgroundBrush = (HBRUSH)CreateSolidBrush(RGB(0, 0, 0));
        _this->hContourBrush = (HBRUSH)CreateSolidBrush(_this->bIsDarkMode
            ? SWS_WINDOWSWITCHER_CONTOUR_COLOR
            : SWS_WINDOWSWITCHER_CONTOUR_COLOR_LIGHT);
        _this->hFlashBrush = (HBRUSH)CreateSolidBrush(SWS_WINDOWSWITCHER_FLASH_COLOR);
        _this->hCloseButtonBrush = (HBRUSH)CreateSolidBrush(SWS_WINDOWSWITCHER_CLOSE_COLOR);
        _this->hTheme = OpenThemeData(NULL, _T(SWS_WINDOWSWITCHER_THEME_CLASS));
        _this->last_change = 0;
        _this->bWallpaperAlwaysLast = SWS_WINDOWSWITCHERLAYOUT_WALLPAPER_ALWAYS_LAST;
        _this->mode = SWS_WINDOWSWITCHER_LAYOUTMODE_FULL;
        _this->lastMiniModehWnd = NULL;
        _this->dwOriginalMouseRouting = -1;
    }
    if (!rv) {
        _this->msgShellHook = RegisterWindowMessageW(L"SHELLHOOK");
        if (!_this->msgShellHook) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        rv = sws_error_Report(sws_error_GetFromInternalError(_sws_WindowSwitcher_RegisterWindowClass(_this)),
            NULL);
    }
    if (!rv) {
        sws_WindowHelpers_PermitDarkMode(NULL);
        BufferedPaintInit();
#ifndef _DEBUG
        _this->hWnd = _sws_CreateWindowInBand(
#else
        _this->hWnd = CreateWindowEx(
#endif
            WS_EX_TOOLWINDOW | WS_EX_LAYERED, _T(SWS_WINDOWSWITCHER_CLASSNAME), L"", WS_POPUP,
            0, 0, 0, 0, NULL, NULL, GetModuleHandle(NULL), _this
#ifndef _DEBUG
            ,
            ZBID_UIACCESS
#endif
        );
        if (!_this->hWnd) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        if (!SetWinEventHook(EVENT_MIN, EVENT_MAX, NULL, _sws_WindowSwitcher_Wineventproc, 0, 0,
            WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS)) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        rv = sws_error_Report(sws_WindowSwitcher_RegisterHotkeys(_this, NULL), NULL);
    }
    if (!rv) {
        if (_this->hWnd && !RegisterShellHookWindow(_this->hWnd)) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->hEvExit = CreateEventW(NULL, FALSE, FALSE, NULL);
        if (!_this->hEvExit) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        rv = sws_error_GetFromHRESULT(CoCreateInstance(&sws_CLSID_InputSwitchControl, NULL,
            CLSCTX_INPROC_SERVER, &sws_IID_InputSwitchControl, &_this->pInputSwitchControl));
    }
    if (!rv) {
        rv = sws_error_GetFromHRESULT(
            _this->pInputSwitchControl->lpVtbl->Init(_this->pInputSwitchControl, 100));
    }
    if (!rv) {
        _this->InputSwitchCallback.lpVtbl = &_sws_WindowSwitcher_InputSwitchCallbackVtbl;
        rv = sws_error_GetFromHRESULT(_this->pInputSwitchControl->lpVtbl->SetCallback(
            _this->pInputSwitchControl, &_this->InputSwitchCallback));
    }
    if (!rv) {
        _this->hWndAccessible = CreateWindowExW(0, L"Static", L"", WS_CHILD, 0, 0, 0, 0, _this->hWnd, NULL,
            (HINSTANCE)GetWindowLongPtrW(_this->hWnd, GWLP_HINSTANCE), NULL);
        if (!_this->hWndAccessible) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        rv = sws_error_GetFromHRESULT(CoCreateInstance(&CLSID_AccPropServices, NULL, CLSCTX_INPROC,
            &IID_IAccPropServices, &_this->pAccPropServices));
    }
    if (!rv) {
        VARIANT var;
        var.vt = VT_I4;
        var.lVal = 2;
        rv = sws_error_GetFromHRESULT(_this->pAccPropServices->lpVtbl->SetHwndProp(_this->pAccPropServices,
            _this->hWndAccessible, OBJID_CLIENT, CHILDID_SELF, LiveSetting_Property_GUID, var));
    }

    if (!rv) {
        _this->bWithRegMon = bWithRegMon;
        if (_this->bWithRegMon) {
            DWORD dwInitial = 95, dwSize = sizeof(DWORD);
            rv = sws_RegistryMonitor_Initialize(&_this->rm,
                L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\MultitaskingView\\AltTabViewHost",
                L"Grid_backgroundPercent", KEY_READ, REG_NOTIFY_CHANGE_LAST_SET, SRRF_RT_REG_DWORD,
                (BYTE*)&dwInitial, dwSize, _sws_WindowSwitcher_RegistryChanged, _this, _this->hEvExit);
            DWORD blur = (DWORD)(dwInitial / 100.0 * 255);
            if (_this->hTheme) {
                DWORD backgroundColor = _this->bIsDarkMode
                    ? SWS_WINDOWSWITCHER_BACKGROUND_COLOR
                    : SWS_WINDOWSWITCHER_BACKGROUND_COLOR_LIGHT;
                sws_WindowHelpers_SetWindowBlur(_this->hWnd, 4, backgroundColor, blur);
            }
        }
        if (_this->bIsDynamic) {
            sws_WindowSwitcher_InitializeDefaultSettings(_this);
        }
        BOOL bExcludedFromPeek = TRUE;
        DwmSetWindowAttribute(_this->hWnd, DWMWA_EXCLUDED_FROM_PEEK, &bExcludedFromPeek, sizeof(BOOL));
    }
    if (!rv) {
        if (_this->dwWallpaperSupport == SWS_WALLPAPERSUPPORT_EXPLORER) {
            _sws_WindowSwitcher_InitializeWallpaper(_this);
        }
    }
    if (!rv) {
        _this->bIsInitialized = TRUE;
    }
    if (rv && *__this && (*__this)->bIsDynamic) {
        free(*__this);
        *__this = NULL;
    }
    return rv;
}
