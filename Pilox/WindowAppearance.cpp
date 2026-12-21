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
 * Last modified for version 1.4.3.0
 */

#include "WindowAppearance.h"
#include "TaskbarConnection.h"
#include <cwchar>
#include "NativePlatform.h"
#include "Pilox.h"
#include "resource.h"
#include "VisualStylesHook.h"
#include "EdgeHook.h"
#include "ExplorerMenu.h"
#include <cstring>
#include <vector>
#include <shlobj.h>

/// Caption-font members in the native nonclient metrics.
using CaptionFontMember = LOGFONTW NONCLIENTMETRICSW::*;

/// Shell window classes whose corners are managed separately.
constexpr const wchar_t* TaskbarCornerClasses[]{
    L"Shell_TrayWnd",
    L"Shell_SecondaryTrayWnd",
    L"XamlExplorerHostIslandWindow",
    L"Xaml_WindowedPopupClass",
    L"TopLevelWindowForOverflowXamlIsland"
};

/// Native caption colors, fonts and border colors saved during appearance changes.
constexpr int CaptionColorIndices[]{
    COLOR_ACTIVECAPTION,
    COLOR_GRADIENTACTIVECAPTION,
    COLOR_CAPTIONTEXT,
    COLOR_INACTIVECAPTION,
    COLOR_GRADIENTINACTIVECAPTION,
    COLOR_INACTIVECAPTIONTEXT
};

constexpr CaptionFontMember CaptionFontMembers[]{
    &NONCLIENTMETRICSW::lfCaptionFont,
    &NONCLIENTMETRICSW::lfSmCaptionFont
};

constexpr int BorderColorIndices[]{ COLOR_ACTIVEBORDER, COLOR_INACTIVEBORDER };

/// Active controllers used by the window-event callbacks.
CornerController* CornerController::activeController = nullptr;
BasicThemeController* BasicThemeController::activeController = nullptr;

/// Stops corner management and restores tracked window preferences.
CornerController::~CornerController() {
    Stop();
}

/// Installs corner-event tracking and applies the feature to existing windows.
HRESULT CornerController::Start(bool applyExisting) {
    if (running) {
        return S_FALSE;
    }
    if (activeController) {
        return HRESULT_FROM_WIN32(ERROR_BUSY);
    }
    failureCount = 0;
    lastError = S_OK;
    activeController = this;
    eventHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, HandleEvent,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!eventHook) {
        activeController = nullptr;
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    running = true;
    if (applyExisting) {
        Refresh();
    }
    return S_OK;
}

/// Removes corner-event tracking and restores eligible tracked window preferences.
HRESULT CornerController::Stop() {
    running = false;
    if (eventHook) {
        UnhookWinEvent(eventHook);
        eventHook = nullptr;
    }
    if (activeController == this) {
        activeController = nullptr;
    }
    failureCount = 0;
    lastError = S_OK;
    for (std::map<HWND, WindowCornerState>::iterator entry = windows.begin(); entry != windows.end();) {
        HWND window = entry->first;
        const WindowCornerState& state = entry->second;
        if (!MatchesWindow(window, state)) {
            entry = windows.erase(entry);
            continue;
        }
        HRESULT result = RestoreWindow(window, state);
        if (FAILED(result) && MatchesWindow(window, state)) {
            RecordWindowFailure(result);
            ++entry;
        } else {
            entry = windows.erase(entry);
        }
    }
    return lastError;
}

/// Reapplies corner preferences to currently enumerated windows.
void CornerController::Refresh() {
    if (!running) {
        return;
    }
    failureCount = 0;
    lastError = S_OK;
    for (std::map<HWND, WindowCornerState>::iterator entry = windows.begin(); entry != windows.end();) {
        if (!MatchesWindow(entry->first, entry->second)) {
            entry = windows.erase(entry);
        } else if (IsManagedShellWindow(entry->first)) {
            HRESULT result = RestoreWindow(entry->first, entry->second);
            if (FAILED(result) && MatchesWindow(entry->first, entry->second)) {
                RecordWindowFailure(result);
                ++entry;
            } else {
                entry = windows.erase(entry);
            }
        } else {
            ++entry;
        }
    }
    if (!EnumWindows(EnumerateWindow, reinterpret_cast<LPARAM>(this))) {
        ++failureCount;
        lastError = HRESULT_FROM_WIN32(::GetLastError());
    }
}

/// Updates shell-window exclusions and refreshes corner management.
void CornerController::SetShellOwnership(bool taskbar, bool start) {
    if (taskbarOwned == taskbar && startOwned == start) {
        return;
    }
    taskbarOwned = taskbar;
    startOwned = start;
    Refresh();
}

/// Checks whether another active Pilox feature owns this shell window's appearance.
bool CornerController::IsManagedShellWindow(HWND window) const {
    if (!taskbarOwned && !startOwned) {
        return false;
    }
    wchar_t name[128]{};
    if (!GetClassNameW(window, name, ARRAYSIZE(name))) {
        return false;
    }
    bool taskbar = false;
    if (taskbarOwned) {
        for (const wchar_t* candidate : TaskbarCornerClasses) {
            if (wcscmp(name, candidate) == 0) {
                taskbar = true;
                break;
            }
        }
    }
    bool start = startOwned
        && (wcscmp(name, L"Windows.UI.Core.CoreWindow") == 0
            || wcscmp(name, L"Xaml_WindowedPopupClass") == 0);
    if (!taskbar && !start) {
        return false;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    wchar_t image[MAX_PATH]{};
    DWORD length = ARRAYSIZE(image);
    BOOL queried = QueryFullProcessImageNameW(process, 0, image, &length);
    CloseHandle(process);
    if (!queried) {
        return false;
    }
    const wchar_t* fileName = wcsrchr(image, L'\\');
    if (fileName) {
        ++fileName;
    } else {
        fileName = image;
    }
    return taskbar && _wcsicmp(fileName, L"explorer.exe") == 0
        || start && _wcsicmp(fileName, L"StartMenuExperienceHost.exe") == 0;
}

/// Restores a tracked window's previously recorded DWM corner preference.
HRESULT CornerController::RestoreWindow(HWND window, const WindowCornerState& state) {
    DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_DEFAULT;
    HRESULT result = DwmGetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE,
        &preference, sizeof(preference));
    if (SUCCEEDED(result) && preference == DWMWCP_DONOTROUND) {
        result = DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE,
            &state.originalPreference, sizeof(state.originalPreference));
    }
    return result;
}

/// Returns whether corner management is active.
bool CornerController::IsRunning() const {
    return running;
}

/// Returns the number of windows tracked by corner management.
size_t CornerController::GetWindowCount() const {
    return windows.size();
}

/// Returns the number of recorded corner-operation failures.
size_t CornerController::GetFailureCount() const {
    return failureCount;
}

/// Returns the most recently recorded corner-management error.
HRESULT CornerController::GetLastError() const {
    return lastError;
}

