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

#include "ExplorerMenu.h"
#include <shlwapi.h>
#include <objbase.h>
#include <delayimp.h>
#include <atomic>
#include <mutex>
#include <cstring>

/// Native context-menu presenter classes, interfaces and service.
constexpr CLSID LegacyPresenter = {
    0x86CA1AA0,
    0x34AA,
    0x4E8B,
    { 0xA5, 0x09, 0x50, 0xC9, 0x05, 0xBA, 0xE2, 0xA2 }
};

constexpr CLSID CurrentPresenter = {
    0x51668040,
    0x5E31,
    0x4023,
    { 0xBB, 0xE3, 0x14, 0x91, 0x63, 0xBD, 0x80, 0xF1 }
};

constexpr IID PresenterInterface = {
    0x706461D1,
    0xAC5F,
    0x4730,
    { 0xBF, 0xE3, 0xCA, 0xC6, 0xCA, 0xD5, 0xEF, 0x5E }
};

constexpr IID PresenterInterface2 = {
    0x37A472F7,
    0x63CF,
    0x4CCF,
    { 0xA8, 0x8B, 0x52, 0x31, 0xA3, 0xC7, 0xD8, 0xB6 }
};

constexpr GUID PresenterService = {
    0xB306C5B1,
    0xB4F2,
    0x473C,
    { 0xB6, 0xFF, 0x70, 0x1B, 0x24, 0x6C, 0xE2, 0xD2 }
};

/// Context-menu hook synchronization, activation and owner.
static std::mutex contextGate;
static std::atomic<LONG> contextCallbacks{ 0 };
static bool processTerminating = false;
static std::atomic<bool> contextEnabled{ false };
static std::atomic<HWND> contextController{ nullptr };
static ExplorerMenu* contextOwner = nullptr;

/// Records process termination before C++ teardown without waiting for already terminated threads.
extern "C" BOOL APIENTRY DllMain(HINSTANCE instance, DWORD reason, void* reserved) {
    UNREFERENCED_PARAMETER(instance);
    if (reason == DLL_PROCESS_DETACH && reserved != nullptr) {
        processTerminating = true;
    }
    return TRUE;
}

/// Records a context-menu import callback before it calls application or COM code.
ExplorerContextMenuCall::ExplorerContextMenuCall() {
    contextCallbacks.fetch_add(1, std::memory_order_acq_rel);
}

/// Records completion after the callback's native activation request has returned.
ExplorerContextMenuCall::~ExplorerContextMenuCall() {
    contextCallbacks.fetch_sub(1, std::memory_order_acq_rel);
}

/// Returns whether this process should use the enabled Explorer context-menu hook.
static bool IsContextEnabled() {
    if (!contextEnabled.load()) {
        return false;
    }
    HWND owner = contextController.load();
    return !owner || IsWindow(owner) && GetPropW(owner, ExplorerMenusEnabledProperty);
}

/// Creates the context-menu presenter through the selected activation path.
static HRESULT WINAPI CreateContextPresenter(REFCLSID clsid, IUnknown* outer, DWORD context, REFIID iid,
        void** value) {
    ExplorerContextMenuCall callback;
    if (IsContextEnabled()
            && iid == PresenterInterface2
            && (clsid == LegacyPresenter || clsid == CurrentPresenter)) {
        if (value) {
            *value = nullptr;
        }
        return REGDB_E_CLASSNOTREG;
    }
    return CoCreateInstance(clsid, outer, context, iid, value);
}

/// Resolves the requested context-menu presenter interface.
static HRESULT WINAPI QueryContextPresenter(IUnknown* object, REFGUID service, REFIID iid, void** value) {
    ExplorerContextMenuCall callback;
    if (IsContextEnabled()
            && service == PresenterService
            && (iid == PresenterInterface || iid == PresenterInterface2)) {
        if (value) {
            *value = nullptr;
        }
        return E_FAIL;
    }
    return IUnknown_QueryService(object, service, iid, value);
}

/// Finds a named function in a module's import table.
static void** FindNamedImport(BYTE* base, IMAGE_THUNK_DATA* names, IMAGE_THUNK_DATA* addresses,
        const char* name) {
    for (size_t index = 0; names[index].u1.AddressOfData; ++index) {
        if (IMAGE_SNAP_BY_ORDINAL(names[index].u1.Ordinal)) {
            continue;
        }
        IMAGE_IMPORT_BY_NAME* entry = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base
            + names[index].u1.AddressOfData);
        if (std::strcmp(reinterpret_cast<const char*>(entry->Name), name) == 0) {
            return reinterpret_cast<void**>(&addresses[index].u1.Function);
        }
    }
    return nullptr;
}

