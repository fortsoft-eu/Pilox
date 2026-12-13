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

#pragma once

#include "EdgeSettingsState.h"
#include "EdgeExtensionBootstrap.h"
#include <vector>

/// Owns browser overrides, periodic enforcement, and conditional restoration of original settings.
class EdgeSettingsController {

public:
    EdgeSettingsController() = default;
    ~EdgeSettingsController();
    EdgeSettingsController(const EdgeSettingsController&) = delete;
    EdgeSettingsController& operator=(const EdgeSettingsController&) = delete;

    HRESULT SetEnabled(bool squareContent, bool simplify, bool keepWindowOpen);
    HRESULT Refresh(bool force = false);
    HRESULT Stop();
    bool HasSquareContent() const;
    bool IsSimplified() const;
    bool KeepsWindowOpen() const;

private:
    EdgeExtensionBootstrap extensionBootstrap;
    bool squareContent = false;
    bool simplify = false;
    bool keepWindowOpen = false;
    bool recovered = false;
    ULONGLONG refreshed = 0;
    HRESULT lastError = S_OK;
    std::wstring extensionPath;
    std::wstring statePath;
    std::vector<EdgeRegistryValue> values;
    std::vector<EdgeShortcutState> shortcuts;

    HRESULT InitializeStorage();
    HRESULT SaveState() const;
    HRESULT ApplyPolicies();
    HRESULT PrepareBlankPage() const;
    HRESULT ApplyRegistryCommands();
    HRESULT ApplyShortcuts();
    HRESULT ApplyShortcut(const std::wstring& path);
    HRESULT WriteValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type,
        const void* data, DWORD size);
    std::wstring ConfigureArguments(const std::wstring& arguments, bool executable) const;
};