/// Applies corner management to an enumerated top-level window.
BOOL CALLBACK CornerController::EnumerateWindow(HWND window, LPARAM parameter) {
    CornerController* controller = reinterpret_cast<CornerController*>(parameter);
    controller->Apply(window);
    return TRUE;
}

/// Applies corner management to relevant native window events.
void CALLBACK CornerController::HandleEvent(HWINEVENTHOOK hook, DWORD event, HWND window, LONG objectId,
        LONG childId, DWORD threadId, DWORD time) {
    UNREFERENCED_PARAMETER(hook);
    UNREFERENCED_PARAMETER(threadId);
    UNREFERENCED_PARAMETER(time);
    if (!activeController || !activeController->running || !window
            || objectId != OBJID_WINDOW
            || childId != CHILDID_SELF) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        activeController->windows.erase(window);
    } else {
        activeController->Apply(window);
    }
}

/// Checks the tracked process and thread identity before reusing window state.
bool CornerController::MatchesWindow(HWND window, const WindowCornerState& state) {
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    return threadId != 0 && processId == state.processId && threadId == state.threadId;
}

/// Applies sharp corners to an eligible window and preserves its previous preference.
void CornerController::Apply(HWND window) {
    if (!running
            || !IsWindowVisible(window)
            || GetWindowLongPtrW(window, GWL_STYLE) & WS_CHILD
            || window == GetDesktopWindow()
            || window == GetShellWindow()
            || IsManagedShellWindow(window)) {
        return;
    }
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    if (!threadId) {
        return;
    }
    DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_DEFAULT;
    HRESULT result = DwmGetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE,
        &preference, sizeof(preference));
    if (FAILED(result)) {
        if (GetWindowThreadProcessId(window, nullptr) == threadId) {
            RecordWindowFailure(result);
        }
        return;
    }
    std::map<HWND, WindowCornerState>::iterator entry = windows.find(window);
    if (entry != windows.end() && !MatchesWindow(window, entry->second)) {
        windows.erase(entry);
        entry = windows.end();
    }
    if (preference == DWMWCP_DONOTROUND) {
        return;
    }
    bool added = entry == windows.end();
    if (added) {
        entry = windows.emplace(window, WindowCornerState{ processId, threadId, preference }).first;
    }
    DWM_WINDOW_CORNER_PREFERENCE squarePreference = DWMWCP_DONOTROUND;
    result = DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE,
        &squarePreference, sizeof(squarePreference));
    if (FAILED(result)) {
        if (added) {
            windows.erase(entry);
        }
        if (GetWindowThreadProcessId(window, nullptr) == threadId) {
            RecordWindowFailure(result);
        }
    } else {
        entry->second.originalPreference = preference;
    }
}

/// Records a corner-operation failure while ignoring windows already destroyed.
void CornerController::RecordWindowFailure(HRESULT result) {
    if (result != E_HANDLE && result != HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE)) {
        ++failureCount;
        lastError = result;
    }
}

/// Stops Windows Basic frame management and restores tracked frames.
BasicThemeController::~BasicThemeController() {
    Stop();
}

/// Installs Basic-frame event tracking and processes existing windows.
HRESULT BasicThemeController::Start(bool applyExisting) {
    if (running) {
        return S_FALSE;
    }
    if (activeController) {
        return HRESULT_FROM_WIN32(ERROR_BUSY);
    }
    failureCount = 0;
    lastError = S_OK;
    activeController = this;
    eventHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, HandleEvent,
        0, 0, WINEVENT_OUTOFCONTEXT);
    if (!eventHook) {
        activeController = nullptr;
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    running = true;
    if (applyExisting) {
        Refresh();
    }
    return S_OK;
}

/// Removes Basic-frame event tracking and restores tracked nonclient rendering state.
HRESULT BasicThemeController::Stop() {
    running = false;
    if (eventHook) {
        UnhookWinEvent(eventHook);
        eventHook = nullptr;
    }
    if (activeController == this) {
        activeController = nullptr;
    }
    failureCount = 0;
    lastError = S_OK;
    for (std::map<HWND, WindowThemeState>::iterator entry = windows.begin(); entry != windows.end();) {
        HWND window = entry->first;
        const WindowThemeState& state = entry->second;
        if (!MatchesWindow(window, state)) {
            entry = windows.erase(entry);
            continue;
        }
        HRESULT result = RestoreFrame(window);
        if (FAILED(result) && MatchesWindow(window, state)) {
            RecordWindowFailure(result);
            ++entry;
        } else {
            entry = windows.erase(entry);
        }
    }
    return lastError;
}

/// Reapplies the Basic-frame preference to enumerated windows.
void BasicThemeController::Refresh() {
    if (!running) {
        return;
    }
    failureCount = 0;
    lastError = S_OK;
    for (std::map<HWND, WindowThemeState>::iterator entry = windows.begin(); entry != windows.end();) {
        if (!MatchesWindow(entry->first, entry->second)) {
            entry = windows.erase(entry);
        } else if (!IsBasicWindowAllowed(entry->first, true)) {
            HRESULT result = RestoreFrame(entry->first);
            if (FAILED(result) && MatchesWindow(entry->first, entry->second)) {
                RecordWindowFailure(result);
                ++entry;
            } else {
                entry = windows.erase(entry);
            }
        } else {
            ++entry;
        }
    }
    if (!EnumWindows(EnumerateWindow, reinterpret_cast<LPARAM>(this))) {
        ++failureCount;
        lastError = HRESULT_FROM_WIN32(::GetLastError());
    }
}

/// Returns whether Basic-frame management is active.
bool BasicThemeController::IsRunning() const {
    return running;
}

/// Returns the number of windows tracked by Basic-frame management.
size_t BasicThemeController::GetWindowCount() const {
    return windows.size();
}

/// Returns the number of recorded Basic-frame operation failures.
size_t BasicThemeController::GetFailureCount() const {
    return failureCount;
}

/// Returns the latest Basic-frame management error.
HRESULT BasicThemeController::GetLastError() const {
    return lastError;
}

/// Applies Basic-frame management to an enumerated window.
BOOL CALLBACK BasicThemeController::EnumerateWindow(HWND window, LPARAM parameter) {
    BasicThemeController* controller = reinterpret_cast<BasicThemeController*>(parameter);
    controller->Apply(window);
    return TRUE;
}

/// Applies Basic-frame management to relevant native window events.
void CALLBACK BasicThemeController::HandleEvent(HWINEVENTHOOK hook, DWORD event, HWND window, LONG objectId,
        LONG childId, DWORD threadId, DWORD time) {
    UNREFERENCED_PARAMETER(hook);
    UNREFERENCED_PARAMETER(threadId);
    UNREFERENCED_PARAMETER(time);
    if (!activeController
            || !activeController->running
            || !window
            || objectId != OBJID_WINDOW
            || childId != CHILDID_SELF) {
        return;
    }
    if (event == EVENT_OBJECT_DESTROY) {
        activeController->windows.erase(window);
    } else {
        activeController->Apply(window);
    }
}

