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

#include <windows.h>
#include <cstdio>
#include <cwchar>
#include "WindowSwitcherBridge.h"

/// Prefix of the window-switcher host synchronization objects.
constexpr wchar_t SharedPrefix[] = L"Local\\Pilox.Switcher.";

/// Waits for switcher shutdown or owner termination while processing runtime messages.
static HRESULT WaitForSwitcher(HANDLE owner, HANDLE stop) {
    HANDLE handles[]{ owner, stop };
    while (true) {
        DWORD waited = MsgWaitForMultipleObjectsEx(ARRAYSIZE(handles), handles, INFINITE, QS_ALLINPUT,
            MWMO_INPUTAVAILABLE);
        if (waited == WAIT_OBJECT_0 || waited == WAIT_OBJECT_0 + 1) {
            return S_OK;
        }
        if (waited == WAIT_FAILED) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            if (message.message == WM_QUIT) {
                return static_cast<HRESULT>(message.wParam);
            }
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
}

/// Runs the switcher host using the owner connection supplied through shared startup state.
int APIENTRY wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE previousInstance, _In_ LPWSTR commandLine,
        _In_ int showCommand) {
    UNREFERENCED_PARAMETER(instance);
    UNREFERENCED_PARAMETER(previousInstance);
    UNREFERENCED_PARAMETER(showCommand);
    if (*commandLine) {
        return ERROR_INVALID_PARAMETER;
    }
    wchar_t name[96]{};
    DWORD identifier = GetCurrentProcessId();
    swprintf_s(name, L"%s%lu.Stop", SharedPrefix, identifier);
    HANDLE stop = OpenEventW(SYNCHRONIZE, FALSE, name);
    swprintf_s(name, L"%s%lu.Ready", SharedPrefix, identifier);
    HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    swprintf_s(name, L"%s%lu.Status", SharedPrefix, identifier);
    HANDLE mapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, name);
    WindowSwitcherStatus* status;
    if (mapping) {
        status = static_cast<WindowSwitcherStatus*>(MapViewOfFile(mapping, FILE_MAP_ALL_ACCESS,
            0, 0, sizeof(WindowSwitcherStatus)));
    } else {
        status = nullptr;
    }
    HANDLE owner = status ? OpenProcess(SYNCHRONIZE, FALSE, status->ownerProcess) : nullptr;
    if (!stop || !ready || !status || !owner) {
        DWORD error = GetLastError();
        if (status) {
            UnmapViewOfFile(status);
        }
        HANDLE handles[]{ owner, stop, ready, mapping };
        for (HANDLE handle : handles) {
            if (handle) {
                CloseHandle(handle);
            }
        }
        return static_cast<int>(error);
    }
    void* runtime = nullptr;
    HRESULT result = CreateWindowSwitcherRuntime(&runtime);
    InterlockedExchange(&status->result, result);
    SetEvent(ready);
    if (result == S_OK) {
        result = WaitForSwitcher(owner, stop);
    }
    DestroyWindowSwitcherRuntime(runtime);
    UnmapViewOfFile(status);
    CloseHandle(mapping);
    CloseHandle(ready);
    CloseHandle(stop);
    CloseHandle(owner);
    return static_cast<int>(result);
}
