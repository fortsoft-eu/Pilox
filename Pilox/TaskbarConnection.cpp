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

#include "TaskbarModel.h"
#include "TaskbarConnection.h"
#include <xamlom.h>
#include <cstdio>
#include <cwchar>
#include <tlhelp32.h>
#include <cstring>
#include <string>
#include <sddl.h>
#include <restartmanager.h>
#include <vector>
#include <new>

#pragma comment(lib, "Rstrtmgr.lib")

/// Native XAML diagnostics initialization entry point.
using InitializeDiagnostics = decltype(&InitializeXamlDiagnosticsEx);

/// Checks that a diagnostic connection will not conflict with the taskbar's active styler owner.
static HRESULT CheckDiagnosticOwnership(DWORD processId) {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.Styler.%lu", processId);
    HANDLE owner = OpenMutexW(SYNCHRONIZE, FALSE, name);
    if (owner) {
        CloseHandle(owner);
        return HRESULT_FROM_WIN32(ERROR_BUSY);
    }
    DWORD error = GetLastError();
    if (error == ERROR_FILE_NOT_FOUND) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(error);
}

/// Finds the native taskbar process and verifies that its executable is the expected Explorer.
HRESULT FindTaskbarProcess(DWORD& processId) {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!taskbar || !GetWindowThreadProcessId(taskbar, &processId)) {
        return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    wchar_t actual[MAX_PATH]{};
    DWORD length = ARRAYSIZE(actual);
    BOOL queried = QueryFullProcessImageNameW(process, 0, actual, &length);
    DWORD error = GetLastError();
    CloseHandle(process);
    if (!queried) {
        return HRESULT_FROM_WIN32(error);
    }
    wchar_t expected[MAX_PATH]{};
    if (!GetWindowsDirectoryW(expected, ARRAYSIZE(expected))
            || wcscat_s(expected, L"\\explorer.exe") != 0) {
        return E_FAIL;
    }
    if (lstrcmpiW(actual, expected) == 0) {
        return S_OK;
    }
    return E_ACCESSDENIED;
}

/// Connects the selected shell module to the target process through native XAML diagnostics.
HRESULT ConnectTaskbarDiagnostics(DWORD processId, const wchar_t* modulePath, REFCLSID clsid,
        const wchar_t* initializationData) {
    if (clsid == TaskbarXamlProbeClass) {
        HRESULT ownership = CheckDiagnosticOwnership(processId);
        if (FAILED(ownership)) {
            fputs("A diagnostic connection cannot replace the running taskbar styling session.\n", stderr);
            return ownership;
        }
    }
    HMODULE xaml = LoadLibraryExW(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!xaml) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    InitializeDiagnostics initialize = reinterpret_cast<InitializeDiagnostics>(GetProcAddress(xaml,
        "InitializeXamlDiagnosticsEx"));
    HRESULT result = HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    if (initialize) {
        for (unsigned connection = 1; connection <= 64; ++connection) {
            wchar_t name[64]{};
            swprintf_s(name, L"VisualDiagConnection%u", connection);
            result = initialize(name, processId, nullptr, modulePath, clsid, initializationData);
            printf("Explorer PID %lu, connection %u: 0x%08lX\n", processId, connection, result);
            if (result != HRESULT_FROM_WIN32(ERROR_NOT_FOUND)) {
                break;
            }
        }
    }
    FreeLibrary(xaml);
    return result;
}

/// Reads the requested bytes from a process and rejects a partial read.
static HRESULT ReadRemoteBytes(HANDLE process, const BYTE* address, void* destination, SIZE_T size) {
    SIZE_T received = 0;
    if (!ReadProcessMemory(process, address, destination, size, &received)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (received == size) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_PARTIAL_COPY);
}

