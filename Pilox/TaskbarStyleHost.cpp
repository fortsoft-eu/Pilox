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
 * Last modified for version 1.4.2.0
 */

#include "TaskbarConnection.h"
#include "DownloadProgress.h"
#include "NativeSymbols.h"
#include "StartSymbols.h"
#include <objbase.h>
#include <cstdio>
#include <cwchar>
#include <string>
#include <winhttp.h>
#include <winver.h>
#include <filesystem>
#include <dbghelp.h>
#include <cstring>
#include <vector>
#include <algorithm>

/// Module range and symbol targets for one enumeration pass.
struct TaskbarSymbolSearch {
    DWORD64 base = 0;
    DWORD size = 0;
    TaskbarHookTargets* targets = nullptr;
    bool systemTray = false;
};

/// Owns the detachable native hooks installed in the taskbar UI threads.
struct NativeTaskbarHooks {
    HMODULE module = nullptr;
    HWINEVENTHOOK windows = nullptr;
    HOOKPROC procedure = nullptr;
    DWORD explorer = 0;
    DWORD worker = 0;
    HRESULT result = S_OK;
    std::vector<DWORD> threads;
    std::vector<HHOOK> hooks;
};

/// The worker pumps native window events on its main thread.
static NativeTaskbarHooks* nativeTaskbarHooks = nullptr;

/// Microsoft symbol server and native taskbar symbol names.
constexpr char FrameSymbol[] =
    "?GetFrameSize@TaskbarConfiguration@implementation@Taskbar@winrt@@SANW4Taskbar" "Size@Shell@UI@" "Windows"
    "Udk@4@@"
    "Z";

constexpr char IconInstanceSymbol[] =
    "?GetIconHeightInViewPixels@TaskbarConfiguration@implementation@Taskbar" "@winrt@@QEAANXZ";

constexpr char IconEnumSymbol[] =
    "?GetIconHeightInViewPixels@TaskbarConfiguration@implementation@Taskbar@win" "rt@@SANW4TaskbarSize@"
    "Shell@" "UI@WindowsUdk@"
    "4@@Z";

constexpr char FlyoutEntranceSymbol[] =
    "?StartFlyoutEntranceAnimation@SharedAnimations@implementation@Taskba" "r@winrt@@QEBAXAEBUUIElement@"
    "Xaml@"
    "UI@Windows@4@@Z";

constexpr char ClockCurrentSymbol[] = "?OnIconClicked@?$produce@UClockSystemTrayIconDataModel2@";
constexpr char ClockPreviousSymbol[] = "?OnIconClicked@?$produce@UClockSystemTrayIconDataModel@";
constexpr char NetworkSymbol[] = "?OnIconClicked@?$produce@UNetworkSystemTrayIconDataModel@";
constexpr char LanguageSymbol[] = "?OnIconClicked@?$produce@ULanguageSystemTrayIconDataModel@";
constexpr char PowerSymbol[] = "?OnIconClicked@?$produce@UPowerSystemTrayIconDataModel@";
constexpr char VolumeSymbol[] = "?OnIconClicked@?$produce@UVolumeSystemTrayIconDataModel@";

/// Taskbar and notification-area symbol caching and resolution.
HRESULT ResolveTaskbarSymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
    void* targets);
HRESULT ResolveSystemTraySymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
    void* targets);

/// Reuses matching cached files and downloads only missing or mismatched native symbols.
static HRESULT CacheTaskbarSymbols(const TaskbarModuleIdentity& identity,
        const TaskbarModuleIdentity& trayIdentity, const wchar_t* cacheRoot, HANDLE stop,
        TaskbarHookTargets& targets, DownloadProgress& progress) {
    std::filesystem::path directory(cacheRoot);
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) {
        return HRESULT_FROM_WIN32(error.value());
    }
    NativeSymbolDownload downloads[]{
        NativeSymbolDownload{
            identity,
            L"Taskbar.View.pdb",
            directory / L"TaskbarView.pdb",
            ResolveTaskbarSymbols
        }, NativeSymbolDownload{
            trayIdentity,
            L"SystemTray.pdb",
            directory / L"SystemTray.pdb",
            ResolveSystemTraySymbols
        }
    };
    return CacheNativeSymbols(downloads, ARRAYSIZE(downloads), stop, &targets, progress);
}

