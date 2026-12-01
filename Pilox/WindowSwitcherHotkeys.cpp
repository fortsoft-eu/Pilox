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

#include "WindowSwitcherBridge.h"
#include <array>
#include <atomic>
#include <cstdio>
#include <mutex>

/// Registered hotkey destination, identifier and key combination.
struct WindowSwitcherHotkeyRoute {
    HWND window = nullptr;
    int id = 0;
    UINT modifiers = 0;
    UINT key = 0;
};

/// Keyboard-hook thread and its readiness and stop events.
static HANDLE keyboardThread = nullptr;
static HANDLE keyboardReady = nullptr;
static HANDLE keyboardStop = nullptr;

/// Keyboard-hook startup result.
static std::atomic<HRESULT> keyboardResult{ E_PENDING };

/// Hotkey routes, claimed keys and synchronization, in initialization order.
static std::array<WindowSwitcherHotkeyRoute, 8> hotkeys{};
static std::array<bool, 256> claimedKeys{};
static std::mutex hotkeyGate;

/// Writes the failed keyboard-hook operation and its error code to diagnostics.
static void ReportKeyboardFailure(const wchar_t* operation, DWORD error) {
    wchar_t message[192]{};
    swprintf_s(message, L"Pilox switcher %s failed: %lu.\n", operation, error);
    OutputDebugStringW(message);
}

/// Clears the hotkeys recorded by the switcher keyboard-hook integration.
static void ClearHotkeys() {
    std::lock_guard<std::mutex> guard(hotkeyGate);
    hotkeys.fill(WindowSwitcherHotkeyRoute{});
    claimedKeys.fill(false);
}

/// Registers a switcher hotkey for handling by the keyboard-hook thread.
BOOL WINAPI RegisterWindowSwitcherHotkey(HWND window, int id, UINT modifiers, UINT key) {
    if (!window || !key || key >= claimedKeys.size() || !(modifiers & MOD_ALT)) {
        SetLastError(ERROR_INVALID_PARAMETER);
        return FALSE;
    }
    std::lock_guard<std::mutex> guard(hotkeyGate);
    for (WindowSwitcherHotkeyRoute& route : hotkeys) {
        if (route.window == window && route.id == id) {
            route = WindowSwitcherHotkeyRoute{ window, id, modifiers, key };
            return TRUE;
        }
    }
    for (WindowSwitcherHotkeyRoute& route : hotkeys) {
        if (!route.window) {
            route = WindowSwitcherHotkeyRoute{ window, id, modifiers, key };
            return TRUE;
        }
    }
    SetLastError(ERROR_NOT_ENOUGH_MEMORY);
    return FALSE;
}

/// Removes a switcher hotkey from the keyboard-hook integration.
BOOL WINAPI UnregisterWindowSwitcherHotkey(HWND window, int id) {
    std::lock_guard<std::mutex> guard(hotkeyGate);
    for (WindowSwitcherHotkeyRoute& route : hotkeys) {
        if (route.window == window && route.id == id) {
            route = WindowSwitcherHotkeyRoute{};
            return TRUE;
        }
    }
    SetLastError(ERROR_HOTKEY_NOT_REGISTERED);
    return FALSE;
}

/// Releases the recorded ownership of a key claimed by the switcher.
static bool ReleaseClaimedKey(WPARAM message, const KBDLLHOOKSTRUCT& event) {
    if (message != WM_KEYUP && message != WM_SYSKEYUP || event.vkCode >= claimedKeys.size()) {
        return false;
    }
    std::lock_guard<std::mutex> guard(hotkeyGate);
    bool claimed = claimedKeys[event.vkCode];
    claimedKeys[event.vkCode] = false;
    return claimed;
}

