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

#pragma once

#include <windows.h>
#include <dwmapi.h>
#include <map>
#include <array>
#include "SettingsStorage.h"
#include <string>

/// Retains the owning process, thread and original DWM corner preference of a tracked window.
struct WindowCornerState {
    DWORD processId;
    DWORD threadId;
    DWM_WINDOW_CORNER_PREFERENCE originalPreference;
};

/// Identifies the process and thread of a window whose native frame is tracked.
struct WindowThemeState {
    DWORD processId;
    DWORD threadId;
};

/// Tracks eligible windows and applies or restores their DWM corner preferences.
class CornerController {

public:
    CornerController() = default;
    ~CornerController();
    CornerController(const CornerController& other) = delete;
    CornerController& operator=(const CornerController& other) = delete;

    HRESULT Start(bool applyExisting = true);
    HRESULT Stop();
    void Refresh();
    void SetShellOwnership(bool taskbar, bool start);
    void Apply(HWND window);
    bool IsRunning() const;
    size_t GetWindowCount() const;
    size_t GetFailureCount() const;
    HRESULT GetLastError() const;

private:
    static CornerController* activeController;

    HWINEVENTHOOK eventHook = nullptr;
    bool running = false;
    bool taskbarOwned = false;
    bool startOwned = false;
    size_t failureCount = 0;
    HRESULT lastError = S_OK;
    std::map<HWND, WindowCornerState> windows;

    static BOOL CALLBACK EnumerateWindow(HWND window, LPARAM parameter);
    static void CALLBACK HandleEvent(HWINEVENTHOOK hook, DWORD event, HWND window, LONG objectId,
        LONG childId, DWORD threadId, DWORD time);
    static bool MatchesWindow(HWND window, const WindowCornerState& state);
    static HRESULT RestoreWindow(HWND window, const WindowCornerState& state);
    bool IsManagedShellWindow(HWND window) const;
    void RecordWindowFailure(HRESULT result);
};

/// Tracks eligible windows and applies or restores Windows Basic frames.
class BasicThemeController {

public:
    BasicThemeController() = default;
    ~BasicThemeController();
    BasicThemeController(const BasicThemeController& other) = delete;
    BasicThemeController& operator=(const BasicThemeController& other) = delete;

    HRESULT Start(bool applyExisting = true);
    HRESULT Stop();
    void Refresh();
    void Apply(HWND window);
    bool IsRunning() const;
    size_t GetWindowCount() const;
    size_t GetFailureCount() const;
    HRESULT GetLastError() const;

private:
    static BasicThemeController* activeController;

    HWINEVENTHOOK eventHook = nullptr;
    bool running = false;
    size_t failureCount = 0;
    HRESULT lastError = S_OK;
    std::map<HWND, WindowThemeState> windows;

    static BOOL CALLBACK EnumerateWindow(HWND window, LPARAM parameter);
    static void CALLBACK HandleEvent(HWINEVENTHOOK hook, DWORD event, HWND window, LONG objectId,
        LONG childId, DWORD threadId, DWORD time);
    static bool MatchesWindow(HWND window, const WindowThemeState& state);
    static HRESULT RestoreFrame(HWND window);
    void RecordWindowFailure(HRESULT result);
};

/// Preserves and restores system border colors used by the full-window appearance modes.
class ClassicFrameColors {

public:
    ClassicFrameColors() = default;
    ~ClassicFrameColors();
    ClassicFrameColors(const ClassicFrameColors& other) = delete;
    ClassicFrameColors& operator=(const ClassicFrameColors& other) = delete;

    HRESULT Start();
    HRESULT Stop();

private:
    COLORREF appliedColor = 0;
    bool changed = false;
    std::array<COLORREF, 2> previousColors{};
};

/// Preserves and restores border metrics used by the full-window appearance modes.
class ClassicFrameMetrics {

public:
    ClassicFrameMetrics() = default;
    ~ClassicFrameMetrics();
    ClassicFrameMetrics(const ClassicFrameMetrics& other) = delete;
    ClassicFrameMetrics& operator=(const ClassicFrameMetrics& other) = delete;

    HRESULT Start();
    HRESULT Stop();

private:
    int previousBorderWidth = 0;
    int previousPaddedBorderWidth = 0;
    bool changed = false;
};

/// Preserves and restores the native caption colors and gradient setting.
class ClassicCaptionColors {

public:
    ClassicCaptionColors() = default;
    ~ClassicCaptionColors();
    ClassicCaptionColors(const ClassicCaptionColors& other) = delete;
    ClassicCaptionColors& operator=(const ClassicCaptionColors& other) = delete;