/// Reads the module's PE debug identity from the target process.
static HRESULT ReadRemoteIdentity(HANDLE process, const MODULEENTRY32W& module,
        TaskbarModuleIdentity& identity) {
    IMAGE_DOS_HEADER dos{};
    HRESULT result = ReadRemoteBytes(process, module.modBaseAddr, &dos, sizeof(dos));
    if (FAILED(result)) {
        return result;
    }
    IMAGE_NT_HEADERS image{};
    if (dos.e_magic != IMAGE_DOS_SIGNATURE
            || dos.e_lfanew <= 0
            || module.modBaseSize < sizeof(image)
            || static_cast<DWORD>(dos.e_lfanew) > module.modBaseSize - sizeof(image)) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    result = ReadRemoteBytes(process, module.modBaseAddr + dos.e_lfanew, &image, sizeof(image));
    if (FAILED(result)) {
        return result;
    }
    if (image.Signature != IMAGE_NT_SIGNATURE || image.OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR_MAGIC) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    const IMAGE_DATA_DIRECTORY& directory = image.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (directory.VirtualAddress > module.modBaseSize
            || directory.Size > module.modBaseSize - directory.VirtualAddress) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    DWORD count = directory.Size / sizeof(IMAGE_DEBUG_DIRECTORY);
    for (DWORD index = 0; index < count; ++index) {
        IMAGE_DEBUG_DIRECTORY record{};
        const BYTE* address = module.modBaseAddr + directory.VirtualAddress + index * sizeof(record);
        result = ReadRemoteBytes(process, address, &record, sizeof(record));
        if (FAILED(result)) {
            return result;
        }
        BYTE codeView[24]{};
        if (record.Type != IMAGE_DEBUG_TYPE_CODEVIEW || record.SizeOfData < sizeof(codeView)) {
            continue;
        }
        if (module.modBaseSize < sizeof(codeView)
                || record.AddressOfRawData > module.modBaseSize - sizeof(codeView)) {
            return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
        }
        result = ReadRemoteBytes(process, module.modBaseAddr + record.AddressOfRawData, codeView,
            sizeof(codeView));
        if (FAILED(result)) {
            return result;
        }
        if (std::memcmp(codeView, "RSDS", 4) == 0) {
            std::memcpy(&identity.signature, codeView + 4, sizeof(identity.signature));
            std::memcpy(&identity.age, codeView + 20, sizeof(identity.age));
            identity.imageSize = image.OptionalHeader.SizeOfImage;
            return S_OK;
        }
    }
    return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
}

/// Finds the requested module in a process and reads its symbol identity.
HRESULT ReadTaskbarProcessModuleIdentity(DWORD processId, const wchar_t* name,
        TaskbarModuleIdentity& identity) {
    identity = TaskbarModuleIdentity{};
    if (!processId || !name || !*name) {
        return E_INVALIDARG;
    }
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processId);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    MODULEENTRY32W module{};
    module.dwSize = sizeof(module);
    BOOL found = Module32FirstW(snapshot, &module);
    while (found && _wcsicmp(module.szModule, name) != 0) {
        found = Module32NextW(snapshot, &module);
    }
    DWORD error = found ? ERROR_SUCCESS : GetLastError();
    CloseHandle(snapshot);
    if (!found) {
        return HRESULT_FROM_WIN32(error == ERROR_NO_MORE_FILES ? ERROR_MOD_NOT_FOUND : error);
    }
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, processId);
    if (!process) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = ReadRemoteIdentity(process, module, identity);
    CloseHandle(process);
    return result;
}

/// Reads the taskbar and optional system-tray module identities from Explorer.
HRESULT QueryTaskbarIdentity(DWORD explorer, TaskbarModuleIdentity& identity,
        TaskbarModuleIdentity* trayIdentity) {
    HRESULT result = ReadTaskbarProcessModuleIdentity(explorer, L"Taskbar.View.dll", identity);
    if (SUCCEEDED(result) && trayIdentity) {
        result = ReadTaskbarProcessModuleIdentity(explorer, L"SystemTray.dll", *trayIdentity);
    }
    return result;
}

