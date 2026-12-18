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
 * Last modified for version 1.4.2.0
 */

#include "EdgeToolbarHooks.h"
#include "EdgeHook.h"
#include "MinHook/MinHook.h"
#include <atomic>
#include <cstring>

#ifdef _WIN64
#include "MinHook/hde64.h"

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
static ULONGLONG nextToolbarAttempt = 0;
static std::atomic<bool> toolbarEnabled{ false };
static thread_local bool synchronizingToolbar = false;

/// Recognizes the actual toolbar preference without depending on localized button captions.
static bool IsFavoritesPreference(const EdgeStringView* name) {
    return name
        && name->text
        && name->length == sizeof(FavoritesPreference) - 1
        && std::memcmp(name->text, FavoritesPreference, sizeof(FavoritesPreference) - 1) == 0;
}

/// Uses the native preference service to unpin Favorites as soon as the profile becomes available.
static bool ReadToolbarBoolean(void* preferences, const EdgeStringView* name) {
    if (toolbarEnabled.load(std::memory_order_acquire) && !synchronizingToolbar) {
        synchronizingToolbar = true;
        EdgeStringView favorites{ FavoritesPreference, sizeof(FavoritesPreference) - 1 };
        if (findPreference(preferences, &favorites) && originalReadBoolean(preferences, &favorites)) {
            originalWriteBoolean(preferences, &favorites, false);
            OutputDebugStringW(L"Pilox unpinned the Edge Favorites toolbar button.\n");
        }
        synchronizingToolbar = false;
    }
    return originalReadBoolean(preferences, name);
}

/// Keeps the toolbar preference unpinned while the browser simplification option is active.
static void WriteToolbarBoolean(void* preferences, const EdgeStringView* name, bool value) {
    if (toolbarEnabled.load(std::memory_order_acquire) && IsFavoritesPreference(name)) {
        value = false;
    }
    originalWriteBoolean(preferences, name, value);
}

/// Resolves one direct call within a bounded native function using the bundled instruction decoder.
static BYTE* FindToolbarCall(BYTE* function, unsigned requested, BYTE** callSite = nullptr) {
    size_t offset = 0;
    unsigned found = 0;
    while (offset < 256) {
        hde64s instruction{};
        unsigned length = hde64_disasm(function + offset, &instruction);
        if (!length || instruction.flags & F_ERROR || instruction.opcode == 0xC3) {
            return nullptr;
        }
        if (instruction.opcode == 0xE8) {
            if (found == requested) {
                if (callSite) {
                    *callSite = function + offset;
                }
                return EdgeCallTarget(function + offset);
            }
            ++found;
        }
        offset += length;
    }
    return nullptr;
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
static HRESULT ResolveToolbarMethods(HMODULE module, BYTE*& getter, BYTE*& setter) {
    BYTE* read = FindEdgePattern(module, ".text",
        "48 8B 49 ?? 48 8D 05 ?? ?? ?? ?? 48 8D 54 24 ?? 48 89 02 48 C7 42 08 25 00 00 00 E8 "
        "?? ?? ?? ?? 89 C3 0F 57 C0", FavoritesPreference, 4);
    BYTE* write = FindEdgePattern(module, ".text",
        "44 8A 84 24 ?? ?? ?? ?? 48 8D 05 ?? ?? ?? ?? 48 8D 54 24 ?? 48 89 02 48 C7 42 08 18 "
        "00 00 00 48 89 F9 E8 ?? ?? ?? ?? 80 BC 24", HomePreference, 8);
    if (!read || !write) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    getter = EdgeCallTarget(read + 27);
    setter = EdgeCallTarget(write + 34);
    if (!IsToolbarCode(module, getter) || !IsToolbarCode(module, setter)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    }
    BYTE* constructor = FindToolbarCall(setter, 0);
    BYTE* setValue = FindToolbarCall(setter, 1);
    const BYTE booleanConstructor[]{ 0x48, 0x89, 0xC8, 0x88, 0x11, 0xC6, 0x41, 0x18, 0x01, 0xC3 };
    if (!IsToolbarCode(module, constructor)
            || !IsToolbarCode(module, setValue)
            || std::memcmp(constructor, booleanConstructor, sizeof(booleanConstructor)) != 0) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    BYTE* findCall = nullptr;
    BYTE* find = FindToolbarCall(setValue, 0, &findCall);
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
    result = ResolveToolbarMethods(module, getter, setter);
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
    toolbarRetained = true;
    return S_OK;
}
#endif

/// Updates toolbar integration independently of the already installed tab and window hooks.
HRESULT UpdateEdgeToolbarHooks(HMODULE module, bool enabled) {
#ifdef _WIN64
    if (!enabled) {
        return StopEdgeToolbarHooks();
    }
    if (toolbarEnabled.load(std::memory_order_acquire)) {
        return S_OK;
    }
    if (!toolbarRetained) {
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
    toolbarEnabled.store(true, std::memory_order_release);
    return S_OK;
#else
    UNREFERENCED_PARAMETER(module);
    UNREFERENCED_PARAMETER(enabled);
    return S_FALSE;
#endif
}

/// Withdraws toolbar behavior while retaining trampolines reachable by an in-flight browser call.
HRESULT StopEdgeToolbarHooks() {
#ifdef _WIN64
    toolbarEnabled.store(false, std::memory_order_release);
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
