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

#include "StartupRegistration.h"
#include <taskschd.h>
#include <shellapi.h>
#include <sddl.h>
#include <comdef.h>
#include <wrl/client.h>
#include <string>
#include <vector>

/// COM smart-pointer type used by Task Scheduler registration.
using Microsoft::WRL::ComPtr;

/// Determines the current user's identity for the owned logon task.
static HRESULT StartupIdentity(std::wstring& account, std::wstring& name, std::wstring& executable) {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<BYTE> data(size);
    BOOL read = GetTokenInformation(token, TokenUser, data.data(), size, &size);
    DWORD failure = GetLastError();
    CloseHandle(token);
    if (!read) {
        return HRESULT_FROM_WIN32(failure);
    }
    TOKEN_USER* user = reinterpret_cast<TOKEN_USER*>(data.data());
    wchar_t* sid = nullptr;
    if (!ConvertSidToStringSidW(user->User.Sid, &sid)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    account = sid;
    LocalFree(sid);
    name = L"FortSoft.Pilox." + account;
    std::wstring path(32768, L'\0');
    DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (!length || length >= path.size()) {
        return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    }
    executable.assign(path.data(), length);
    return S_OK;
}

/// Connects to Task Scheduler and obtains the folder used by the startup task.
static HRESULT ConnectStartupService(ComPtr<ITaskService>& service, ComPtr<ITaskFolder>& folder) {
    HRESULT result = CoCreateInstance(CLSID_TaskScheduler, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(service.GetAddressOf()));
    _variant_t empty;
    if (SUCCEEDED(result)) {
        result = service->Connect(empty, empty, empty, empty);
    }
    if (SUCCEEDED(result)) {
        _bstr_t root(L"\\");
        result = service->GetFolder(root, folder.GetAddressOf());
    }
    return result;
}

/// Reads approved startup switches in either order without replacing the saved all-options mode.
static HRESULT ReadStartupArguments(IExecAction* execution, bool& automatic, bool& allOptions) {
    automatic = false;
    allOptions = false;
    _bstr_t arguments;
    HRESULT result = execution->get_Arguments(arguments.GetAddress());
    if (FAILED(result)) {
        return result;
    }
    const wchar_t* value = arguments.length() ? static_cast<const wchar_t*>(arguments) : L"";
    std::wstring command = L"Pilox.exe ";
    command += value;
    int count = 0;
    wchar_t** values = CommandLineToArgvW(command.c_str(), &count);
    if (!values) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    bool supported = true;
    for (int index = 1; index < count; ++index) {
        if (_wcsicmp(values[index], L"/startup") == 0 || _wcsicmp(values[index], L"-startup") == 0) {
            automatic = true;
        } else if (_wcsicmp(values[index], L"/all") == 0 || _wcsicmp(values[index], L"-all") == 0) {
            allOptions = true;
        } else {
            supported = false;
        }
    }
    LocalFree(values);
    automatic = automatic && supported;
    return S_OK;
}

/// Reads startup registration and reconciles the registered executable path.
HRESULT StartupRegistration::Read(bool& enabled, bool* pathChanged) const {
    enabled = false;
    if (pathChanged) {
        *pathChanged = false;
    }
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        return initialized;
    }
    bool changed = false;
    HRESULT result = ReadTask(enabled, changed);
    if (pathChanged) {
        *pathChanged = changed;
    }
    CoUninitialize();
    return result;
}

/// Creates or removes the application's startup registration.
HRESULT StartupRegistration::SetEnabled(bool enabled, bool allOptions) const {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        return initialized;
    }
    HRESULT result = WriteTask(enabled, allOptions);
    CoUninitialize();
    return result;
}

