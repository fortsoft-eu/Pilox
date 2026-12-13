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

#include "VisualStylesHook.h"
#include "EdgeHook.h"
#include "NativePlatform.h"
#include "ControlColors.h"
#include "WindowHeader.h"
#include "SettingsStorage.h"
#include "ExplorerMenu.h"
#include <windows.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <cwchar>
#include <atomic>
#include <dwmapi.h>
#include "MinHook/MinHook.h"
#include <winternl.h>
#include <algorithm>
#include <new>

/// Native directory-query entry points used to filter dot-prefixed files.
using QueryDirectory = NTSTATUS(NTAPI*)(HANDLE file, HANDLE event, PIO_APC_ROUTINE apc, PVOID context,
    PIO_STATUS_BLOCK statusBlock, PVOID buffer, ULONG length, FILE_INFORMATION_CLASS informationClass,
    BOOLEAN singleEntry, PUNICODE_STRING name, BOOLEAN restart);

using QueryDirectoryEx = NTSTATUS(NTAPI*)(HANDLE file, HANDLE event, PIO_APC_ROUTINE apc, PVOID context,
    PIO_STATUS_BLOCK statusBlock, PVOID buffer, ULONG length, FILE_INFORMATION_CLASS informationClass,
    ULONG flags, PUNICODE_STRING name);

/// Owns the balanced module and hook-host process references of a hook watcher.
struct VisualStylesLifetime {
    HWND owner = nullptr;
    HMODULE module = nullptr;
    HANDLE process = nullptr;
    HANDLE ownership = nullptr;
};

/// Controller and dot-file owner windows.
std::atomic<HWND> controllerWindow{ nullptr };
std::atomic<HWND> dotFilesOwner{ nullptr };
static std::atomic<HWND> visualStylesLifetimeOwner{ nullptr };
static std::atomic<HWND> dotFilesRequestedOwner{ nullptr };

/// Window-message, paint and creation hooks.
HHOOK windowHook = nullptr;
HHOOK paintHook = nullptr;
HWINEVENTHOOK creationHook = nullptr;

/// Process that owns the dot-file filtering request.
HANDLE dotFilesOwnerProcess = nullptr;

/// Original and target native directory-query entry points.
QueryDirectory queryDirectoryTarget = nullptr;
QueryDirectory queryDirectoryOriginal = nullptr;
QueryDirectoryEx queryDirectoryExTarget = nullptr;
QueryDirectoryEx queryDirectoryExOriginal = nullptr;

/// Refresh message, hook activation and per-thread recursion state.
UINT refreshMessage = 0;
thread_local bool applyingStyles = false;
bool dotFilesInstalled = false;
std::atomic<bool> dotFilesEnabled{ false };
static std::atomic<bool> dotFilesUpdatePending{ false };
static std::atomic<ULONG> dotFilesUpdateGeneration{ 0 };
static bool explorerMenusInstalled = false;

/// Locks protecting directory filtering and secondary Explorer menu hooks.
SRWLOCK dotFilesLock = SRWLOCK_INIT;
static SRWLOCK explorerMenusLock = SRWLOCK_INIT;

/// Live callback and window-state counts used by process-local hook rundown.
std::atomic<LONG> VisualStylesWindowStates{ 0 };
static std::atomic<LONG> visualStylesCallbacks{ 0 };
static std::atomic<bool> visualStylesWindowChanges{ false };
static std::atomic<bool> visualStylesStopping{ false };
static SRWLOCK visualStylesLifetimeLock = SRWLOCK_INIT;
static std::atomic<bool> visualStylesWatcherRunning{ false };
static std::atomic<bool> visualStylesHosting{ false };
static std::atomic<HRESULT> visualStylesRestoreResult{ S_OK };

/// Process-local hook restoration and lifetime worker declarations.
static HRESULT UpdateExplorerMenuHooks(HWND owner);
static HRESULT StopExplorerMenuHooks();
static BOOL CALLBACK RestoreProcessWindow(HWND window, LPARAM parameter);
static BOOL CALLBACK ResumeProcessWindow(HWND window, LPARAM parameter);
static DWORD WINAPI WatchVisualStylesOwner(void* parameter);
static void RestoreWindowStyles(HWND window);
static HRESULT ApplyDotFilesHooks(HWND owner, bool wait);
static DWORD WINAPI ApplyDeferredDotFilesHooks(void* parameter);
static HRESULT QueueDotFilesUpdate();
static LRESULT CALLBACK RestoreWindowMessage(int code, WPARAM wParam, LPARAM lParam);

/// Process theme and Explorer menu state, in initialization order.
ProcessThemeState processThemeState;
static ExplorerMenu secondaryExplorerMenus;

/// Records entry into a native callback before it can access hook-owned resources.
VisualStylesCallback::VisualStylesCallback() {
    visualStylesCallbacks.fetch_add(1, std::memory_order_acq_rel);
}

/// Records callback completion after its local resources have been released.
VisualStylesCallback::~VisualStylesCallback() {
    visualStylesCallbacks.fetch_sub(1, std::memory_order_acq_rel);
}

/// Returns the registered process-local window-subclass teardown message.
UINT VisualStylesDetachMessage() {
    static UINT message = RegisterWindowMessageW(L"Pilox.VisualStyles.Detach");
    return message;
}

/// Names the architecture-specific controller property holding the hook-host process ID.
static void VisualStylesHostName(wchar_t(&name)[64]) {
    unsigned bits = static_cast<unsigned>(sizeof(void*) * 8);
    swprintf_s(name, VisualStylesHostProcessFormat, bits);
}

/// Returns the published process ID of this architecture's hook host.
static DWORD VisualStylesHostProcess(HWND owner) {
    wchar_t name[64] = {};
    VisualStylesHostName(name);
    return static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(GetPropW(owner, name)));
}

/// Captures the actual hook host so cleanup starts after its hooks have been removed.
static HRESULT ConnectVisualStylesHost(VisualStylesLifetime& lifetime) {
    DWORD processId = VisualStylesHostProcess(lifetime.owner);
    if (!processId) {
        return HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }
    lifetime.process = OpenProcess(SYNCHRONIZE, FALSE, processId);
    if (!lifetime.process) {
        DWORD error = GetLastError();
        return HRESULT_FROM_WIN32(error == ERROR_INVALID_PARAMETER ? ERROR_CANCELLED : error);
    }
    if (VisualStylesHostProcess(lifetime.owner) != processId
            || !GetPropW(lifetime.owner, VisualStylesHostProperty)
            || WaitForSingleObject(lifetime.process, 0) != WAIT_TIMEOUT) {
        return HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }
    return S_OK;
}

