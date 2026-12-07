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
 * Last modified for version 1.2.2.0
 */

#include "SettingsStorage.h"
#include "WindowSwitcherBridge.h"
#include "SimpleWindowSwitcher/WindowSwitcher.h"

/// Application settings registry key.
static const wchar_t SettingsPath[] = L"Software\\FortSoft\\Pilox";

/// Desktop-raised state exposed to the window-switcher runtime.
BOOL g_bIsDesktopRaised = FALSE;

/// Reads a switcher setting or returns its default value when no valid DWORD is stored.
static DWORD ReadProfileValue(const wchar_t* name, DWORD defaultValue) {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, SettingsPath, name, RRF_RT_REG_DWORD,
        NULL, &value, &size);
    if (result == ERROR_SUCCESS && size == sizeof(value)) {
        return value;
    }
    return defaultValue;
}

/// Applies the stored Pilox switcher profile to the initialized switcher runtime.
static void ConfigureSwitcher(sws_WindowSwitcher* value) {
    sws_WindowSwitcher_InitializeDefaultSettings(value);
    value->dwWallpaperSupport = SWS_WALLPAPERSUPPORT_EXPLORER;
    value->dwCornerPreference = ReadProfileValue(L"CornerPreference", 1);
    value->dwMaxWP = ReadProfileValue(L"MaxWidth", 80);
    value->dwMaxHP = ReadProfileValue(L"MaxHeight", 80);
    value->dwShowDelay = ReadProfileValue(L"ShowDelay", 100);
    value->dwRowHeight = ReadProfileValue(L"RowHeight", 230);
    value->bPrimaryOnly = ReadProfileValue(L"PrimaryOnly", 1);
    value->bPerMonitor = ReadProfileValue(L"PerMonitor", 0);
    value->dwColorScheme = ReadProfileValue(L"ColorScheme", 0);
    value->dwTheme = ReadProfileValue(L"Theme", 0);
    value->dwMasterPadding = ReadProfileValue(L"MasterPadding", 20);
    value->bIncludeWallpaper = ReadProfileValue(L"IncludeWallpaper", 0);
    value->bSwitcherIsPerApplication = ReadProfileValue(L"SwitcherIsPerApplication", 0);
    value->bNoPerApplicationList = ReadProfileValue(L"NoPerApplicationList", 0);
    value->dwMaxAbsoluteWP = ReadProfileValue(L"MaxAbsoluteWidth", 0);
    value->dwMaxAbsoluteHP = ReadProfileValue(L"MaxAbsoluteHeight", 0);
    value->bAlwaysUseWindowTitleAndIcon = ReadProfileValue(L"AlwaysUseWindowTitleAndIcon", 0);
    value->dwScrollWheelBehavior = ReadProfileValue(L"ScrollWheelBehavior", 0);
    value->bScrollWheelInvert = ReadProfileValue(L"ScrollWheelInvert", 0);
}

/// Creates a topmost switcher window without activating it.
static HWND WINAPI CreateSwitcherWindow(DWORD extended, LPCWSTR name, LPCWSTR title, DWORD style, int x,
        int y, int width, int height, HWND parent, HMENU menu, HINSTANCE instance, LPVOID parameter,
        DWORD band) {
    UNREFERENCED_PARAMETER(band);
    return CreateWindowExW(extended | WS_EX_TOPMOST | WS_EX_NOACTIVATE, name, title, style, x, y,
        width, height, parent, menu, instance, parameter);
}

/// Creates and configures the switcher runtime and starts its keyboard hook.
HRESULT CreateWindowSwitcherRuntime(void** runtime) {
    sws_WindowSwitcher* value = calloc(1, sizeof(sws_WindowSwitcher));
    HRESULT result = S_OK;
    *runtime = NULL;
    if (!value) {
        return E_OUTOFMEMORY;
    }
    ConfigureSwitcher(value);
    _sws_CreateWindowInBand = CreateSwitcherWindow;
    result = sws_WindowSwitcher_Initialize(&value, FALSE);
    if (result == S_OK) {
        result = StartWindowSwitcherKeyboardHook();
    }
    if (result == S_OK) {
        *runtime = value;
    } else {
        StopWindowSwitcherKeyboardHook();
        sws_WindowSwitcher_Clear(value);
        free(value);
    }
    return result;
}

/// Stops the switcher keyboard hook and releases the allocated switcher runtime.
void DestroyWindowSwitcherRuntime(void* runtime) {
    StopWindowSwitcherKeyboardHook();
    if (runtime) {
        sws_WindowSwitcher_Clear(runtime);
        free(runtime);
    }
}