/// Records supported function offsets found while enumerating module symbols.
static BOOL CALLBACK FoundTaskbarSymbol(SYMBOL_INFO* symbol, ULONG symbolSize, void* parameter) {
    UNREFERENCED_PARAMETER(symbolSize);
    TaskbarSymbolSearch* search = static_cast<TaskbarSymbolSearch*>(parameter);
    if (symbol->Address < search->base || symbol->Address - search->base >= search->size) {
        return TRUE;
    }
    DWORD offset = static_cast<DWORD>(symbol->Address - search->base);
    if (search->systemTray) {
        if (strncmp(symbol->Name, ClockCurrentSymbol, strlen(ClockCurrentSymbol)) == 0) {
            search->targets->clockCurrent = offset;
        } else if (strncmp(symbol->Name, ClockPreviousSymbol, strlen(ClockPreviousSymbol)) == 0) {
            search->targets->clockPrevious = offset;
        } else if (strncmp(symbol->Name, NetworkSymbol, strlen(NetworkSymbol)) == 0) {
            search->targets->networkClick = offset;
        } else if (strncmp(symbol->Name, LanguageSymbol, strlen(LanguageSymbol)) == 0) {
            search->targets->languageClick = offset;
        } else if (strncmp(symbol->Name, VolumeSymbol, strlen(VolumeSymbol)) == 0) {
            search->targets->volumeClick = offset;
        } else if (strncmp(symbol->Name, PowerSymbol, strlen(PowerSymbol)) == 0) {
            search->targets->powerClick = offset;
        }
    } else if (strcmp(symbol->Name, FrameSymbol) == 0) {
        search->targets->frameSize = offset;
    } else if (strcmp(symbol->Name, IconInstanceSymbol) == 0) {
        search->targets->iconInstance = offset;
    } else if (strcmp(symbol->Name, IconEnumSymbol) == 0) {
        search->targets->iconEnum = offset;
    } else if (strcmp(symbol->Name, FlyoutEntranceSymbol) == 0) {
        search->targets->flyoutEntrance = offset;
    }
    return TRUE;
}

/// Validates PDB identity and resolves the native function offsets required by the selected module.
static HRESULT ResolveModuleSymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
        TaskbarHookTargets& targets, bool systemTray) {
    if (!identity.imageSize || !pdb || !*pdb) {
        return E_INVALIDARG;
    }
    HRESULT result = S_OK;
    std::filesystem::path path(pdb);
    std::wstring folder = path.parent_path().wstring();
    HANDLE process = GetCurrentProcess();
    DWORD options =
        SYMOPT_DEFERRED_LOADS | SYMOPT_EXACT_SYMBOLS | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_NO_PROMPTS;
    SymSetOptions(options);
    if (!SymInitializeW(process, folder.c_str(), FALSE)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD64 base = SymLoadModuleExW(process, nullptr, pdb, nullptr, 0x180000000, identity.imageSize,
        nullptr, 0);
    if (!base) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        IMAGEHLP_MODULE64 information{};
        information.SizeOfStruct = sizeof(information);
        TaskbarSymbolSearch search{ base, identity.imageSize, &targets, systemTray };
        const char* mask = systemTray ? "*OnIconClicked*" : "*TaskbarConfiguration*";
        BOOL resolved = SymEnumSymbols(process, base, mask, FoundTaskbarSymbol, &search);
        if (resolved && !systemTray) {
            resolved = SymEnumSymbols(process, base, "*StartFlyoutEntranceAnimation@SharedAnimations*",
                FoundTaskbarSymbol, &search);
        }
        if (!resolved || !SymGetModuleInfo64(process, base, &information)) {
            DWORD error = GetLastError();
            result = error ? HRESULT_FROM_WIN32(error) : E_FAIL;
        } else if (information.SymType != SymPdb && information.SymType != SymDia
                || information.PdbSig70 != identity.signature
                || information.PdbAge != identity.age) {
            result = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        } else if (systemTray) {
            if (!targets.clockCurrent && !targets.clockPrevious
                    || !targets.networkClick
                    || !targets.languageClick
                    || !targets.volumeClick
                    || !targets.powerClick) {
                result = HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
            } else {
                targets.traySignature = information.PdbSig70;
                targets.trayAge = information.PdbAge;
            }
        } else if (!targets.frameSize || !targets.iconInstance && !targets.iconEnum) {
            result = HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
        } else {
            targets.signature = information.PdbSig70;
            targets.age = information.PdbAge;
        }
    }
    if (!SymCleanup(process) && SUCCEEDED(result)) {
        DWORD error = GetLastError();
        result = error ? HRESULT_FROM_WIN32(error) : E_FAIL;
    }
    return result;
}