/// Locates the Explorer import entry required for the context-menu hook.
static void** FindExplorerImport(HMODULE module, const char* name) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    IMAGE_NT_HEADERS* header = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    DWORD imports = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
    if (imports) {
        IMAGE_IMPORT_DESCRIPTOR* item = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + imports);
        for (; item->Name; ++item) {
            if (!item->OriginalFirstThunk) {
                continue;
            }
            IMAGE_THUNK_DATA* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + item->OriginalFirstThunk);
            IMAGE_THUNK_DATA* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + item->FirstThunk);
            void** slot = FindNamedImport(base, names, slots, name);
            if (slot) {
                return slot;
            }
        }
    }
    DWORD delay = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].VirtualAddress;
    if (delay) {
        ImgDelayDescr* item = reinterpret_cast<ImgDelayDescr*>(base + delay);
        for (; item->rvaDLLName; ++item) {
            IMAGE_THUNK_DATA* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + item->rvaINT);
            IMAGE_THUNK_DATA* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + item->rvaIAT);
            void** slot = FindNamedImport(base, names, slots, name);
            if (slot) {
                return slot;
            }
        }
    }
    return nullptr;
}

/// Replaces an import pointer while preserving the original page protection.
static HRESULT ExchangeExplorerImport(void** slot, void* replacement, void* expected) {
    DWORD protection = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &protection)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    void* previous = InterlockedCompareExchangePointer(slot, replacement, expected);
    DWORD unused = 0;
    if (!VirtualProtect(slot, sizeof(*slot), protection, &unused)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (previous == expected || previous == replacement) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
}

/// Restores any import pointers still owned by this hook object.
ExplorerMenu::~ExplorerMenu() {
    if (!processTerminating && contextOwner == this && FAILED(Stop())) {
        OutputDebugStringW(L"Pilox could not restore its Explorer context-menu imports.\n");
    }
}

/// Installs or restores one tracked context-menu import patch.
HRESULT ExplorerMenu::Patch(HMODULE module, const char* name, void* replacement) {
    void** slot = FindExplorerImport(module, name);
    if (!slot) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    patches.push_back(ExplorerImportPatch{ slot, *slot, replacement });
    return ExchangeExplorerImport(slot, replacement, patches.back().previous);
}

/// Finds and patches the supported Explorer context-menu activation imports.
HRESULT ExplorerMenu::Start(bool enabled, HWND controller) {
    std::unique_lock<std::mutex> guard(contextGate);
    if (contextOwner == this) {
        return S_FALSE;
    }
    if (contextOwner) {
        return HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS);
    }
    contextOwner = this;
    explorerFrame = LoadLibraryExW(L"ExplorerFrame.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    HRESULT result = explorerFrame ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    if (SUCCEEDED(result)) {
        shell = LoadLibraryExW(L"shell32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!shell) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    if (SUCCEEDED(result)) {
        result = Patch(explorerFrame, "CoCreateInstance", reinterpret_cast<void*>(CreateContextPresenter));
    }
    if (SUCCEEDED(result)) {
        result = Patch(shell, "IUnknown_QueryService", reinterpret_cast<void*>(QueryContextPresenter));
    }
    if (SUCCEEDED(result)) {
        contextController.store(controller);
        contextEnabled.store(enabled);
        return S_OK;
    }
    guard.unlock();
    HRESULT restored = Stop();
    if (FAILED(restored)) {
        OutputDebugStringW(L"Pilox Explorer context-menu import rollback failed.\n");
    }
    return result;
}

/// Updates whether the installed context-menu hooks affect activation requests.
HRESULT ExplorerMenu::SetEnabled(bool value, HWND controller) {
    std::lock_guard<std::mutex> guard(contextGate);
    if (contextOwner != this) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_STATE);
    }
    if (controller) {
        contextController.store(controller);
    }
    contextEnabled.store(value);
    return S_OK;
}

/// Disables the hooks and restores the original import targets.
HRESULT ExplorerMenu::Stop() {
    std::lock_guard<std::mutex> guard(contextGate);
    if (contextOwner != this) {
        return S_FALSE;
    }
    contextEnabled.store(false);
    HRESULT result = S_OK;
    for (const ExplorerImportPatch& patch : patches) {
        HRESULT restored = ExchangeExplorerImport(patch.slot, patch.previous, patch.replacement);
        if (FAILED(restored)) {
            result = restored;
        }
    }
    if (FAILED(result)) {
        return result;
    }
    while (contextCallbacks.load(std::memory_order_acquire)) {
        Sleep(1);
    }
    patches.clear();
    if (shell) {
        FreeLibrary(shell);
    }
    if (explorerFrame) {
        FreeLibrary(explorerFrame);
    }
    shell = nullptr;
    explorerFrame = nullptr;
    contextController.store(nullptr);
    contextOwner = nullptr;
    return S_OK;
}
