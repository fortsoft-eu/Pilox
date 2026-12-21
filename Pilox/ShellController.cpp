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

#include "ShellController.h"
#include "DownloadProgress.h"
#include "TaskbarConnection.h"
#include "TaskbarSettings.h"
#include <cstdio>
#include <vector>
#include "Pilox.h"
#include "NativePlatform.h"
#include <uxtheme.h>
#include <vssym32.h>
#include <string>
#include <cwchar>
#include "SettingsStorage.h"
#include <tlhelp32.h>
#include <servprov.h>
#include <wrl.h>
#include <winhttp.h>

/// Window-switcher, Start-menu and Explorer registry and host names.
constexpr wchar_t SwitcherClass[] = L"SimpleWindowSwitcher_{BEA057BB-66C7-4758-A610-FAE6013E9F98}";
constexpr wchar_t StartSettingsPath[] = L"Software\\FortSoft\\Pilox";
constexpr wchar_t StartHostName[] = L"StartMenuExperienceHost.exe";
constexpr wchar_t StartHostDirectory[] =
    L"\\SystemApps\\Microsoft.Windows.StartMenuExperienceHost_cw5n1h2txyewy";
constexpr wchar_t IntegrationSettings[] = L"Software\\FortSoft\\Pilox";
constexpr wchar_t AdvancedSettings[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";

constexpr ULONGLONG StartLogonTimeout = 60000;
constexpr ULONGLONG SymbolPreparationTimeout = 120000;
constexpr ULONGLONG SymbolDownloadRetryInterval = 15000;
constexpr ULONGLONG ShellStartupRetryInterval = 5000;
constexpr unsigned ShellStartupAttempts = 12;

/// Native immersive shell class and Start launcher service.
constexpr CLSID StartImmersiveShell{
    0xC2F03A33,
    0x21F5,
    0x47FA,
    { 0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39 }
};

constexpr GUID StartLauncherService{
    0x6F86E01C,
    0xC649,
    0x4D61,
    { 0xBE, 0x23, 0xF1, 0x32, 0x2D, 0xDE, 0xCA, 0x9D }
};

/// Explorer controller used by the window-enumeration callback.
static ExplorerAppearanceController* currentController = nullptr;

/// Identifies startup failures which can clear after the shell finishes loading or restarts.
static bool IsTransientShellFailure(HRESULT result) {
    return result == HRESULT_FROM_WIN32(ERROR_NOT_FOUND)
        || result == HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND)
        || result == HRESULT_FROM_WIN32(ERROR_BAD_LENGTH)
        || result == HRESULT_FROM_WIN32(ERROR_TIMEOUT)
        || result == HRESULT_FROM_WIN32(ERROR_RESTART_APPLICATION);
}

/// Recognizes symbol failures that can recover while Pilox remains running.
static bool IsSymbolDownloadFailure(HRESULT result) {
    if (HRESULT_FACILITY(result) == FACILITY_HTTP) {
        DWORD status = HRESULT_CODE(result);
        return status == HTTP_STATUS_NOT_FOUND
            || status == HTTP_STATUS_REQUEST_TIMEOUT
            || status == 429
            || status >= 500 && status < 600;
    }
    return result == HRESULT_FROM_WIN32(ERROR_WINHTTP_TIMEOUT)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_NAME_NOT_RESOLVED)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_CANNOT_CONNECT)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_CONNECTION_ERROR)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_RESEND_REQUEST)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_AUTODETECTION_FAILED)
        || result == HRESULT_FROM_WIN32(ERROR_WINHTTP_UNABLE_TO_DOWNLOAD_SCRIPT)
        || result == HRESULT_FROM_WIN32(ERROR_NETWORK_UNREACHABLE)
        || result == HRESULT_FROM_WIN32(ERROR_HOST_UNREACHABLE)
        || result == HRESULT_FROM_WIN32(ERROR_NO_NETWORK)
        || result == HRESULT_FROM_WIN32(ERROR_NOT_CONNECTED);
}

/// Uses the shared backup to preserve taskbar settings across shell worker restarts.
ShellController::ShellController(SettingsBackup& storage) : backup(storage) {}

