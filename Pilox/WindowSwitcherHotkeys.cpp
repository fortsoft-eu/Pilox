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
 * Last modified for version 1.3.0.0
 */

#include "WindowSwitcherBridge.h"
#include <cwchar>

extern "C" IMAGE_DOS_HEADER __ImageBase;

/// Window classes for the shell shortcut receiver and the Pilox switcher.
static const wchar_t ImmersiveClass[] = L"ApplicationManager_ImmersiveShellWindow";
static const wchar_t SwitcherClass[] = L"SimpleWindowSwitcher_{BEA057BB-66C7-4758-A610-FAE6013E9F98}";

/// Window properties that identify the connected shell and the shortcuts it forwards.
static const wchar_t ShellProperty[] = L"Pilox.Switcher.Shell";
static const wchar_t MaskProperty[] = L"Pilox.Switcher.AltTabMask";

/// Alt+Tab modifier combinations in switcher hotkey ID order, starting at ID 1.
static const UINT TabModifiers[]{
    MOD_ALT,
    MOD_ALT | MOD_SHIFT,
    MOD_ALT | MOD_CONTROL,
    MOD_ALT | MOD_SHIFT | MOD_CONTROL
};

/// Shell connection and separate masks for directly registered and forwarded shortcuts.
static HWND attachedShell;
static HHOOK messageHook;
static UINT registeredTabs;
static UINT forwardedTabs;

/// Checks whether the process executable matches the expected full path, ignoring case.
static bool HasProcessImage(DWORD processId, const wchar_t* expected) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return false;
    }
    wchar_t actual[MAX_PATH]{};
    DWORD length = ARRAYSIZE(actual);
    BOOL read = QueryFullProcessImageNameW(process, 0, actual, &length);
    CloseHandle(process);
    return read && CompareStringOrdinal(actual, -1, expected, -1, TRUE) == CSTR_EQUAL;
}

/// Checks that the destination process runs the companion executable beside this DLL.
static bool IsSwitcherHost(DWORD processId) {
    wchar_t expected[MAX_PATH]{};
    HMODULE module = reinterpret_cast<HMODULE>(&__ImageBase);
    DWORD length = GetModuleFileNameW(module, expected, ARRAYSIZE(expected));
    if (!length || length >= ARRAYSIZE(expected)) {
        return false;
    }
    wchar_t* extension = wcsrchr(expected, L'.');
    if (!extension || _wcsicmp(extension, L".dll")) {
        return false;
    }
    wcscpy_s(extension, 5, L".exe");
    return HasProcessImage(processId, expected);
}

/// Finds the shortcut receiver owned by the desktop shell and identifies its thread and process.
static HWND FindImmersiveShell(DWORD& thread, DWORD& process) {
    HWND shell = FindWindowW(ImmersiveClass, nullptr);
    DWORD desktopProcess = 0;
    thread = GetWindowThreadProcessId(shell, &process);
    if (!thread
            || !GetWindowThreadProcessId(GetShellWindow(), &desktopProcess)
            || process != desktopProcess) {
        return nullptr;
    }
    return shell;
}

/// Returns the mask bit for a one-based switcher hotkey ID.
static UINT TabBit(UINT id) {
    UINT index = id - 1;
    return 1U << index;
}

/// Maps the Shift and Control modifiers of an Alt+Tab shortcut to its switcher hotkey ID.
static UINT HotkeyId(UINT modifiers) {
    return 1 + ((modifiers & MOD_SHIFT) != 0) + 2 * ((modifiers & MOD_CONTROL) != 0);
}

/// Grants the verified switcher host foreground access and delivers its requested Alt+Tab shortcut.
static bool ForwardTab(MSG& message) {
    UINT modifiers = LOWORD(message.lParam);
    if (HIWORD(message.lParam) != VK_TAB
            || !(modifiers & MOD_ALT)
            || modifiers & ~(MOD_ALT | MOD_SHIFT | MOD_CONTROL)) {
        return false;
    }
    DWORD thread = 0;
    DWORD process = 0;
    HWND shell = FindImmersiveShell(thread, process);
    if (!shell
            || thread != GetCurrentThreadId()
            || process != GetCurrentProcessId()
            || message.hwnd && GetWindowThreadProcessId(message.hwnd, nullptr) != thread) {
        return false;
    }
    HWND window = FindWindowW(SwitcherClass, nullptr);
    if (!window || GetPropW(window, ShellProperty) != shell) {
        return false;
    }
    UINT id = HotkeyId(modifiers);
    UINT mask = static_cast<UINT>(reinterpret_cast<UINT_PTR>(GetPropW(window, MaskProperty)));
    if (!(mask & TabBit(id))) {
        return false;
    }
    DWORD host = 0;
    return GetWindowThreadProcessId(window, &host)
        && IsSwitcherHost(host)
        && AllowSetForegroundWindow(host)
        && PostMessageW(window, WM_HOTKEY, id, message.lParam);
}

