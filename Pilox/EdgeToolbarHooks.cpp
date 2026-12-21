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

#include "EdgeToolbarHooks.h"
#include "EdgeHook.h"
#include "EdgeSymbols.h"
#include "MinHook/MinHook.h"
#include <atomic>
#include <cstring>

#ifdef _WIN64
/// Native preference methods retain ownership of preference storage and notification delivery.
using ReadBrowserBoolean = bool(*)(void* preferences, const EdgeStringView* name);
using WriteBrowserBoolean = void(*)(void* preferences, const EdgeStringView* name, bool value);
using FindBrowserPreference = void*(*)(void* preferences, const EdgeStringView* name);

/// Native Edge toolbar preference, shared by its toolbar and appearance settings.
constexpr char FavoritesPreference[] = "browser.show_toolbar_bookmarks_button";
constexpr char HomePreference[] = "browser.show_home_button";

/// Native methods and detours retained after publication to browser threads.
static ReadBrowserBoolean originalReadBoolean = nullptr;
static WriteBrowserBoolean originalWriteBoolean = nullptr;
static FindBrowserPreference findPreference = nullptr;
static void* toolbarTargets[2]{};
static bool toolbarRetained = false;
static HRESULT toolbarStatus = S_FALSE;
static DWORD toolbarSymbolGeneration = 0;
static ULONGLONG nextToolbarAttempt = 0;
static std::atomic<ULONG_PTR> toolbarOptions{ 0 };
static thread_local bool synchronizingToolbar = false;

/// Recognizes the actual toolbar preference without depending on localized button captions.
static bool IsBrowserPreference(const EdgeStringView* name, const char* preference) {
    size_t length = std::strlen(preference);
    return name
        && name->text
        && name->length == length
        && std::memcmp(name->text, preference, length) == 0;
}

/// Applies the active toolbar and window options to native Boolean preferences.
static bool ReadToolbarBoolean(void* preferences, const EdgeStringView* name) {
    ULONG_PTR options = toolbarOptions.load(std::memory_order_acquire);
    if (options & EdgeBlankPageFlag && !synchronizingToolbar) {
        synchronizingToolbar = true;
        EdgeStringView favorites{ FavoritesPreference, sizeof(FavoritesPreference) - 1 };
        if (findPreference(preferences, &favorites) && originalReadBoolean(preferences, &favorites)) {
            originalWriteBoolean(preferences, &favorites, false);
            OutputDebugStringW(L"Pilox unpinned the Edge Favorites toolbar button.\n");
        }
        synchronizingToolbar = false;
    }
    if (options & EdgeBlankPageFlag
        && (IsBrowserPreference(name, "bookmark_bar.show_on_all_tabs")
            || IsBrowserPreference(name, "bookmark_bar.show_only_on_ntp"))) {
        return false;
    }
    return originalReadBoolean(preferences, name);
}

/// Enforces active options while preserving the original stored bar and tab preferences.
static void WriteToolbarBoolean(void* preferences, const EdgeStringView* name, bool value) {
    ULONG_PTR options = toolbarOptions.load(std::memory_order_acquire);
    if (options & EdgeBlankPageFlag && IsBrowserPreference(name, FavoritesPreference)) {
        value = false;
    }
    if (options & EdgeBlankPageFlag
        && (IsBrowserPreference(name, "bookmark_bar.show_on_all_tabs")
            || IsBrowserPreference(name, "bookmark_bar.show_only_on_ntp"))) {
        return;
    }
    originalWriteBoolean(preferences, name, value);
}

/// Rejects resolved addresses outside executable committed pages belonging to the expected module.
static bool IsToolbarCode(HMODULE module, const BYTE* address) {
    MEMORY_BASIC_INFORMATION memory{};
    return address
        && VirtualQuery(address, &memory, sizeof(memory))
        && memory.AllocationBase == module
        && memory.State == MEM_COMMIT
        && memory.Protect & 0xF0;
}

/// Resolves preference methods through validated callers and the native Boolean value constructor.
HRESULT ResolveEdgeToolbarMethods(HMODULE module, BYTE*& getter, BYTE*& setter) {
    EdgeSymbolTargets symbols;
    RequestEdgeSymbols(module, false, symbols);
    getter = EdgeSymbolAddress(module, symbols.readBoolean);
    setter = EdgeSymbolAddress(module, symbols.writeBoolean);
    BYTE* namedFind = EdgeSymbolAddress(module, symbols.findPreference);
    if (getter && setter && namedFind) {
        findPreference = reinterpret_cast<FindBrowserPreference>(namedFind);
        return S_OK;
    }
    BYTE* read = FindEdgePattern(module, ".text",
        "48 8B 49 ?? 48 8D 05 ?? ?? ?? ?? 48 8D 54 24 ?? 48 89 02 48 C7 42 08 25 00 00 00 E8 "
        "?? ?? ?? ?? 89 C3 0F 57 C0", FavoritesPreference, 4);
    BYTE* write = FindEdgePattern(module, ".text",
        "44 8A 84 24 ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 8D 54 24 ?? 48 89 02 48 C7 42 08 18 "
        "00 00 00 48 89 F9 E8 ?? ?? ?? ?? 80 BC 24", HomePreference, 8);
    if (!read || !write) {
        RequestEdgeSymbols(module, true, symbols);
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    getter = EdgeCallTarget(read + 27);
    setter = EdgeCallTarget(write + 34);
    if (!IsToolbarCode(module, getter) || !IsToolbarCode(module, setter)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    }
    BYTE* constructor = FindEdgeCall(setter, 0);
    BYTE* setValue = FindEdgeCall(setter, 1);
    const BYTE booleanConstructor[]{ 0x48, 0x89, 0xC8, 0x88, 0x11, 0xC6, 0x41, 0x18, 0x01, 0xC3 };
    if (!IsToolbarCode(module, constructor)
            || !IsToolbarCode(module, setValue)
            || std::memcmp(constructor, booleanConstructor, sizeof(booleanConstructor)) != 0) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    BYTE* findCall = nullptr;
    BYTE* find = FindEdgeCall(setValue, 0, &findCall);
    const BYTE checkedPreference[]{ 0x48, 0x85, 0xC0, 0x0F, 0x84 };
    const BYTE checkedType[]{ 0x8A, 0x48, 0x18, 0x3A, 0x4E, 0x18 };
    if (!IsToolbarCode(module, find)
            || !findCall
            || std::memcmp(findCall + 5, checkedPreference, sizeof(checkedPreference)) != 0
            || std::memcmp(findCall + 14, checkedType, sizeof(checkedType)) != 0) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    }
    findPreference = reinterpret_cast<FindBrowserPreference>(find);
    return S_OK;
}