/// Stops the shell worker and releases the controller's process and IPC resources.
ShellController::~ShellController() {
    HRESULT result = Stop();
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox shell shutdown failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Applies the requested shell features and starts or stops the shell worker as needed.
HRESULT ShellController::SetEnabled(HWND suppliedOwner, UINT suppliedNotification, bool value, bool explorer,
        bool suppliedClassicVolume, bool atLogon) {
    owner = suppliedOwner;
    notification = suppliedNotification;
    recovery.Reset();
    symbolFailure = S_OK;
    bool modeChanged = compactTaskbar != value || classicVolume != suppliedClassicVolume;
    bool explorerChanged = explorerMenus != explorer;
    classicVolume = suppliedClassicVolume;
    compactTaskbar = value;
    explorerMenus = explorer;
    enabled = value || explorer;
    HRESULT nativeSettings;
    if (value) {
        nativeSettings = S_OK;
    } else {
        nativeSettings = RestoreCompactTaskbarSettings(backup);
    }
    if (!enabled) {
        startupAttemptsRemaining = 0;
        restarting = false;
        if (stop && !SetEvent(stop)) {
            return HRESULT_FROM_WIN32(::GetLastError());
        }
        return nativeSettings;
    }
    if (process) {
        if (modeChanged) {
            restarting = true;
            if (SetEvent(stop)) {
                return nativeSettings;
            }
            return HRESULT_FROM_WIN32(::GetLastError());
        }
        InterlockedExchange(&status->explorerRequested, explorer ? 1 : 0);
        if (explorerChanged && !SetEvent(explorerChange)) {
            return HRESULT_FROM_WIN32(::GetLastError());
        }
        restarting = WaitForSingleObject(stop, 0) == WAIT_OBJECT_0;
        if (FAILED(nativeSettings)) {
            return nativeSettings;
        }
        return S_FALSE;
    }
    UNREFERENCED_PARAMETER(atLogon);
    startupAttemptsRemaining = ShellStartupAttempts;
    nextStartupAttempt = 0;
    HRESULT started = StartWhenReady();
    if (FAILED(started)) {
        return started;
    }
    if (FAILED(nativeSettings)) {
        return nativeSettings;
    }
    return started;
}

HRESULT ShellController::StartWhenReady() {
    if (recovery.IsPaused()) {
        return ShellHookPausedStatus;
    }
    if (startupAttemptsRemaining
        && (GetTickCount64() < nextStartupAttempt
            || !GetShellWindow()
            || !FindWindowW(L"Shell_TrayWnd", nullptr))) {
        return S_FALSE;
    }
    HRESULT result = Start();
    if (FAILED(result)) {
        if (IsSymbolDownloadFailure(result)) {
            symbolFailure = result;
            startupAttemptsRemaining = ShellStartupAttempts;
            nextStartupAttempt = GetTickCount64() + SymbolDownloadRetryInterval;
            return S_FALSE;
        }
        symbolFailure = S_OK;
        if (startupAttemptsRemaining > 1 && IsTransientShellFailure(result)) {
            --startupAttemptsRemaining;
            nextStartupAttempt = GetTickCount64() + ShellStartupRetryInterval;
            return S_FALSE;
        }
        startupAttemptsRemaining = 0;
        enabled = false;
    } else if (FAILED(symbolFailure)) {
        return S_FALSE;
    }
    return result;
}

/// Stores the localized manual-launch message used by an actual symbol download.
void ShellController::SetDownloadMessage(const wchar_t* message) {
    downloadMessage = message ? message : L"";
}

/// Creates the worker-specific shared message mapping when progress feedback is enabled.
HRESULT ShellController::InitializeDownloadMessage(DWORD childId, SECURITY_ATTRIBUTES* security) {
    if (downloadMessage.empty()) {
        return S_OK;
    }
    if (downloadMessage.size() >= DownloadMessageCharacters) {
        return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Download", childId);
    downloadMapping = CreateFileMappingW(INVALID_HANDLE_VALUE, security, PAGE_READWRITE,
        0, DownloadMessageCharacters * sizeof(wchar_t), name);
    if (!downloadMapping) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    wchar_t* text = static_cast<wchar_t*>(MapViewOfFile(downloadMapping, FILE_MAP_WRITE,
        0, 0, DownloadMessageCharacters * sizeof(wchar_t)));
    if (!text) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    wcscpy_s(text, DownloadMessageCharacters, downloadMessage.c_str());
    UnmapViewOfFile(text);
    return S_OK;
}

/// Creates the worker control mapping, events and security needed for shell integration.
HRESULT ShellController::InitializeControl(DWORD childId) {
    TaskbarIpcSecurity security;
    HRESULT result = security.Initialize();
    if (FAILED(result)) {
        return result;
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Stop", childId);
    stop = CreateEventW(security.Get(), TRUE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Ready", childId);
    ready = CreateEventW(security.Get(), TRUE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Refresh", childId);
    refresh = CreateEventW(security.Get(), FALSE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Explorer", childId);
    explorerChange = CreateEventW(security.Get(), FALSE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Status", childId);
    mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, security.Get(), PAGE_READWRITE,
        0, sizeof(TaskbarStyleStatus), name);
    if (!stop || !ready || !refresh || !explorerChange || !mapping) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    status = static_cast<TaskbarStyleStatus*>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS,
        0, 0, sizeof(TaskbarStyleStatus)));
    if (!status) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    *status = TaskbarStyleStatus{};
    status->ownerProcess = GetCurrentProcessId();
    status->features = 0;
    if (compactTaskbar) {
        status->features |= ShellFeatureTaskbar;
    }
    if (explorerMenus) {
        status->features |= ShellFeatureExplorer;
    }
    if (!classicVolume) {
        status->features |= ShellFeatureModernVolume;
    }
    status->explorerRequested = explorerMenus ? 1 : 0;
    return InitializeDownloadMessage(childId, security.Get());
}

/// Prepares payloads, starts the suspended shell worker and publishes its startup connection.
HRESULT ShellController::Start() {
    HRESULT result = compactTaskbar ? ApplyCompactTaskbarSettings(backup) : S_OK;
    if (SUCCEEDED(result)) {
        result = payload.Prepare();
    }
    if (FAILED(result)) {
        return result;
    }
    std::wstring executable = payload.Directory() + L"\\PiloxShellHost.exe";
    std::wstring command = L"\"" + executable + L"\"";
    std::vector<wchar_t> arguments(command.begin(), command.end());
    arguments.push_back(L'\0');
    wchar_t desktop[256]{};
    DWORD bytes = 0;
    if (!GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME, desktop, sizeof(desktop),
            &bytes)) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.lpDesktop = desktop;
    PROCESS_INFORMATION child{};
    if (!CreateProcessW(executable.c_str(), arguments.data(), nullptr, nullptr, FALSE,
            CREATE_SUSPENDED | CREATE_NO_WINDOW, nullptr, payload.Directory().c_str(), &startup, &child)) {
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    process = child.hProcess;
    ++generation;
    result = InitializeControl(child.dwProcessId);
    if (SUCCEEDED(result)
        && !RegisterWaitForSingleObject(&readyWait, ready, ReadyCallback, this, INFINITE,
            WT_EXECUTEONLYONCE)) {
        result = HRESULT_FROM_WIN32(::GetLastError());
    }
    if (SUCCEEDED(result)
        && !RegisterWaitForSingleObject(&exitWait, process, ExitCallback, this, INFINITE,
            WT_EXECUTEONLYONCE)) {
        result = HRESULT_FROM_WIN32(::GetLastError());
    }
    if (FAILED(result)) {
        if (!TerminateProcess(process, ERROR_CANCELLED)) {
            OutputDebugStringW(L"Pilox could not cancel its suspended shell process.\n");
        }
        CloseHandle(child.hThread);
        Release();
        return result;
    }
    if (ResumeThread(child.hThread) == static_cast<DWORD>(-1)) {
        result = HRESULT_FROM_WIN32(::GetLastError());
        if (!TerminateProcess(process, ERROR_CANCELLED)) {
            OutputDebugStringW(L"Pilox could not close its unstarted shell process.\n");
        }
        Release();
    }
    CloseHandle(child.hThread);
    return result;
}

/// Posts the worker-ready notification to the controller window.
VOID CALLBACK ShellController::ReadyCallback(void* context, BOOLEAN timedOut) {
    UNREFERENCED_PARAMETER(timedOut);
    ShellController* controller = static_cast<ShellController*>(context);
    PostMessageW(controller->owner, controller->notification, controller->generation, 1);
}

/// Posts the shell-worker exit notification to the controller window.
VOID CALLBACK ShellController::ExitCallback(void* context, BOOLEAN timedOut) {
    UNREFERENCED_PARAMETER(timedOut);
    ShellController* controller = static_cast<ShellController*>(context);
    PostMessageW(controller->owner, controller->notification, controller->generation, 2);
}

/// Processes shell-worker readiness, exit and failure notifications.
HRESULT ShellController::HandleNotification(WPARAM suppliedGeneration, LPARAM event) {
    if (!process || suppliedGeneration != generation) {
        return S_FALSE;
    }
    if (event == 1) {
        active = enabled && !restarting && InterlockedCompareExchange(&status->active, 0, 0) != 0;
        if (active) {
            startupAttemptsRemaining = 0;
            symbolFailure = S_OK;
        }
        if (active) {
            return S_OK;
        }
        return S_FALSE;
    }
    if (event != 2) {
        return E_INVALIDARG;
    }
    HRESULT result = InterlockedCompareExchange(&status->error, S_OK, S_OK);
    DWORD exitCode = 0;
    if (!GetExitCodeProcess(process, &exitCode)) {
        result = HRESULT_FROM_WIN32(::GetLastError());
    } else if (exitCode && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(exitCode);
    }
    if (status->explorerProcess && status->explorerExitCode != STILL_ACTIVE) {
        result = HRESULT_FROM_WIN32(ERROR_RESTART_APPLICATION);
    }
    bool paused = enabled
        && status
        && recovery.RecordExit(status->explorerProcess, status->explorerExitCode, GetTickCount64());
    bool cancelled = !enabled || restarting;
    bool restart = enabled && restarting;
    restarting = false;
    Release();
    if (paused) {
        startupAttemptsRemaining = 0;
        return ShellHookPausedStatus;
    }
    if (restart) {
        startupAttemptsRemaining = ShellStartupAttempts;
        nextStartupAttempt = GetTickCount64() + recovery.RetryInterval();
        return S_FALSE;
    }
    if (cancelled) {
        return S_OK;
    }
    if (IsSymbolDownloadFailure(result)) {
        symbolFailure = result;
        startupAttemptsRemaining = ShellStartupAttempts;
        nextStartupAttempt = GetTickCount64() + SymbolDownloadRetryInterval;
        return S_FALSE;
    }
    symbolFailure = S_OK;
    if (startupAttemptsRemaining > 1 && IsTransientShellFailure(result)) {
        --startupAttemptsRemaining;
        const ULONGLONG attempt = static_cast<ULONGLONG>(ShellStartupAttempts) - startupAttemptsRemaining;
        nextStartupAttempt = GetTickCount64() + ShellStartupRetryInterval * attempt;
        return S_FALSE;
    }
    if (!startupAttemptsRemaining && result == HRESULT_FROM_WIN32(ERROR_RESTART_APPLICATION)) {
        startupAttemptsRemaining = ShellStartupAttempts;
        nextStartupAttempt = GetTickCount64() + recovery.RetryInterval();
        return S_FALSE;
    }
    startupAttemptsRemaining = 0;
    if (FAILED(result)) {
        enabled = false;
    }
    return result;
}

/// Reestablishes requested shell integration after Explorer restarts.
HRESULT ShellController::ExplorerRestarted() {
    if (recovery.IsPaused()) {
        return ShellHookPausedStatus;
    }
    if (!enabled) {
        return S_FALSE;
    }
    if (!startupAttemptsRemaining) {
        startupAttemptsRemaining = ShellStartupAttempts;
        nextStartupAttempt = 0;
    }
    if (process) {
        restarting = true;
        if (SetEvent(stop)) {
            return S_OK;
        }
        return HRESULT_FROM_WIN32(::GetLastError());
    }
    return StartWhenReady();
}

/// Starts another requested shell-hook attempt after the user acknowledges the recovery pause.
HRESULT ShellController::Retry() {
    if (!enabled || !recovery.IsPaused()) {
        return S_FALSE;
    }
    recovery.Reset();
    symbolFailure = S_OK;
    startupAttemptsRemaining = ShellStartupAttempts;
    nextStartupAttempt = 0;
    return StartWhenReady();
}

/// Returns whether automatic shell-hook injection is paused after repeated abnormal shell exits.
bool ShellController::IsPaused() const {
    return recovery.IsPaused();
}

/// Requests a shell-worker font refresh and returns the published operation status.
HRESULT ShellController::RefreshFonts() const {
    if (compactTaskbar) {
        HRESULT result = ApplyCompactTaskbarSettings(backup);
        if (FAILED(result)) {
            return result;
        }
    }
    if (!refresh || SetEvent(refresh)) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(::GetLastError());
}

/// Unregisters worker waits and closes owned process, event and shared-mapping handles.
void ShellController::Release() {
    if (readyWait) {
        if (!UnregisterWaitEx(readyWait, INVALID_HANDLE_VALUE)) {
            DWORD error = ::GetLastError();
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox ready-wait unregistration failed: %lu.\n", error);
            OutputDebugStringW(message);
        }
        readyWait = nullptr;
    }
    if (exitWait) {
        if (!UnregisterWaitEx(exitWait, INVALID_HANDLE_VALUE)) {
            DWORD error = ::GetLastError();
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox exit-wait unregistration failed: %lu.\n", error);
            OutputDebugStringW(message);
        }
        exitWait = nullptr;
    }
    if (status) {
        UnmapViewOfFile(status);
        status = nullptr;
    }
    CloseHandle(mapping);
    CloseHandle(downloadMapping);
    CloseHandle(ready);
    CloseHandle(stop);
    CloseHandle(refresh);
    CloseHandle(explorerChange);
    CloseHandle(process);
    mapping = nullptr;
    downloadMapping = nullptr;
    ready = nullptr;
    stop = nullptr;
    refresh = nullptr;
    explorerChange = nullptr;
    process = nullptr;
    active = false;
}

/// Stops the worker and restores taskbar preferences only for the instance that owns the shell session.
HRESULT ShellController::Stop() {
    recovery.Reset();
    symbolFailure = S_OK;
    startupAttemptsRemaining = 0;
    enabled = false;
    compactTaskbar = false;
    explorerMenus = false;
    restarting = false;
    HRESULT result = StopWorker();
    if (owner) {
        HRESULT restored = RestoreCompactTaskbarSettings(backup);
        if (SUCCEEDED(result)) {
            result = restored;
        }
    }
    return result;
}

/// Waits for the worker to undo its shell changes before releasing the process and IPC handles.
HRESULT ShellController::StopWorker() {
    HRESULT result = S_OK;
    if (process) {
        if (stop && !SetEvent(stop)) {
            result = HRESULT_FROM_WIN32(::GetLastError());
        }
        DWORD wait = WaitForSingleObject(process, 12000);
        if (wait != WAIT_OBJECT_0) {
            if (wait == WAIT_TIMEOUT) {
                return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            }
            return HRESULT_FROM_WIN32(::GetLastError());
        } else if (status) {
            HRESULT restored = InterlockedCompareExchange(&status->restoreResult, S_OK, S_OK);
            if (FAILED(restored) && restored != E_PENDING) {
                result = restored;
            }
        }
    }
    Release();
    return result;
}

/// Returns whether any shell-worker feature is requested.
bool ShellController::IsEnabled() const {
    return enabled;
}

/// Returns whether the shell worker has reported active integration.
bool ShellController::IsActive() const {
    return active;
}

/// Returns whether the worker's requested features include the retro volume control.
bool ShellController::UsesClassicVolume() const {
    return classicVolume;
}

/// Returns whether the worker's requested features include Explorer integration.
bool ShellController::UsesClassicExplorer() const {
    return enabled && explorerMenus;
}

/// Returns whether the compact taskbar feature is requested.
bool ShellController::UsesCompactTaskbar() const {
    return enabled && compactTaskbar;
}

/// Advances a pending logon activation and reads the running shell worker's status.
HRESULT ShellController::Refresh() {
    if (compactTaskbar) {
        HRESULT nativeSettings = ApplyCompactTaskbarSettings(backup);
        if (FAILED(nativeSettings)) {
            return nativeSettings;
        }
    }
    if (recovery.IsPaused()) {
        return ShellHookPausedStatus;
    }
    if (startupAttemptsRemaining) {
        if (process) {
            return S_FALSE;
        } else {
            return StartWhenReady();
        }
    }
    if (status) {
        return InterlockedCompareExchange(&status->error, S_OK, S_OK);
    }
    return S_OK;
}

/// Checks the ExplorerPatcher installation relevant to Explorer appearance integration.
static bool ExplorerPatcherInstalled() {
    wchar_t directory[MAX_PATH]{};
    return GetWindowsDirectoryW(directory, ARRAYSIZE(directory))
        && IsStartExplorerPatcherFile(std::wstring(directory) + L"\\dxgi.dll");
}

/// Reads the previously stored Explorer appearance flags.
static DWORD PreviousExplorerFlags() {
    DWORD flags = 0;
    DWORD bytes = sizeof(flags);
    if (ExplorerPatcherInstalled()) {
        RegGetValueW(HKEY_CURRENT_USER, L"Software\\ExplorerPatcher", L"HideIconAndTitleInExplorer",
            RRF_RT_REG_DWORD, nullptr, &flags, &bytes);
    }
    return flags & (WTNCA_NODRAWCAPTION | WTNCA_NODRAWICON);
}

/// Applies the requested Explorer appearance flags.
static HRESULT SetExplorerFlags(HWND window, DWORD flags) {
    WTA_OPTIONS options{};
    options.dwFlags = flags;
    options.dwMask = WTNCA_NODRAWCAPTION | WTNCA_NODRAWICON;
    return SetWindowThemeAttribute(window, WTA_NONCLIENT, &options, sizeof(options));
}

/// Stops Explorer appearance tracking and restores owned window changes.
ExplorerAppearanceController::~ExplorerAppearanceController() {
    if (FAILED(Stop())) {
        OutputDebugStringW(L"Pilox could not restore Explorer appearance.\n");
    }
}

/// Applies the requested title-and-icon appearance to an eligible Explorer window.
HRESULT ExplorerAppearanceController::Apply(HWND window) {
    wchar_t name[64]{};
    if (!GetClassNameW(window, name, ARRAYSIZE(name))
            || wcscmp(name, L"CabinetWClass") != 0
            || !IsExplorerWindow(window)) {
        return S_FALSE;
    }
    for (const ExplorerWindowState& previous : windows) {
        if (previous.window == window) {
            return S_FALSE;
        }
    }
    HRESULT result = SetExplorerFlags(window, WTNCA_NODRAWCAPTION | WTNCA_NODRAWICON);
    if (SUCCEEDED(result)) {
        ExplorerWindowState state{ window, PreviousExplorerFlags() };
        windows.push_back(state);
    }
    return result;
}

/// Processes one enumerated Explorer window for the appearance controller.
BOOL CALLBACK ExplorerAppearanceController::Visit(HWND window, LPARAM context) {
    ExplorerAppearanceController* controller = reinterpret_cast<ExplorerAppearanceController*>(context);
    HRESULT result = controller->Apply(window);
    if (FAILED(result)) {
        controller->error = result;
    }
    return TRUE;
}

/// Removes a destroyed window from the tracked Explorer appearance state.
void ExplorerAppearanceController::Forget(HWND window) {
    size_t index = windows.size();
    while (index > 0) {
        if (windows[--index].window == window) {
            windows.erase(windows.begin() + static_cast<ptrdiff_t>(index));
        }
    }
}

/// Routes relevant native window events to Explorer appearance tracking.
void CALLBACK ExplorerAppearanceController::Event(HWINEVENTHOOK hook, DWORD event, HWND window, LONG object,
        LONG child, DWORD threadId, DWORD time) {
    UNREFERENCED_PARAMETER(hook);
    UNREFERENCED_PARAMETER(threadId);
    UNREFERENCED_PARAMETER(time);
    if (currentController && object == OBJID_WINDOW && child == CHILDID_SELF && window) {
        if (event == EVENT_OBJECT_DESTROY) {
            currentController->Forget(window);
        } else {
            Visit(window, reinterpret_cast<LPARAM>(currentController));
        }
    }
}

/// Updates Explorer title-and-icon hiding and its native window-event hook.
HRESULT ExplorerAppearanceController::SetEnabled(bool value) {
    if (!value) {
        return Stop();
    }
    if (enabled) {
        return S_FALSE;
    }
    HRESULT result = S_OK;
    currentController = this;
    eventHook = SetWinEventHook(EVENT_OBJECT_DESTROY, EVENT_OBJECT_SHOW, nullptr, Event,
        0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    if (!eventHook) {
        result = HRESULT_FROM_WIN32(::GetLastError());
        Stop();
        return result;
    }
    enabled = true;
    result = Refresh();
    if (FAILED(result)) {
        HRESULT restored = Stop();
        if (FAILED(restored)) {
            OutputDebugStringW(L"Pilox Explorer appearance rollback failed.\n");
        }
    }
    return result;
}

/// Reapplies the requested Explorer appearance to existing eligible windows.
HRESULT ExplorerAppearanceController::Refresh() {
    if (!enabled) {
        return S_OK;
    }
    error = S_OK;
    for (const ExplorerWindowState& state : windows) {
        if (IsWindow(state.window)) {
            HRESULT result = SetExplorerFlags(state.window, WTNCA_NODRAWCAPTION | WTNCA_NODRAWICON);
            if (FAILED(result)) {
                error = result;
            }
        }
    }
    EnumWindows(Visit, reinterpret_cast<LPARAM>(this));
    return error;
}

/// Stops Explorer appearance tracking and restores the recorded window state.
HRESULT ExplorerAppearanceController::Stop() {
    if (eventHook) {
        UnhookWinEvent(eventHook);
        eventHook = nullptr;
    }
    if (currentController == this) {
        currentController = nullptr;
    }
    HRESULT result = S_OK;
    bool patcher = ExplorerPatcherInstalled();
    for (const ExplorerWindowState& state : windows) {
        if (IsWindow(state.window)) {
            HRESULT restored = SetExplorerFlags(state.window, patcher ? state.previousFlags : 0);
            if (FAILED(restored)) {
                result = restored;
            }
        }
    }
    windows.clear();
    enabled = false;
    return result;
}

/// Recovers the previous Explorer appearance integration state.
HRESULT ExplorerAppearanceController::Recover() {
    return S_OK;
}

/// Returns whether Explorer title-and-icon hiding is requested.
bool ExplorerAppearanceController::IsEnabled() const {
    return enabled;
}

/// Returns the number of tracked Explorer windows.
size_t ExplorerAppearanceController::GetWindowCount() const {
    return windows.size();
}

/// Returns the latest Explorer appearance operation result.
HRESULT ExplorerAppearanceController::GetLastError() const {
    return error;
}

/// Stops the owned switcher process and releases its handles.
WindowSwitcherController::~WindowSwitcherController() {
    HRESULT result = Stop();
    if (FAILED(result)) {
        OutputDebugStringW(L"Pilox could not restore the previous window switcher.\n");
    }
}

/// Closes the owned switcher process and synchronization handles.
void WindowSwitcherController::Release() {
    if (status) {
        UnmapViewOfFile(status);
    }
    CloseHandle(mapping);
    CloseHandle(ready);
    CloseHandle(stop);
    CloseHandle(process);
    status = nullptr;
    mapping = nullptr;
    ready = nullptr;
    stop = nullptr;
    process = nullptr;
    enabled = false;
}

/// Starts the bundled switcher host and establishes its lifetime connection.
HRESULT WindowSwitcherController::Start() {
    HRESULT result = payload.Prepare();
    if (FAILED(result)) {
        return result;
    }
    TaskbarIpcSecurity security;
    result = security.Initialize();
    if (FAILED(result)) {
        return result;
    }
    PROCESS_INFORMATION child{};
    result = payload.StartWindowSwitcher(child);
    if (FAILED(result)) {
        return result;
    }
    process = child.hProcess;
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Switcher.%lu.Stop", child.dwProcessId);
    stop = CreateEventW(security.Get(), TRUE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Switcher.%lu.Ready", child.dwProcessId);
    ready = CreateEventW(security.Get(), TRUE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Switcher.%lu.Status", child.dwProcessId);
    mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, security.Get(), PAGE_READWRITE,
        0, sizeof(WindowSwitcherStatus), name);
    if (mapping) {
        status = static_cast<WindowSwitcherStatus*>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS,
            0, 0, sizeof(WindowSwitcherStatus)));
    } else {
        status = nullptr;
    }
    if (!stop || !ready || !status) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        *status = WindowSwitcherStatus{};
        status->ownerProcess = GetCurrentProcessId();
        if (ResumeThread(child.hThread) == static_cast<DWORD>(-1)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    CloseHandle(child.hThread);
    if (FAILED(result)) {
        if (!TerminateProcess(process, ERROR_CANCELLED)) {
            OutputDebugStringW(L"Pilox could not cancel its suspended window switcher.\n");
        }
        Release();
        return result;
    }
    HANDLE handles[]{ ready, process };
    DWORD waited = WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, 10000);
    if (waited != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : ERROR_PROCESS_ABORTED);
    }
    result = InterlockedCompareExchange(&status->result, S_OK, S_OK);
    if (result != S_OK && SUCCEEDED(result)) {
        return E_FAIL;
    }
    return result;
}

/// Starts or stops the switcher according to the requested preference.
HRESULT WindowSwitcherController::SetEnabled(bool value) {
    if (!value) {
        return Stop();
    }
    if (enabled) {
        return S_FALSE;
    }
    if (FindWindowW(SwitcherClass, nullptr)) {
        return HRESULT_FROM_WIN32(ERROR_HOTKEY_ALREADY_REGISTERED);
    }
    HRESULT result = Start();
    if (FAILED(result)) {
        HRESULT restored = Stop();
        if (FAILED(restored)) {
            OutputDebugStringW(L"Pilox window switcher startup rollback failed.\n");
        }
        return result;
    }
    enabled = true;
    return S_OK;
}

/// Requests switcher shutdown and waits for its runtime cleanup.
HRESULT WindowSwitcherController::Stop() {
    if (process) {
        if (!SetEvent(stop)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        DWORD waited = WaitForSingleObject(process, 10000);
        if (waited != WAIT_OBJECT_0) {
            return HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
        }
    }
    Release();
    return S_OK;
}

/// Checks the running switcher and updates its recorded status.
HRESULT WindowSwitcherController::Refresh() {
    if (!process || WaitForSingleObject(process, 0) == WAIT_TIMEOUT) {
        return S_OK;
    }
    DWORD code = 0;
    BOOL queried = GetExitCodeProcess(process, &code);
    HRESULT result = queried ? static_cast<HRESULT>(code) : HRESULT_FROM_WIN32(GetLastError());
    HRESULT restored = Stop();
    if (FAILED(restored)) {
        return restored;
    }
    if (FAILED(result)) {
        return result;
    }
    return HRESULT_FROM_WIN32(ERROR_PROCESS_ABORTED);
}

/// Returns whether the switcher is currently requested.
bool WindowSwitcherController::IsEnabled() const {
    return enabled;
}

/// Stores one typed value used by Start-menu integration.
static HRESULT WriteStartSetting(const wchar_t* name, DWORD type, const void* value, DWORD size) {
    return HRESULT_FROM_WIN32(WriteSettingsValue(StartSettingsPath, name, type, value, size));
}

/// Stores the requested Start-menu enablement state.
static HRESULT WriteStartSwitch(bool value) {
    DWORD data = value ? 1 : 0;
    return WriteStartSetting(L"StartMenuEnabled", REG_DWORD, &data, sizeof(data));
}

/// Reads the initialization result published by the Start-menu hook.
static HRESULT ReadStartHookStatus() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS status = ReadSettingsValue(HKEY_CURRENT_USER, StartSettingsPath, L"StartMenuStatus",
        RRF_RT_REG_DWORD, nullptr, &value, &size);
    if (status == ERROR_SUCCESS) {
        return static_cast<HRESULT>(value);
    }
    return HRESULT_FROM_WIN32(status);
}

/// Stores a path used by Start-menu installation or restoration.
static HRESULT WriteStartPath(const wchar_t* name, const std::wstring& value) {
    DWORD size = static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t));
    return WriteStartSetting(name, REG_SZ, value.c_str(), size);
}

/// Reads a path recorded by Start-menu installation.
static HRESULT ReadStartPath(const wchar_t* name, std::wstring& value) {
    std::wstring buffer(32768, L'\0');
    DWORD size = static_cast<DWORD>(buffer.size() * sizeof(wchar_t));
    LSTATUS status = ReadSettingsValue(HKEY_CURRENT_USER, StartSettingsPath, name, RRF_RT_REG_SZ, nullptr,
        buffer.data(), &size);
    if (status == ERROR_SUCCESS) {
        value = buffer.c_str();
    }
    return HRESULT_FROM_WIN32(status);
}

/// Stops the selected Start-menu host process.
static HRESULT StopStartProcess(const PROCESSENTRY32W& entry, const std::wstring& expectedPath,
        DWORD session) {
    DWORD processSession = 0;
    if (!ProcessIdToSessionId(entry.th32ProcessID, &processSession) || processSession != session) {
        return S_FALSE;
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_TERMINATE | SYNCHRONIZE,
        FALSE, entry.th32ProcessID);
    if (!process) {
        DWORD error = GetLastError();
        if (error == ERROR_INVALID_PARAMETER) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    std::wstring image(32768, L'\0');
    DWORD size = static_cast<DWORD>(image.size());
    HRESULT status = S_OK;
    if (!QueryFullProcessImageNameW(process, 0, image.data(), &size)) {
        status = HRESULT_FROM_WIN32(GetLastError());
    } else if (_wcsicmp(image.c_str(), expectedPath.c_str()) != 0) {
        status = HRESULT_FROM_WIN32(ERROR_INVALID_OWNER);
    } else if (!TerminateProcessWithoutDialog(process, 0)) {
        status = HRESULT_FROM_WIN32(GetLastError());
    } else if (WaitForSingleObject(process, 3000) != WAIT_OBJECT_0) {
        status = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    CloseHandle(process);
    return status;
}

/// Stops the matching Start-menu hosts before changing their local integration.
static HRESULT StopStartHosts(const std::wstring& hostDirectory) {
    DWORD session = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    HRESULT status = S_OK;
    BOOL available = Process32FirstW(snapshot, &entry);
    while (available) {
        if (_wcsicmp(entry.szExeFile, StartHostName) == 0) {
            std::wstring expected = hostDirectory + L"\\" + StartHostName;
            HRESULT stopped = StopStartProcess(entry, expected, session);
            if (FAILED(stopped)) {
                status = stopped;
                break;
            }
        }
        available = Process32NextW(snapshot, &entry);
    }
    CloseHandle(snapshot);
    return status;
}

/// Replaces the local Start-menu proxy with the supplied file.
static HRESULT ReplaceStartProxy(const std::wstring& host, const std::wstring& source,
        const std::wstring& target, bool remove) {
    HRESULT status = S_OK;
    for (int attempt = 0; attempt < 10; ++attempt) {
        status = StopStartHosts(host);
        if (FAILED(status)) {
            return status;
        }
        BOOL written;
        if (remove) {
            written = DeleteFileW(target.c_str());
        } else {
            written = CopyFileW(source.c_str(), target.c_str(), FALSE);
        }
        if (written) {
            return S_OK;
        }
        DWORD error = GetLastError();
        if (error != ERROR_SHARING_VIOLATION && error != ERROR_ACCESS_DENIED) {
            return HRESULT_FROM_WIN32(error);
        }
        status = HRESULT_FROM_WIN32(error);
        Sleep(50);
    }
    return status;
}

/// Stops the previous Start host before extracting bundled payloads and resolving backup paths.
HRESULT StartMenuController::Prepare() {
    SYSTEM_INFO system{};
    GetNativeSystemInfo(&system);
    if (system.wProcessorArchitecture != PROCESSOR_ARCHITECTURE_AMD64) {
        return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
    }
    wchar_t windows[MAX_PATH]{};
    if (!GetWindowsDirectoryW(windows, ARRAYSIZE(windows))) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    hostDirectory = std::wstring(windows) + StartHostDirectory;
    std::wstring executable = hostDirectory + L"\\" + StartHostName;
    if (GetFileAttributesW(executable.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT status = WriteStartSwitch(false);
    if (SUCCEEDED(status)) {
        status = StopStartHosts(hostDirectory);
    }
    if (SUCCEEDED(status)) {
        status = payload.Prepare();
    }
    if (FAILED(status)) {
        return status;
    }
    std::wstring root = payload.Directory();
    backupPath = root + L"\\PreviousWincorlib.dll";
    integration.Initialize(hostDirectory, root);
    return S_OK;
}

/// Starts native Start symbol preparation in the existing helper without blocking the controller.
static HRESULT BeginStartSymbolCache(HANDLE& process) {
    ShellPayload payload;
    HRESULT result = payload.Prepare();
    if (FAILED(result)) {
        return result;
    }
    std::wstring executable = payload.Directory() + L"\\PiloxShellHost.exe";
    std::wstring command = L"\"" + executable + L"\" --start-symbols";
    std::vector<wchar_t> arguments(command.begin(), command.end());
    arguments.push_back(L'\0');
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION child{};
    if (!CreateProcessW(executable.c_str(), arguments.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
            nullptr, payload.Directory().c_str(), &startup, &child)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(child.hThread);
    process = child.hProcess;
    return S_OK;
}

/// Records the previous local proxy and enables the bundled Start-menu integration.
HRESULT StartMenuController::Install(bool waitForHook) {
    std::wstring proxy = hostDirectory + L"\\wincorlib.dll";
    std::wstring source = payload.Directory() + L"\\wincorlib.dll";
    std::wstring previousInstallation;
    HRESULT previous = ReadStartPath(L"StartInstalledProxy", previousInstallation);
    if (SUCCEEDED(previous)) {
        DWORD attributes = GetFileAttributesW(proxy.c_str());
        HRESULT ours = CompareStartFiles(proxy, previousInstallation);
        bool absent = attributes == INVALID_FILE_ATTRIBUTES
            && ours == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND);
        if (SUCCEEDED(ours) || absent) {
            HRESULT restored = Restore();
            if (FAILED(restored)) {
                return restored;
            }
        }
    }
    DWORD original = GetFileAttributesW(proxy.c_str()) != INVALID_FILE_ATTRIBUTES ? 1 : 0;
    if (original && !CopyFileW(proxy.c_str(), backupPath.c_str(), FALSE)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT status = WriteStartSetting(L"StartOriginalProxyPresent", REG_DWORD, &original, sizeof(original));
    if (SUCCEEDED(status)) {
        status = WriteStartPath(L"StartInstalledProxy", source);
    }
    if (SUCCEEDED(status)) {
        status = WriteStartPath(L"StartPayloadPath", payload.Directory());
    }
    if (SUCCEEDED(status)) {
        DWORD pending = static_cast<DWORD>(E_PENDING);
        status = WriteStartSetting(L"StartMenuStatus", REG_DWORD, &pending, sizeof(pending));
    }
    if (SUCCEEDED(status)) {
        status = StopStartHosts(hostDirectory);
    }
    if (SUCCEEDED(status)) {
        status = integration.Enable();
    }
    std::wstring runtime = hostDirectory + L"\\PiloxStartRuntime.dll";
    std::wstring runtimeSource = payload.Directory() + L"\\PiloxStartRuntime.dll";
    if (SUCCEEDED(status)) {
        if (GetFileAttributesW(runtime.c_str()) != INVALID_FILE_ATTRIBUTES) {
            status = CompareStartFiles(runtime, runtimeSource);
        } else if (!CopyFileW(runtimeSource.c_str(), runtime.c_str(), TRUE)) {
            status = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    if (SUCCEEDED(status)) {
        status = ReplaceStartProxy(hostDirectory, source, proxy, false);
    }
    if (SUCCEEDED(status)) {
        status = integration.Activate();
    }
    if (SUCCEEDED(status)) {
        status = WriteStartSwitch(true);
    }
    if (SUCCEEDED(status)) {
        status = StopStartHosts(hostDirectory);
    }
    if (SUCCEEDED(status) && waitForHook) {
        status = PrepareStartMenuHost();
    }
    if (FAILED(status)) {
        RollBackInstallation();
    }
    return status;
}

/// Rolls back Start-menu integration after an installation or activation failure.
void StartMenuController::RollBackInstallation() {
    HRESULT status = Restore();
    if (SUCCEEDED(status)) {
        enabled = false;
    } else {
        OutputDebugStringW(L"Pilox Start could not roll back its failed installation.\n");
    }
}

/// Restores the previous local proxy and recorded Start-menu integration state.
HRESULT StartMenuController::Restore() {
    HRESULT status = WriteStartSwitch(false);
    if (FAILED(status)) {
        return status;
    }
    std::wstring installed;
    status = ReadStartPath(L"StartInstalledProxy", installed);
    if (status == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
        HRESULT integrated = integration.Restore();
        HRESULT released = ReleaseRuntime();
        if (FAILED(integrated)) {
            return integrated;
        }
        return released;
    }
    if (FAILED(status)) {
        return status;
    }
    std::wstring proxy = hostDirectory + L"\\wincorlib.dll";
    if (GetFileAttributesW(proxy.c_str()) == INVALID_FILE_ATTRIBUTES) {
        HRESULT integrated = integration.Restore();
        HRESULT released = ReleaseRuntime();
        if (FAILED(integrated)) {
            return integrated;
        }
        return released;
    }
    status = CompareStartFiles(proxy, installed);
    if (FAILED(status)) {
        HRESULT original = CompareStartFiles(proxy, backupPath);
        HRESULT restored = integration.Restore();
        if (SUCCEEDED(original)) {
            HRESULT released = ReleaseRuntime();
            if (FAILED(restored)) {
                return restored;
            }
            return released;
        }
        if (FAILED(restored)) {
            return restored;
        }
        return status;
    }
    DWORD original = 0;
    DWORD size = sizeof(original);
    LSTATUS read = ReadSettingsValue(HKEY_CURRENT_USER, StartSettingsPath, L"StartOriginalProxyPresent",
        RRF_RT_REG_DWORD, nullptr, &original, &size);
    if (read != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(read);
    }
    if (original && IsStartExplorerPatcherFile(backupPath) && !IsStartExplorerPatcherInstalled()) {
        original = 0;
    }
    status = DismissStartMenuHost();
    if (FAILED(status)) {
        return status;
    }
    status = integration.Restore();
    if (FAILED(status)) {
        return status;
    }
    status = ReplaceStartProxy(hostDirectory, backupPath, proxy, original == 0);
    if (FAILED(status)) {
        return status;
    }
    return ReleaseRuntime();
}

/// Releases an outstanding Start symbol helper when the controller is destroyed.
StartMenuController::~StartMenuController() {
    HRESULT result = StopSymbols();
    if (FAILED(result)) {
        wchar_t message[128]{};
        swprintf_s(message, L"Pilox could not stop Start symbol preparation: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Stops only this controller's symbol helper and releases its process handle.
HRESULT StartMenuController::StopSymbols() {
    if (!symbolProcess) {
        return S_OK;
    }
    HRESULT result = S_OK;
    DWORD waited = WaitForSingleObject(symbolProcess, 0);
    if (waited == WAIT_TIMEOUT) {
        BOOL stopped = TerminateProcess(symbolProcess, ERROR_CANCELLED);
        DWORD error = GetLastError();
        if (!stopped && WaitForSingleObject(symbolProcess, 0) != WAIT_OBJECT_0) {
            result = HRESULT_FROM_WIN32(error);
        } else {
            waited = WaitForSingleObject(symbolProcess, 5000);
            if (waited != WAIT_OBJECT_0) {
                result = HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
            }
        }
    } else if (waited != WAIT_OBJECT_0) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    if (!CloseHandle(symbolProcess) && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    symbolProcess = nullptr;
    symbolDeadline = 0;
    return result;
}

/// Starts another requested symbol attempt while retaining its last recoverable failure.
HRESULT StartMenuController::BeginSymbols() {
    startupDeadline = 0;
    nextSymbolAttempt = 0;
    HRESULT result = BeginStartSymbolCache(symbolProcess);
    if (FAILED(result)) {
        symbolFailure = result;
        return result;
    }
    symbolDeadline = GetTickCount64() + SymbolPreparationTimeout;
    return S_FALSE;
}

/// Completes background symbol preparation or schedules another attempt after a recoverable failure.
HRESULT StartMenuController::RefreshSymbols() {
    DWORD waited = WaitForSingleObject(symbolProcess, 0);
    if (waited == WAIT_TIMEOUT && GetTickCount64() < symbolDeadline) {
        return S_FALSE;
    }
    HRESULT result = S_OK;
    DWORD code = 0;
    if (waited == WAIT_OBJECT_0) {
        if (GetExitCodeProcess(symbolProcess, &code)) {
            result = static_cast<HRESULT>(code);
        } else {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    } else {
        result = HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
    }
    HRESULT stopped = StopSymbols();
    if (SUCCEEDED(result) && FAILED(stopped)) {
        result = stopped;
    }
    if (FAILED(result)) {
        symbolFailure = result;
        if (IsSymbolDownloadFailure(result) || result == HRESULT_FROM_WIN32(ERROR_TIMEOUT)) {
            nextSymbolAttempt = GetTickCount64() + SymbolDownloadRetryInterval;
            return S_FALSE;
        }
        return result;
    }
    symbolFailure = S_OK;
    result = Apply(true, false);
    if (SUCCEEDED(result)) {
        startupDeadline = GetTickCount64() + StartLogonTimeout;
        return S_FALSE;
    }
    return result;
}

/// Applies the requested compact Start-menu preference or defers it until the shell starts.
HRESULT StartMenuController::SetEnabled(bool value, bool atLogon) {
    if (IsEnabled() == value) {
        return S_FALSE;
    }
    if (!value) {
        startupDeadline = 0;
        nextSymbolAttempt = 0;
        symbolFailure = S_OK;
        HRESULT stopped = StopSymbols();
        if (FAILED(stopped)) {
            return stopped;
        }
        if (enabled) {
            return Apply(false, true);
        } else {
            return Recover();
        }
    }
    if (atLogon) {
        startupDeadline = GetTickCount64() + StartLogonTimeout;
        return S_FALSE;
    }
    return BeginSymbols();
}

/// Prepares and applies the requested Start-menu integration.
HRESULT StartMenuController::Apply(bool value, bool waitForHook) {
    HRESULT status = Prepare();
    if (SUCCEEDED(status)) {
        status = value ? Install(waitForHook) : Restore();
    }
    if (SUCCEEDED(status)) {
        enabled = value;
    }
    return status;
}

/// Restarts the requested Start-menu integration after stopping its current host.
HRESULT StartMenuController::Restart() const {
    if (!enabled) {
        return S_FALSE;
    }
    DWORD pending = static_cast<DWORD>(E_PENDING);
    HRESULT result = WriteStartSetting(L"StartMenuStatus", REG_DWORD, &pending, sizeof(pending));
    if (SUCCEEDED(result)) {
        result = StopStartHosts(hostDirectory);
    }
    if (SUCCEEDED(result)) {
        result = PrepareStartMenuHost();
    }
    return result;
}

/// Stops the compact Start menu and restores the recorded native integration.
HRESULT StartMenuController::Stop() {
    startupDeadline = 0;
    nextSymbolAttempt = 0;
    symbolFailure = S_OK;
    HRESULT stopped = StopSymbols();
    if (FAILED(stopped)) {
        return stopped;
    }
    if (enabled) {
        return SetEnabled(false);
    }
    return Recover();
}

/// Returns whether compact Start-menu integration is requested.
bool StartMenuController::IsEnabled() const {
    return enabled || startupDeadline != 0 || symbolProcess != nullptr || nextSymbolAttempt != 0;
}

/// Checks the Start-menu integration and advances a pending logon activation on the refresh timer.
HRESULT StartMenuController::Refresh(bool timer) {
    if (symbolProcess) {
        if (timer) {
            return RefreshSymbols();
        }
        return S_FALSE;
    }
    if (nextSymbolAttempt) {
        if (timer && GetTickCount64() >= nextSymbolAttempt) {
            return BeginSymbols();
        }
        return S_FALSE;
    }
    if (startupDeadline) {
        if (timer) {
            return RefreshAtLogon();
        } else {
            return S_FALSE;
        }
    }
    if (!enabled) {
        return S_FALSE;
    }
    std::wstring proxy = hostDirectory + L"\\wincorlib.dll";
    if (GetFileAttributesW(proxy.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT status = ReadStartHookStatus();
    if (status == E_PENDING) {
        return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    return status;
}

/// Waits for Explorer at logon and retries prelaunch while the hook is still initializing.
HRESULT StartMenuController::RefreshAtLogon() {
    if (!enabled && GetShellWindow() && FindWindowW(L"Shell_TrayWnd", nullptr)) {
        return BeginSymbols();
    }
    HRESULT status;
    if (enabled) {
        status = ReadStartHookStatus();
    } else {
        status = E_PENDING;
    }
    if (status == E_PENDING) {
        HRESULT launched;
        if (enabled) {
            launched = PrepareStartMenuHost(false);
        } else {
            launched = S_FALSE;
        }
        if (GetTickCount64() < startupDeadline) {
            return S_FALSE;
        }
        if (enabled) {
            status = ReadStartHookStatus();
        } else {
            status = E_PENDING;
        }
        if (status == E_PENDING) {
            if (FAILED(launched)) {
                status = launched;
            } else {
                status = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            }
        }
    }
    startupDeadline = 0;
    if (enabled && FAILED(status)) {
        RollBackInstallation();
    }
    return status;
}

/// Recovers the previously recorded Start-menu integration state.
HRESULT StartMenuController::Recover() {
    DWORD active = 0;
    DWORD size = sizeof(active);
    LSTATUS status = ReadSettingsValue(HKEY_CURRENT_USER, StartSettingsPath, L"StartIntegrationActive",
        RRF_RT_REG_DWORD, nullptr, &active, &size);
    if (status == ERROR_FILE_NOT_FOUND || status == ERROR_PATH_NOT_FOUND) {
        return S_FALSE;
    }
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    if (!active) {
        wchar_t windows[MAX_PATH]{};
        if (!GetWindowsDirectoryW(windows, ARRAYSIZE(windows))) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        std::wstring runtime = std::wstring(windows) + StartHostDirectory + L"\\PiloxStartRuntime.dll";
        if (GetFileAttributesW(runtime.c_str()) == INVALID_FILE_ATTRIBUTES) {
            DWORD error = GetLastError();
            if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
                return S_FALSE;
            }
            return HRESULT_FROM_WIN32(error);
        }
    }
    HRESULT prepared = Prepare();
    if (SUCCEEDED(prepared)) {
        return Restore();
    }
    return prepared;
}

/// Releases the Start-menu runtime connection and owned handles.
HRESULT StartMenuController::ReleaseRuntime() {
    std::wstring runtime = hostDirectory + L"\\PiloxStartRuntime.dll";
    DWORD attributes = GetFileAttributesW(runtime.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES) {
        const DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    std::wstring source = payload.Directory() + L"\\PiloxStartRuntime.dll";
    HRESULT status = CompareStartFiles(runtime, source);
    if (FAILED(status)) {
        return status;
    }
    status = StopStartHosts(hostDirectory);
    if (FAILED(status)) {
        return status;
    }
    if (DeleteFileW(runtime.c_str())) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(GetLastError());
}

/// Records one native integration value before it is changed.
static HRESULT SaveIntegrationValue(const wchar_t* name, DWORD value) {
    return HRESULT_FROM_WIN32(WriteSettingsValue(IntegrationSettings, name, REG_DWORD,
        &value, sizeof(value)));
}

/// Reads a previously recorded integration value for restoration.
static HRESULT ReadIntegrationValue(const wchar_t* name, DWORD& value) {
    DWORD size = sizeof(value);
    LSTATUS status = ReadSettingsValue(HKEY_CURRENT_USER, IntegrationSettings, name, RRF_RT_REG_DWORD,
        nullptr, &value, &size);
    return HRESULT_FROM_WIN32(status);
}

/// Applies the requested shell Start-menu mode.
static HRESULT SetShellStartMode(bool present, DWORD value) {
    HKEY key = nullptr;
    LSTATUS status = RegCreateKeyExW(HKEY_CURRENT_USER, AdvancedSettings, 0, nullptr, 0, KEY_SET_VALUE,
        nullptr, &key, nullptr);
    if (status == ERROR_SUCCESS) {
        if (present) {
            status = RegSetValueExW(key, L"Start_ShowClassicMode", 0, REG_DWORD,
                reinterpret_cast<const BYTE*>(&value), sizeof(value));
        } else {
            status = RegDeleteValueW(key, L"Start_ShowClassicMode");
            if (status == ERROR_FILE_NOT_FOUND) {
                status = ERROR_SUCCESS;
            }
        }
        RegCloseKey(key);
    }
    return HRESULT_FROM_WIN32(status);
}

/// Records the previous shell Start-menu mode.
static HRESULT SaveShellStartMode() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS read = ReadSettingsValue(HKEY_CURRENT_USER, AdvancedSettings, L"Start_ShowClassicMode",
        RRF_RT_REG_DWORD, nullptr, &value, &size);
    if (read != ERROR_SUCCESS && read != ERROR_FILE_NOT_FOUND && read != ERROR_PATH_NOT_FOUND) {
        return HRESULT_FROM_WIN32(read);
    }
    HRESULT status = SaveIntegrationValue(L"StartOriginalModePresent", read == ERROR_SUCCESS ? 1 : 0);
    if (SUCCEEDED(status)) {
        status = SaveIntegrationValue(L"StartOriginalMode", value);
    }
    return status;
}

/// Records the native Start host and payload directories used by integration.
void StartMenuIntegration::Initialize(const std::wstring& host, const std::wstring& suppliedBackup) {
    hostDirectory = host;
    backupDirectory = suppliedBackup;
}

/// Applies and records the native integration needed by the compact Start menu.
HRESULT StartMenuIntegration::Enable() const {
    HRESULT status = SaveShellStartMode();
    if (FAILED(status)) {
        return status;
    }
    status = SaveIntegrationValue(L"StartIntegrationActive", 1);
    if (FAILED(status)) {
        return status;
    }
    std::wstring module = hostDirectory + L"\\dxgi.dll";
    std::wstring staged = hostDirectory + L"\\PiloxPreviousDxgi.dll";
    std::wstring backup = backupDirectory + L"\\PreviousDxgi.dll";
    if (IsStartExplorerPatcherFile(module)) {
        if (GetFileAttributesW(staged.c_str()) != INVALID_FILE_ATTRIBUTES) {
            return HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);
        }
        if (!CopyFileW(module.c_str(), backup.c_str(), FALSE)
                || !MoveFileExW(module.c_str(), staged.c_str(), MOVEFILE_WRITE_THROUGH)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    return S_OK;
}

/// Restores native integration values previously recorded by this object.
HRESULT StartMenuIntegration::Restore() const {
    DWORD active = 0;
    HRESULT status = ReadIntegrationValue(L"StartIntegrationActive", active);
    if (status == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
        return S_FALSE;
    }
    if (FAILED(status)) {
        return status;
    }
    if (!active) {
        return S_FALSE;
    }
    DWORD present = 0;
    DWORD value = 0;
    status = ReadIntegrationValue(L"StartOriginalModePresent", present);
    if (SUCCEEDED(status)) {
        status = ReadIntegrationValue(L"StartOriginalMode", value);
    }
    if (SUCCEEDED(status)) {
        status = SetShellStartMode(present != 0, value);
    }
    std::wstring module = hostDirectory + L"\\dxgi.dll";
    std::wstring staged = hostDirectory + L"\\PiloxPreviousDxgi.dll";
    std::wstring backup = backupDirectory + L"\\PreviousDxgi.dll";
    if (SUCCEEDED(status) && GetFileAttributesW(staged.c_str()) != INVALID_FILE_ATTRIBUTES) {
        status = CompareStartFiles(staged, backup);
        if (SUCCEEDED(status)) {
            if (!IsStartExplorerPatcherInstalled() || IsStartExplorerPatcherFile(module)) {
                if (!DeleteFileW(staged.c_str())) {
                    status = HRESULT_FROM_WIN32(GetLastError());
                }
            } else if (GetFileAttributesW(module.c_str()) == INVALID_FILE_ATTRIBUTES) {
                if (!MoveFileExW(staged.c_str(), module.c_str(), MOVEFILE_WRITE_THROUGH)) {
                    status = HRESULT_FROM_WIN32(GetLastError());
                }
            } else {
                status = HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);
            }
        }
    }
    if (SUCCEEDED(status)) {
        status = SaveIntegrationValue(L"StartIntegrationActive", 0);
    }
    return status;
}

/// Requests activation of the selected Start-menu experience.
HRESULT StartMenuIntegration::Activate() {
    return SetShellStartMode(true, 1);
}

/// Recognizes a window belonging to the selected Start-menu host.
static bool IsStartHostWindow(HWND window) {
    DWORD id = 0;
    GetWindowThreadProcessId(window, &id);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, id);
    if (!process) {
        return false;
    }
    std::wstring image(32768, L'\0');
    DWORD length = static_cast<DWORD>(image.size());
    BOOL queried = QueryFullProcessImageNameW(process, 0, image.data(), &length);
    CloseHandle(process);
    const wchar_t* name = wcsrchr(image.c_str(), L'\\');
    return queried && name && _wcsicmp(name, L"\\StartMenuExperienceHost.exe") == 0;
}

/// Waits for a usable Start-menu host window or an operation timeout.
static HRESULT WaitForStartMenuHost() {
    ULONGLONG deadline = GetTickCount64() + 5000;
    while (GetTickCount64() < deadline) {
        HRESULT status = ReadStartHookStatus();
        if (status == E_PENDING) {
            Sleep(50);
            continue;
        }
        if (FAILED(status)) {
            return status;
        }
        HWND window = nullptr;
        while (true) {
            window = FindWindowExW(nullptr, window, L"Windows.UI.Core.CoreWindow", nullptr);
            if (!window) {
                break;
            }
            if (IsStartHostWindow(window)) {
                DWORD_PTR ignored = 0;
                if (SendMessageTimeoutW(window, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 500, &ignored)) {
                    return S_OK;
                }
            }
        }
        Sleep(50);
    }
    return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
}

/// Performs the requested operation on the matching Start-menu host.
static HRESULT OperateStartMenuHost(bool prepare) {
    Microsoft::WRL::ComPtr<IServiceProvider> services;
    HRESULT status = CoCreateInstance(StartImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
        IID_PPV_ARGS(&services));
    Microsoft::WRL::ComPtr<IStartMenuLauncher> launcher;
    if (SUCCEEDED(status)) {
        status = services->QueryService(StartLauncherService, IID_PPV_ARGS(&launcher));
    }
    if (SUCCEEDED(status)) {
        if (prepare) {
            status = launcher->Prelaunch();
        } else {
            status = launcher->DismissSynchronouslyWithoutTransition();
        }
    }
    return status;
}

/// Starts the native operation used to prepare or dismiss the Start host.
static HRESULT BeginStartMenuOperation(bool prepare) {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized) && initialized != RPC_E_CHANGED_MODE) {
        return initialized;
    }
    HRESULT status = OperateStartMenuHost(prepare);
    if (SUCCEEDED(initialized)) {
        CoUninitialize();
    }
    return status;
}

/// Prelaunches the Start host and optionally waits for confirmation from the hook and host window.
HRESULT PrepareStartMenuHost(bool waitForHook) {
    HRESULT status = BeginStartMenuOperation(true);
    if (SUCCEEDED(status) && waitForHook) {
        return WaitForStartMenuHost();
    }
    return status;
}

/// Dismisses the compact Start-menu host.
HRESULT DismissStartMenuHost() {
    return BeginStartMenuOperation(false);
}
