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

#include "TaskbarConnection.h"
#include "DownloadProgress.h"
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

/// Module-specific taskbar symbol resolver.
using ModuleSymbolResolver = HRESULT(*)(const TaskbarModuleIdentity& identity, const wchar_t* cacheRoot,
    TaskbarHookTargets& targets);

/// One required symbol file, its cached destination and its open HTTP response.
struct SymbolDownload {
    TaskbarModuleIdentity identity;
    const wchar_t* name;
    std::filesystem::path destination;
    ModuleSymbolResolver resolve;
    HINTERNET request = nullptr;
    ULONGLONG size = 0;
    bool required = false;
};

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
constexpr wchar_t SymbolServer[] = L"msdl.microsoft.com";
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
    TaskbarHookTargets& targets);
HRESULT ResolveSystemTraySymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
    TaskbarHookTargets& targets);

/// Builds the Microsoft symbol-server key from the module's PDB signature and age.
static std::wstring SymbolKey(const TaskbarModuleIdentity& identity) {
    wchar_t key[64]{};
    const GUID& id = identity.signature;
    swprintf_s(key, L"%08lX%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X%lX", id.Data1, id.Data2, id.Data3,
        id.Data4[0], id.Data4[1], id.Data4[2], id.Data4[3], id.Data4[4], id.Data4[5], id.Data4[6],
        id.Data4[7], identity.age);
    return key;
}

/// Writes a successful HTTP response to the symbol file and observes shutdown requests.
static HRESULT DownloadResponse(HINTERNET request, const wchar_t* destination, HANDLE stop,
        DownloadProgress& progress, ULONGLONG& completed, ULONGLONG total) {
    HANDLE file = CreateFileW(destination, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    std::vector<BYTE> buffer(65536);
    while (true) {
        if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) {
            result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
            break;
        }
        DWORD read = 0;
        if (!WinHttpReadData(request, buffer.data(), static_cast<DWORD>(buffer.size()), &read)) {
            result = HRESULT_FROM_WIN32(GetLastError());
            break;
        }
        if (!read) {
            break;
        }
        DWORD written = 0;
        BOOL saved = WriteFile(file, buffer.data(), read, &written, nullptr);
        if (!saved || written != read) {
            result = HRESULT_FROM_WIN32(saved ? ERROR_WRITE_FAULT : GetLastError());
            break;
        }
        completed += written;
        result = progress.Update(completed, total);
        if (FAILED(result)) {
            break;
        }
    }
    CloseHandle(file);
    return result;
}

/// Builds the download User-Agent from the executable's four-part product version.
static HRESULT GetUserAgent(std::wstring& userAgent) {
    std::wstring path(32768, L'\0');
    DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (!length) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (length >= path.size()) {
        return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    }
    path.resize(length);
    DWORD ignored = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &ignored);
    if (!size) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, data.data())) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    VS_FIXEDFILEINFO* information = nullptr;
    UINT informationSize = 0;
    BOOL queried = VerQueryValueW(data.data(), L"\\", reinterpret_cast<void**>(&information),
        &informationSize);
    if (!queried
            || !information
            || informationSize < sizeof(VS_FIXEDFILEINFO)
            || information->dwSignature != VS_FFI_SIGNATURE) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    wchar_t agent[48]{};
    swprintf_s(agent, L"Pilox/%u.%u.%u.%u",
        HIWORD(information->dwProductVersionMS),
        LOWORD(information->dwProductVersionMS),
        HIWORD(information->dwProductVersionLS),
        LOWORD(information->dwProductVersionLS));
    userAgent = agent;
    return S_OK;
}

