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
#include <vector>

/// Window properties that carry the Explorer context-menu request and last result.
constexpr wchar_t ExplorerMenusEnabledProperty[] = L"Pilox.ExplorerMenus.Enabled";
constexpr wchar_t ExplorerMenusErrorProperty[] = L"Pilox.ExplorerMenus.Error";

/// Records one original import-table entry so a context-menu hook can be restored.
struct ExplorerImportPatch {
    void** slot = nullptr;
    void* previous = nullptr;
    void* replacement = nullptr;
};

/// Tracks an in-flight import callback until its original native call has returned.
class ExplorerContextMenuCall {

public:
    ExplorerContextMenuCall();
    ~ExplorerContextMenuCall();
    ExplorerContextMenuCall(const ExplorerContextMenuCall& other) = delete;
    ExplorerContextMenuCall& operator=(const ExplorerContextMenuCall& other) = delete;
};

/// Installs and restores native Explorer context-menu presenter hooks.
class ExplorerMenu {

public:
    ExplorerMenu() = default;
    ~ExplorerMenu();
    ExplorerMenu(const ExplorerMenu& other) = delete;
    ExplorerMenu& operator=(const ExplorerMenu& other) = delete;
    HRESULT Start(bool enabled = true, HWND controller = nullptr);
    HRESULT SetEnabled(bool value, HWND controller = nullptr);
    HRESULT Stop();

private:
    HMODULE explorerFrame = nullptr;
    HMODULE shell = nullptr;
    std::vector<ExplorerImportPatch> patches;

    HRESULT Patch(HMODULE module, const char* name, void* replacement);
};