/// Removes only detours which have never been published to a browser thread.
static HRESULT RemoveToolbarHooks() {
    for (void*& target : toolbarTargets) {
        if (target) {
            MH_STATUS status = MH_RemoveHook(target);
            if (status != MH_OK && status != MH_ERROR_NOT_CREATED) {
                return ReportEdgeHookFailure(L"remove unpublished toolbar", target, status);
            }
            target = nullptr;
        }
    }
    return S_OK;
}

/// Creates both preference hooks before publishing the native toolbar behavior.
static HRESULT PrepareToolbarHooks(HMODULE module) {
    HRESULT result = RemoveToolbarHooks();
    if (FAILED(result)) {
        return result;
    }
    BYTE* getter = nullptr;
    BYTE* setter = nullptr;
    result = ResolveEdgeToolbarMethods(module, getter, setter);
    if (FAILED(result)) {
        return result;
    }
    MH_STATUS status = MH_CreateHook(getter, reinterpret_cast<void*>(ReadToolbarBoolean),
        reinterpret_cast<void**>(&originalReadBoolean));
    if (status == MH_OK) {
        toolbarTargets[0] = getter;
        status = MH_CreateHook(setter, reinterpret_cast<void*>(WriteToolbarBoolean),
            reinterpret_cast<void**>(&originalWriteBoolean));
    }
    if (status != MH_OK) {
        result = ReportEdgeHookFailure(L"create toolbar", setter, status);
        HRESULT removed = RemoveToolbarHooks();
        if (FAILED(removed)) {
            return removed;
        }
        return result;
    }
    toolbarTargets[1] = setter;
    HMODULE hookModule = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(ReadToolbarBoolean), &hookModule)) {
        HRESULT failure = HRESULT_FROM_WIN32(GetLastError());
        HRESULT removed = RemoveToolbarHooks();
        if (FAILED(removed)) {
            return removed;
        }
        return failure;
    }
    toolbarRetained = true;
    return S_OK;
}
#endif

/// Updates toolbar integration independently of the already installed tab and window hooks.
HRESULT UpdateEdgeToolbarHooks(HMODULE module, ULONG_PTR options) {
#ifdef _WIN64
    if (!options) {
        return StopEdgeToolbarHooks();
    }
    if (toolbarOptions.load(std::memory_order_acquire)) {
        toolbarOptions.store(options, std::memory_order_release);
        return S_OK;
    }
    if (!toolbarRetained) {
        DWORD generation = EdgeSymbolGeneration();
        if (toolbarSymbolGeneration != generation) {
            toolbarStatus = S_FALSE;
            toolbarSymbolGeneration = generation;
        }
        if (toolbarStatus == HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH)
                || FAILED(toolbarStatus) && GetTickCount64() < nextToolbarAttempt) {
            return toolbarStatus;
        }
        toolbarStatus = PrepareToolbarHooks(module);
        nextToolbarAttempt = GetTickCount64() + 1000;
        if (FAILED(toolbarStatus)) {
            return toolbarStatus;
        }
    }
    HRESULT result = S_OK;
    for (void* target : toolbarTargets) {
        MH_STATUS status = MH_EnableHook(target);
        if (status != MH_OK && status != MH_ERROR_ENABLED) {
            result = ReportEdgeHookFailure(L"enable toolbar", target, status);
            HRESULT stopped = StopEdgeToolbarHooks();
            if (FAILED(stopped)) {
                return stopped;
            }
            return result;
        }
    }
    toolbarOptions.store(options, std::memory_order_release);
    return S_OK;
#else
    UNREFERENCED_PARAMETER(module);
    UNREFERENCED_PARAMETER(options);
    return S_FALSE;
#endif
}

/// Withdraws toolbar behavior while retaining trampolines reachable by an in-flight browser call.
HRESULT StopEdgeToolbarHooks() {
#ifdef _WIN64
    toolbarOptions.store(0, std::memory_order_release);
    HRESULT result = S_OK;
    for (void* target : toolbarTargets) {
        if (target) {
            MH_STATUS status = MH_DisableHook(target);
            if (status != MH_OK && status != MH_ERROR_DISABLED) {
                result = ReportEdgeHookFailure(L"disable toolbar", target, status);
            }
        }
    }
    return result;
#else
    return S_OK;
#endif
}

/// Reports retained toolbar trampolines to the shared hook allocator owner.
bool RetainsEdgeToolbarHooks() {
#ifdef _WIN64
    return toolbarRetained;
#else
    return false;
#endif
}