/// Clears and resolves the taskbar-specific native hook targets.
HRESULT ResolveTaskbarSymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
        void* suppliedTargets) {
    TaskbarHookTargets& targets = *static_cast<TaskbarHookTargets*>(suppliedTargets);
    targets = TaskbarHookTargets{};
    return ResolveModuleSymbols(identity, pdb, targets, false);
}

/// Clears and resolves the native system-tray click targets.
HRESULT ResolveSystemTraySymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
        void* suppliedTargets) {
    TaskbarHookTargets& targets = *static_cast<TaskbarHookTargets*>(suppliedTargets);
    targets.traySignature = GUID{};
    targets.trayAge = 0;
    targets.clockCurrent = 0;
    targets.clockPrevious = 0;
    targets.networkClick = 0;
    targets.languageClick = 0;
    targets.volumeClick = 0;
    targets.powerClick = 0;
    return ResolveModuleSymbols(identity, pdb, targets, true);
}

/// Creates a worker-specific named control event with the supplied security attributes.
static HANDLE ControlEvent(const wchar_t* suffix, SECURITY_ATTRIBUTES* security, bool manual = true) {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.%s", GetCurrentProcessId(), suffix);
    return CreateEventW(security, manual, FALSE, name);
}

/// Resolves cached or downloaded symbols for the requested native taskbar hooks.
static HRESULT PrepareNativeTargets(DWORD explorer, const wchar_t* cache, HANDLE stop,
        TaskbarStyleStatus& status, DownloadProgress& progress) {
    if (!(status.features & ShellFeatureTaskbar)) {
        return S_FALSE;
    }
    TaskbarModuleIdentity identity;
    TaskbarModuleIdentity trayIdentity;
    HRESULT result = QueryTaskbarIdentity(explorer, identity, &trayIdentity);
    if (SUCCEEDED(result)) {
        result = CacheTaskbarSymbols(identity, trayIdentity, cache, stop, status.targets, progress);
    }
    if (SUCCEEDED(result)) {
        status.nativeMetrics = 1;
    }
    return result;
}

/// Installs one thread hook and initializes its styling session through a native message.
static HRESULT AttachTaskbarWindow(NativeTaskbarHooks& state, HWND window) {
    DWORD process = 0;
    DWORD thread = GetWindowThreadProcessId(window, &process);
    if (!thread || process != state.explorer) {
        return S_FALSE;
    }
    wchar_t name[64]{};
    GetClassNameW(window, name, ARRAYSIZE(name));
    if (wcscmp(name, L"Shell_TrayWnd") && wcscmp(name, L"Shell_SecondaryTrayWnd")) {
        return S_FALSE;
    }
    if (std::find(state.threads.begin(), state.threads.end(), thread) != state.threads.end()) {
        return S_FALSE;
    }
    HHOOK hook = SetWindowsHookExW(WH_CALLWNDPROC, state.procedure, state.module, thread);
    if (!hook) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    state.hooks.push_back(hook);
    state.threads.push_back(thread);
    bool propertySet = SetPropW(window, TaskbarAttachResult,
        reinterpret_cast<HANDLE>(static_cast<INT_PTR>(E_PENDING) + 1)) != FALSE;
    if (!propertySet) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD_PTR reply = 0;
    UINT message = RegisterWindowMessageW(TaskbarAttachMessage);
    SetLastError(ERROR_SUCCESS);
    LRESULT sent = SendMessageTimeoutW(window, message, state.worker, 0, SMTO_ABORTIFHUNG | SMTO_BLOCK,
        10000, &reply);
    if (!sent) {
        DWORD error = GetLastError();
        RemovePropW(window, TaskbarAttachResult);
        return HRESULT_FROM_WIN32(error ? error : ERROR_TIMEOUT);
    }
    INT_PTR status = reinterpret_cast<INT_PTR>(RemovePropW(window, TaskbarAttachResult));
    if (status) {
        return static_cast<HRESULT>(status - 1);
    }
    return E_UNEXPECTED;
}

