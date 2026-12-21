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
 * Last modified for version 1.4.3.1
 */

#pragma once

#include "Pilox.h"
#include "WindowSwitcherBridge.h"
#include <windows.h>
#include <string>
#include <unknwn.h>
#include "TaskbarConnection.h"
#include "ShellRecoveryState.h"
#include <vector>

/// Prepares, starts and stops the separate window-switcher host.
class WindowSwitcherController {

public:
    WindowSwitcherController() = default;
    ~WindowSwitcherController();
    WindowSwitcherController(const WindowSwitcherController& other) = delete;
    WindowSwitcherController& operator=(const WindowSwitcherController& other) = delete;

    HRESULT SetEnabled(bool value);
    HRESULT Stop();
    HRESULT Refresh();
    bool IsEnabled() const;

private:
    HANDLE process = nullptr;
    HANDLE stop = nullptr;
    HANDLE ready = nullptr;
    HANDLE mapping = nullptr;
    WindowSwitcherStatus* status = nullptr;
    ShellPayload payload;
    bool enabled = false;

    HRESULT Start();
    void Release();
};

/// Manages native Start-menu activation and restoration.
class StartMenuIntegration {

public:
    void Initialize(const std::wstring& host, const std::wstring& backupDirectory);
    HRESULT Enable() const;
    HRESULT Activate();
    HRESULT Restore() const;

private:
    std::wstring hostDirectory;
    std::wstring backupDirectory;
};

/// Coordinates the Start-menu host and its requested options.
class StartMenuController {

public:
    StartMenuController() = default;
    ~StartMenuController();
    StartMenuController(const StartMenuController& other) = delete;
    StartMenuController& operator=(const StartMenuController& other) = delete;

    HRESULT SetEnabled(bool value, bool atLogon = false);
    HRESULT Stop();
    HRESULT Restart() const;
    HRESULT Recover();
    HRESULT Refresh(bool timer);
    bool IsEnabled() const;

private:
    HANDLE symbolProcess = nullptr;
    bool enabled = false;
    ULONGLONG startupDeadline = 0;
    ULONGLONG symbolDeadline = 0;
    ULONGLONG nextSymbolAttempt = 0;
    HRESULT symbolFailure = S_OK;
    StartMenuPayload payload;
    StartMenuIntegration integration;
    std::wstring hostDirectory;
    std::wstring backupPath;

    HRESULT Apply(bool value, bool waitForHook);
    HRESULT Prepare();
    HRESULT Install(bool waitForHook);
    HRESULT RefreshAtLogon();
    HRESULT BeginSymbols();
    HRESULT RefreshSymbols();
    HRESULT StopSymbols();
    HRESULT Restore();
    HRESULT ReleaseRuntime();
    void RollBackInstallation();
};

/// Native immersive-shell command service.
MIDL_INTERFACE("D8D60399-A0F1-F987-5551-321FD1B49864")
IStartMenuLauncher : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE ShowStartView(int method, int flags) = 0;
    virtual HRESULT STDMETHODCALLTYPE Dismiss(int method) = 0;
    virtual HRESULT STDMETHODCALLTYPE DismissToLastDesktopApplication(int method) = 0;
    virtual HRESULT STDMETHODCALLTYPE DismissSynchronouslyWithoutTransition() = 0;
    virtual HRESULT STDMETHODCALLTYPE IsVisible(BOOL* visible) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnStartButtonPressed(int showMethod, int dismissMethod) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetForeground() = 0;
    virtual HRESULT STDMETHODCALLTYPE ConnectToMonitor(IUnknown* monitor) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetMonitor(IUnknown** monitor) = 0;
    virtual HRESULT STDMETHODCALLTYPE OnFirstSignAnimationFinished() = 0;
    virtual HRESULT STDMETHODCALLTYPE Prelaunch() = 0;
};

class SettingsBackup;

/// Coordinates shell-host preparation, taskbar integration and runtime status.
class ShellController {

public:
    explicit ShellController(SettingsBackup& storage);
    ~ShellController();
    ShellController(const ShellController& other) = delete;
    ShellController& operator=(const ShellController& other) = delete;

    HRESULT SetEnabled(HWND owner, UINT notification, bool value, bool explorer = false,
        bool classicVolume = true, bool atLogon = false);
    void SetDownloadMessage(const wchar_t* message);
    HRESULT HandleNotification(WPARAM generation, LPARAM event);
    HRESULT ExplorerRestarted();
    HRESULT Retry();
    bool IsPaused() const;
    HRESULT RefreshFonts() const;
    HRESULT Stop();
    bool IsEnabled() const;
    bool IsActive() const;
    bool UsesCompactTaskbar() const;
    bool UsesClassicVolume() const;
    bool UsesClassicExplorer() const;
    HRESULT Refresh();

private:
    SettingsBackup& backup;
    HWND owner = nullptr;
    HANDLE process = nullptr;
    HANDLE ready = nullptr;
    HANDLE stop = nullptr;
    HANDLE refresh = nullptr;
    HANDLE explorerChange = nullptr;
    HANDLE mapping = nullptr;
    HANDLE downloadMapping = nullptr;
    HANDLE readyWait = nullptr;
    HANDLE exitWait = nullptr;
    TaskbarStyleStatus* status = nullptr;
    UINT notification = 0;
    WPARAM generation = 0;
    unsigned startupAttemptsRemaining = 0;
    ULONGLONG nextStartupAttempt = 0;
    HRESULT symbolFailure = S_OK;
    bool enabled = false;
    bool compactTaskbar = false;
    bool explorerMenus = false;
    bool classicVolume = true;
    bool active = false;
    bool restarting = false;
    std::wstring downloadMessage;
    ShellPayload payload;
    ShellRecoveryState recovery;

    HRESULT StopWorker();
    HRESULT StartWhenReady();
    HRESULT Start();
    HRESULT InitializeControl(DWORD childId);
    HRESULT InitializeDownloadMessage(DWORD childId, SECURITY_ATTRIBUTES* security);
    void Release();
    static VOID CALLBACK ReadyCallback(void* context, BOOLEAN timedOut);
    static VOID CALLBACK ExitCallback(void* context, BOOLEAN timedOut);
};

/// Retains the original title and icon state of a tracked Explorer window.
struct ExplorerWindowState {
    HWND window = nullptr;
    DWORD previousFlags = 0;
};

/// Tracks Explorer windows and applies or restores their title and icon visibility.
class ExplorerAppearanceController {

public:
    ExplorerAppearanceController() = default;
    ~ExplorerAppearanceController();
    ExplorerAppearanceController(const ExplorerAppearanceController& other) = delete;
    ExplorerAppearanceController& operator=(const ExplorerAppearanceController& other) = delete;

    HRESULT SetEnabled(bool value);
    HRESULT Stop();
    HRESULT Recover();
    HRESULT Refresh();
    bool IsEnabled() const;
    size_t GetWindowCount() const;
    HRESULT GetLastError() const;

private:
    HWINEVENTHOOK eventHook = nullptr;
    std::vector<ExplorerWindowState> windows;
    HRESULT error = S_OK;
    bool enabled = false;

    HRESULT Apply(HWND window);
    void Forget(HWND window);
    static BOOL CALLBACK Visit(HWND window, LPARAM context);
    static void CALLBACK Event(HWINEVENTHOOK hook, DWORD event, HWND window, LONG object, LONG child,
        DWORD threadId, DWORD time);
};

/// Start-menu host preparation.
HRESULT PrepareStartMenuHost(bool waitForHook = true);
HRESULT DismissStartMenuHost();