/// Reads symbol signature, age and image size from a loaded module's PE headers.
HRESULT ReadTaskbarModuleIdentity(HMODULE module, TaskbarModuleIdentity& identity) {
    identity = TaskbarModuleIdentity{};
    if (!module) {
        return E_INVALIDARG;
    }
    const BYTE* bytes = reinterpret_cast<const BYTE*>(module);
    const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(bytes);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE || dos->e_lfanew <= 0) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    const IMAGE_NT_HEADERS* image = reinterpret_cast<const IMAGE_NT_HEADERS*>(bytes + dos->e_lfanew);
    if (image->Signature != IMAGE_NT_SIGNATURE) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    const IMAGE_DATA_DIRECTORY& directory = image->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    const IMAGE_DEBUG_DIRECTORY* records = reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(bytes
        + directory.VirtualAddress);
    size_t count = directory.Size / sizeof(IMAGE_DEBUG_DIRECTORY);
    for (size_t index = 0; index < count; ++index) {
        if (records[index].Type != IMAGE_DEBUG_TYPE_CODEVIEW || records[index].SizeOfData < 24) {
            continue;
        }
        const BYTE* data = bytes + records[index].AddressOfRawData;
        if (memcmp(data, "RSDS", 4) != 0) {
            continue;
        }
        memcpy(&identity.signature, data + 4, sizeof(identity.signature));
        memcpy(&identity.age, data + 20, sizeof(identity.age));
        identity.imageSize = image->OptionalHeader.SizeOfImage;
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
}

/// Publishes module identity through the requesting process's shared status mapping.
HRESULT ReportTaskbarModuleIdentity(const wchar_t* owner) {
    wchar_t* end = nullptr;
    DWORD processId = wcstoul(owner, &end, 10);
    if (!processId || !end || *end) {
        return E_INVALIDARG;
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Identity", processId);
    HANDLE mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, name);
    if (!mapping) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    TaskbarIdentityStatus* status = static_cast<TaskbarIdentityStatus*>(MapViewOfFile(mapping,
        FILE_MAP_ALL_ACCESS, 0, 0, sizeof(TaskbarIdentityStatus)));
    HRESULT result = S_OK;
    if (!status) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Identity.Ready", processId);
        HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
        if (!ready) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else {
            if (status->version != TaskbarIdentityProtocolVersion || status->size != sizeof(*status)) {
                result = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
            } else {
                HMODULE taskbar = GetModuleHandleW(L"Taskbar.View.dll");
                if (taskbar) {
                    result = ReadTaskbarModuleIdentity(taskbar, status->identity);
                    HMODULE tray = GetModuleHandleW(L"SystemTray.dll");
                    if (SUCCEEDED(result) && tray) {
                        result = ReadTaskbarModuleIdentity(tray, status->trayIdentity);
                    }
                } else {
                    result = HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
                }
            }
            InterlockedExchange(&status->result, result);
            if (!SetEvent(ready)) {
                result = HRESULT_FROM_WIN32(GetLastError());
            }
            CloseHandle(ready);
        }
        UnmapViewOfFile(status);
    }
    CloseHandle(mapping);
    return result;
}