/// Checks the tracked process and thread identity before restoring a Basic frame.
bool BasicThemeController::MatchesWindow(HWND window, const WindowThemeState& state) {
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    return threadId != 0 && processId == state.processId && threadId == state.threadId;
}

/// Restores a tracked window's previous DWM nonclient rendering preference.
HRESULT BasicThemeController::RestoreFrame(HWND window) {
    BOOL rendering = FALSE;
    HRESULT result = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED, &rendering, sizeof(rendering));
    if (SUCCEEDED(result) && !rendering) {
        DWMNCRENDERINGPOLICY policy = DWMNCRP_ENABLED;
        result = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    }
    return result;
}

/// Applies the Basic frame only to eligible windows and preserves the previous state.
void BasicThemeController::Apply(HWND window) {
    if (!running || !IsWindowVisible(window)) {
        return;
    }
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    if (!threadId) {
        return;
    }
    WindowThemeState state{ processId, threadId };
    std::map<HWND, WindowThemeState>::iterator entry = windows.find(window);
    if (entry != windows.end() && !MatchesWindow(window, entry->second)) {
        windows.erase(entry);
        entry = windows.end();
    }
    if (!IsBasicWindowAllowed(window, entry != windows.end())) {
        if (entry != windows.end()) {
            HRESULT result = RestoreFrame(window);
            if (FAILED(result)) {
                RecordWindowFailure(result);
            } else {
                windows.erase(entry);
            }
        }
        return;
    }
    BOOL rendering = FALSE;
    HRESULT result = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED, &rendering, sizeof(rendering));
    if (FAILED(result)) {
        if (MatchesWindow(window, state)) {
            RecordWindowFailure(result);
        }
        return;
    }
    if (!rendering) {
        return;
    }
    bool added = entry == windows.end();
    if (added) {
        entry = windows.emplace(window, state).first;
    }
    DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
    result = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
    if (FAILED(result)) {
        if (added) {
            windows.erase(entry);
        }
        if (MatchesWindow(window, state)) {
            RecordWindowFailure(result);
        }
    }
}

/// Records a Basic-frame failure while ignoring windows already destroyed.
void BasicThemeController::RecordWindowFailure(HRESULT result) {
    if (result != E_HANDLE && result != HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE)) {
        ++failureCount;
        lastError = result;
    }
}

/// Stops hook hosts and releases the visual-style controller's resources.
VisualStylesController::~VisualStylesController() {
    Release();
    for (size_t index = 0; index < hosts.size(); ++index) {
        ReleaseHostStartup(index);
        if (hosts[index]) {
            CloseHandle(hosts[index]);
        }
    }
}

/// Prepares the controller-owned hook hosts needed by the active features.
HRESULT VisualStylesController::EnsureHosts(HWND owner) {
    if (!IsWindow(owner)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE);
    }
    if (!runtimeDirectory.empty() && owner != controllerWindow) {
        return E_INVALIDARG;
    }
    controllerWindow = owner;
    refreshMessage = RegisterWindowMessageW(VisualStylesRefreshMessage);
    lastError = S_OK;
    if (!runtimeDirectory.empty() && !GetPropW(owner, VisualStylesHostProperty)) {
        StopHosts();
        if (FAILED(lastError)) {
            return lastError;
        }
    }
    if (!SetPropW(owner, VisualStylesHostProperty, reinterpret_cast<HANDLE>(1))) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    if (runtimeDirectory.empty()) {
        lastError = PreparePayloadDirectory(runtimeDirectory);
        if (SUCCEEDED(lastError)) {
#ifdef _WIN64
            lastError = StartHost(0, IDR_VISUAL_STYLES_HOOK64, L"PiloxVisualStyles64", false);
#else
            lastError = StartHost(0, IDR_VISUAL_STYLES_HOOK32, L"PiloxVisualStyles32", false);
            BOOL wow64 = FALSE;
            if (SUCCEEDED(lastError) && !IsWow64Process(GetCurrentProcess(), &wow64)) {
                lastError = HRESULT_FROM_WIN32(::GetLastError());
            }
            if (SUCCEEDED(lastError) && wow64) {
                lastError = StartHost(1, IDR_VISUAL_STYLES_HOOK64, L"PiloxVisualStyles64", true);
            }
#endif
        }
        if (FAILED(lastError)) {
            HRESULT result = lastError;
            Release();
            lastError = result;
            return result;
        }
    }
    return RefreshHosts();
}

/// Applies or restores the caption-font and caption-palette state for the selected mode.
HRESULT VisualStylesController::SetCaptionStyle(bool enabled, bool classicPalette) {
    bool classic = headerStyle == WindowHeaderStyle::WindowsClassic || enabled && classicPalette;
    HRESULT result;
    if (enabled) {
        result = captionFonts.Start(classic);
    } else {
        result = captionFonts.Stop();
    }
    if (FAILED(result)) {
        return result;
    }
    if (enabled) {
        result = captionColors.Start(classic);
        if (FAILED(result)) {
            captionColors.Stop();
            captionFonts.Stop();
        }
        return result;
    }
    return captionColors.Stop();
}