/// Routes a matching key press to the registered switcher action.
static bool RouteKeyDown(WPARAM message, const KBDLLHOOKSTRUCT& event) {
    if (message != WM_KEYDOWN && message != WM_SYSKEYDOWN || event.vkCode >= claimedKeys.size()) {
        return false;
    }
    UINT modifiers = event.flags & LLKHF_ALTDOWN ? MOD_ALT : 0;
    if (GetAsyncKeyState(VK_SHIFT) < 0) {
        modifiers |= MOD_SHIFT;
    }
    if (GetAsyncKeyState(VK_CONTROL) < 0) {
        modifiers |= MOD_CONTROL;
    }
    std::lock_guard<std::mutex> guard(hotkeyGate);
    for (const WindowSwitcherHotkeyRoute& route : hotkeys) {
        if (route.window && route.key == event.vkCode && route.modifiers == modifiers) {
            LPARAM details = MAKELPARAM(modifiers, event.vkCode);
            BOOL posted = PostMessageW(route.window, WM_HOTKEY, static_cast<WPARAM>(route.id), details);
            if (posted) {
                claimedKeys[event.vkCode] = true;
            }
            return posted || claimedKeys[event.vkCode];
        }
    }
    return claimedKeys[event.vkCode];
}

/// Processes switcher key events and forwards unhandled input to the next keyboard hook.
static LRESULT CALLBACK KeyboardProcedure(int code, WPARAM message, LPARAM parameter) {
    if (code != HC_ACTION || !parameter) {
        return CallNextHookEx(nullptr, code, message, parameter);
    }
    const KBDLLHOOKSTRUCT& event = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(parameter);
    bool claimedRelease = ReleaseClaimedKey(message, event);
    LRESULT next = CallNextHookEx(nullptr, code, message, parameter);
    if (next) {
        return next;
    }
    return claimedRelease || RouteKeyDown(message, event) ? 1 : 0;
}

/// Runs the switcher keyboard-hook thread and its native message loop.
static DWORD WINAPI KeyboardThreadProcedure(void* parameter) {
    UNREFERENCED_PARAMETER(parameter);
    MSG message{};
    PeekMessageW(&message, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    HHOOK hook = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProcedure, GetModuleHandleW(nullptr), 0);
    HRESULT result = hook ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    keyboardResult.store(result);
    SetEvent(keyboardReady);
    if (!hook) {
        return static_cast<DWORD>(result);
    }
    while (true) {
        DWORD waited =
            MsgWaitForMultipleObjectsEx(1, &keyboardStop, INFINITE, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (waited == WAIT_OBJECT_0) {
            break;
        }
        if (waited == WAIT_FAILED) {
            ReportKeyboardFailure(L"keyboard message wait", GetLastError());
            break;
        }
        while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&message);
        }
    }
    if (!UnhookWindowsHookEx(hook)) {
        ReportKeyboardFailure(L"keyboard hook removal", GetLastError());
    }
    return 0;
}

/// Closes the handles owned by the switcher keyboard-hook thread.
static void ReleaseKeyboardHandles() {
    CloseHandle(keyboardThread);
    CloseHandle(keyboardReady);
    CloseHandle(keyboardStop);
    keyboardThread = nullptr;
    keyboardReady = nullptr;
    keyboardStop = nullptr;
}

/// Requests keyboard-hook shutdown and releases its thread resources.
void StopWindowSwitcherKeyboardHook() {
    ClearHotkeys();
    if (keyboardThread) {
        if (!SetEvent(keyboardStop)) {
            DWORD error = GetLastError();
            ReportKeyboardFailure(L"keyboard stop event", error);
            ExitProcess(error);
        }
        DWORD waited = WaitForSingleObject(keyboardThread, 5000);
        if (waited != WAIT_OBJECT_0) {
            DWORD error = waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError();
            ReportKeyboardFailure(L"keyboard thread shutdown", error);
            ExitProcess(error);
        }
    }
    ReleaseKeyboardHandles();
}

/// Starts the keyboard-hook thread and waits for its initialization result.
HRESULT StartWindowSwitcherKeyboardHook() {
    if (keyboardThread) {
        return S_FALSE;
    }
    keyboardReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    keyboardStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!keyboardReady || !keyboardStop) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        ReleaseKeyboardHandles();
        return result;
    }
    keyboardResult.store(E_PENDING);
    keyboardThread = CreateThread(nullptr, 0, KeyboardThreadProcedure, nullptr, 0, nullptr);
    if (!keyboardThread) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        ReleaseKeyboardHandles();
        return result;
    }
    DWORD waited = WaitForSingleObject(keyboardReady, 5000);
    HRESULT result = keyboardResult.load();
    if (waited != WAIT_OBJECT_0) {
        result = HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
    }
    if (FAILED(result)) {
        StopWindowSwitcherKeyboardHook();
    }
    return result;
}
