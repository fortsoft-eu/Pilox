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

#include "EdgeExtensionBootstrap.h"
#include <shlobj.h>
#include <tlhelp32.h>
#include <shellapi.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <roapi.h>
#include <roerrorapi.h>
#include <wincrypt.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>

using JsonObject = winrt::Windows::Data::Json::JsonObject;
using JsonArray = winrt::Windows::Data::Json::JsonArray;
using JsonValue = winrt::Windows::Data::Json::IJsonValue;
using JsonProperty = winrt::Windows::Foundation::Collections::IKeyValuePair<winrt::hstring, JsonValue>;

/// Keeps C++/WinRT error reporting compatible with Windows 8 using its native error-information API.
extern "C" int32_t __stdcall WINRT_IMPL_RoOriginateLanguageException(int32_t code, void* message,
        void*) noexcept {
    return RoOriginateError(code, static_cast<HSTRING>(message));
}

/// Finds existing Edge processes before starting a configuration-only instance.
static bool IsEdgeRunning() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        throw winrt::hresult_error(HRESULT_FROM_WIN32(GetLastError()));
    }
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    BOOL found = Process32FirstW(snapshot, &entry);
    bool running = false;
    while (found) {
        if (_wcsicmp(entry.szExeFile, L"msedge.exe") == 0) {
            running = true;
            break;
        }
        found = Process32NextW(snapshot, &entry);
    }
    CloseHandle(snapshot);
    return running;
}

/// Reads only the local JSON file needed to determine extension readiness.
static JsonObject ReadProfileJson(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) {
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_READ_FAULT));
    }
    std::istreambuf_iterator<char> first(input);
    std::istreambuf_iterator<char> last;
    std::string text(first, last);
    return JsonObject::Parse(winrt::to_hstring(text));
}

/// Checks both the profile choice and any stored disable reason for Pilox's own extension.
static bool NeedsBootstrap(const std::filesystem::path& profile, const std::wstring& extensionPath) {
    std::filesystem::path securePath = profile / L"Secure Preferences";
    if (!std::filesystem::exists(securePath)) {
        return true;
    }
    JsonObject secure = ReadProfileJson(securePath);
    JsonObject extensions = secure.GetNamedObject(L"extensions", JsonObject{});
    JsonObject ui = extensions.GetNamedObject(L"ui", JsonObject{});
    if (!ui.GetNamedBoolean(L"developer_mode", false)) {
        return true;
    }
    JsonObject settings = extensions.GetNamedObject(L"settings", JsonObject{});
    for (const JsonProperty& property : settings) {
        JsonObject extension = property.Value().GetObject();
        winrt::hstring path = extension.GetNamedString(L"path", L"");
        if (_wcsicmp(path.c_str(), extensionPath.c_str()) == 0) {
            JsonArray disabled = extension.GetNamedArray(L"disable_reasons", JsonArray{});
            return disabled.Size() != 0;
        }
    }
    return false;
}

/// Computes Chromium's Windows extension identifier from the native UTF-16 installation path.
static HRESULT ExtensionIdentifier(const std::wstring& path, std::string& identifier) {
    BYTE hash[32]{};
    DWORD size = sizeof(hash);
    BOOL hashed = CryptHashCertificate2(L"SHA256", 0, nullptr,
        reinterpret_cast<const BYTE*>(path.data()), static_cast<DWORD>(path.size() * sizeof(wchar_t)),
        hash, &size);
    if (!hashed) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    identifier.clear();
    for (size_t index = 0; index < 16; ++index) {
        identifier += static_cast<char>('a' + (hash[index] >> 4));
        identifier += static_cast<char>('a' + (hash[index] & 15));
    }
    return S_OK;
}

/// Quotes an argument whose synthetic values cannot contain embedded quotation marks.
static std::wstring QuoteBootstrapArgument(const std::wstring& text) {
    return L"\"" + text + L"\"";
}