/// Starts the experimental visual-style mode and optionally processes existing windows.
HRESULT VisualStylesController::Start(HWND owner, ClassicMode mode, bool applyExisting) {
    if (headerStyle != WindowHeaderStyle::System) {
        HRESULT result = SetHeaderStyle(owner, WindowHeaderStyle::System, applyExisting);
        if (FAILED(result)) {
            return result;
        }
    }
    if (running) {
        if (owner != controllerWindow) {
            return E_INVALIDARG;
        }
        if (mode == activeMode) {
            return S_FALSE;
        }
        lastError = SetCaptionStyle(mode != ClassicMode::Standard, mode == ClassicMode::Windows2000Controls);
        if (SUCCEEDED(lastError)) {
            if (mode == ClassicMode::Windows2000Controls) {
                if (!SetPropW(owner, VisualStylesControlColorsProperty, reinterpret_cast<HANDLE>(1))) {
                    lastError = HRESULT_FROM_WIN32(::GetLastError());
                    SetCaptionStyle(activeMode != ClassicMode::Standard,
                        activeMode == ClassicMode::Windows2000Controls);
                    return lastError;
                }
            } else {
                RemovePropW(owner, VisualStylesControlColorsProperty);
            }
            lastError = S_OK;
            activeMode = mode;
            EnumWindows(NotifyWindowTree, reinterpret_cast<LPARAM>(this));
            refreshExcludedFrames = true;
            Refresh();
        }
        return lastError;
    }
    lastError = EnsureHosts(owner);
    if (FAILED(lastError)) {
        return lastError;
    }
    lastError = frameMetrics.Start();
    if (FAILED(lastError)) {
        return lastError;
    }
    lastError = frameColors.Start();
    if (FAILED(lastError)) {
        if (headerStyle == WindowHeaderStyle::System) {
            frameMetrics.Stop();
        }
        return lastError;
    }
    lastError = SetCaptionStyle(mode != ClassicMode::Standard, mode == ClassicMode::Windows2000Controls);
    if (FAILED(lastError)) {
        if (headerStyle == WindowHeaderStyle::System) {
            frameColors.Stop();
        }
        if (headerStyle == WindowHeaderStyle::System) {
            frameMetrics.Stop();
        }
        return lastError;
    }
    lastError = S_OK;
    if (!SetPropW(owner, VisualStylesEnabledProperty, reinterpret_cast<HANDLE>(1))) {
        lastError = HRESULT_FROM_WIN32(::GetLastError());
        SetCaptionStyle(false);
        if (headerStyle == WindowHeaderStyle::System) {
            frameColors.Stop();
        }
        if (headerStyle == WindowHeaderStyle::System) {
            frameMetrics.Stop();
        }
        return lastError;
    }
    if (mode == ClassicMode::Windows2000Controls
            && !SetPropW(owner, VisualStylesControlColorsProperty, reinterpret_cast<HANDLE>(1))) {
        lastError = HRESULT_FROM_WIN32(::GetLastError());
        RemovePropW(owner, VisualStylesEnabledProperty);
        SetCaptionStyle(false);
        if (headerStyle == WindowHeaderStyle::System) {
            frameColors.Stop();
        }
        if (headerStyle == WindowHeaderStyle::System) {
            frameMetrics.Stop();
        }
        return lastError;
    }
    refreshMessage = RegisterWindowMessageW(VisualStylesRefreshMessage);
    activeMode = mode;
    running = true;
    refreshExcludedFrames = true;
    if (applyExisting) {
        EnumWindows(NotifyWindowTree, reinterpret_cast<LPARAM>(this));
        Refresh();
    }
    return lastError;
}

/// Stops the experimental visual-style mode and restores its recorded appearance state.
HRESULT VisualStylesController::Stop() {
    bool wasRunning = running;
    running = false;
    refreshExcludedFrames = false;
    if (controllerWindow) {
        RemovePropW(controllerWindow, VisualStylesControlColorsProperty);
        RemovePropW(controllerWindow, VisualStylesEnabledProperty);
        lastError = S_OK;
    }
    if (!dotFilesHidden
            && !explorerMenusEnabled
            && !edgeHooksEnabled
            && headerStyle == WindowHeaderStyle::System) {
        StopHosts();
        windowCount = 0;
        headerWindowCount = 0;
    } else if (controllerWindow) {
        EnumWindows(NotifyWindowTree, reinterpret_cast<LPARAM>(this));
        Refresh();
    }
    HRESULT result = SetCaptionStyle(false);
    if (FAILED(result)) {
        lastError = result;
    }
    if (headerStyle == WindowHeaderStyle::System) {
        result = frameColors.Stop();
        if (FAILED(result) && SUCCEEDED(lastError)) {
            lastError = result;
        }
        result = frameMetrics.Stop();
        if (FAILED(result) && SUCCEEDED(lastError)) {
            lastError = result;
        }
    }
    if (wasRunning) {
        refreshExcludedFrames = true;
        Refresh();
    }
    return lastError;
}

/// Removes controller properties and stops the shared appearance and browser hook hosts.
void VisualStylesController::StopHosts() {
    if (controllerWindow) {
        RemovePropW(controllerWindow, VisualStylesHostProperty);
    }
    bool stopped = true;
    for (size_t index = 0; index < hosts.size(); ++index) {
        HANDLE& host = hosts[index];
        if (!host) {
            ReleaseHostStartup(index);
            continue;
        }
        DWORD waitResult = WaitForModuleProcess(host, 5000);
        if (waitResult != WAIT_OBJECT_0) {
            BOOL terminated = TerminateProcessWithoutDialog(host, ERROR_CANCELLED);
            DWORD error = terminated ? ERROR_SUCCESS : ::GetLastError();
            waitResult = WaitForModuleProcess(host, terminated ? 5000 : 0);
            if (waitResult != WAIT_OBJECT_0 && SUCCEEDED(lastError)) {
                if (terminated) {
                    if (waitResult == WAIT_TIMEOUT) {
                        error = ERROR_TIMEOUT;
                    } else {
                        error = ::GetLastError();
                    }
                }
                lastError = HRESULT_FROM_WIN32(error);
            }
        }
        if (waitResult != WAIT_OBJECT_0) {
            stopped = false;
            continue;
        }
        DWORD processId = GetProcessId(host);
        HWND owner = controllerWindow;
        if (owner && processId) {
            constexpr unsigned bits[]{ 32, 64 };
            for (unsigned architecture : bits) {
                wchar_t name[64] = {};
                swprintf_s(name, VisualStylesHostProcessFormat, architecture);
                HANDLE published = GetPropW(owner, name);
                if (reinterpret_cast<ULONG_PTR>(published) == processId) {
                    RemovePropW(owner, name);
                }
            }
        }
        ReleaseHostStartup(index);
        CloseHandle(host);
        host = nullptr;
    }
    if (stopped) {
        hostStatus = S_OK;
    }
    if (stopped && !runtimeDirectory.empty()) {
        PostMessageW(HWND_BROADCAST, WM_NULL, 0, 0);
        runtimeDirectory.clear();
    }
}

/// Restores system headers and stops appearance, Explorer, dot-file and browser hook features.
HRESULT VisualStylesController::StopAll() {
    headerStyle = WindowHeaderStyle::System;
    explorerMenusEnabled = false;
    dotFilesHidden = false;
    edgeHooksEnabled = false;
    if (controllerWindow) {
        RemovePropW(controllerWindow, WindowHeaderStyleProperty);
        RemovePropW(controllerWindow, ExplorerMenusEnabledProperty);
        RemovePropW(controllerWindow, DotFilesEnabledProperty);
        RemovePropW(controllerWindow, EdgeHookOptionsProperty);
    }
    return Stop();
}