/// Attaches to each existing primary or secondary taskbar without changing its activation state.
static BOOL CALLBACK AttachTaskbarWindowCallback(HWND window, LPARAM parameter) {
    NativeTaskbarHooks& state = *reinterpret_cast<NativeTaskbarHooks*>(parameter);
    state.result = AttachTaskbarWindow(state, window);
    return SUCCEEDED(state.result);
}

/// Includes taskbar threads created after the native styling session starts.
static void CALLBACK TaskbarWindowCreated(HWINEVENTHOOK hook, DWORD event, HWND window, LONG object,
        LONG child, DWORD thread, DWORD time) {
    UNREFERENCED_PARAMETER(hook);
    UNREFERENCED_PARAMETER(thread);
    UNREFERENCED_PARAMETER(time);
    if (nativeTaskbarHooks
            && window
            && object == OBJID_WINDOW
            && child == CHILDID_SELF
            && (event == EVENT_OBJECT_CREATE || event == EVENT_OBJECT_SHOW)) {
        HRESULT result = AttachTaskbarWindow(*nativeTaskbarHooks, window);
        if (FAILED(result)) {
            nativeTaskbarHooks->result = result;
        }
    }
}

/// Loads the existing shell DLL through ordinary removable Windows hooks.
static HRESULT StartTaskbarHooks(NativeTaskbarHooks& state, DWORD explorer, const wchar_t* path) {
    state.explorer = explorer;
    state.worker = GetCurrentProcessId();
    state.module = LoadLibraryW(path);
    if (!state.module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    state.procedure = reinterpret_cast<HOOKPROC>(GetProcAddress(state.module, "PiloxTaskbarHook"));
    if (!state.procedure) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    nativeTaskbarHooks = &state;
    state.windows = SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_SHOW, nullptr, TaskbarWindowCreated,
        explorer, 0, WINEVENT_OUTOFCONTEXT);
    if (!state.windows) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    state.result = AttachTaskbarWindow(state, FindWindowW(L"Shell_TrayWnd", nullptr));
    if (SUCCEEDED(state.result)) {
        EnumWindows(AttachTaskbarWindowCallback, reinterpret_cast<LPARAM>(&state));
    }
    if (FAILED(state.result)) {
        return state.result;
    }
    if (state.hooks.empty()) {
        return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }
    return S_OK;
}