/// Waits for the response matching one command on Edge's private, inherited debugging pipes.
static HRESULT PipeCommand(HANDLE input, HANDLE output, HANDLE process, unsigned id,
        const char* method, const std::string& parameters, const std::string& session,
        std::stop_token stop, std::string& pending, JsonObject& response) {
    std::string command = "{\"id\":" + std::to_string(id) + ",\"method\":\"" + method;
    command += "\",\"params\":" + parameters;
    if (!session.empty()) {
        command += ",\"sessionId\":\"" + session + "\"";
    }
    command += '}';
    DWORD written = 0;
    if (!WriteFile(input, command.c_str(), static_cast<DWORD>(command.size() + 1), &written, nullptr)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (written != command.size() + 1) {
        return HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);
    }
    ULONGLONG deadline = GetTickCount64() + 15000;
    while (!stop.stop_requested() && GetTickCount64() < deadline) {
        size_t end = pending.find('\0');
        if (end != std::string::npos) {
            std::string message = pending.substr(0, end);
            pending.erase(0, end + 1);
            JsonObject parsed = JsonObject::Parse(winrt::to_hstring(message));
            if (parsed.GetNamedNumber(L"id", 0) == id) {
                if (parsed.HasKey(L"error")) {
                    JsonObject error = parsed.GetNamedObject(L"error");
                    if (error.GetNamedString(L"message", L"")
                            == L"Hidden target can be created only when remote debugging is enabled") {
                        return HRESULT_FROM_WIN32(ERROR_NOT_READY);
                    }
                    OutputDebugStringW(parsed.Stringify().c_str());
                    return E_FAIL;
                }
                response = parsed.GetNamedObject(L"result", JsonObject{});
                return S_OK;
            }
            continue;
        }
        DWORD available = 0;
        if (!PeekNamedPipe(output, nullptr, 0, nullptr, &available, nullptr)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        if (available != 0) {
            char buffer[4096] = {};
            DWORD read = 0;
            if (!ReadFile(output, buffer, sizeof(buffer), &read, nullptr)) {
                return HRESULT_FROM_WIN32(GetLastError());
            }
            pending.append(buffer, read);
        } else if (WaitForSingleObject(process, 20) != WAIT_TIMEOUT) {
            return HRESULT_FROM_WIN32(ERROR_PROCESS_ABORTED);
        }
    }
    if (stop.stop_requested()) {
        return HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }
    return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
}

/// Serializes launches while isolating the temporary instance from normal launch notifications.
static HRESULT IsolateBootstrapProcess(DWORD processId, HANDLE process, const std::wstring& userData,
        std::stop_token stop, HANDLE& startupMutex) {
    HWND window = nullptr;
    ULONGLONG deadline = GetTickCount64() + 10000;
    while (!stop.stop_requested() && GetTickCount64() < deadline) {
        window = FindWindowExW(HWND_MESSAGE, nullptr, L"Chrome_MessageWindow", userData.c_str());
        if (window != nullptr) {
            DWORD owner = 0;
            GetWindowThreadProcessId(window, &owner);
            if (owner != processId) {
                return HRESULT_FROM_WIN32(ERROR_BUSY);
            }
            break;
        }
        if (WaitForSingleObject(process, 10) != WAIT_TIMEOUT) {
            return HRESULT_FROM_WIN32(ERROR_PROCESS_ABORTED);
        }
    }
    if (window == nullptr) {
        return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    std::wstring temporaryName = L"Pilox.EdgeBootstrap." + std::to_wstring(processId);
    startupMutex = CreateMutexW(nullptr, FALSE, L"Local\\ChromeProcessSingletonStartup!");
    if (startupMutex == nullptr) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD acquired = WaitForSingleObject(startupMutex, 5000);
    if (acquired != WAIT_OBJECT_0 && acquired != WAIT_ABANDONED) {
        HRESULT result = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
        if (acquired == WAIT_FAILED) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
        CloseHandle(startupMutex);
        startupMutex = nullptr;
        return result;
    }
    if (!SetWindowTextW(window, temporaryName.c_str())) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        ReleaseMutex(startupMutex);
        CloseHandle(startupMutex);
        startupMutex = nullptr;
        return result;
    }
    return S_OK;
}

/// Prevents any preparation window on the private desktop from activating.
static BOOL CALLBACK KeepBootstrapWindowInactive(HWND window, LPARAM parameter) {
    DWORD owner = 0;
    GetWindowThreadProcessId(window, &owner);
    if (owner == static_cast<DWORD>(parameter)) {
        LONG_PTR style = GetWindowLongPtrW(window, GWL_EXSTYLE);
        SetWindowLongPtrW(window, GWL_EXSTYLE, style | WS_EX_NOACTIVATE);
        SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return TRUE;
}

/// Removes startup-window arguments before the private configuration instance is launched.
static HRESULT BootstrapArguments(const std::wstring& arguments, std::wstring& configured) {
    int count = 0;
    wchar_t** parsed = CommandLineToArgvW(arguments.c_str(), &count);
    if (parsed == nullptr) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    configured.clear();
    for (int index = 0; index < count; ++index) {
        if (wcscmp(parsed[index], L"--no-startup-window") == 0
                || wcscmp(parsed[index], L"about:blank") == 0) {
            continue;
        }
        if (!configured.empty()) {
            configured += L' ';
        }
        configured += QuoteBootstrapArgument(parsed[index]);
    }
    LocalFree(parsed);
    return S_OK;
}

/// Stops and joins a configuration worker before its owning settings controller is destroyed.
EdgeExtensionBootstrap::~EdgeExtensionBootstrap() {
    Stop();
}

/// Schedules profile preparation only while Edge is closed; running browser sessions are preserved.
HRESULT EdgeExtensionBootstrap::Refresh(const std::wstring& suppliedArguments,
        const std::wstring& suppliedExtensionPath) {
    if (running) {
        return S_OK;
    }
    if (worker.joinable()) {
        worker.join();
    }
    wchar_t* local = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local);
    if (FAILED(result)) {
        return result;
    }
    userDataPath = std::wstring(local) + L"\\Microsoft\\Edge\\User Data";
    CoTaskMemFree(local);
    arguments = suppliedArguments;
    extensionPath = suppliedExtensionPath;
    running = true;
    try {
        worker = std::jthread(Run, this);
    } catch (const std::exception& error) {
        running = false;
        lastError = E_FAIL;
        OutputDebugStringA(error.what());
    }
    return lastError;
}

/// Cancels preparation without closing a browser window opened by the user.
void EdgeExtensionBootstrap::Stop() {
    if (worker.joinable()) {
        worker.request_stop();
        worker.join();
    }
    running = false;
    lastError = S_OK;
}

/// Uses Edge's native WebUI API so that the browser maintains its own protected preference hashes.
void EdgeExtensionBootstrap::Run(std::stop_token stop, EdgeExtensionBootstrap* owner) {
    HRESULT result = RoInitialize(RO_INIT_MULTITHREADED);
    if (FAILED(result)) {
        owner->lastError = result;
        owner->running = false;
        return;
    }
    try {
        while (!stop.stop_requested() && IsEdgeRunning()) {
            Sleep(50);
        }
        if (stop.stop_requested()) {
            RoUninitialize();
            owner->running = false;
            return;
        }
        std::error_code error;
        std::filesystem::directory_iterator profiles(owner->userDataPath, error);
        bool foundProfile = false;
        if (!error) {
            for (const std::filesystem::directory_entry& profile : profiles) {
                std::wstring name = profile.path().filename().wstring();
                if (stop.stop_requested() || IsEdgeRunning()) {
                    break;
                }
                if ((name == L"Default" || name.starts_with(L"Profile ")) && profile.is_directory()) {
                    foundProfile = true;
                    if (!std::filesystem::exists(profile.path() / L"Preferences")
                            || NeedsBootstrap(profile.path(), owner->extensionPath)) {
                        result = owner->ConfigureProfile(name, stop);
                        if (FAILED(result)) {
                            break;
                        }
                    }
                }
            }
            if (!foundProfile && !stop.stop_requested() && !IsEdgeRunning()) {
                result = owner->ConfigureProfile(L"Default", stop);
            }
        } else if (error == std::errc::no_such_file_or_directory) {
            result = owner->ConfigureProfile(L"Default", stop);
        } else {
            result = HRESULT_FROM_WIN32(error.value());
        }
    } catch (const winrt::hresult_error& error) {
        result = error.code();
        OutputDebugStringW(error.message().c_str());
    } catch (const std::exception& error) {
        result = E_FAIL;
        OutputDebugStringA(error.what());
    }
    if (FAILED(result) && result != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
        OutputDebugStringW(L"Pilox: preparing the local Edge extension failed.\r\n");
    }
    RoUninitialize();
    owner->lastError = result;
    owner->running = false;
}

/// Prepares a profile on a private desktop and closes only that temporary browser instance.
HRESULT EdgeExtensionBootstrap::ConfigureProfile(const std::wstring& profile, std::stop_token stop) const {
    std::wstring baseArguments;
    HRESULT configured = BootstrapArguments(arguments, baseArguments);
    if (FAILED(configured)) {
        return configured;
    }
    SECURITY_ATTRIBUTES security{ sizeof(security), nullptr, TRUE };
    HANDLE inputRead = nullptr;
    HANDLE inputWrite = nullptr;
    HANDLE outputRead = nullptr;
    HANDLE outputWrite = nullptr;
    if (!CreatePipe(&inputRead, &inputWrite, &security, 0)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (!CreatePipe(&outputRead, &outputWrite, &security, 0)) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        CloseHandle(inputRead);
        CloseHandle(inputWrite);
        return result;
    }
    BOOL inheritance = SetHandleInformation(inputWrite, HANDLE_FLAG_INHERIT, 0);
    if (inheritance) {
        inheritance = SetHandleInformation(outputRead, HANDLE_FLAG_INHERIT, 0);
    }
    if (!inheritance) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        CloseHandle(inputRead);
        CloseHandle(inputWrite);
        CloseHandle(outputRead);
        CloseHandle(outputWrite);
        return result;
    }
    std::wstring command = baseArguments + L" --headless=new --do-not-de-elevate --remote-debugging-pipe";
    command += L" --remote-debugging-io-pipes=" + std::to_wstring(reinterpret_cast<UINT_PTR>(inputRead));
    command += L"," + std::to_wstring(reinterpret_cast<UINT_PTR>(outputWrite));
    command += L" --user-data-dir=" + QuoteBootstrapArgument(userDataPath);
    command += L" --profile-directory=" + QuoteBootstrapArgument(profile) + L" about:blank";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESHOWWINDOW;
    startup.wShowWindow = SW_HIDE;
    std::wstring desktopName = L"Pilox.EdgeBootstrap." + std::to_wstring(GetCurrentProcessId());
    desktopName += L"." + std::to_wstring(GetTickCount64());
    HDESK desktop = CreateDesktopW(desktopName.c_str(), nullptr, nullptr, 0, DESKTOP_CREATEWINDOW
        | DESKTOP_CREATEMENU | DESKTOP_ENUMERATE | DESKTOP_READOBJECTS | DESKTOP_WRITEOBJECTS, nullptr);
    if (desktop == nullptr) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        CloseHandle(inputRead);
        CloseHandle(inputWrite);
        CloseHandle(outputRead);
        CloseHandle(outputWrite);
        return result;
    }
    HDESK originalDesktop = GetThreadDesktop(GetCurrentThreadId());
    if (!SetThreadDesktop(desktop)) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        CloseHandle(inputRead);
        CloseHandle(inputWrite);
        CloseHandle(outputRead);
        CloseHandle(outputWrite);
        CloseDesktop(desktop);
        return result;
    }
    startup.lpDesktop = desktopName.data();
    PROCESS_INFORMATION process{};
    BOOL created = CreateProcessW(nullptr, command.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr,
        &startup, &process);
    HRESULT result = S_OK;
    if (!created) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(inputRead);
    CloseHandle(outputWrite);
    HANDLE startupMutex = nullptr;
    if (created) {
        try {
            result = IsolateBootstrapProcess(process.dwProcessId, process.hProcess, userDataPath, stop,
                startupMutex);
            std::string pending;
            JsonObject response;
            ULONGLONG targetDeadline = GetTickCount64() + 10000;
            if (SUCCEEDED(result)) {
                result = HRESULT_FROM_WIN32(ERROR_NOT_READY);
            }
            while (result == HRESULT_FROM_WIN32(ERROR_NOT_READY)
                    && !stop.stop_requested()
                    && GetTickCount64() < targetDeadline) {
                result = PipeCommand(inputWrite, outputRead, process.hProcess, 1, "Target.createTarget",
                    "{\"url\":\"edge://extensions\",\"hidden\":true}", "", stop, pending, response);
                if (result == HRESULT_FROM_WIN32(ERROR_NOT_READY)) {
                    Sleep(50);
                }
            }
            EnumDesktopWindows(desktop, KeepBootstrapWindowInactive, process.dwProcessId);
            std::string target;
            std::string session;
            if (SUCCEEDED(result)) {
                target = winrt::to_string(response.GetNamedString(L"targetId"));
                result = PipeCommand(inputWrite, outputRead, process.hProcess, 2, "Target.attachToTarget",
                    "{\"targetId\":\"" + target + "\",\"flatten\":true}", "", stop, pending, response);
            }
            if (SUCCEEDED(result)) {
                session = winrt::to_string(response.GetNamedString(L"sessionId"));
                ULONGLONG deadline = GetTickCount64() + 10000;
                bool ready = false;
                while (!ready && !stop.stop_requested() && GetTickCount64() < deadline) {
                    result = PipeCommand(inputWrite, outputRead, process.hProcess, 3, "Runtime.evaluate",
                        "{\"expression\":\"location.href.startsWith('edge://extensions') && document."
                        "readyState !== 'loading' && typeof chrome.developerPrivate !== 'undefined'\","
                        "\"returnByValue\":true}", session, stop, pending, response);
                    if (SUCCEEDED(result)) {
                        ready = response.GetNamedObject(L"result").GetNamedBoolean(L"value", false);
                    }
                    if (!ready) {
                        Sleep(20);
                    }
                }
                if (!ready) {
                    result = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
                }
                std::string identifier;
                if (SUCCEEDED(result)) {
                    result = ExtensionIdentifier(extensionPath, identifier);
                }
                std::string expression = "{\"expression\":\"(async function configure(){"
                    "await chrome.developerPrivate.updateProfileConfiguration({inDeveloperMode:true});"
                    "await chrome.management.setEnabled('" + identifier + "',true);"
                    "const profile=await chrome.developerPrivate.getProfileConfiguration();"
                    "return profile.inDeveloperMode;})()\",\"awaitPromise\":true,\"returnByValue\":true}";
                if (SUCCEEDED(result)) {
                    result = PipeCommand(inputWrite, outputRead, process.hProcess, 4, "Runtime.evaluate",
                        expression, session, stop, pending, response);
                }
                if (SUCCEEDED(result)
                        && (response.HasKey(L"exceptionDetails")
                            || !response.GetNamedObject(L"result").GetNamedBoolean(L"value", false))) {
                    OutputDebugStringW(response.Stringify().c_str());
                    result = E_ACCESSDENIED;
                }
            }
            if (!target.empty()) {
                HRESULT closed = PipeCommand(inputWrite, outputRead, process.hProcess, 5,
                    "Target.closeTarget", "{\"targetId\":\"" + target + "\"}", "", stop, pending, response);
                if (FAILED(closed)) {
                    OutputDebugStringW(L"Pilox: closing the hidden Edge configuration target failed.\r\n");
                }
            }
        } catch (const winrt::hresult_error& error) {
            result = error.code();
            OutputDebugStringW(error.message().c_str());
        } catch (const std::exception& error) {
            result = E_FAIL;
            OutputDebugStringA(error.what());
        }
    }
    CloseHandle(inputWrite);
    CloseHandle(outputRead);
    if (created) {
        DWORD exited = WaitForSingleObject(process.hProcess, 5000);
        if (exited != WAIT_OBJECT_0) {
            result = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
            BOOL terminated = TerminateProcess(process.hProcess, ERROR_CANCELLED);
            if (terminated) {
                WaitForSingleObject(process.hProcess, 5000);
            } else {
                OutputDebugStringW(L"Pilox: the temporary Edge configuration process did not exit.\r\n");
            }
        }
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    }
    if (startupMutex != nullptr) {
        if (!ReleaseMutex(startupMutex)) {
            OutputDebugStringW(L"Pilox: releasing the Edge startup mutex failed.\r\n");
        }
        CloseHandle(startupMutex);
    }
    if (!SetThreadDesktop(originalDesktop)) {
        OutputDebugStringW(L"Pilox: restoring the configuration worker's desktop failed.\r\n");
    }
    if (!CloseDesktop(desktop)) {
        OutputDebugStringW(L"Pilox: releasing the private Edge configuration desktop failed.\r\n");
    }
    return result;
}