/// Switches caption-only appearance independently of the experimental client-style mode.
HRESULT VisualStylesController::SetHeaderStyle(HWND owner, WindowHeaderStyle style, bool applyExisting) {
    if (style != WindowHeaderStyle::System && running) {
        HRESULT result = Stop();
        if (FAILED(result)) {
            return result;
        }
    }
    if (headerStyle == style) {
        return S_FALSE;
    }
    if (style != WindowHeaderStyle::System) {
        HRESULT result = EnsureHosts(owner);
        if (FAILED(result)) {
            return result;
        }
    }
    WindowHeaderStyle previous = headerStyle;
    headerStyle = style;
    HRESULT result = SetCaptionStyle(running && activeMode != ClassicMode::Standard,
        activeMode == ClassicMode::Windows2000Controls);
    if (SUCCEEDED(result) && !running) {
        result = frameColors.Stop();
        HRESULT metricsResult = frameMetrics.Stop();
        if (SUCCEEDED(result)) {
            result = metricsResult;
        }
    }
    if (SUCCEEDED(result) && style != WindowHeaderStyle::System) {
        if (!SetPropW(owner, WindowHeaderStyleProperty,
                reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(style)))) {
            result = HRESULT_FROM_WIN32(::GetLastError());
        }
    } else if (SUCCEEDED(result) && controllerWindow) {
        RemovePropW(controllerWindow, WindowHeaderStyleProperty);
    }
    if (FAILED(result)) {
        headerStyle = previous;
        HRESULT restored = SetCaptionStyle(running && activeMode != ClassicMode::Standard,
            activeMode == ClassicMode::Windows2000Controls);
        if (previous == WindowHeaderStyle::System && !running) {
            HRESULT colorsResult = frameColors.Stop();
            HRESULT metricsResult = frameMetrics.Stop();
            if (FAILED(colorsResult) || FAILED(metricsResult)) {
                OutputDebugStringW(L"Pilox: Could not restore the previous nonclient frame settings.\r\n");
            }
        }
        if (FAILED(restored)) {
            OutputDebugStringW(L"Pilox: Could not restore the previous caption appearance.\r\n");
        }
        if (previous == WindowHeaderStyle::System
                && !running
                && !dotFilesHidden
                && !explorerMenusEnabled
                && !edgeHooksEnabled) {
            StopHosts();
        }
        return result;
    }
    if (controllerWindow) {
        RemovePropW(controllerWindow, WindowHeaderErrorProperty);
        if (applyExisting) {
            EnumWindows(NotifyWindowTree, reinterpret_cast<LPARAM>(this));
            Refresh();
        }
    }
    if (headerStyle == WindowHeaderStyle::System
            && !running && !dotFilesHidden
            && !explorerMenusEnabled
            && !edgeHooksEnabled) {
        StopHosts();
    }
    return GetHeaderError();
}

/// Returns the selected caption-only appearance mode.
WindowHeaderStyle VisualStylesController::GetHeaderStyle() const {
    return headerStyle;
}

/// Returns the header error published by the hook through the controller window.
HRESULT VisualStylesController::GetHeaderError() const {
    if (headerStyle != WindowHeaderStyle::System && hostStatus != S_OK) {
        return hostStatus;
    }
    if (!controllerWindow) {
        return S_OK;
    }
    HANDLE error = GetPropW(controllerWindow, WindowHeaderErrorProperty);
    return static_cast<HRESULT>(reinterpret_cast<ULONG_PTR>(error));
}

/// Returns the recorded number of windows handled by the header feature.
size_t VisualStylesController::GetHeaderWindowCount() const {
    return headerWindowCount;
}

/// Updates dot-file filtering and ensures its hook hosts and windows are refreshed.
HRESULT VisualStylesController::SetDotFilesHidden(HWND owner, bool enabled, bool applyExisting) {
    if (dotFilesHidden == enabled) {
        return S_FALSE;
    }
    if (enabled) {
        HRESULT result = EnsureHosts(owner);
        if (FAILED(result)) {
            return result;
        }
        RemovePropW(owner, DotFilesErrorProperty);
        if (!SetPropW(owner, DotFilesEnabledProperty, reinterpret_cast<HANDLE>(1))) {
            result = HRESULT_FROM_WIN32(::GetLastError());
            if (!running
                    && !explorerMenusEnabled
                    && !edgeHooksEnabled
                    && headerStyle == WindowHeaderStyle::System) {
                StopHosts();
            }
            return result;
        }
    } else if (controllerWindow) {
        RemovePropW(controllerWindow, DotFilesEnabledProperty);
    }
    dotFilesHidden = enabled;
    if (!dotFilesHidden
            && !running
            && !explorerMenusEnabled
            && !edgeHooksEnabled
            && headerStyle == WindowHeaderStyle::System) {
        StopHosts();
    } else if (applyExisting && controllerWindow) {
        EnumWindows(NotifyDotFilesWindow, reinterpret_cast<LPARAM>(this));
    }
    if (enabled) {
        return GetDotFilesError();
    }
    return S_OK;
}

/// Publishes browser behavior to the existing native hook hosts and refreshes running windows.
HRESULT VisualStylesController::SetEdgeOptions(HWND owner, bool blankPage, bool keepWindowOpen,
        bool squareContent) {
    ULONG_PTR options = 0;
    if (blankPage) {
        options |= EdgeBlankPageFlag;
    }
    if (keepWindowOpen) {
        options |= EdgeKeepWindowFlag;
    }
    if (squareContent) {
        options |= EdgeSquareContentFlag;
    }
    if (options) {
        HRESULT result = EnsureHosts(owner);
        if (FAILED(result)) {
            return result;
        }
        if (!SetPropW(owner, EdgeHookOptionsProperty, reinterpret_cast<HANDLE>(options))) {
            return HRESULT_FROM_WIN32(::GetLastError());
        }
    } else if (controllerWindow) {
        RemovePropW(controllerWindow, EdgeHookOptionsProperty);
    }
    edgeHooksEnabled = options != 0;
    if (controllerWindow) {
        RemovePropW(controllerWindow, EdgeHookErrorProperty);
        EnumWindows(RefreshWindow, reinterpret_cast<LPARAM>(this));
    }
    if (!edgeHooksEnabled
            && !running
            && !dotFilesHidden
            && !explorerMenusEnabled
            && headerStyle == WindowHeaderStyle::System) {
        StopHosts();
    }
    return GetEdgeError();
}

/// Returns browser hook failures reported by the running browser process.
HRESULT VisualStylesController::GetEdgeError() const {
    if (edgeHooksEnabled && hostStatus != S_OK) {
        return hostStatus;
    }
    HANDLE error = GetPropW(controllerWindow, EdgeHookErrorProperty);
    return static_cast<HRESULT>(reinterpret_cast<ULONG_PTR>(error));
}

/// Updates Explorer-menu integration and refreshes the relevant windows.
HRESULT VisualStylesController::SetExplorerMenus(HWND owner, bool enabled, bool applyExisting) {
    if (explorerMenusEnabled == enabled) {
        return S_FALSE;
    }
    if (enabled) {
        HRESULT result = EnsureHosts(owner);
        if (FAILED(result)) {
            return result;
        }
        RemovePropW(owner, ExplorerMenusErrorProperty);
        if (!SetPropW(owner, ExplorerMenusEnabledProperty, reinterpret_cast<HANDLE>(1))) {
            result = HRESULT_FROM_WIN32(::GetLastError());
            if (!running
                    && !dotFilesHidden
                    && !edgeHooksEnabled
                    && headerStyle == WindowHeaderStyle::System) {
                StopHosts();
            }
            return result;
        }
    } else if (controllerWindow) {
        RemovePropW(controllerWindow, ExplorerMenusEnabledProperty);
        RemovePropW(controllerWindow, ExplorerMenusErrorProperty);
    }
    explorerMenusEnabled = enabled;
    if (!explorerMenusEnabled
            && !running
            && !dotFilesHidden
            && !edgeHooksEnabled
            && headerStyle == WindowHeaderStyle::System) {
        StopHosts();
    } else if (applyExisting && controllerWindow) {
        EnumWindows(NotifyExplorerMenusWindow, reinterpret_cast<LPARAM>(this));
    }
    if (enabled) {
        return GetExplorerMenusError();
    }
    return S_OK;
}