/// Grants one generation of the hook exclusive access to this process until rundown completes.
static HRESULT ClaimVisualStylesProcess(VisualStylesLifetime& lifetime) {
    wchar_t legacyName[64] = {};
    swprintf_s(legacyName, L"PiloxVisualStyles%u.dll", static_cast<unsigned>(sizeof(void*) * 8));
    HMODULE legacy = GetModuleHandleW(legacyName);
    if (legacy && legacy != lifetime.module) {
        return HRESULT_FROM_WIN32(ERROR_BUSY);
    }
    wchar_t name[64] = {};
    swprintf_s(name, L"Local\\Pilox.VisualStyles.Process.%lu", GetCurrentProcessId());
    lifetime.ownership = CreateMutexW(nullptr, FALSE, name);
    DWORD error = GetLastError();
    if (!lifetime.ownership) {
        return HRESULT_FROM_WIN32(error);
    }
    return error == ERROR_ALREADY_EXISTS ? HRESULT_FROM_WIN32(ERROR_BUSY) : S_OK;
}

/// Retains an injected module until its hook host exits and process-local cleanup completes.
HRESULT RetainVisualStylesHook(HWND owner) {
    if (VisualStylesHostProcess(owner) == GetCurrentProcessId()) {
        return S_FALSE;
    }
    AcquireSRWLockExclusive(&visualStylesLifetimeLock);
    HRESULT result = S_OK;
    if (visualStylesWatcherRunning && visualStylesLifetimeOwner.load() != owner) {
        result = HRESULT_FROM_WIN32(ERROR_BUSY);
    } else if (visualStylesStopping.load(std::memory_order_acquire)) {
        result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
    } else if (!visualStylesWatcherRunning) {
        VisualStylesLifetime* lifetime = new (std::nothrow) VisualStylesLifetime;
        if (!lifetime) {
            result = E_OUTOFMEMORY;
        } else {
            lifetime->owner = owner;
            result = ConnectVisualStylesHost(*lifetime);
            if (SUCCEEDED(result)
                && !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                    reinterpret_cast<LPCWSTR>(WatchVisualStylesOwner), &lifetime->module)) {
                result = HRESULT_FROM_WIN32(GetLastError());
            }
            if (SUCCEEDED(result)) {
                result = ClaimVisualStylesProcess(*lifetime);
            }
            if (SUCCEEDED(result)) {
                HANDLE worker = CreateThread(nullptr, 0, WatchVisualStylesOwner, lifetime, 0, nullptr);
                if (worker) {
                    visualStylesLifetimeOwner.store(owner);
                    visualStylesWatcherRunning = true;
                    BeginEdgeHooks(owner);
                    CloseHandle(worker);
                } else {
                    result = HRESULT_FROM_WIN32(GetLastError());
                }
            }
            if (FAILED(result)) {
                if (lifetime->ownership) {
                    CloseHandle(lifetime->ownership);
                }
                if (lifetime->process) {
                    CloseHandle(lifetime->process);
                }
                if (lifetime->module) {
                    FreeLibrary(lifetime->module);
                }
                delete lifetime;
            }
        }
    }
    ReleaseSRWLockExclusive(&visualStylesLifetimeLock);
    return result;
}

/// Checks the properties that record this owner's window changes, including parent-only color subclasses.
static bool OwnsWindowStyles(HWND window, HWND owner) {
    return GetPropW(window, VisualStylesAppliedProperty) == owner
        || GetPropW(window, VisualStylesWindowOverrideProperty) == owner
        || GetPropW(window, VisualStylesFrameOverrideProperty) == owner
        || GetPropW(window, WindowHeaderAppliedProperty) == owner
        || GetPropW(window, ControlColorsAttachedProperty) == owner;
}

/// Requests restoration on the owning UI thread only for windows changed by this process.
static BOOL CALLBACK RestoreProcessWindow(HWND window, LPARAM parameter) {
    HWND owner = visualStylesLifetimeOwner.load(std::memory_order_relaxed);
    DWORD processId = 0;
    DWORD threadId = GetWindowThreadProcessId(window, &processId);
    if (owner
            && processId == GetCurrentProcessId()
            && GetPropW(window, VisualStylesRefreshPendingProperty) == owner) {
        RemovePropW(window, VisualStylesRefreshPendingProperty);
    }
    if (owner && processId == GetCurrentProcessId() && OwnsWindowStyles(window, owner)) {
        HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, RestoreWindowMessage, nullptr, threadId);
        if (hook) {
            DWORD_PTR result = 0;
            SetLastError(ERROR_SUCCESS);
            if (!SendMessageTimeoutW(window, VisualStylesDetachMessage(), 0, 0,
                    SMTO_ABORTIFHUNG | SMTO_BLOCK, 200, &result)) {
                DWORD error = GetLastError();
                if (OwnsWindowStyles(window, owner)) {
                    visualStylesRestoreResult.store(HRESULT_FROM_WIN32(error ? error : ERROR_TIMEOUT));
                }
            }
            if (!UnhookWindowsHookEx(hook)) {
                visualStylesRestoreResult.store(HRESULT_FROM_WIN32(GetLastError()));
            }
        } else {
            DWORD error = GetLastError();
            if (OwnsWindowStyles(window, owner)) {
                visualStylesRestoreResult.store(HRESULT_FROM_WIN32(error));
            }
        }
    }
    if (!parameter) {
        EnumChildWindows(window, RestoreProcessWindow, 1);
    }
    return TRUE;
}

/// Queues the new owner's settings after an interrupted teardown or controller replacement.
static BOOL CALLBACK ResumeProcessWindow(HWND window, LPARAM parameter) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (processId == GetCurrentProcessId()) {
        PostMessageW(window, RegisterWindowMessageW(VisualStylesRefreshMessage),
            static_cast<WPARAM>(parameter), 0);
    }
    return TRUE;
}

