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

#pragma once

#include <windows.h>

#ifdef __cplusplus
/// Startup owner and result shared with the window-switcher host.
struct WindowSwitcherStatus {
    DWORD ownerProcess = 0;
    LONG result = E_PENDING;
};

extern "C" {
#endif
    /// Runtime lifetime and keyboard-hook adapter entry points.
    HRESULT CreateWindowSwitcherRuntime(void** runtime);
    void DestroyWindowSwitcherRuntime(void* runtime);
    HRESULT StartWindowSwitcherKeyboardHook(void);
    void StopWindowSwitcherKeyboardHook(void);
    BOOL WINAPI RegisterWindowSwitcherHotkey(HWND window, int id, UINT modifiers, UINT key);
    BOOL WINAPI UnregisterWindowSwitcherHotkey(HWND window, int id);
#ifdef __cplusplus
}
#endif

/// Routes the embedded switcher hotkey calls through the Pilox keyboard-hook adapter.
#ifdef PILOX_SWITCHER_HOTKEY_ADAPTER
#ifdef RegisterHotKey
#undef RegisterHotKey
#endif
#ifdef UnregisterHotKey
#undef UnregisterHotKey
#endif
#define RegisterHotKey RegisterWindowSwitcherHotkey
#define UnregisterHotKey UnregisterWindowSwitcherHotkey
#endif