/// Returns the Explorer-menu error published through the controller window.
HRESULT VisualStylesController::GetExplorerMenusError() const {
    if (explorerMenusEnabled && hostStatus != S_OK) {
        return hostStatus;
    }
    if (!controllerWindow) {
        return S_OK;
    }
    HANDLE error = GetPropW(controllerWindow, ExplorerMenusErrorProperty);
    return static_cast<HRESULT>(reinterpret_cast<ULONG_PTR>(error));
}

/// Refreshes Explorer folder windows after the menu preference changes.
BOOL CALLBACK VisualStylesController::NotifyExplorerMenusWindow(HWND window, LPARAM parameter) {
    if (IsExplorerFolderWindow(window)) {
        return RefreshWindow(window, parameter);
    }
    return TRUE;
}

/// Returns whether dot-file filtering is requested.
bool VisualStylesController::AreDotFilesHidden() const {
    return dotFilesHidden;
}

/// Returns the dot-file hook error published through the controller window.
HRESULT VisualStylesController::GetDotFilesError() const {
    if (dotFilesHidden && hostStatus != S_OK) {
        return hostStatus;
    }
    if (!controllerWindow) {
        return S_OK;
    }
    HANDLE error = GetPropW(controllerWindow, DotFilesErrorProperty);
    return static_cast<HRESULT>(reinterpret_cast<ULONG_PTR>(error));
}

/// Notifies an enumerated window that dot-file filtering changed.
BOOL CALLBACK VisualStylesController::NotifyDotFilesWindow(HWND window, LPARAM parameter) {
    return RefreshWindow(window, parameter);
}

/// Releases the readiness event and image pin once host startup has completed or stopped.
void VisualStylesController::ReleaseHostStartup(size_t index) {
    if (hostReady[index]) {
        CloseHandle(hostReady[index]);
        hostReady[index] = nullptr;
    }
    if (hostImages[index]) {
        CloseHandle(hostImages[index]);
        hostImages[index] = nullptr;
    }
}

/// Polls pending host startup without treating a slow live process as a failed hook.
HRESULT VisualStylesController::RefreshHosts() {
    HRESULT result = S_OK;
    bool completed = false;
    for (size_t index = 0; index < hosts.size(); ++index) {
        if (!hosts[index]) {
            continue;
        }
        HANDLE handles[]{ hosts[index], hostReady[index] };
        DWORD count = hostReady[index] ? 2 : 1;
        DWORD waited = WaitForMultipleObjects(count, handles, FALSE, 0);
        if (waited == WAIT_TIMEOUT) {
            if (hostReady[index]) {
                result = S_FALSE;
            }
            continue;
        }
        HRESULT status = S_OK;
        if (waited == WAIT_FAILED) {
            status = HRESULT_FROM_WIN32(::GetLastError());
        } else {
            DWORD error = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(GetPropW(controllerWindow,
                VisualStylesErrorProperty)));
            if (!error && waited == WAIT_OBJECT_0) {
                DWORD exitCode = 0;
                if (!GetExitCodeProcess(hosts[index], &exitCode)) {
                    error = ::GetLastError();
                } else if (exitCode) {
                    error = exitCode;
                } else {
                    error = ERROR_DLL_INIT_FAILED;
                }
            }
            status = HRESULT_FROM_WIN32(error);
        }
        ReleaseHostStartup(index);
        if (FAILED(status)) {
            hostStatus = status;
            return status;
        }
        completed = true;
    }
    hostStatus = result;
    if (completed && result == S_OK) {
        EnumWindows(NotifyWindowTree, reinterpret_cast<LPARAM>(this));
        Refresh();
    }
    return result;
}

/// Refreshes the active hook features while preventing recursive refresh dispatch.
void VisualStylesController::Refresh() {
    if (!controllerWindow || !refreshMessage || refreshing) {
        return;
    }
    refreshing = true;
    windowCount = 0;
    headerWindowCount = 0;
    if (!EnumWindows(RefreshWindowTree, reinterpret_cast<LPARAM>(this))) {
        lastError = HRESULT_FROM_WIN32(::GetLastError());
    }
    if (refreshExcludedFrames) {
        refreshExcludedFrames = false;
        EnumWindows(RefreshExcludedFrame, 0);
    }
    refreshing = false;
}

/// Returns whether the experimental visual-style mode is active.
bool VisualStylesController::IsRunning() const {
    return running;
}

/// Returns whether the active experimental mode uses the legacy caption font.
bool VisualStylesController::UsesWindows2000Caption() const {
    return running && activeMode != ClassicMode::Standard;
}

/// Returns whether the active experimental mode also adjusts client controls.
bool VisualStylesController::UsesWindows2000Controls() const {
    return running && activeMode == ClassicMode::Windows2000Controls;
}

/// Returns the recorded number of windows handled by the visual-style feature.
size_t VisualStylesController::GetWindowCount() const {
    return windowCount;
}

/// Returns the latest controller-level visual-style error.
HRESULT VisualStylesController::GetLastError() const {
    if (SUCCEEDED(lastError) && running && hostStatus != S_OK) {
        return hostStatus;
    }
    return lastError;
}

/// Sends the registered refresh message to an enumerated window with a bounded wait.
BOOL CALLBACK VisualStylesController::RefreshWindow(HWND window, LPARAM parameter) {
    VisualStylesController* controller = reinterpret_cast<VisualStylesController*>(parameter);
    DWORD_PTR result = 0;
    SendMessageTimeoutW(window, controller->refreshMessage,
        reinterpret_cast<WPARAM>(controller->controllerWindow), 0, SMTO_ABORTIFHUNG, 200, &result);
    return TRUE;
}

/// Requests native frame recalculation for excluded visible Explorer folder windows.
BOOL CALLBACK VisualStylesController::RefreshExcludedFrame(HWND window, LPARAM parameter) {
    UNREFERENCED_PARAMETER(parameter);
    if (IsWindowVisible(window) && IsExplorerFolderWindow(window)) {
        SetWindowPos(window, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN);
    }
    return TRUE;
}

/// Refreshes an eligible top-level window and its child hierarchy.
BOOL CALLBACK VisualStylesController::RefreshWindowTree(HWND window, LPARAM parameter) {
    if (!IsWindowVisible(window) || window == GetDesktopWindow() || window == GetShellWindow()) {
        return TRUE;
    }
    VisualStylesController* controller = reinterpret_cast<VisualStylesController*>(parameter);
    if (!IsClassicWindowAllowed(window, controller->controllerWindow)) {
        return TRUE;
    }
    if (GetPropW(window, WindowHeaderAppliedProperty) == controller->controllerWindow) {
        ++controller->headerWindowCount;
    }
    if (GetPropW(window, VisualStylesAppliedProperty) == controller->controllerWindow) {
        ++controller->windowCount;
    }
    return TRUE;
}

