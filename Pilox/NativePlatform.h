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
#include <cstddef>

/// Preserves and restores the process theme flags overridden by Pilox.
class ProcessThemeState {

public:
    bool Apply(bool enabled);

private:
    SRWLOCK lock = SRWLOCK_INIT;
    DWORD previousFlags = 0;
    DWORD appliedFlags = 0;
    bool overridden = false;
};

/// Native system, shell-window, nonclient-metric and directory-entry functions.
bool IsWindows11();
bool IsWindows8OrLater();
bool IsRunDialog(HWND window);
bool IsThemeProcessAllowed(HWND window, bool explorerProcess);
bool IsExplorerFolderWindow(HWND window);
bool IsExplorerWindow(HWND window);
bool IsBasicWindowAllowed(HWND window);
bool IsClassicWindowAllowed(HWND window);
HRESULT ReadSystemWindowMetrics(NONCLIENTMETRICSW& metrics);
void HideDotFileEntries(void* buffer, size_t length, unsigned long informationClass);