/// Consumes a shell hotkey only after Pilox receives permission to activate and the message is posted.
static LRESULT CALLBACK ForwardShellHotkey(int code, WPARAM action, LPARAM parameter) {
    if (code == HC_ACTION && action == PM_REMOVE && parameter) {
        MSG* message = reinterpret_cast<MSG*>(parameter);
        if (message->message == WM_HOTKEY && ForwardTab(*message)) {
            message->message = WM_NULL;
        }
    }
    return CallNextHookEx(nullptr, code, action, parameter);
}

/// Removes the forwarding properties from the switcher window and detaches the shell hook.
static void DisconnectShell(HWND window) {
    RemovePropW(window, ShellProperty);
    RemovePropW(window, MaskProperty);
    if (messageHook && !UnhookWindowsHookEx(messageHook)) {
        DWORD error = GetLastError();
        if (error != ERROR_INVALID_HOOK_HANDLE) {
            wchar_t message[96]{};
            swprintf_s(message, L"Pilox could not detach the Alt+Tab shell hook (error %lu).\n", error);
            OutputDebugStringW(message);
        }
    }
    messageHook = nullptr;
    attachedShell = nullptr;
}

/// Registers previously forwarded shortcuts directly when they become available.
static HRESULT RetryNativeTabs(HWND window) {
    for (int id = 1; id <= 4; id++) {
        UINT bit = TabBit(id);
        if (!(forwardedTabs & bit)) {
            continue;
        }
        if (RegisterHotKey(window, id, TabModifiers[id - 1], VK_TAB)) {
            registeredTabs |= bit;
            forwardedTabs &= ~bit;
        } else {
            DWORD error = GetLastError();
            if (error != ERROR_HOTKEY_ALREADY_REGISTERED) {
                return HRESULT_FROM_WIN32(error);
            }
        }
    }
    return S_OK;
}

/// Updates shortcut forwarding and returns S_FALSE while the shell receiver is unavailable.
static HRESULT UpdateShellTabs(HWND window, bool retryNative) {
    if (!forwardedTabs) {
        return S_OK;
    }
    DWORD thread = 0;
    DWORD process = 0;
    HWND shell = FindImmersiveShell(thread, process);
    HANDLE mask = reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(forwardedTabs));
    if (shell && shell == attachedShell && GetPropW(window, ShellProperty) == shell) {
        if (GetPropW(window, MaskProperty) != mask && !SetPropW(window, MaskProperty, mask)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        return S_OK;
    }
    if (attachedShell) {
        DisconnectShell(window);
    }
    if (!shell) {
        return S_FALSE;
    }
    if (retryNative) {
        HRESULT result = RetryNativeTabs(window);
        if (FAILED(result) || !forwardedTabs) {
            return result;
        }
        mask = reinterpret_cast<HANDLE>(static_cast<UINT_PTR>(forwardedTabs));
    }
    wchar_t explorer[MAX_PATH]{};
    UINT size = GetWindowsDirectoryW(explorer, ARRAYSIZE(explorer));
    if (!size
            || size >= ARRAYSIZE(explorer)
            || wcscat_s(explorer, L"\\explorer.exe")
            || !HasProcessImage(process, explorer)) {
        return E_ACCESSDENIED;
    }
    HMODULE module = reinterpret_cast<HMODULE>(&__ImageBase);
    messageHook = SetWindowsHookExW(WH_GETMESSAGE, ForwardShellHotkey, module, thread);
    if (!messageHook) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    attachedShell = shell;
    if (!SetPropW(window, ShellProperty, shell) || !SetPropW(window, MaskProperty, mask)) {
        HRESULT error = HRESULT_FROM_WIN32(GetLastError());
        DisconnectShell(window);
        return error;
    }
    return S_OK;
}

/// Reconnects to a recreated shell and retries direct registration of previously forwarded shortcuts.
HRESULT RefreshWindowSwitcherTabHotkeys(HWND window) {
    return UpdateShellTabs(window, true);
}

/// Registers an Alt+Tab shortcut or requests forwarding when the combination is already registered.
BOOL RegisterWindowSwitcherTabHotkey(HWND window, int id, UINT modifiers) {
    if (id < 1
            || id > 4
            || modifiers != TabModifiers[id - 1]
            || GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    UINT bit = TabBit(id);
    if (RegisterHotKey(window, id, modifiers, VK_TAB)) {
        registeredTabs |= bit;
        return TRUE;
    }
    if (GetLastError() != ERROR_HOTKEY_ALREADY_REGISTERED) {
        return FALSE;
    }
    forwardedTabs |= bit;
    HRESULT result = UpdateShellTabs(window, false);
    if (FAILED(result)) {
        forwardedTabs &= ~bit;
        SetLastError(HRESULT_CODE(result));
        return FALSE;
    }
    return TRUE;
}

/// Disconnects shell forwarding and releases the hotkeys registered by the switcher window.
void UnregisterWindowSwitcherTabHotkeys(HWND window) {
    if (attachedShell) {
        DisconnectShell(window);
    }
    for (int id = 1; id <= 4; id++) {
        if (registeredTabs & TabBit(id)) {
            UnregisterHotKey(window, id);
        }
    }
    registeredTabs = 0;
    forwardedTabs = 0;
}