/// Applies the controller's feature state to an enumerated window hierarchy.
BOOL CALLBACK VisualStylesController::NotifyWindowTree(HWND window, LPARAM parameter) {
    VisualStylesController* controller = reinterpret_cast<VisualStylesController*>(parameter);
    controller->Apply(window);
    return TRUE;
}

/// Publishes the active hook state to an eligible window.
void VisualStylesController::Apply(HWND window) {
    if (!IsWindowVisible(window) || window == GetDesktopWindow() || window == GetShellWindow()) {
        return;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (dotFilesHidden
            || IsClassicWindowAllowed(window, controllerWindow)
            || HasWindowAppearance(window, controllerWindow)) {
        LPARAM parameter = reinterpret_cast<LPARAM>(this);
        bool controls = running || GetPropW(window, VisualStylesAppliedProperty) == controllerWindow;
        RefreshWindow(window, parameter);
        if (controls) {
            EnumChildWindows(window, RefreshWindow, parameter);
        }
    }
}

/// Starts the architecture-specific host with the current embedded hook image.
HRESULT VisualStylesController::StartHost(size_t index, int resourceId, const wchar_t* name,
        bool nativeHost) {
    std::wstring path;
    HANDLE imageFile = INVALID_HANDLE_VALUE;
    HRESULT result = ExtractVisualStylesHook(resourceId, runtimeDirectory, name, path, imageFile);
    if (SUCCEEDED(result)) {
        result = LaunchHost(index, path, nativeHost);
        if (result == S_FALSE) {
            hostImages[index] = imageFile;
        } else {
            CloseHandle(imageFile);
        }
    }
    return result;
}

/// Starts a hook host and retains slow initialization for nonblocking readiness checks.
HRESULT VisualStylesController::LaunchHost(size_t index, const std::wstring& path, bool nativeHost) {
    wchar_t windowsDirectory[MAX_PATH]{};
    wchar_t desktopName[256]{};
    DWORD bytes = 0;
    if (!GetWindowsDirectoryW(windowsDirectory, ARRAYSIZE(windowsDirectory))
        || !GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME, desktopName,
            sizeof(desktopName), &bytes)) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    std::wstring executable = windowsDirectory;
    if (nativeHost) {
        executable += L"\\Sysnative\\rundll32.exe";
    } else {
        executable += L"\\System32\\rundll32.exe";
    }
    std::wstring eventName = L"Local\\Pilox.VisualStyles." + std::to_wstring(GetCurrentProcessId())
        + L"." + std::to_wstring(index);
    HANDLE readyEvent = CreateEventW(nullptr, FALSE, FALSE, eventName.c_str());
    if (!readyEvent) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    RemovePropW(controllerWindow, VisualStylesErrorProperty);
    RemovePropW(controllerWindow, VisualStylesErrorStageProperty);
    std::wstring commandLine = L"\"" + executable + L"\" \"" + path
        + L"\",RunVisualStylesHook " + std::to_wstring(reinterpret_cast<ULONG_PTR>(controllerWindow))
        + L" " + eventName;
    STARTUPINFOW startup{ sizeof(startup) };
    startup.lpDesktop = desktopName;
    startup.dwFlags = STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION process{};
    BOOL created = CreateProcessW(executable.c_str(), commandLine.data(), nullptr, nullptr, FALSE,
        CREATE_NO_WINDOW, nullptr, runtimeDirectory.c_str(), &startup, &process);
    HRESULT result = S_OK;
    if (created) {
        hosts[index] = process.hProcess;
        CloseHandle(process.hThread);
        HANDLE handles[]{ readyEvent, process.hProcess };
        DWORD waitResult = WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, 5000);
        if (waitResult != WAIT_OBJECT_0) {
            if (waitResult == WAIT_FAILED) {
                result = HRESULT_FROM_WIN32(::GetLastError());
            } else if (waitResult == WAIT_TIMEOUT) {
                hostReady[index] = readyEvent;
                OutputDebugStringW(L"Pilox hook host is still starting; awaiting readiness.\n");
                return S_FALSE;
            } else {
                result = HRESULT_FROM_WIN32(ERROR_DLL_INIT_FAILED);
            }
        } else {
            DWORD error = static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(RemovePropW(controllerWindow,
                VisualStylesErrorProperty)));
            result = HRESULT_FROM_WIN32(error);
        }
    } else {
        result = HRESULT_FROM_WIN32(::GetLastError());
    }
    CloseHandle(readyEvent);
    return result;
}

/// Stops all owned features and releases the controller window association.
void VisualStylesController::Release() {
    StopAll();
    if (runtimeDirectory.empty()) {
        controllerWindow = nullptr;
    }
}

/// Restores the caption-color state owned by this object.
ClassicCaptionColors::~ClassicCaptionColors() {
    Stop();
}