/// Removes process hooks and subclasses, then releases the module from outside every callback.
static DWORD WINAPI WatchVisualStylesOwner(void* parameter) {
    VisualStylesLifetime* lifetime = static_cast<VisualStylesLifetime*>(parameter);
    if (WaitForSingleObject(lifetime->process, INFINITE) == WAIT_FAILED) {
        OutputDebugStringW(L"Pilox could not wait for its visual-style hook host.\r\n");
    }
    AcquireSRWLockExclusive(&visualStylesLifetimeLock);
    visualStylesStopping.store(true, std::memory_order_release);
    ReleaseSRWLockExclusive(&visualStylesLifetimeLock);
    HRESULT directories = ApplyDotFilesHooks(nullptr, true);
    HRESULT menus = StopExplorerMenuHooks();
    HRESULT edge = StopEdgeHooks();
    visualStylesRestoreResult.store(S_OK);
    while (true) {
        if (visualStylesWindowChanges.exchange(false)
                || VisualStylesWindowStates.load(std::memory_order_acquire)
                || FAILED(visualStylesRestoreResult.load())) {
            visualStylesRestoreResult.store(S_OK);
            EnumWindows(RestoreProcessWindow, 0);
        }
        if (SUCCEEDED(directories)
                && SUCCEEDED(menus)
                && SUCCEEDED(edge)
                && SUCCEEDED(visualStylesRestoreResult.load())
                && !VisualStylesWindowStates.load(std::memory_order_acquire)
                && !visualStylesCallbacks.load(std::memory_order_acquire)
                && !visualStylesWindowChanges.load(std::memory_order_acquire)) {
            if (RetainsEdgeHooks()) {
                break;
            }
            MH_STATUS released = MH_Uninitialize();
            if (released == MH_OK || released == MH_ERROR_NOT_INITIALIZED) {
                break;
            }
            OutputDebugStringW(L"Pilox could not release its native hook allocator.\r\n");
        }
        if (FAILED(edge)) {
            edge = StopEdgeHooks();
        }
        if (FAILED(directories)) {
            directories = ApplyDotFilesHooks(nullptr, true);
        }
        if (FAILED(menus)) {
            menus = StopExplorerMenuHooks();
        }
        Sleep(10);
    }
    processThemeState.Apply(false);
    AcquireSRWLockExclusive(&visualStylesLifetimeLock);
    CloseHandle(lifetime->ownership);
    visualStylesWatcherRunning = false;
    visualStylesLifetimeOwner.store(nullptr);
    controllerWindow.store(nullptr, std::memory_order_relaxed);
    visualStylesStopping.store(false, std::memory_order_release);
    ReleaseSRWLockExclusive(&visualStylesLifetimeLock);
    HWND nextOwner = FindWindowW(L"Pilox.Controller", nullptr);
    if (nextOwner && GetPropW(nextOwner, VisualStylesHostProperty) && VisualStylesHostProcess(nextOwner)) {
        EnumWindows(ResumeProcessWindow, reinterpret_cast<LPARAM>(nextOwner));
    }
    HMODULE module = lifetime->module;
    CloseHandle(lifetime->process);
    delete lifetime;
    MSG message = {};
    PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    if (!PostThreadMessageW(GetCurrentThreadId(), WM_NULL, 0, 0)) {
        OutputDebugStringW(L"Pilox could not queue its final hook-cache cleanup.\r\n");
    }
    PeekMessageW(&message, nullptr, WM_NULL, WM_NULL, PM_REMOVE);
    FreeLibraryAndExitThread(module, 0);
}

/// Installs or removes the process directory-query hooks used by dot-file filtering.
static void ApplyDirectoryHooks() {
    if (controllerWindow) {
        HRESULT result = UpdateDotFilesHooks(controllerWindow);
        if (FAILED(result)) {
            SetPropW(controllerWindow, DotFilesErrorProperty,
                reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(result)));
        }
    }
}

/// Returns the registered message used to refresh Pilox hook state.
static UINT GetRefreshMessage() {
    static UINT message = RegisterWindowMessageW(VisualStylesRefreshMessage);
    return message;
}

/// Reads the executable filename into the process-local cached buffer.
static const wchar_t* LoadExecutableName(wchar_t* executable, DWORD capacity) {
    if (!GetModuleFileNameW(nullptr, executable, capacity)) {
        return executable;
    }
    const wchar_t* separator = wcsrchr(executable, L'\\');
    if (separator) {
        return separator + 1;
    }
    return executable;
}

/// Returns the executable name used to classify the current process.
static const wchar_t* GetExecutableName() {
    static wchar_t executable[MAX_PATH]{};
    static const wchar_t* name = LoadExecutableName(executable, ARRAYSIZE(executable));
    return name;
}

/// Checks whether the hook is running inside explorer.exe.
static bool IsExplorerProcess() {
    return lstrcmpiW(GetExecutableName(), L"explorer.exe") == 0;
}

/// Updates the process Explorer-menu hooks from the active controller state.
static HRESULT UpdateExplorerMenuHooks(HWND owner) {
    if (!IsExplorerProcess()) {
        return S_FALSE;
    }
    DWORD shellProcess = 0;
    GetWindowThreadProcessId(GetShellWindow(), &shellProcess);
    if (!shellProcess || shellProcess == GetCurrentProcessId()) {
        return S_FALSE;
    }
    if (!TryAcquireSRWLockExclusive(&explorerMenusLock)) {
        return S_FALSE;
    }
    bool enabled = IsWindow(owner)
        && GetPropW(owner, VisualStylesHostProperty)
        && GetPropW(owner, ExplorerMenusEnabledProperty);
    HRESULT result = S_FALSE;
    if (!explorerMenusInstalled && enabled) {
        result = RetainVisualStylesHook(owner);
        if (SUCCEEDED(result)) {
            result = secondaryExplorerMenus.Start(true, owner);
            explorerMenusInstalled = SUCCEEDED(result);
        }
    } else if (explorerMenusInstalled) {
        result = secondaryExplorerMenus.SetEnabled(enabled, owner);
    }
    ReleaseSRWLockExclusive(&explorerMenusLock);
    if (FAILED(result)) {
        SetPropW(owner, ExplorerMenusErrorProperty, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(result)));
    }
    return result;
}

/// Restores Explorer imports on the lifetime worker after all import callbacks finish.
static HRESULT StopExplorerMenuHooks() {
    AcquireSRWLockExclusive(&explorerMenusLock);
    HRESULT result = secondaryExplorerMenus.Stop();
    if (SUCCEEDED(result)) {
        explorerMenusInstalled = false;
    }
    ReleaseSRWLockExclusive(&explorerMenusLock);
    return result;
}

/// Checks whether the hook is running inside Total Commander.
static bool IsTotalCommanderProcess() {
    const wchar_t* name = GetExecutableName();
    return lstrcmpiW(name, L"TOTALCMD64.EXE") == 0 || lstrcmpiW(name, L"TOTALCMD.EXE") == 0;
}