/// Waits for the render operation and verifies its output file.
static HRESULT WaitForRender(HANDLE ready, const wchar_t* path) {
    DWORD waited = WaitForSingleObject(ready, 10000);
    if (waited != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
    }
    std::wstring statusPath = std::wstring(path) + L".status";
    HANDLE file = CreateFileW(statusPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = E_FAIL;
    DWORD read = 0;
    if (!ReadFile(file, &result, sizeof(result), &read, nullptr) || read != sizeof(result)) {
        result = HRESULT_FROM_WIN32(ERROR_READ_FAULT);
    }
    CloseHandle(file);
    return result;
}

/// Requests a capture through an established taskbar diagnostic connection.
static HRESULT CaptureConnectedTaskbar(DWORD processId, const wchar_t* modulePath, const wchar_t* outputPath,
        const wchar_t* imagePath, bool overflow, bool startAnimation) {
    HRESULT result = S_OK;
    if (GetFileAttributesW(modulePath) == INVALID_FILE_ATTRIBUTES) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (GetFileAttributesW(outputPath) != INVALID_FILE_ATTRIBUTES) {
        return HRESULT_FROM_WIN32(ERROR_FILE_EXISTS);
    }
    wchar_t snapshotName[96]{};
    swprintf_s(snapshotName, L"Local\\Pilox.Taskbar.Snapshot.%lu", GetCurrentProcessId());
    HANDLE snapshotReady = CreateEventW(nullptr, TRUE, FALSE, snapshotName);
    if (!snapshotReady) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HANDLE ready = nullptr;
    std::wstring parameters = outputPath;
    if (overflow) {
        parameters.insert(0, L"overflow:");
    } else if (startAnimation) {
        parameters.insert(0, L"start-animation:");
    }
    if (imagePath) {
        wchar_t name[96]{};
        swprintf_s(name, L"Local\\Pilox.Taskbar.Render.%lu", GetCurrentProcessId());
        ready = CreateEventW(nullptr, TRUE, FALSE, name);
        if (!ready) {
            DWORD error = GetLastError();
            CloseHandle(snapshotReady);
            return HRESULT_FROM_WIN32(error);
        }
    }
    parameters.insert(0, L"capture:");
    parameters += L"|" + std::wstring(imagePath ? imagePath : L"");
    parameters += L"|" + std::to_wstring(GetCurrentProcessId());
    result = ConnectTaskbarDiagnostics(processId, modulePath, TaskbarXamlProbeClass, parameters.c_str());
    if (SUCCEEDED(result)) {
        result = WaitForRender(snapshotReady, outputPath);
    }
    CloseHandle(snapshotReady);
    if (ready) {
        if (SUCCEEDED(result)) {
            result = WaitForRender(ready, imagePath);
        }
        CloseHandle(ready);
    }
    return result;
}

/// Finds the taskbar process, connects the capture module and waits for its result.
HRESULT CaptureTaskbar(const wchar_t* modulePath, const wchar_t* outputPath, const wchar_t* imagePath,
        bool overflow, bool startAnimation) {
    DWORD processId = 0;
    HRESULT result = FindTaskbarProcess(processId);
    if (FAILED(result)) {
        return result;
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.Active.%lu", processId);
    HANDLE session = CreateSemaphoreW(nullptr, 1, 1, name);
    if (!session) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD waited = WaitForSingleObject(session, 0);
    if (waited != WAIT_OBJECT_0) {
        DWORD error = waited == WAIT_TIMEOUT ? ERROR_BUSY : GetLastError();
        CloseHandle(session);
        fputs("The active taskbar styling session cannot be interrupted by a diagnostic snapshot.\n", stderr);
        return HRESULT_FROM_WIN32(error);
    }
    result = CaptureConnectedTaskbar(processId, modulePath, outputPath, imagePath, overflow, startAnimation);
    if (!ReleaseSemaphore(session, 1, nullptr) && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(session);
    return result;
}

/// Releases the security descriptor owned by the taskbar IPC connection.
TaskbarIpcSecurity::~TaskbarIpcSecurity() {
    LocalFree(descriptor);
}

/// Creates the security descriptor and attributes used by taskbar IPC objects.
HRESULT TaskbarIpcSecurity::Initialize() {
    if (descriptor) {
        return S_FALSE;
    }
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE]{};
    DWORD needed = 0;
    BOOL queried = GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &needed);
    DWORD error = queried ? ERROR_SUCCESS : GetLastError();
    CloseHandle(token);
    if (!queried) {
        return HRESULT_FROM_WIN32(error);
    }
    const TOKEN_USER* user = reinterpret_cast<const TOKEN_USER*>(buffer);
    wchar_t* sid = nullptr;
    if (!ConvertSidToStringSidW(user->User.Sid, &sid)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    wchar_t definition[384]{};
    swprintf_s(definition, L"D:P(A;;GA;;;SY)(A;;GA;;;%s)S:(ML;;NW;;;ME)", sid);
    LocalFree(sid);
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(definition, SDDL_REVISION_1, &descriptor,
            nullptr)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    attributes.lpSecurityDescriptor = descriptor;
    return S_OK;
}

/// Returns the security attributes owned by this IPC security state.
SECURITY_ATTRIBUTES* TaskbarIpcSecurity::Get() {
    return &attributes;
}

/// Wakes existing GUI queues so Windows can release detached global-hook libraries.
static HRESULT WakeHookThreads() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    THREADENTRY32 entry = {};
    entry.dwSize = sizeof(entry);
    BOOL found = Thread32First(snapshot, &entry);
    while (found) {
        if (!PostThreadMessageW(entry.th32ThreadID, WM_NULL, 0, 0)) {
            DWORD error = GetLastError();
            if (error != ERROR_INVALID_THREAD_ID && error != ERROR_ACCESS_DENIED) {
                wchar_t message[128] = {};
                swprintf_s(message, L"Pilox: Could not wake hook thread %lu: 0x%08lX.\r\n",
                    entry.th32ThreadID, error);
                OutputDebugStringW(message);
            }
        }
        found = Thread32Next(snapshot, &entry);
    }
    DWORD error = GetLastError();
    if (!CloseHandle(snapshot)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (error == ERROR_NO_MORE_FILES) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(error);
}

/// Stops enumeration when the target process has a visible native dialog awaiting user input.
static BOOL CALLBACK CheckProcessDialog(HWND window, LPARAM parameter) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    if (processId != static_cast<DWORD>(parameter) || !IsWindowVisible(window)) {
        return TRUE;
    }
    wchar_t className[16]{};
    int length = GetClassNameW(window, className, ARRAYSIZE(className));
    if (length && wcscmp(className, L"#32770") == 0) {
        SetLastError(ERROR_BUSY);
        return FALSE;
    }
    return TRUE;
}

/// Refuses forced process termination while a visible native dialog awaits user confirmation.
BOOL TerminateProcessWithoutDialog(HANDLE process, UINT exitCode) {
    DWORD processId = GetProcessId(process);
    if (!processId) {
        return FALSE;
    }
    BOOL enumerated = EnumWindows(CheckProcessDialog, static_cast<LPARAM>(processId));
    if (!enumerated) {
        return FALSE;
    }
    return TerminateProcess(process, exitCode);
}

/// Waits for process exit while allowing the caller's UI thread to service sent cleanup messages.
DWORD WaitForModuleProcess(HANDLE process, DWORD timeout) {
    ULONGLONG deadline = GetTickCount64() + timeout;
    while (true) {
        ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            return WaitForSingleObject(process, 0);
        }
        DWORD remaining = static_cast<DWORD>(deadline - now);
        DWORD wait = MsgWaitForMultipleObjects(1, &process, FALSE, remaining, QS_SENDMESSAGE);
        if (wait != WAIT_OBJECT_0 + 1) {
            return wait;
        }
        MSG message = {};
        PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    }
}