/// Records the previous caption colors and applies the selected legacy caption palette.
HRESULT ClassicCaptionColors::Start(bool classic) {
    if (running) {
        if (applied && windowsClassic == classic) {
            return S_FALSE;
        }
        HRESULT result = Stop();
        if (FAILED(result)) {
            return result;
        }
    }
    BOOL gradient = FALSE;
    if (!SystemParametersInfoW(SPI_GETGRADIENTCAPTIONS, 0, &gradient, 0)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    windowsClassic = classic;
    const COLORREF* palette = classic ? ClassicCaptionColorsValues : StandardCaptionColors;
    constexpr BOOL requestedGradient = TRUE;
    bool different = false;
    for (size_t index = 0; index < previousColors.size(); ++index) {
        previousColors[index] = GetSysColor(CaptionColorIndices[index]);
        different = different || previousColors[index] != palette[index];
    }
    if (gradient != requestedGradient
        && !SystemParametersInfoW(SPI_SETGRADIENTCAPTIONS, 0,
            reinterpret_cast<PVOID>(static_cast<INT_PTR>(requestedGradient)), SPIF_SENDCHANGE)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    previousGradient = gradient;
    appliedGradient = requestedGradient;
    gradientChanged = gradient != requestedGradient;
    running = true;
    if (different && !SetSysColors(ARRAYSIZE(CaptionColorIndices), CaptionColorIndices, palette)) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        Stop();
        return result;
    }
    applied = true;
    return S_OK;
}

/// Restores the caption colors and gradient setting recorded before activation.
HRESULT ClassicCaptionColors::Stop() {
    if (!running) {
        return S_FALSE;
    }
    const COLORREF* palette = windowsClassic ? ClassicCaptionColorsValues : StandardCaptionColors;
    int count = 0;
    int indices[6]{};
    COLORREF colors[6]{};
    for (size_t index = 0; index < previousColors.size(); ++index) {
        if (GetSysColor(CaptionColorIndices[index]) == palette[index]
                && previousColors[index] != palette[index]) {
            indices[count] = CaptionColorIndices[index];
            colors[count] = previousColors[index];
            ++count;
        }
    }
    if (count && !SetSysColors(count, indices, colors)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (gradientChanged) {
        BOOL gradient = FALSE;
        if (!SystemParametersInfoW(SPI_GETGRADIENTCAPTIONS, 0, &gradient, 0)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        if (gradient == appliedGradient
            && !SystemParametersInfoW(SPI_SETGRADIENTCAPTIONS, 0,
                reinterpret_cast<PVOID>(static_cast<INT_PTR>(previousGradient)), SPIF_SENDCHANGE)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    running = false;
    applied = false;
    gradientChanged = false;
    return S_OK;
}

/// Restores the caption-font state owned by this object.
ClassicCaptionFonts::~ClassicCaptionFonts() {
    Stop();
}

/// Records the previous caption fonts and applies the selected legacy caption families.
HRESULT ClassicCaptionFonts::Start(bool classic) {
    if (running) {
        if (windowsClassic == classic) {
            return S_FALSE;
        }
        HRESULT result = Stop();
        if (FAILED(result)) {
            return result;
        }
    }
    NONCLIENTMETRICSW metrics{};
    HRESULT result = ReadSystemWindowMetrics(metrics);
    if (FAILED(result)) {
        return result;
    }
    bool different = false;
    for (size_t index = 0; index < previousFonts.size(); ++index) {
        LOGFONTW& font = metrics.*CaptionFontMembers[index];
        previousFonts[index] = font;
        font.lfWeight = FW_BOLD;
        ZeroMemory(font.lfFaceName, sizeof(font.lfFaceName));
        wcscpy_s(font.lfFaceName, classic ? L"Microsoft Sans Serif" : L"Tahoma");
        appliedFonts[index] = font;
        different = different || memcmp(&font, &previousFonts[index], sizeof(font)) != 0;
    }
    if (different) {
        if (!SystemParametersInfoW(SPI_SETNONCLIENTMETRICS, sizeof(metrics), &metrics, SPIF_SENDCHANGE)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    changed = different;
    windowsClassic = classic;
    running = true;
    return S_OK;
}

/// Restores the caption fonts recorded before activation.
HRESULT ClassicCaptionFonts::Stop() {
    if (!running) {
        return S_FALSE;
    }
    if (changed) {
        NONCLIENTMETRICSW metrics{};
        HRESULT result = ReadSystemWindowMetrics(metrics);
        if (FAILED(result)) {
            return result;
        }
        bool restore = false;
        for (size_t index = 0; index < previousFonts.size(); ++index) {
            LOGFONTW& font = metrics.*CaptionFontMembers[index];
            if (memcmp(&font, &appliedFonts[index], sizeof(font)) == 0) {
                if (memcmp(&font, &previousFonts[index], sizeof(font)) != 0) {
                    font = previousFonts[index];
                    restore = true;
                }
            }
        }
        if (restore) {
            if (!SystemParametersInfoW(SPI_SETNONCLIENTMETRICS, sizeof(metrics), &metrics, SPIF_SENDCHANGE)) {
                return HRESULT_FROM_WIN32(GetLastError());
            }
        }
    }
    running = false;
    changed = false;
    return S_OK;
}

/// Restores the frame-color state owned by this object.
ClassicFrameColors::~ClassicFrameColors() {
    Stop();
}

/// Records the previous frame colors and applies the configured legacy frame palette.
HRESULT ClassicFrameColors::Start() {
    if (changed) {
        return S_FALSE;
    }
    appliedColor = GetSysColor(COLOR_3DFACE);
    previousColors[0] = GetSysColor(COLOR_ACTIVEBORDER);
    previousColors[1] = GetSysColor(COLOR_INACTIVEBORDER);
    if (previousColors[0] == appliedColor && previousColors[1] == appliedColor) {
        return S_OK;
    }
    COLORREF colors[]{ appliedColor, appliedColor };
    if (!SetSysColors(ARRAYSIZE(BorderColorIndices), BorderColorIndices, colors)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    changed = true;
    return S_OK;
}

/// Restores the frame colors recorded before activation.
HRESULT ClassicFrameColors::Stop() {
    if (!changed) {
        return S_FALSE;
    }
    int count = 0;
    int indices[2]{};
    COLORREF colors[2]{};
    for (size_t index = 0; index < previousColors.size(); ++index) {
        if (GetSysColor(BorderColorIndices[index]) == appliedColor && previousColors[index] != appliedColor) {
            indices[count] = BorderColorIndices[index];
            colors[count] = previousColors[index];
            ++count;
        }
    }
    if (count && !SetSysColors(count, indices, colors)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    changed = false;
    return S_OK;
}

/// Restores the frame-metric state owned by this object.
ClassicFrameMetrics::~ClassicFrameMetrics() {
    Stop();
}

/// Records previous frame metrics and applies the configured legacy frame dimensions.
HRESULT ClassicFrameMetrics::Start() {
    if (changed) {
        return S_FALSE;
    }
    NONCLIENTMETRICSW metrics{};
    HRESULT result = ReadSystemWindowMetrics(metrics);
    if (FAILED(result)) {
        return result;
    }
    previousBorderWidth = metrics.iBorderWidth;
    previousPaddedBorderWidth = metrics.iPaddedBorderWidth;
    if (metrics.iBorderWidth == 1 && metrics.iPaddedBorderWidth == 0) {
        return S_OK;
    }
    metrics.iBorderWidth = 1;
    metrics.iPaddedBorderWidth = 0;
    if (!SystemParametersInfoW(SPI_SETNONCLIENTMETRICS, sizeof(metrics), &metrics, SPIF_SENDCHANGE)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    changed = true;
    return S_OK;
}

/// Restores the frame metrics recorded before activation.
HRESULT ClassicFrameMetrics::Stop() {
    if (!changed) {
        return S_FALSE;
    }
    NONCLIENTMETRICSW metrics{};
    HRESULT result = ReadSystemWindowMetrics(metrics);
    if (FAILED(result)) {
        return result;
    }
    bool restoreBorder = metrics.iBorderWidth == 1 && previousBorderWidth != 1;
    bool restorePadding = metrics.iPaddedBorderWidth == 0 && previousPaddedBorderWidth != 0;
    if (restoreBorder || restorePadding) {
        if (restoreBorder) {
            metrics.iBorderWidth = previousBorderWidth;
        }
        if (restorePadding) {
            metrics.iPaddedBorderWidth = previousPaddedBorderWidth;
        }
        if (!SystemParametersInfoW(SPI_SETNONCLIENTMETRICS, sizeof(metrics), &metrics, SPIF_SENDCHANGE)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    changed = false;
    return S_OK;
}