/// Filters native windows eligible for the experimental visual-style change.
static bool IsNativeThemeTarget(HWND window) {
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

/// Applies or restores the selected window theme while reporting whether its state changed.
static bool ApplyWindowTheme(HWND window, HWND owner, bool enabled, bool& changed, bool force = false) {
    bool overridden = GetPropW(window, VisualStylesWindowOverrideProperty) == owner;
    bool themed = GetWindowTheme(window) != nullptr;
    if (enabled && !overridden && !themed) {
        HTHEME theme = OpenThemeData(window, L"WINDOW");
        themed = theme != nullptr;
        if (theme) {
            CloseThemeData(theme);
        }
    }
    if (enabled && (themed || force && !overridden)) {
        if (!SetPropW(window, VisualStylesWindowOverrideProperty, owner)) {
            return false;
        }
        if (FAILED(SetWindowTheme(window, L"", L""))) {
            if (!overridden) {
                RemovePropW(window, VisualStylesWindowOverrideProperty);
            }
            return false;
        }
        changed = true;
    } else if (!enabled && overridden) {
        if (FAILED(SetWindowTheme(window, nullptr, nullptr))) {
            return false;
        }
        RemovePropW(window, VisualStylesWindowOverrideProperty);
        changed = true;
    }
    return true;
}

/// Applies the requested process-frame state without changing excluded window categories.
static HRESULT ApplyProcessFrame(HWND window, HWND owner, bool enabled, bool& changed) {
    BOOL rendering = FALSE;
    HRESULT result = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED, &rendering, sizeof(rendering));
    if (FAILED(result)) {
        return result;
    }
    bool overridden = GetPropW(window, VisualStylesFrameOverrideProperty) == owner;
    if (enabled && rendering) {
        if (!SetPropW(window, VisualStylesFrameOverrideProperty, owner)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
        result = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
        if (FAILED(result)) {
            if (!overridden) {
                RemovePropW(window, VisualStylesFrameOverrideProperty);
            }
            return result;
        }
        changed = true;
    } else if (!enabled && overridden) {
        DWMNCRENDERINGPOLICY policy = DWMNCRP_ENABLED;
        if (!rendering) {
            result = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));
            if (FAILED(result)) {
                return result;
            }
        }
        RemovePropW(window, VisualStylesFrameOverrideProperty);
        changed = true;
    }
    return S_OK;
}

/// Restores only the window theme, frame and subclasses previously owned by this hook.
static void RestoreWindowStyles(HWND window) {
    if (!visualStylesStopping.load(std::memory_order_acquire)) {
        return;
    }
    HWND owner = visualStylesLifetimeOwner.load(std::memory_order_relaxed);
    if (!owner) {
        return;
    }
    ClassicControlColors::Restore(window);
    HRESULT result = WindowHeader::Apply(window, owner, WindowHeaderStyle::System);
    bool changed = false;
    if (!ApplyWindowTheme(window, owner, false, changed)) {
        result = E_FAIL;
    }
    if (SUCCEEDED(result) && GetPropW(window, VisualStylesFrameOverrideProperty) == owner) {
        result = ApplyProcessFrame(window, owner, false, changed);
    }
    if (FAILED(result)) {
        visualStylesRestoreResult.store(result);
        return;
    }
    if (GetPropW(window, VisualStylesAppliedProperty) == owner) {
        RemovePropW(window, VisualStylesAppliedProperty);
        changed = true;
    }
    if (GetPropW(window, WindowHeaderAppliedProperty) == owner) {
        RemovePropW(window, WindowHeaderAppliedProperty);
    }
    if (GetPropW(window, VisualStylesRefreshPendingProperty) == owner) {
        RemovePropW(window, VisualStylesRefreshPendingProperty);
    }
    if (changed) {
        RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_ERASE | RDW_NOCHILDREN);
    }
}

