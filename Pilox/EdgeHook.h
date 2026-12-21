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

#pragma once

#include <windows.h>
#include <cstddef>
#include <string_view>

/// Matches the two-word string view passed to native Edge URL entry points.
struct EdgeStringView {
    const char* text;
    size_t length;
};

/// Publishes requested browser behavior and native hook failures through the controller window.
constexpr wchar_t EdgeHookOptionsProperty[] = L"Pilox.Edge.Options";
constexpr wchar_t EdgeHookErrorProperty[] = L"Pilox.Edge.Error";

/// Selects direct blank new tabs and preservation of the window after its last tab closes.
constexpr ULONG_PTR EdgeBlankPageFlag = 1;
constexpr ULONG_PTR EdgeKeepWindowFlag = 2;
constexpr ULONG_PTR EdgeSquareContentFlag = 4;

/// Starts a new host generation after the previous host has completed its hook teardown.
void BeginEdgeHooks(HWND owner);

/// Publishes options only after complete installation, retrying transient failures with a bounded delay.
HRESULT UpdateEdgeHooks(HWND owner);

/// Closes the host generation and restores native entry points without freeing reachable code.
HRESULT StopEdgeHooks();

/// Keeps the shared MinHook allocator alive whenever a browser thread may still use its trampolines.
bool RetainsEdgeHooks();

#ifdef _WIN64
BYTE* FindEdgePattern(HMODULE module, const char* section, std::string_view pattern,
    const char* reference = nullptr, size_t instruction = 0);
BYTE* EdgeCallTarget(BYTE* call);
BYTE* FindEdgeCall(BYTE* function, unsigned requested, BYTE** callSite = nullptr);
HRESULT ReportEdgeHookFailure(const wchar_t* operation, void* target, int status);
#endif