/// Reads the owned logon task and its executable path and startup marker.
HRESULT StartupRegistration::ReadTask(bool& enabled, bool& pathChanged) const {
    try {
        std::wstring account;
        std::wstring name;
        std::wstring executable;
        HRESULT result = StartupIdentity(account, name, executable);
        ComPtr<ITaskService> service;
        ComPtr<ITaskFolder> folder;
        ComPtr<IRegisteredTask> task;
        if (SUCCEEDED(result)) {
            result = ConnectStartupService(service, folder);
        }
        _bstr_t taskName(name.c_str());
        if (SUCCEEDED(result)) {
            result = folder->GetTask(taskName, task.GetAddressOf());
        }
        if (result == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
            return S_OK;
        }
        VARIANT_BOOL active = VARIANT_FALSE;
        if (SUCCEEDED(result)) {
            result = task->get_Enabled(&active);
        }
        ComPtr<ITaskDefinition> definition;
        ComPtr<IActionCollection> actions;
        ComPtr<IAction> action;
        ComPtr<IExecAction> execution;
        if (SUCCEEDED(result)) {
            result = task->get_Definition(definition.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = definition->get_Actions(actions.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = actions->get_Item(1, action.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = action.As(&execution);
        }
        _bstr_t path;
        if (SUCCEEDED(result)) {
            result = execution->get_Path(path.GetAddress());
        }
        if (SUCCEEDED(result)) {
            if (path.length() && _wcsicmp(path, executable.c_str()) == 0) {
                enabled = active != VARIANT_FALSE;
                if (enabled) {
                    bool automatic = false;
                    bool allOptions = false;
                    result = ReadStartupArguments(execution.Get(), automatic, allOptions);
                    if (SUCCEEDED(result) && !automatic) {
                        result = WriteTask(true, allOptions);
                    }
                }
            } else {
                pathChanged = true;
                result = folder->DeleteTask(taskName, 0);
            }
        }
        return result;
    } catch (const _com_error& failure) {
        OutputDebugStringW(L"Pilox: Reading Windows startup registration failed: ");
        OutputDebugStringW(failure.ErrorMessage());
        OutputDebugStringW(L"\r\n");
        return failure.Error();
    }
}

/// Creates or removes the elevated logon task with canonical /startup and optional /all arguments.
HRESULT StartupRegistration::WriteTask(bool enabled, bool allOptions) const {
    try {
        std::wstring account;
        std::wstring name;
        std::wstring executable;
        HRESULT result = StartupIdentity(account, name, executable);
        ComPtr<ITaskService> service;
        ComPtr<ITaskFolder> folder;
        if (SUCCEEDED(result)) {
            result = ConnectStartupService(service, folder);
        }
        if (FAILED(result)) {
            return result;
        }
        _bstr_t taskName(name.c_str());
        if (!enabled) {
            result = folder->DeleteTask(taskName, 0);
            if (result == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
                return S_OK;
            }
            return result;
        }
        ComPtr<ITaskDefinition> definition;
        ComPtr<IPrincipal> principal;
        ComPtr<ITriggerCollection> triggers;
        ComPtr<ITrigger> trigger;
        ComPtr<ILogonTrigger> logon;
        ComPtr<IActionCollection> actions;
        ComPtr<IAction> action;
        ComPtr<IExecAction> execution;
        ComPtr<ITaskSettings> settings;
        ComPtr<IRegisteredTask> registered;
        _bstr_t user(account.c_str());
        _bstr_t path(executable.c_str());
        _bstr_t arguments(allOptions ? L"/startup /all" : L"/startup");
        _bstr_t unlimited(L"PT0S");
        _variant_t userId(user);
        _variant_t empty;
        result = service->NewTask(0, definition.GetAddressOf());
        if (SUCCEEDED(result)) {
            result = definition->get_Principal(principal.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = principal->put_UserId(user);
        }
        if (SUCCEEDED(result)) {
            result = principal->put_LogonType(TASK_LOGON_INTERACTIVE_TOKEN);
        }
        if (SUCCEEDED(result)) {
            result = principal->put_RunLevel(TASK_RUNLEVEL_HIGHEST);
        }
        if (SUCCEEDED(result)) {
            result = definition->get_Triggers(triggers.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = triggers->Create(TASK_TRIGGER_LOGON, trigger.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = trigger.As(&logon);
        }
        if (SUCCEEDED(result)) {
            result = logon->put_UserId(user);
        }
        if (SUCCEEDED(result)) {
            result = definition->get_Actions(actions.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = actions->Create(TASK_ACTION_EXEC, action.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = action.As(&execution);
        }
        if (SUCCEEDED(result)) {
            result = execution->put_Path(path);
        }
        if (SUCCEEDED(result)) {
            result = execution->put_Arguments(arguments);
        }
        if (SUCCEEDED(result)) {
            result = definition->get_Settings(settings.GetAddressOf());
        }
        if (SUCCEEDED(result)) {
            result = settings->put_DisallowStartIfOnBatteries(VARIANT_FALSE);
        }
        if (SUCCEEDED(result)) {
            result = settings->put_StopIfGoingOnBatteries(VARIANT_FALSE);
        }
        if (SUCCEEDED(result)) {
            result = settings->put_ExecutionTimeLimit(unlimited);
        }
        if (SUCCEEDED(result)) {
            result = settings->put_MultipleInstances(TASK_INSTANCES_IGNORE_NEW);
        }
        if (SUCCEEDED(result)) {
            result = folder->RegisterTaskDefinition(taskName, definition.Get(), TASK_CREATE_OR_UPDATE, userId,
                empty, TASK_LOGON_INTERACTIVE_TOKEN, empty, registered.GetAddressOf());
        }
        return result;
    } catch (const _com_error& failure) {
        OutputDebugStringW(L"Pilox: Saving Windows startup registration failed: ");
        OutputDebugStringW(failure.ErrorMessage());
        OutputDebugStringW(L"\r\n");
        return failure.Error();
    }
}