/// Runs teardown on the owning UI thread even after the desktop-wide hooks have been removed.
static LRESULT CALLBACK RestoreWindowMessage(int code, WPARAM wParam, LPARAM lParam) {
    VisualStylesCallback callback;
    DWORD previousError = GetLastError();
    if (code == HC_ACTION) {
        const CWPSTRUCT* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
        if (message->message == VisualStylesDetachMessage()) {
            RestoreWindowStyles(message->hwnd);
        }
    }
    SetLastError(previousError);
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

/// Applies the selected hook state to one eligible native window.
static void ApplyWindowStyles(HWND window, UINT message) {
    HWND owner = controllerWindow.load(std::memory_order_relaxed);
    bool processScope = IsTotalCommanderProcess();
    if (owner
            && !applyingStyles
            && IsThemeProcessAllowed(window, IsExplorerProcess())
            && IsClassicWindowAllowed(window)
            && (processScope || IsNativeThemeTarget(window))) {
        DWORD processId = 0;
        DWORD threadId = GetWindowThreadProcessId(window, &processId);
        if (processId == GetCurrentProcessId() && threadId == GetCurrentThreadId()) {
            applyingStyles = true;
            bool enabled = IsWindow(owner)
                && GetPropW(owner, VisualStylesEnabledProperty) != nullptr;
            if (enabled && FAILED(RetainVisualStylesHook(owner))) {
                applyingStyles = false;
                return;
            }
            if (enabled && !IsWindowVisible(GetAncestor(window, GA_ROOT))) {
                applyingStyles = false;
                return;
            }
            bool topLevel = GetAncestor(window, GA_ROOT) == window;
            bool marked = GetPropW(window, VisualStylesAppliedProperty) == owner;
            bool overridden = GetPropW(window, VisualStylesWindowOverrideProperty) == owner;
            bool frameOverridden = GetPropW(window, VisualStylesFrameOverrideProperty) == owner;
            bool headerMarked = GetPropW(window, WindowHeaderAppliedProperty) == owner;
            if (!enabled && !topLevel && !marked && !overridden) {
                applyingStyles = false;
                return;
            }
            WindowHeaderStyle header = static_cast<WindowHeaderStyle>(
                reinterpret_cast<ULONG_PTR>(GetPropW(owner, WindowHeaderStyleProperty)));
            bool headerEnabled = topLevel
                && header != WindowHeaderStyle::System
                && IsWindowVisible(window)
                && (GetWindowLongPtrW(window, GWL_STYLE) & WS_CAPTION) == WS_CAPTION;
            if (!enabled && !headerEnabled && !marked && !overridden && !frameOverridden && !headerMarked) {
                applyingStyles = false;
                return;
            }
            bool changed = processThemeState.Apply(processScope && enabled);
            if (changed) {
                SendMessageW(GetAncestor(window, GA_ROOT), WM_THEMECHANGED, 0, 0);
            }
            bool applied = true;
            HRESULT frameResult = S_OK;
            if (processScope) {
                if (topLevel) {
                    if (!headerEnabled && !headerMarked && (enabled || frameOverridden)) {
                        frameResult = ApplyProcessFrame(window, owner, enabled, changed);
                        applied = SUCCEEDED(frameResult);
                    }
                    if (applied) {
                        applied = ApplyWindowTheme(window, owner, enabled, changed, enabled);
                    }
                }
            } else {
                if (topLevel && !headerEnabled && !headerMarked && frameOverridden) {
                    frameResult = ApplyProcessFrame(window, owner, false, changed);
                    applied = SUCCEEDED(frameResult);
                }
                if (applied) {
                    applied = ApplyWindowTheme(window, owner, enabled, changed);
                }
            }
            if (applied && topLevel && (headerEnabled || headerMarked)) {
                WindowHeaderStyle selected = headerEnabled ? header : WindowHeaderStyle::System;
                frameResult = WindowHeader::Apply(window, owner, selected);
                applied = SUCCEEDED(frameResult);
                changed = changed || frameResult == S_OK;
            }
            if (applied) {
                bool colors = enabled && GetPropW(owner, VisualStylesControlColorsProperty);
                applied = ClassicControlColors::Apply(window, owner, colors, changed);
            }
            if (applied) {
                if (enabled && !marked) {
                    SetPropW(window, VisualStylesAppliedProperty, owner);
                } else if (!enabled && marked) {
                    RemovePropW(window, VisualStylesAppliedProperty);
                }
                if (changed || enabled != marked) {
                    if (window != owner && message != WM_THEMECHANGED && message != WM_NCDESTROY) {
                        if (!changed && (enabled || marked || overridden)) {
                            SendMessageW(window, WM_THEMECHANGED, 0, 0);
                        }
                        UINT redraw = RDW_INVALIDATE | RDW_FRAME;
                        redraw |= enabled || marked ? RDW_ERASE | RDW_ALLCHILDREN : RDW_NOCHILDREN;
                        RedrawWindow(window, nullptr, nullptr, redraw);
                    }
                }
            }
            if (topLevel) {
                if (applied && headerEnabled) {
                    applied = SetPropW(window, WindowHeaderAppliedProperty, owner) != FALSE;
                } else if (applied && !headerEnabled) {
                    RemovePropW(window, WindowHeaderAppliedProperty);
                }
                if (!applied && (headerEnabled || headerMarked)) {
                    HRESULT result = FAILED(frameResult) ? frameResult : E_FAIL;
                    if (!headerMarked) {
                        HRESULT restored = ApplyProcessFrame(window, owner, false, changed);
                        if (FAILED(restored)) {
                            wchar_t rollback[112] = {};
                            swprintf_s(rollback, L"Pilox: Header rollback failed, HRESULT=0x%08lX.\r\n",
                                restored);
                            OutputDebugStringW(rollback);
                        }
                    }
                    SetPropW(owner, WindowHeaderErrorProperty,
                        reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(result)));
                    wchar_t className[64] = {};
                    GetClassNameW(window, className, ARRAYSIZE(className));
                    wchar_t diagnostic[192] = {};
                    swprintf_s(diagnostic, L"Pilox header failed: window=%p class=%s HRESULT=0x%08lX\r\n",
                        window, className, result);
                    OutputDebugStringW(diagnostic);
                }
            }
            visualStylesWindowChanges.store(true, std::memory_order_release);
            applyingStyles = false;
        }
    }
}

/// Applies the selected experimental client-control state to an enumerated child window.
static BOOL CALLBACK ApplyChildStyles(HWND window, LPARAM parameter) {
    HWND owner = controllerWindow.load(std::memory_order_relaxed);
    if (!GetPropW(owner, VisualStylesControlColorsProperty)) {
        ClassicControlColors::Restore(window);
    }
    ApplyWindowStyles(window, static_cast<UINT>(parameter));
    return TRUE;
}

/// Adopts a controller only after the preceding controller's persistent window state is gone.
static bool AdoptVisualStylesController(HWND owner) {
    AcquireSRWLockShared(&visualStylesLifetimeLock);
    bool allowed = (!visualStylesHosting.load(std::memory_order_relaxed) || controllerWindow.load() == owner)
        && (!visualStylesWatcherRunning || visualStylesLifetimeOwner.load() == owner);
    if (allowed) {
        controllerWindow.store(owner, std::memory_order_relaxed);
    }
    ReleaseSRWLockShared(&visualStylesLifetimeLock);
    return allowed;
}