/// Opens a required symbol response and reads its size before any file is transferred.
static HRESULT OpenSymbolDownload(HINTERNET connection, SymbolDownload& download) {
    std::wstring path = L"/download/symbols/" + std::wstring(download.name) + L"/"
        + SymbolKey(download.identity) + L"/" + download.name;
    download.request = WinHttpOpenRequest(connection, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!download.request) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    BOOL sent = WinHttpSendRequest(download.request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
        WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
    if (!sent || !WinHttpReceiveResponse(download.request, nullptr)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD status = 0;
    DWORD size = sizeof(status);
    DWORD flags = WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER;
    BOOL queried = WinHttpQueryHeaders(download.request, flags, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
        WINHTTP_NO_HEADER_INDEX);
    if (!queried) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (status != HTTP_STATUS_OK) {
        return status == HTTP_STATUS_NOT_FOUND ? HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND) : E_FAIL;
    }
    ULONGLONG length = 0;
    size = sizeof(length);
    flags = WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER64;
    queried = WinHttpQueryHeaders(download.request, flags, WINHTTP_HEADER_NAME_BY_INDEX, &length, &size,
        WINHTTP_NO_HEADER_INDEX);
    download.size = download.identity.imageSize;
    if (queried) {
        if (length) {
            download.size = length;
        }
    } else {
        DWORD error = GetLastError();
        if (error != ERROR_WINHTTP_HEADER_NOT_FOUND) {
            return HRESULT_FROM_WIN32(error);
        }
    }
    return S_OK;
}

/// Saves and validates a symbol file while retaining the existing cache-replacement behavior.
static HRESULT SaveSymbolDownload(SymbolDownload& download, HANDLE stop, TaskbarHookTargets& targets,
        DownloadProgress& progress, ULONGLONG& completed, ULONGLONG total) {
    std::filesystem::path path = download.destination;
    HRESULT result = S_OK;
    if (download.required) {
        path.replace_extension(L".partial.pdb");
        result = DownloadResponse(download.request, path.c_str(), stop, progress, completed, total);
    }
    if (SUCCEEDED(result)) {
        result = download.resolve(download.identity, path.c_str(), targets);
    }
    if (download.required) {
        if (SUCCEEDED(result)) {
            BOOL moved = MoveFileExW(path.c_str(), download.destination.c_str(),
                MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
            if (!moved) {
                result = HRESULT_FROM_WIN32(GetLastError());
            }
        }
        if (FAILED(result) && !DeleteFileW(path.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) {
            OutputDebugStringW(L"Pilox could not remove its temporary symbol download.\n");
        }
    }
    return result;
}

/// Downloads missing symbol files with one combined byte total and closes every HTTP handle.
static HRESULT DownloadSymbols(SymbolDownload* downloads, size_t count, HANDLE stop,
        TaskbarHookTargets& targets, DownloadProgress& progress) {
    std::wstring userAgent;
    HRESULT result = GetUserAgent(userAgent);
    if (FAILED(result)) {
        return result;
    }
    result = progress.Start();
    if (FAILED(result)) {
        return result;
    }
    HINTERNET session = WinHttpOpen(userAgent.c_str(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HINTERNET connection = nullptr;
    if (!WinHttpSetTimeouts(session, 10000, 10000, 15000, 30000)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        connection = WinHttpConnect(session, SymbolServer, INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!connection) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    ULONGLONG total = 0;
    for (size_t index = 0; index < count && SUCCEEDED(result); ++index) {
        SymbolDownload& download = downloads[index];
        if (download.required) {
            if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) {
                result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
                break;
            }
            result = OpenSymbolDownload(connection, download);
            if (SUCCEEDED(result)) {
                total += download.size;
            }
        }
    }
    if (SUCCEEDED(result)) {
        result = progress.Update(0, total);
    }
    ULONGLONG completed = 0;
    for (size_t index = 0; index < count && SUCCEEDED(result); ++index) {
        result = SaveSymbolDownload(downloads[index], stop, targets, progress, completed, total);
    }
    for (size_t index = 0; index < count; ++index) {
        if (downloads[index].request) {
            WinHttpCloseHandle(downloads[index].request);
        }
    }
    if (connection) {
        WinHttpCloseHandle(connection);
    }
    WinHttpCloseHandle(session);
    return result;
}

/// Reuses matching cached files and downloads only missing or mismatched native symbols.
static HRESULT CacheNativeSymbols(const TaskbarModuleIdentity& identity,
        const TaskbarModuleIdentity& trayIdentity, const wchar_t* cacheRoot, HANDLE stop,
        TaskbarHookTargets& targets, DownloadProgress& progress) {
    std::filesystem::path directory(cacheRoot);
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) {
        return HRESULT_FROM_WIN32(error.value());
    }
    SymbolDownload downloads[]{
        SymbolDownload{
            identity,
            L"Taskbar.View.pdb",
            directory / L"TaskbarView.pdb",
            ResolveTaskbarSymbols
        },
        SymbolDownload{
            trayIdentity,
            L"SystemTray.pdb",
            directory / L"SystemTray.pdb",
            ResolveSystemTraySymbols
        }
    };
    bool pending = false;
    for (SymbolDownload& download : downloads) {
        HRESULT cached = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        if (GetFileAttributesW(download.destination.c_str()) != INVALID_FILE_ATTRIBUTES) {
            cached = download.resolve(download.identity, download.destination.c_str(), targets);
        }
        download.required = cached == HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        if (!download.required && FAILED(cached)) {
            return cached;
        }
        pending = pending || download.required;
    }
    if (!pending) {
        return S_OK;
    }
    return DownloadSymbols(downloads, ARRAYSIZE(downloads), stop, targets, progress);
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
        TaskbarHookTargets& targets) {
    targets = TaskbarHookTargets{};
    return ResolveModuleSymbols(identity, pdb, targets, false);
}

/// Clears and resolves the native system-tray click targets.
HRESULT ResolveSystemTraySymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
        TaskbarHookTargets& targets) {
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
        result = CacheNativeSymbols(identity, trayIdentity, cache, stop, status.targets, progress);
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
    EnumWindows(AttachTaskbarWindowCallback, reinterpret_cast<LPARAM>(&state));
    if (FAILED(state.result)) {
        return state.result;
    }
    return state.hooks.empty() ? HRESULT_FROM_WIN32(ERROR_NOT_FOUND) : S_OK;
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
            remaining = elapsed < timeout ? timeout - static_cast<DWORD>(elapsed) : 0;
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
    HANDLE explorerProcess = OpenProcess(SYNCHRONIZE, FALSE, explorer);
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
    UNREFERENCED_PARAMETER(arguments);
    if (count != 1) {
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
    result = RunStyle(module.c_str(), application.c_str());
    CoUninitialize();
    return static_cast<int>(result);
}