    HRESULT Start(bool classic = false);
    HRESULT Stop();

private:
    bool running = false;
    bool windowsClassic = false;
    bool applied = false;
    bool gradientChanged = false;
    BOOL previousGradient = FALSE;
    BOOL appliedGradient = TRUE;
    std::array<COLORREF, 6> previousColors{};
};

/// Preserves and restores native caption fonts when applying a selected font family.
class ClassicCaptionFonts {

public:
    ClassicCaptionFonts() = default;
    ~ClassicCaptionFonts();
    ClassicCaptionFonts(const ClassicCaptionFonts& other) = delete;
    ClassicCaptionFonts& operator=(const ClassicCaptionFonts& other) = delete;

    HRESULT Start(bool classic = false);
    HRESULT Stop();

private:
    bool running = false;
    bool changed = false;
    bool windowsClassic = false;
    std::array<LOGFONTW, 2> previousFonts{};
    std::array<LOGFONTW, 2> appliedFonts{};
};

/// Coordinates appearance and browser hooks, their runtime hosts and managed-window restoration.
class VisualStylesController {

public:
    VisualStylesController() = default;
    ~VisualStylesController();
    VisualStylesController(const VisualStylesController& other) = delete;
    VisualStylesController& operator=(const VisualStylesController& other) = delete;

    HRESULT Start(HWND owner, ClassicMode mode = ClassicMode::Standard, bool applyExisting = true);
    HRESULT Stop();
    HRESULT StopAll();
    HRESULT SetDotFilesHidden(HWND owner, bool enabled, bool applyExisting = true);
    HRESULT SetHeaderStyle(HWND owner, WindowHeaderStyle style, bool applyExisting = true);
    WindowHeaderStyle GetHeaderStyle() const;
    HRESULT GetHeaderError() const;
    size_t GetHeaderWindowCount() const;
    HRESULT SetEdgeOptions(HWND owner, bool blankPage, bool keepWindowOpen, bool squareContent);
    HRESULT GetEdgeError() const;
    HRESULT RefreshHosts();
    HRESULT SetExplorerMenus(HWND owner, bool enabled, bool applyExisting = true);
    HRESULT GetExplorerMenusError() const;
    bool AreDotFilesHidden() const;
    HRESULT GetDotFilesError() const;
    void Refresh();
    void Apply(HWND window);
    bool IsRunning() const;
    bool UsesWindows2000Caption() const;
    bool UsesWindows2000Controls() const;
    size_t GetWindowCount() const;
    HRESULT GetLastError() const;

private:
    HWND controllerWindow = nullptr;
    std::array<HANDLE, 2> hosts{};
    std::array<HANDLE, 2> hostReady{};
    std::array<HANDLE, 2> hostImages{};
    UINT refreshMessage = 0;
    bool running = false;
    bool refreshing = false;
    bool refreshExcludedFrames = false;
    bool dotFilesHidden = false;
    bool explorerMenusEnabled = false;
    bool edgeHooksEnabled = false;
    ClassicMode activeMode = ClassicMode::Standard;
    WindowHeaderStyle headerStyle = WindowHeaderStyle::System;
    size_t headerWindowCount = 0;
    size_t windowCount = 0;
    HRESULT lastError = S_OK;
    HRESULT hostStatus = S_OK;
    ClassicCaptionFonts captionFonts;
    ClassicCaptionColors captionColors;
    ClassicFrameColors frameColors;
    ClassicFrameMetrics frameMetrics;
    std::wstring runtimeDirectory;

    static BOOL CALLBACK RefreshWindow(HWND window, LPARAM parameter);
    static BOOL CALLBACK RefreshExcludedFrame(HWND window, LPARAM parameter);
    static BOOL CALLBACK RefreshWindowTree(HWND window, LPARAM parameter);
    static BOOL CALLBACK NotifyWindowTree(HWND window, LPARAM parameter);
    static BOOL CALLBACK NotifyDotFilesWindow(HWND window, LPARAM parameter);
    static BOOL CALLBACK NotifyExplorerMenusWindow(HWND window, LPARAM parameter);
    HRESULT EnsureHosts(HWND owner);
    HRESULT SetCaptionStyle(bool enabled, bool classicPalette = false);
    void StopHosts();
    void ReleaseHostStartup(size_t index);
    HRESULT StartHost(size_t index, int resourceId, const wchar_t* name, bool nativeHost);
    HRESULT LaunchHost(size_t index, const std::wstring& path, bool nativeHost);
    void Release();
};