/// Processes the hook refresh request for the supplied native message.
static void HandleHookMessage(HWND window, UINT message, WPARAM parameter) {
    if (message == VisualStylesDetachMessage()) {
        RestoreWindowStyles(window);
        return;
    }
    if (visualStylesStopping.load(std::memory_order_acquire)) {
        return;
    }
    HWND previousOwner = controllerWindow.load(std::memory_order_relaxed);
    if (!IsWindow(previousOwner) || !GetPropW(previousOwner, VisualStylesHostProperty)) {
        HWND owner = FindWindowW(L"Pilox.Controller", nullptr);
        if (owner && GetPropW(owner, VisualStylesHostProperty) && AdoptVisualStylesController(owner)) {
            UpdateExplorerMenuHooks(owner);
        }
    }
    if (message == WM_NCCREATE || message == WM_CONTEXTMENU) {
        UpdateExplorerMenuHooks(controllerWindow.load(std::memory_order_relaxed));
    }
    if (message == WM_NCDESTROY) {
        DotFilesWindowDestroyed(window);
    }
    if (message == GetRefreshMessage()) {
        HWND owner = reinterpret_cast<HWND>(parameter);
        if (IsWindow(owner) && GetPropW(owner, VisualStylesHostProperty)) {
            AdoptVisualStylesController(owner);
        }
    }
    if (message == GetRefreshMessage()) {
        RemovePropW(window, VisualStylesRefreshPendingProperty);
        HWND owner = controllerWindow.load(std::memory_order_relaxed);
        if (!GetPropW(owner, VisualStylesControlColorsProperty)) {
            ClassicControlColors::Restore(window);
        }
        UpdateExplorerMenuHooks(owner);
        ApplyDirectoryHooks();
        bool controls = GetPropW(owner, VisualStylesEnabledProperty)
            || GetPropW(window, VisualStylesAppliedProperty) == owner;
        ApplyWindowStyles(window, message);
        if (controls && GetAncestor(window, GA_ROOT) == window) {
            EnumChildWindows(window, ApplyChildStyles, message);
        }
    } else if (message == WM_THEMECHANGED
            || message == WM_STYLECHANGED
            || message == WM_SHOWWINDOW
            || message == WM_WINDOWPOSCHANGED) {
        if (!applyingStyles) {
            HWND owner = controllerWindow.load(std::memory_order_relaxed);
            if (message == WM_WINDOWPOSCHANGED && GetPropW(window, WindowHeaderAppliedProperty) == owner) {
                return;
            }
            if (IsWindow(owner)
                    && (GetPropW(owner, VisualStylesEnabledProperty)
                        || GetPropW(owner, WindowHeaderStyleProperty)
                            && GetAncestor(window, GA_ROOT) == window)
                    && !GetPropW(window, VisualStylesRefreshPendingProperty)
                    && SetPropW(window, VisualStylesRefreshPendingProperty, owner)) {
                visualStylesWindowChanges.store(true, std::memory_order_release);
                if (!PostMessageW(window, GetRefreshMessage(), reinterpret_cast<WPARAM>(owner), 0)) {
                    RemovePropW(window, VisualStylesRefreshPendingProperty);
                }
            }
        }
    }
}

/// Tracks every injected process, including queues without windows or active appearance features.
static bool TrackVisualStylesCallback() {
    if (visualStylesHosting.load(std::memory_order_relaxed)) {
        return true;
    }
    if (visualStylesWatcherRunning.load(std::memory_order_acquire)) {
        return !visualStylesStopping.load(std::memory_order_acquire);
    }
    HWND owner = FindWindowW(L"Pilox.Controller", nullptr);
    if (!owner || !GetPropW(owner, VisualStylesHostProperty)) {
        return false;
    }
    HRESULT result = RetainVisualStylesHook(owner);
    if (FAILED(result)
            && result != HRESULT_FROM_WIN32(ERROR_BUSY)
            && result != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
        wchar_t message[128] = {};
        swprintf_s(message, L"Pilox could not track an injected hook process: 0x%08lX.\r\n", result);
        OutputDebugStringW(message);
    }
    return SUCCEEDED(result);
}

/// Handles window lifecycle and appearance notifications observed by the hook.
static LRESULT CALLBACK HandleWindowMessage(int code, WPARAM wParam, LPARAM lParam) {
    VisualStylesCallback callback;
    DWORD previousError = GetLastError();
    if (code == HC_ACTION && TrackVisualStylesCallback()) {
        const CWPSTRUCT* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
        UpdateEdgeHooks(controllerWindow.load(std::memory_order_relaxed));
        HandleHookMessage(message->hwnd, message->message, message->wParam);
    }
    SetLastError(previousError);
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

/// Handles painting notifications relevant to the requested appearance mode.
static LRESULT CALLBACK HandlePaintMessage(int code, WPARAM wParam, LPARAM lParam) {
    VisualStylesCallback callback;
    DWORD previousError = GetLastError();
    if (code == HC_ACTION && TrackVisualStylesCallback()) {
        if (wParam == PM_REMOVE) {
            const MSG* message = reinterpret_cast<const MSG*>(lParam);
            UpdateEdgeHooks(controllerWindow.load(std::memory_order_relaxed));
            HandleHookMessage(message->hwnd, message->message, message->wParam);
        }
    }
    SetLastError(previousError);
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

/// Applies the active hook state to a newly created eligible window.
static void CALLBACK HandleCreatedWindow(HWINEVENTHOOK hook, DWORD event, HWND window, LONG objectId,
        LONG childId, DWORD threadId, DWORD time) {
    UNREFERENCED_PARAMETER(hook);
    UNREFERENCED_PARAMETER(threadId);
    UNREFERENCED_PARAMETER(time);
    if (event != EVENT_OBJECT_DESTROY && window && objectId == OBJID_WINDOW && childId == CHILDID_SELF) {
        HWND owner = controllerWindow.load(std::memory_order_relaxed);
        PostMessageW(window, refreshMessage, reinterpret_cast<WPARAM>(owner), 0);
    }
}

/// Runs the architecture-specific hook host and its controller lifetime connection.
extern "C" void CALLBACK RunVisualStylesHookW(HWND hostWindow, HINSTANCE instance, LPWSTR commandLine,
        int showCommand) {
    UNREFERENCED_PARAMETER(instance);
    UNREFERENCED_PARAMETER(showCommand);
    visualStylesHosting.store(true, std::memory_order_relaxed);
    SetWindowLongPtrW(hostWindow, GWL_EXSTYLE, GetWindowLongPtrW(hostWindow, GWL_EXSTYLE) | WS_EX_NOACTIVATE);
    while (*commandLine == L' ' || *commandLine == L'\t') {
        ++commandLine;
    }
    int count = 0;
    wchar_t** arguments = CommandLineToArgvW(commandLine, &count);
    if (!arguments || count != 2) {
        LocalFree(arguments);
        return;
    }
    unsigned long windowValue = 0;
    if (swscanf_s(arguments[0], L"%lu", &windowValue) != 1) {
        LocalFree(arguments);
        return;
    }
    HWND owner = reinterpret_cast<HWND>(static_cast<ULONG_PTR>(windowValue));
    controllerWindow.store(owner, std::memory_order_relaxed);
    HANDLE readyEvent = OpenEventW(EVENT_MODIFY_STATE, FALSE, arguments[1]);
    LocalFree(arguments);
    if (!owner || !readyEvent || !IsWindow(owner)) {
        if (readyEvent) {
            CloseHandle(readyEvent);
        }
        return;
    }
    wchar_t hostProperty[64] = {};
    VisualStylesHostName(hostProperty);
    HANDLE hostProcess = reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(GetCurrentProcessId()));
    if (!SetPropW(owner, hostProperty, hostProcess)) {
        DWORD error = GetLastError();
        SetPropW(owner, VisualStylesErrorProperty,
            reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(error)));
        SetPropW(owner, VisualStylesErrorStageProperty, reinterpret_cast<HANDLE>(5));
        SetEvent(readyEvent);
        CloseHandle(readyEvent);
        return;
    }
    refreshMessage = GetRefreshMessage();
    HMODULE module = nullptr;
    DWORD errorStage = 0;
    DWORD moduleFlags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
    if (!GetModuleHandleExW(moduleFlags, reinterpret_cast<LPCWSTR>(HandleWindowMessage), &module)) {
        errorStage = 1;
    } else {
        windowHook = SetWindowsHookExW(WH_CALLWNDPROC, HandleWindowMessage, module, 0);
        if (!windowHook) {
            errorStage = 2;
        } else {
            paintHook = SetWindowsHookExW(WH_GETMESSAGE, HandlePaintMessage, module, 0);
            if (!paintHook) {
                errorStage = 3;
            }
        }
    }
    if (!errorStage) {
        creationHook = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, HandleCreatedWindow,
            0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!creationHook) {
            errorStage = 4;
        }
    }
    if (errorStage) {
        DWORD error = GetLastError();
        if (paintHook) {
            UnhookWindowsHookEx(paintHook);
            paintHook = nullptr;
        }
        if (windowHook) {
            UnhookWindowsHookEx(windowHook);
            windowHook = nullptr;
        }
        SetPropW(owner, VisualStylesErrorProperty,
            reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(error)));
        SetPropW(owner, VisualStylesErrorStageProperty,
            reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(errorStage)));
        SetEvent(readyEvent);
        CloseHandle(readyEvent);
        if (GetPropW(owner, hostProperty) == hostProcess) {
            RemovePropW(owner, hostProperty);
        }
        return;
    }
    SetEvent(readyEvent);
    CloseHandle(readyEvent);
    while (IsWindow(owner) && GetPropW(owner, VisualStylesHostProperty)) {
        MSG message{};
        if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        } else {
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 100, QS_ALLINPUT);
        }
    }
    UnhookWinEvent(creationHook);
    creationHook = nullptr;
    UnhookWindowsHookEx(paintHook);
    paintHook = nullptr;
    UnhookWindowsHookEx(windowHook);
    windowHook = nullptr;
    if (GetPropW(owner, hostProperty) == hostProcess) {
        RemovePropW(owner, hostProperty);
    }
}

