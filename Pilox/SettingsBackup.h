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
 * Last modified for version 1.4.3.1
 */

#pragma once

#include "EdgeSettingsState.h"

/// Groups settings that Pilox can restore independently when a feature is turned off.
enum class SettingsGroup {
    Browser,
    Taskbar,
    Explorer,
    Title
};

/// Shares one recovery file between the browser, taskbar, Explorer and title bar options.
class SettingsBackup {

public:
    std::vector<EdgeRegistryValue> values;
    std::vector<EdgeShortcutState> shortcuts;

    HRESULT Open();
    HRESULT Save() const;
    HRESULT ApplyAppearance(SettingsGroup group, bool enabled);
    HRESULT Restore(SettingsGroup group);
    HRESULT WriteValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size);
    static HRESULT ReadValue(HKEY root, const wchar_t* path, const wchar_t* name, bool& present, DWORD& type,
        std::vector<BYTE>& data);

private:
    std::wstring statePath;

    HRESULT InitializeStorage();
    HRESULT Capture(SettingsGroup group);
    HRESULT RestoreValue(const EdgeRegistryValue& value);
    HRESULT RestoreCompactMode(const EdgeRegistryValue& value);
};