/// Allows normal process exit to finish before completing a confirmed, stalled shutdown.
static HRESULT CompleteModuleProcessExit(HANDLE process, DWORD exitCode) {
    DWORD wait = WaitForModuleProcess(process, 5000);
    if (wait == WAIT_OBJECT_0) {
        return S_OK;
    }
    if (wait != WAIT_TIMEOUT) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    BOOL terminated = TerminateProcessWithoutDialog(process, exitCode);
    DWORD error = terminated ? ERROR_SUCCESS : GetLastError();
    wait = WaitForModuleProcess(process, terminated ? 5000 : 0);
    if (wait == WAIT_OBJECT_0) {
        return S_OK;
    }
    if (terminated) {
        if (wait == WAIT_TIMEOUT) {
            error = ERROR_TIMEOUT;
        } else {
            error = GetLastError();
        }
    }
    return HRESULT_FROM_WIN32(error);
}

/// Completes an already exiting process only while its creation time still matches the DLL's holder.
static HRESULT StopExitingModuleProcess(const RM_PROCESS_INFO& information) {
    DWORD access = PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_TERMINATE | SYNCHRONIZE;
    HANDLE process = OpenProcess(access, FALSE, information.Process.dwProcessId);
    if (!process) {
        DWORD error = GetLastError();
        if (error == ERROR_INVALID_PARAMETER) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    FILETIME created = {};
    FILETIME exited = {};
    FILETIME kernel = {};
    FILETIME user = {};
    HRESULT result = S_FALSE;
    DWORD exitCode = STILL_ACTIVE;
    BOOL timed = GetProcessTimes(process, &created, &exited, &kernel, &user);
    if (!timed) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else if (CompareFileTime(&created, &information.Process.ProcessStartTime) == 0) {
        BOOL queried = GetExitCodeProcess(process, &exitCode);
        if (!queried) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else if (exitCode != STILL_ACTIVE) {
            result = CompleteModuleProcessExit(process, exitCode);
        }
    }
    if (!CloseHandle(process) && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    return result;
}

/// Releases DLL holders stuck in process exit without stopping active applications or other sessions.
static HRESULT ReleaseExitingModuleProcesses(const std::wstring& path) {
    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD session = 0;
    wchar_t key[CCH_RM_SESSION_KEY + 1] = {};
    DWORD status = RmStartSession(&session, 0, key);
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    const wchar_t* file = path.c_str();
    status = RmRegisterResources(session, 1, &file, 0, nullptr, 0, nullptr);
    std::vector<RM_PROCESS_INFO> processes;
    UINT count = 0;
    DWORD reasons = 0;
    try {
        while (status == ERROR_SUCCESS) {
            UINT needed = 0;
            count = static_cast<UINT>(processes.size());
            status = RmGetList(session, &needed, &count, processes.data(), &reasons);
            if (status != ERROR_MORE_DATA) {
                break;
            }
            processes.resize(needed);
            status = ERROR_SUCCESS;
        }
    } catch (const std::bad_alloc& exception) {
        UNREFERENCED_PARAMETER(exception);
        status = ERROR_OUTOFMEMORY;
    }
    HRESULT result = status == ERROR_SUCCESS ? S_FALSE : HRESULT_FROM_WIN32(status);
    if (status == ERROR_SUCCESS) {
        for (UINT index = 0; index < count; ++index) {
            const RM_PROCESS_INFO& information = processes[index];
            if (information.ApplicationType == RmCritical
                    || information.ApplicationType == RmService
                    || information.Process.dwProcessId == GetCurrentProcessId()
                    || information.TSSessionId != sessionId) {
                continue;
            }
            HRESULT released = StopExitingModuleProcess(information);
            if (FAILED(released) || released == S_OK && result == S_FALSE) {
                result = released;
            }
        }
    }
    status = RmEndSession(session);
    if (status != ERROR_SUCCESS && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(status);
    }
    return result;
}

/// Waits for mapped-image sharing restrictions to end while servicing hook cleanup and sent messages.
HRESULT WaitForModuleRelease(const std::wstring& path, DWORD timeout) {
    ULONGLONG deadline = GetTickCount64() + timeout;
    bool notified = false;
    bool recovered = false;
    HRESULT recoveryResult = S_FALSE;
    while (true) {
        HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (file != INVALID_HANDLE_VALUE) {
            CloseHandle(file);
            return S_OK;
        }
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            return S_FALSE;
        }
        if (error != ERROR_SHARING_VIOLATION
                && error != ERROR_LOCK_VIOLATION
                && error != ERROR_USER_MAPPED_FILE
                && error != ERROR_ACCESS_DENIED) {
            return HRESULT_FROM_WIN32(error);
        }
        if (!notified) {
            HRESULT result = WakeHookThreads();
            if (FAILED(result)) {
                return result;
            }
            notified = true;
        }
        if (GetTickCount64() >= deadline) {
            if (recovered) {
                if (FAILED(recoveryResult)) {
                    return recoveryResult;
                }
                return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            }
            recoveryResult = ReleaseExitingModuleProcesses(path);
            recovered = true;
            if (recoveryResult == S_OK) {
                notified = false;
            }
            deadline = GetTickCount64();
            if (recoveryResult == S_OK) {
                deadline += timeout;
            }
            continue;
        }
        DWORD wait = MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_SENDMESSAGE);
        if (wait == WAIT_FAILED) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        MSG message{};
        PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
    }
}