/// Filters dot-prefixed records returned by the original native directory query.
static NTSTATUS NTAPI QueryDirectoryHook(HANDLE file, HANDLE event, PIO_APC_ROUTINE apc, PVOID context,
        PIO_STATUS_BLOCK statusBlock, PVOID buffer, ULONG length, FILE_INFORMATION_CLASS informationClass,
        BOOLEAN singleEntry, PUNICODE_STRING name, BOOLEAN restart) {
    VisualStylesCallback callback;
    AcquireSRWLockShared(&dotFilesLock);
    QueryDirectory original = dotFilesInstalled ? queryDirectoryOriginal : queryDirectoryTarget;
    NTSTATUS status = original(file, event, apc, context, statusBlock, buffer, length, informationClass,
        singleEntry, name, restart);
    DWORD previousError = GetLastError();
    if (status == 0
            && dotFilesInstalled
            && dotFilesEnabled.load(std::memory_order_relaxed)
            && dotFilesOwnerProcess
            && WaitForSingleObject(dotFilesOwnerProcess, 0) == WAIT_TIMEOUT
            && statusBlock) {
        HideDotFileEntries(buffer, std::min<size_t>(length, statusBlock->Information), informationClass);
    }
    ReleaseSRWLockShared(&dotFilesLock);
    SetLastError(previousError);
    return status;
}

/// Filters dot-prefixed records returned by the extended native directory query.
static NTSTATUS NTAPI QueryDirectoryExHook(HANDLE file, HANDLE event, PIO_APC_ROUTINE apc, PVOID context,
        PIO_STATUS_BLOCK statusBlock, PVOID buffer, ULONG length, FILE_INFORMATION_CLASS informationClass,
        ULONG flags, PUNICODE_STRING name) {
    VisualStylesCallback callback;
    AcquireSRWLockShared(&dotFilesLock);
    QueryDirectoryEx original = dotFilesInstalled ? queryDirectoryExOriginal : queryDirectoryExTarget;
    NTSTATUS status = original(file, event, apc, context, statusBlock, buffer, length, informationClass,
        flags, name);
    DWORD previousError = GetLastError();
    if (status == 0
            && dotFilesInstalled
            && dotFilesEnabled.load(std::memory_order_relaxed)
            && dotFilesOwnerProcess
            && WaitForSingleObject(dotFilesOwnerProcess, 0) == WAIT_TIMEOUT
            && statusBlock) {
        HideDotFileEntries(buffer, std::min<size_t>(length, statusBlock->Information), informationClass);
    }
    ReleaseSRWLockShared(&dotFilesLock);
    SetLastError(previousError);
    return status;
}

/// Removes dot-file state associated with a destroyed tracked window.
void DotFilesWindowDestroyed(HWND window) {
    if (dotFilesOwner.load(std::memory_order_relaxed) == window) {
        dotFilesEnabled.store(false, std::memory_order_relaxed);
    }
}

/// Removes only the directory-query hooks while preserving other process-local hooks.
static MH_STATUS RemoveDirectoryHooks() {
    void* targets[] = {
        reinterpret_cast<void*>(queryDirectoryTarget),
        reinterpret_cast<void*>(queryDirectoryExTarget)
    };
    MH_STATUS result = MH_OK;
    for (void* target : targets) {
        if (!target) {
            continue;
        }
        MH_STATUS status = MH_DisableHook(target);
        if (status == MH_OK || status == MH_ERROR_DISABLED) {
            status = MH_RemoveHook(target);
        }
        if (status != MH_OK
                && status != MH_ERROR_NOT_CREATED
                && status != MH_ERROR_NOT_INITIALIZED) {
            result = status;
        }
    }
    return result;
}