/// Stops window observation and releases the worker's native hook and module references.
static HRESULT StopTaskbarHooks(NativeTaskbarHooks& state) {
    HRESULT result = S_OK;
    nativeTaskbarHooks = nullptr;
    if (state.windows && !UnhookWinEvent(state.windows)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    state.windows = nullptr;
    for (HHOOK hook : state.hooks) {
        if (!UnhookWindowsHookEx(hook)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    state.hooks.clear();
    state.threads.clear();
    if (state.module && !FreeLibrary(state.module)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    state.module = nullptr;
    return result;
}

/// Waits for controller events while delivering new-taskbar notifications on the worker thread.
static DWORD WaitForTaskbarEvents(const NativeTaskbarHooks& state, DWORD count, const HANDLE* handles,
        DWORD timeout) {
    ULONGLONG started = GetTickCount64();
    while (true) {
        DWORD remaining = timeout;
        if (timeout != INFINITE) {
            ULONGLONG elapsed = GetTickCount64() - started;
            if (elapsed < timeout) {
                remaining = timeout - static_cast<DWORD>(elapsed);
            } else {
                remaining = 0;
            }
        }
        DWORD result = MsgWaitForMultipleObjectsEx(count, handles, remaining, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (result != WAIT_OBJECT_0 + count) {
            return result;
        }
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
        if (FAILED(state.result)) {
            SetLastError(HRESULT_CODE(state.result));
            return WAIT_FAILED;
        }
    }
}

/// Runs shell integration until its owner or Explorer exits and waits for owned-state restoration.
static HRESULT RunStyle(const wchar_t* module, const wchar_t* cache) {
    DownloadProgress progress;
    NativeTaskbarHooks hooks;
    DWORD explorer = 0;
    HRESULT result = FindTaskbarProcess(explorer);
    if (FAILED(result)) {
        return result;
    }
    TaskbarIpcSecurity security;
    result = security.Initialize();
    if (FAILED(result)) {
        return result;
    }
    wchar_t mutexName[96]{};
    swprintf_s(mutexName, L"Local\\Pilox.Taskbar.Styler.%lu", explorer);
    HANDLE mutex = CreateMutexW(security.Get(), TRUE, mutexName);
    DWORD mutexError = GetLastError();
    if (!mutex || mutexError == ERROR_ALREADY_EXISTS) {
        if (mutex) {
            CloseHandle(mutex);
        }
        return HRESULT_FROM_WIN32(mutexError);
    }
    HANDLE ready = ControlEvent(L"Ready", security.Get());
    HANDLE stop = ControlEvent(L"Stop", security.Get());
    HANDLE done = ControlEvent(L"Done", security.Get());
    HANDLE refresh = ControlEvent(L"Refresh", security.Get(), false);
    HANDLE explorerChange = ControlEvent(L"Explorer", security.Get(), false);
    HANDLE explorerProcess = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, explorer);
    wchar_t statusName[96]{};
    swprintf_s(statusName, L"Local\\Pilox.Taskbar.%lu.Status", GetCurrentProcessId());
    HANDLE mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, statusName);
    TaskbarStyleStatus* status;
    if (mapping) {
        status = static_cast<TaskbarStyleStatus*>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS,
            0, 0, sizeof(TaskbarStyleStatus)));
    } else {
        status = nullptr;
    }
    bool valid = status
        && status->version == TaskbarProtocolVersion
        && status->size == sizeof(TaskbarStyleStatus)
        && status->ownerProcess;
    HANDLE applicationOwner = valid ? OpenProcess(SYNCHRONIZE, FALSE, status->ownerProcess) : nullptr;
    if (status && !valid) {
        result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    } else if (!ready
            || !stop
            || !done
            || !refresh
            || !explorerChange
            || !applicationOwner
            || !explorerProcess
            || !status) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else if (WaitForSingleObject(stop, 0) != WAIT_TIMEOUT
            || WaitForSingleObject(applicationOwner, 0) != WAIT_TIMEOUT) {
        result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
    } else {
        status->explorerProcess = explorer;
        result = PrepareNativeTargets(explorer, cache, stop, *status, progress);
    }
    if (SUCCEEDED(result)
        && (WaitForSingleObject(stop, 0) != WAIT_TIMEOUT
            || WaitForSingleObject(applicationOwner, 0) != WAIT_TIMEOUT)) {
        result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }
    if (SUCCEEDED(result)) {
        result = StartTaskbarHooks(hooks, explorer, module);
        if (SUCCEEDED(result)) {
            HANDLE starting[]{ ready, stop, applicationOwner, explorerProcess };
            DWORD wait = WaitForTaskbarEvents(hooks, ARRAYSIZE(starting), starting, 10000);
            if (wait == WAIT_OBJECT_0) {
                progress.Finish();
                HANDLE running[]{ stop, done, applicationOwner, explorerProcess };
                DWORD stopped = WaitForTaskbarEvents(hooks, ARRAYSIZE(running), running, INFINITE);
                if (stopped == WAIT_FAILED) {
                    result = HRESULT_FROM_WIN32(GetLastError());
                }
            } else if (wait != WAIT_OBJECT_0) {
                progress.Stop();
                DWORD error = ERROR_CANCELLED;
                if (wait == WAIT_TIMEOUT) {
                    error = ERROR_TIMEOUT;
                } else if (wait == WAIT_FAILED) {
                    error = GetLastError();
                }
                result = HRESULT_FROM_WIN32(error);
            }
            nativeTaskbarHooks = nullptr;
            SetEvent(stop);
            HANDLE finishing[]{ done, explorerProcess };
            DWORD restored = WaitForTaskbarEvents(hooks, ARRAYSIZE(finishing), finishing, 10000);
            if (restored != WAIT_OBJECT_0) {
                DWORD error = ERROR_RESTART_APPLICATION;
                if (restored == WAIT_TIMEOUT) {
                    error = ERROR_TIMEOUT;
                } else if (restored == WAIT_FAILED) {
                    error = GetLastError();
                }
                result = HRESULT_FROM_WIN32(error);
            }
            if (SUCCEEDED(result)) {
                result = InterlockedCompareExchange(&status->error, S_OK, S_OK);
            }
            if (SUCCEEDED(result)) {
                result = InterlockedCompareExchange(&status->restoreResult, S_OK, S_OK);
            }
            HRESULT detached = StopTaskbarHooks(hooks);
            if (SUCCEEDED(result)) {
                result = detached;
            }
            if (SUCCEEDED(result)) {
                result = WaitForModuleRelease(module, 10000);
            }
            if (status->nativeMetrics) {
                if (SUCCEEDED(result)
                    && (status->frameActive != 30.0
                        || status->frameRestored != status->frameBefore)) {
                    result = E_UNEXPECTED;
                }
            }
        }
    }
    HRESULT detached = StopTaskbarHooks(hooks);
    if (SUCCEEDED(result)) {
        result = detached;
    }
    if (valid && explorerProcess && WaitForSingleObject(explorerProcess, 0) == WAIT_OBJECT_0) {
        DWORD exitCode = 0;
        if (GetExitCodeProcess(explorerProcess, &exitCode)) {
            status->explorerExitCode = exitCode;
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox observed Explorer %lu exit: 0x%08lX.\n", explorer, exitCode);
            OutputDebugStringW(message);
            result = HRESULT_FROM_WIN32(ERROR_RESTART_APPLICATION);
        } else {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    if (status) {
        if (FAILED(result)) {
            InterlockedCompareExchange(&status->error, result, S_OK);
        }
        UnmapViewOfFile(status);
    }
    HANDLE handles[]{
        mapping,
        ready,
        stop,
        done,
        refresh,
        explorerChange,
        applicationOwner,
        explorerProcess
    };
    for (HANDLE handle : handles) {
        if (handle) {
            CloseHandle(handle);
        }
    }
    ReleaseMutex(mutex);
    CloseHandle(mutex);
    return result;
}

/// Runs the shell worker using its executable directory and the inherited IPC connection.
int wmain(int count, wchar_t** arguments) {
    bool startSymbols = count == 2 && wcscmp(arguments[1], L"--start-symbols") == 0;
    if (count != 1 && !startSymbols) {
        return ERROR_INVALID_PARAMETER;
    }
    std::wstring application(32768, L'\0');
    DWORD length = GetModuleFileNameW(nullptr, application.data(), static_cast<DWORD>(application.size()));
    if (!length || length >= application.size()) {
        return ERROR_BAD_PATHNAME;
    }
    application.resize(length);
    size_t separator = application.find_last_of(L'\\');
    if (separator == std::wstring::npos) {
        return ERROR_BAD_PATHNAME;
    }
    application.resize(separator);
    std::wstring module = application + L"\\PiloxShellHook.dll";
    HRESULT result = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(result)) {
        return static_cast<int>(result);
    }
    if (startSymbols) {
        result = PrepareStartSymbols(application.c_str());
    } else {
        result = RunStyle(module.c_str(), application.c_str());
    }
    CoUninitialize();
    return static_cast<int>(result);
}