/// Applies directory-hook changes after obtaining exclusive access to outstanding native queries.
static HRESULT ApplyDotFilesHooks(HWND owner, bool wait) {
    if (wait) {
        AcquireSRWLockExclusive(&dotFilesLock);
    } else if (!TryAcquireSRWLockExclusive(&dotFilesLock)) {
        return S_FALSE;
    }
    bool enabled = !visualStylesStopping.load(std::memory_order_acquire)
        && IsWindow(owner)
        && GetPropW(owner, VisualStylesHostProperty)
        && GetPropW(owner, DotFilesEnabledProperty);
    if (enabled
        && (dotFilesOwner.load(std::memory_order_relaxed) != owner
            || !dotFilesOwnerProcess
            || WaitForSingleObject(dotFilesOwnerProcess, 0) != WAIT_TIMEOUT)) {
        DWORD processId = 0;
        GetWindowThreadProcessId(owner, &processId);
        HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, processId);
        if (!process) {
            HRESULT error = HRESULT_FROM_WIN32(GetLastError());
            dotFilesEnabled.store(false, std::memory_order_relaxed);
            ReleaseSRWLockExclusive(&dotFilesLock);
            return error;
        }
        if (dotFilesOwnerProcess) {
            CloseHandle(dotFilesOwnerProcess);
        }
        dotFilesOwnerProcess = process;
    }
    dotFilesOwner.store(owner, std::memory_order_relaxed);
    dotFilesEnabled.store(enabled, std::memory_order_relaxed);
    if (!enabled && dotFilesOwnerProcess) {
        CloseHandle(dotFilesOwnerProcess);
        dotFilesOwnerProcess = nullptr;
    }
    MH_STATUS result = MH_OK;
    if (enabled && !dotFilesInstalled) {
        HRESULT retained = RetainVisualStylesHook(owner);
        if (FAILED(retained)) {
            dotFilesEnabled.store(false, std::memory_order_relaxed);
            if (dotFilesOwnerProcess) {
                CloseHandle(dotFilesOwnerProcess);
                dotFilesOwnerProcess = nullptr;
            }
            ReleaseSRWLockExclusive(&dotFilesLock);
            return retained;
        }
        HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
        if (!ntdll) {
            HRESULT error = HRESULT_FROM_WIN32(GetLastError());
            ReleaseSRWLockExclusive(&dotFilesLock);
            return error;
        }
        queryDirectoryTarget = reinterpret_cast<QueryDirectory>(GetProcAddress(ntdll,
            "NtQueryDirectoryFile"));
        queryDirectoryExTarget = reinterpret_cast<QueryDirectoryEx>(GetProcAddress(ntdll,
            "NtQueryDirectoryFileEx"));
        result = MH_Initialize();
        if (result == MH_ERROR_ALREADY_INITIALIZED) {
            result = MH_OK;
        }
        if (result == MH_OK) {
            result = MH_CreateHook(reinterpret_cast<LPVOID>(queryDirectoryTarget),
                reinterpret_cast<LPVOID>(QueryDirectoryHook),
                reinterpret_cast<LPVOID*>(&queryDirectoryOriginal));
        }
        if (result == MH_OK && queryDirectoryExTarget) {
            result = MH_CreateHook(reinterpret_cast<LPVOID>(queryDirectoryExTarget),
                reinterpret_cast<LPVOID>(QueryDirectoryExHook),
                reinterpret_cast<LPVOID*>(&queryDirectoryExOriginal));
        }
        if (result == MH_OK) {
            result = MH_EnableHook(reinterpret_cast<void*>(queryDirectoryTarget));
        }
        if (result == MH_OK && queryDirectoryExTarget) {
            result = MH_EnableHook(reinterpret_cast<void*>(queryDirectoryExTarget));
        }
        dotFilesInstalled = true;
        if (result != MH_OK) {
            MH_STATUS removed = RemoveDirectoryHooks();
            if (removed == MH_OK) {
                dotFilesInstalled = false;
            }
        }
    } else if (!enabled && dotFilesInstalled) {
        result = RemoveDirectoryHooks();
        if (result == MH_OK) {
            dotFilesInstalled = false;
        }
    }
    ReleaseSRWLockExclusive(&dotFilesLock);
    if (result == MH_OK) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_DLL_INIT_FAILED);
}

/// Applies deferred changes and keeps the module loaded until its last queued request finishes.
static DWORD WINAPI ApplyDeferredDotFilesHooks(void* parameter) {
    HMODULE module = static_cast<HMODULE>(parameter);
    while (true) {
        ULONG generation = dotFilesUpdateGeneration.load(std::memory_order_acquire);
        HWND owner = dotFilesRequestedOwner.load(std::memory_order_acquire);
        HRESULT result = ApplyDotFilesHooks(owner, true);
        if (FAILED(result)) {
            SetPropW(owner, DotFilesErrorProperty, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(result)));
            OutputDebugStringW(L"Pilox could not apply the deferred dot-file preference.\r\n");
        }
        dotFilesUpdatePending.store(false, std::memory_order_release);
        if (dotFilesUpdateGeneration.load(std::memory_order_acquire) == generation
                || dotFilesUpdatePending.exchange(true, std::memory_order_acq_rel)) {
            break;
        }
    }
    visualStylesCallbacks.fetch_sub(1, std::memory_order_acq_rel);
    FreeLibraryAndExitThread(module, 0);
}

/// Starts one nonblocking retry while native directory queries own the shared state lock.
static HRESULT QueueDotFilesUpdate() {
    if (dotFilesUpdatePending.exchange(true, std::memory_order_acq_rel)) {
        return S_OK;
    }
    HMODULE module = nullptr;
    HRESULT result = S_OK;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(ApplyDeferredDotFilesHooks), &module)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        visualStylesCallbacks.fetch_add(1, std::memory_order_acq_rel);
        HANDLE worker = CreateThread(nullptr, 0, ApplyDeferredDotFilesHooks, module, 0, nullptr);
        if (worker) {
            CloseHandle(worker);
        } else {
            result = HRESULT_FROM_WIN32(GetLastError());
            visualStylesCallbacks.fetch_sub(1, std::memory_order_acq_rel);
            FreeLibrary(module);
        }
    }
    if (FAILED(result)) {
        dotFilesUpdatePending.store(false, std::memory_order_release);
    }
    return result;
}

/// Publishes the latest preference and defers changes that contend with a native directory query.
HRESULT UpdateDotFilesHooks(HWND owner) {
    dotFilesRequestedOwner.store(owner, std::memory_order_release);
    dotFilesUpdateGeneration.fetch_add(1, std::memory_order_acq_rel);
    bool enabled = IsWindow(owner)
        && GetPropW(owner, VisualStylesHostProperty)
        && GetPropW(owner, DotFilesEnabledProperty);
    dotFilesEnabled.store(enabled, std::memory_order_relaxed);
    HRESULT result = ApplyDotFilesHooks(owner, false);
    if (result == S_FALSE) {
        return QueueDotFilesUpdate();
    }
    return result;
}
