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

#include "EdgeHook.h"
#include "EdgeToolbarHooks.h"
#include "EdgeAppearanceHooks.h"
#include "EdgeSymbols.h"
#include "MinHook/MinHook.h"
#include <atomic>
#include <cstring>
#include <cwchar>
#include <string_view>
#include <vector>

#ifdef _WIN64
#include "MinHook/hde64.h"

/// Native browser entry points for replacement-tab eligibility and its owning state.
using PrepareSpawn = bool(*)(void* browser, void* contents, void* completion);
using SpawnOwner = void*(*)(void* browser);
using SetSpawn = void(*)(void* owner, bool enabled);

/// Native URL construction and move operations that retain Edge ownership of internal storage.
using ConstructUrl = void*(*)(void* url, const EdgeStringView* text);
using MoveUrl = void*(*)(void* destination, void* source);

/// Minimum delay between retries after a transient native-hook installation failure.
constexpr ULONGLONG EdgeHookRetryDelay = 1000;

/// Controller generation allowed to publish browser options.
static HWND edgeOwner = nullptr;

/// Original browser entry points and the native accessors used to enable replacement tabs.
static PrepareSpawn originalPrepareSpawn = nullptr;
static SpawnOwner spawnOwner = nullptr;
static SetSpawn nativeSetSpawn = nullptr;
static DWORD appliedSymbolGeneration = 0;
static ConstructUrl originalConstructUrl = nullptr;
static MoveUrl originalMoveUrl = nullptr;

/// Owned detour targets retained for the process lifetime once their entry points can be reached.
static void* hookTargets[3] = {};

/// Published browser options, installation synchronization and retry state.
static std::atomic<ULONG_PTR> edgeOptions{ 0 };
static SRWLOCK edgeHookLock = SRWLOCK_INIT;
static HRESULT initializationStatus = S_FALSE;
static ULONGLONG nextHookAttempt = 0;
static bool hooksRetained = false;
static ULONG_PTR supportedEdgeOptions = 0;

/// Validates a module image and returns its native PE headers.
static IMAGE_NT_HEADERS* ImageHeader(HMODULE module) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (!module || dos->e_magic != IMAGE_DOS_SIGNATURE) {
        return nullptr;
    }
    IMAGE_NT_HEADERS* header = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (header->Signature == IMAGE_NT_SIGNATURE) {
        return header;
    }
    return nullptr;
}

/// Converts one hexadecimal pattern character to its numeric value.
static int HexDigit(char value) {
    if (value >= '0' && value <= '9') {
        return value - '0';
    }
    if (value >= 'A' && value <= 'F') {
        return value - 'A' + 10;
    }
    return -1;
}

/// Converts a hexadecimal pattern with wildcards into a sequence of bytes.
static bool ParseEdgePattern(std::string_view pattern, std::vector<int>& bytes) {
    for (size_t index = 0; index < pattern.size();) {
        if (pattern[index] == ' ') {
            ++index;
        } else if (pattern[index] == '?' && index + 1 < pattern.size() && pattern[index + 1] == '?') {
            bytes.push_back(-1);
            index += 2;
        } else if (index + 1 < pattern.size()) {
            int high = HexDigit(pattern[index]);
            int low = HexDigit(pattern[index + 1]);
            if (high < 0 || low < 0) {
                return false;
            }
            bytes.push_back(high * 16 + low);
            index += 2;
        } else {
            return false;
        }
    }
    return !bytes.empty();
}

/// Compares a byte sequence against a pattern with wildcard support.
static bool MatchesEdgePattern(const BYTE* address, const std::vector<int>& bytes) {
    for (size_t index = 0; index < bytes.size(); ++index) {
        if (bytes[index] >= 0 && bytes[index] != address[index]) {
            return false;
        }
    }
    return true;
}

/// Validates a RIP-relative string reference within the module image.
static bool MatchesEdgeReference(HMODULE module, DWORD imageSize, const BYTE* address, const char* reference,
        size_t instruction) {
    LONG displacement = 0;
    std::memcpy(&displacement, address + instruction + 3, sizeof(displacement));
    INT_PTR target = reinterpret_cast<INT_PTR>(address + instruction + 7) + displacement;
    INT_PTR first = reinterpret_cast<INT_PTR>(module);
    size_t length = std::strlen(reference) + 1;
    const bool invalidTarget = target < first
        || static_cast<ULONGLONG>(target - first) + length > imageSize
        || std::memcmp(reinterpret_cast<const void*>(target), reference, length) != 0;
    return !invalidTarget;
}

/// Finds a unique byte pattern with wildcard support in the requested PE section.
BYTE* FindEdgePattern(HMODULE module, const char* section, std::string_view pattern, const char* reference,
        size_t instruction) {
    IMAGE_NT_HEADERS* header = ImageHeader(module);
    if (!header) {
        return nullptr;
    }
    std::vector<int> bytes;
    if (!ParseEdgePattern(pattern, bytes)) {
        return nullptr;
    }
    if (reference && (bytes.size() < 7 || instruction > bytes.size() - 7)) {
        return nullptr;
    }
    IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(header);
    BYTE* found = nullptr;
    for (WORD index = 0; index < header->FileHeader.NumberOfSections; ++index) {
        const IMAGE_SECTION_HEADER& entry = sections[index];
        if (std::strncmp(reinterpret_cast<const char*>(entry.Name),
                section, IMAGE_SIZEOF_SHORT_NAME)) {
            continue;
        }
        BYTE* begin = reinterpret_cast<BYTE*>(module) + entry.VirtualAddress;
        SIZE_T size = entry.Misc.VirtualSize;
        if (bytes.size() > size) {
            continue;
        }
        for (SIZE_T offset = 0; offset <= size - bytes.size(); ++offset) {
            BYTE* address = begin + offset;
            if (!MatchesEdgePattern(address, bytes)) {
                continue;
            }
            if (reference
                && !MatchesEdgeReference(module, header->OptionalHeader.SizeOfImage, address,
                    reference, instruction)) {
                continue;
            }
            if (found) {
                return nullptr;
            }
            found = address;
        }
    }
    return found;
}

/// Limits detours to the Edge browser process, excluding renderers and WebView2 hosts.
static bool IsEdgeBrowserProcess() {
    wchar_t path[MAX_PATH] = {};
    if (!GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
        return false;
    }
    const wchar_t* separator = std::wcsrchr(path, L'\\');
    const wchar_t* name = separator ? separator + 1 : path;
    return _wcsicmp(name, L"msedge.exe") == 0 && !std::wcsstr(GetCommandLineW(), L"--type=");
}

/// Recognizes the native Edge and Chromium new-tab addresses replaced by the blank-page option.
static bool IsNewTabAddress(const EdgeStringView& text) {
    const char* addresses[] = {
        "chrome://newtab/",
        "edge://newtab/",
        "chrome://newtab",
        "edge://newtab"
    };
    for (const char* address : addresses) {
        size_t length = std::strlen(address);
        if (text.length == length && std::memcmp(text.text, address, length) == 0) {
            return true;
        }
    }
    return false;
}

/// Preserves native completion cleanup and enables replacement-tab eligibility for a last-tab close.
/// Null contents skip native opt-in and opt-out prompts before the replacement state is enabled.
static bool PrepareSpawnHook(void* browser, void* contents, void* completion) {
    if (!(edgeOptions.load(std::memory_order_acquire) & EdgeKeepWindowFlag)) {
        return originalPrepareSpawn(browser, contents, completion);
    }
    bool result = originalPrepareSpawn(browser, nullptr, completion);
    nativeSetSpawn(spawnOwner(browser), true);
    return result;
}

/// Constructs native new-tab URLs as about:blank when blank new tabs are enabled.
static void* ConstructUrlHook(void* url, const EdgeStringView* text) {
    if (edgeOptions.load(std::memory_order_acquire) & EdgeBlankPageFlag && IsNewTabAddress(*text)) {
        EdgeStringView blank{ "about:blank", 11 };
        return originalConstructUrl(url, &blank);
    }
    return originalConstructUrl(url, text);
}

/// Replaces moved new-tab URLs while preserving native string and parsed-URL ownership.
/// The string layout and URL buffer size match the verified Edge x64 constructor and move code.
static void* MoveUrlHook(void* destination, void* source) {
    if (edgeOptions.load(std::memory_order_acquire) & EdgeBlankPageFlag) {
        BYTE* bytes = static_cast<BYTE*>(source);
        signed char length = static_cast<signed char>(bytes[0x17]);
        EdgeStringView text;
        if (length >= 0) {
            text.text = static_cast<const char*>(source);
            text.length = length;
        } else {
            text.text = *static_cast<const char**>(source);
            text.length = *reinterpret_cast<size_t*>(bytes + 8);
        }
        if (IsNewTabAddress(text)) {
            originalMoveUrl(destination, source);
            alignas(void*) BYTE url[0x78] = {};
            EdgeStringView blank{ "about:blank", 11 };
            originalConstructUrl(url, &blank);
            return originalMoveUrl(destination, url);
        }
    }
    return originalMoveUrl(destination, source);
}

/// Resolves the destination of a relative CALL instruction identified by a validated code pattern.
BYTE* EdgeCallTarget(BYTE* call) {
    LONG displacement = 0;
    std::memcpy(&displacement, call + 1, sizeof(displacement));
    return call + 5 + displacement;
}

/// Resolves one direct call within a bounded native function using the bundled instruction decoder.
BYTE* FindEdgeCall(BYTE* function, unsigned requested, BYTE** callSite) {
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

/// Records the failed MinHook operation without hiding rollback failures.
HRESULT ReportEdgeHookFailure(const wchar_t* operation, void* target, int status) {
    wchar_t message[192] = {};
    swprintf_s(message, L"Pilox could not %s Edge hook %p (MinHook status %d).\r\n",
        operation, target, status);
    OutputDebugStringW(message);
    return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
}

/// Removes only owned trampolines that have never been exposed to a browser thread.
static HRESULT RemoveUnpublishedEdgeHooks() {
    HRESULT result = S_OK;
    for (void*& target : hookTargets) {
        if (target) {
            MH_STATUS status = MH_RemoveHook(target);
            if (status == MH_OK || status == MH_ERROR_NOT_CREATED) {
                target = nullptr;
            } else {
                result = ReportEdgeHookFailure(L"remove unpublished", target, status);
            }
        }
    }
    return result;
}

/// Restores every owned entry point while preserving trampolines reachable by an in-flight call.
static HRESULT DisableEdgeHooks() {
    HRESULT result = S_OK;
    for (void* target : hookTargets) {
        if (target) {
            MH_STATUS status = MH_DisableHook(target);
            if (status != MH_OK && status != MH_ERROR_DISABLED) {
                result = ReportEdgeHookFailure(L"disable", target, status);
            }
        }
    }
    return result;
}

/// Enables available targets without withdrawing another successfully installed browser feature.
static HRESULT EnableEdgeHooks() {
    HRESULT result = S_OK;
    supportedEdgeOptions = 0;
    for (size_t index = 0; index < ARRAYSIZE(hookTargets); ++index) {
        void* target = hookTargets[index];
        if (!target || index == 2 && !(supportedEdgeOptions & EdgeBlankPageFlag)) {
            continue;
        }
        MH_STATUS status = MH_EnableHook(target);
        if (status != MH_OK && status != MH_ERROR_ENABLED) {
            result = ReportEdgeHookFailure(L"enable", target, status);
        } else if (index == 0) {
            supportedEdgeOptions |= EdgeKeepWindowFlag;
        } else if (index == 1) {
            supportedEdgeOptions |= EdgeBlankPageFlag;
        }
    }
    return result;
}

/// Creates the complete owned set and pins its code before exposing any native entry point.
static HRESULT CreateEdgeHooks(BYTE* prepare, BYTE* construct, BYTE* move) {
    MH_STATUS status = MH_Initialize();
    if (status != MH_OK && status != MH_ERROR_ALREADY_INITIALIZED) {
        return ReportEdgeHookFailure(L"initialize", nullptr, status);
    }
    void* targets[] = {
        prepare,
        construct,
        move
    };
    void* detours[] = {
        reinterpret_cast<void*>(PrepareSpawnHook),
        reinterpret_cast<void*>(ConstructUrlHook),
        reinterpret_cast<void*>(MoveUrlHook)
    };
    void** originals[] = {
        reinterpret_cast<void**>(&originalPrepareSpawn),
        reinterpret_cast<void**>(&originalConstructUrl),
        reinterpret_cast<void**>(&originalMoveUrl)
    };
    HMODULE hookModule = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(PrepareSpawnHook), &hookModule)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    for (size_t index = 0; index < ARRAYSIZE(targets); ++index) {
        if (!targets[index] || hookTargets[index]) {
            continue;
        }
        status = MH_CreateHook(targets[index], detours[index], originals[index]);
        if (status != MH_OK) {
            result = ReportEdgeHookFailure(L"create", targets[index], status);
        } else {
            hookTargets[index] = targets[index];
            hooksRetained = true;
        }
    }
    HRESULT enabled = EnableEdgeHooks();
    if (FAILED(enabled)) {
        return enabled;
    }
    return result;
}


static HRESULT ResolveSpawnMethods(HMODULE module, BYTE* prepare, const EdgeSymbolTargets& symbols) {
    if (!prepare) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    BYTE* owner = EdgeSymbolAddress(module, symbols.owner);
    BYTE* setter = EdgeSymbolAddress(module, symbols.spawnSet);
    if (!owner) {
        owner = FindEdgeCall(prepare, 0);
    }
    if (!setter) {
        const BYTE prefix[]{ 0x31, 0xFF, 0x48, 0x89, 0xD9, 0x31, 0xD2, 0xE8 };
        for (size_t offset = 0; offset < 512; ++offset) {
            if (std::memcmp(prepare + offset, prefix, sizeof(prefix)) == 0) {
                if (setter) {
                    return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
                }
                setter = EdgeCallTarget(prepare + offset + sizeof(prefix) - 1);
            }
        }
        if (!setter || setter[0] != 0x88 || setter[1] != 0x51 || setter[3] != 0xC3) {
            return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        }
    }
    if (!owner) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    spawnOwner = reinterpret_cast<SpawnOwner>(owner);
    nativeSetSpawn = reinterpret_cast<SetSpawn>(setter);
    return S_OK;
}

/// Resolves unique native code patterns and installs only the browser detours owned by Pilox.
static HRESULT PrepareEdgeHooks(HMODULE module) {
    EdgeSymbolTargets symbols;
    RequestEdgeSymbols(module, false, symbols);
    appliedSymbolGeneration = EdgeSymbolGeneration();
    HRESULT removed = hooksRetained ? S_OK : RemoveUnpublishedEdgeHooks();
    if (FAILED(removed)) {
        return removed;
    }
    BYTE* prepare = FindEdgePattern(module, ".text",
        "41 57 41 56 41 54 56 57 55 53 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 31 E0 "
        "48 89 84 24 ?? ?? ?? ?? 48 85 C9 0F 84 ?? ?? ?? ?? 4C 89 C6 49 89 D7 48 89 CF "
        "48 8B 49 10 48 8B 01 48 8B 80 18 02 00 00 FF 15 ?? ?? ?? ?? 49 89 C6 48 89 F9 "
        "E8 ?? ?? ?? ?? 48 89 C3 48 89 C1");
    BYTE* construct = FindEdgePattern(module, ".text",
        "41 57 41 56 41 54 56 57 55 53 48 81 EC ?? ?? ?? ?? 48 89 CE 48 8B 05 ?? ?? ?? ?? "
        "48 31 E0 48 89 84 24 ?? ?? ?? ?? 31 C0 48 89 41 10 0F 57 C0 0F 11 01 C6 41 19 00 "
        "48 8D 79 20 0F 28 0D ?? ?? ?? ?? 0F 11 49 20 0F 11 49 30 0F 11 49 40 0F 11 49 50 "
        "66 C7 41 60 00 00 0F 11 41 68 0F 10 0A");
    BYTE* move = FindEdgePattern(module, ".text",
        "56 57 53 48 81 EC ?? ?? ?? ?? 48 89 CE 48 8B 05 ?? ?? ?? ?? 48 31 E0 48 89 84 24 "
        "?? ?? ?? ?? 80 79 17 00 0F 88 ?? ?? ?? ?? 48 8B 42 10 48 89 46 10 0F 10 02 0F 11 06 "
        "31 C0 88 42 17 88 02 8A 42 18");
    if (!prepare) {
        prepare = FindEdgePattern(module, ".text",
            "41 57 41 56 41 54 56 57 55 53 48 81 EC ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? 48 31 E0 "
            "48 89 84 24 ?? ?? ?? ?? 48 85 C9 0F 84 ?? ?? ?? ?? 4C 89 C6 49 89 D6 48 89 CF "
            "E8 ?? ?? ?? ?? 48 89 C3 48 89 C1 E8 ?? ?? ?? ?? 84 C0 74 ?? 31 FF 48 89 F1 E8");
    }
    if (!construct) {
        construct = FindEdgePattern(module, ".text",
            "41 57 41 56 41 55 41 54 56 57 55 53 48 81 EC ?? ?? ?? ?? 48 89 CE 48 8B 05 "
            "?? ?? ?? ?? 48 31 E0 48 89 84 24 ?? ?? ?? ?? 31 C0 48 89 41 10 0F 57 C0 0F 11 01 "
            "66 89 41 19 48 8D 79 20 0F 28 0D ?? ?? ?? ?? 0F 11 49 20 0F 11 49 30 0F 11 49 40 "
            "0F 11 49 50 66 89 41 60 0F 11 41 68 0F 10 0A");
    }
    BYTE* namedPrepare = EdgeSymbolAddress(module, symbols.prepare);
    BYTE* namedConstruct = EdgeSymbolAddress(module, symbols.construct);
    if (namedPrepare) {
        prepare = namedPrepare;
    }
    if (namedConstruct && namedConstruct != construct) {
        construct = namedConstruct;
        move = nullptr;
    }
    if (hookTargets[0]) {
        prepare = static_cast<BYTE*>(hookTargets[0]);
    } else if (FAILED(ResolveSpawnMethods(module, prepare, symbols))) {
        prepare = nullptr;
    }
    if (hookTargets[1]) {
        construct = static_cast<BYTE*>(hookTargets[1]);
    }
    if (!prepare || !construct) {
        RequestEdgeSymbols(module, true, symbols);
    }
    if (!prepare && !construct) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    appliedSymbolGeneration = EdgeSymbolGeneration();
    return CreateEdgeHooks(prepare, construct, move);
}

#endif

/// Starts a new host generation after the previous host has completed its hook teardown.
void BeginEdgeHooks(HWND owner) {
#ifdef _WIN64
    AcquireSRWLockExclusive(&edgeHookLock);
    edgeOwner = owner;
    edgeOptions.store(0, std::memory_order_release);
    initializationStatus = S_FALSE;
    nextHookAttempt = 0;
    ReleaseSRWLockExclusive(&edgeHookLock);
#else
    UNREFERENCED_PARAMETER(owner);
#endif
}

/// Publishes options only after complete installation, retrying transient failures with a bounded delay.
HRESULT UpdateEdgeHooks(HWND owner) {
#ifdef _WIN64
    static const bool browser = IsEdgeBrowserProcess();
    if (!browser) {
        return S_FALSE;
    }
    HMODULE module = GetModuleHandleW(L"msedge.dll");
    if (!module || !TryAcquireSRWLockExclusive(&edgeHookLock)) {
        return S_FALSE;
    }
    HRESULT result = S_FALSE;
    if (owner && owner == edgeOwner) {
        ULONG_PTR options = reinterpret_cast<ULONG_PTR>(GetPropW(owner, EdgeHookOptionsProperty));
        if (!options) {
            edgeOptions.store(0, std::memory_order_release);
            initializationStatus = S_FALSE;
            nextHookAttempt = 0;
            result = UpdateEdgeToolbarHooks(module, 0);
            HRESULT appearance = UpdateEdgeAppearanceHooks(module, false);
            if (SUCCEEDED(result)) {
                result = appearance;
            }
        } else {
            result = S_OK;
            if (options & (EdgeBlankPageFlag | EdgeKeepWindowFlag)) {
                bool retry = FAILED(initializationStatus)
                    && initializationStatus != HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH)
                    && GetTickCount64() >= nextHookAttempt;
                EdgeSymbolTargets symbols;
                bool symbolsRequired = initializationStatus != S_FALSE
                    && (options & (EdgeBlankPageFlag | EdgeKeepWindowFlag) & ~supportedEdgeOptions) != 0;
                RequestEdgeSymbols(module, symbolsRequired, symbols);
                bool symbolsChanged = appliedSymbolGeneration != EdgeSymbolGeneration();
                if (initializationStatus == S_FALSE || retry || symbolsChanged) {
                    initializationStatus = PrepareEdgeHooks(module);
                    nextHookAttempt = GetTickCount64() + EdgeHookRetryDelay;
                }
                result = initializationStatus;
            }
            ULONG_PTR active = options & supportedEdgeOptions;
            edgeOptions.store(active, std::memory_order_release);
            ULONG_PTR missing = options & (EdgeBlankPageFlag | EdgeKeepWindowFlag) & ~supportedEdgeOptions;
            if (missing && EdgeSymbolsPending()) {
                result = S_FALSE;
            } else if (SUCCEEDED(result) && missing) {
                result = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
            }
            HRESULT toolbar = UpdateEdgeToolbarHooks(module, options & EdgeBlankPageFlag);
            HRESULT appearance = UpdateEdgeAppearanceHooks(module, (options & EdgeSquareContentFlag) != 0);
            if (SUCCEEDED(result)) {
                result = toolbar;
            }
            if (SUCCEEDED(result)) {
                result = appearance;
            }
        }
        if (FAILED(result)) {
            SetPropW(owner, EdgeHookErrorProperty, reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(result)));
        } else {
            RemovePropW(owner, EdgeHookErrorProperty);
        }
    }
    ReleaseSRWLockExclusive(&edgeHookLock);
    return result;
#else
    UNREFERENCED_PARAMETER(owner);
    return S_FALSE;
#endif
}

/// Closes the host generation and restores native entry points without freeing reachable code.
HRESULT StopEdgeHooks() {
#ifdef _WIN64
    AcquireSRWLockExclusive(&edgeHookLock);
    edgeOwner = nullptr;
    StopEdgeSymbols();
    edgeOptions.store(0, std::memory_order_release);
    HRESULT result = hooksRetained ? DisableEdgeHooks() : RemoveUnpublishedEdgeHooks();
    HRESULT toolbar = StopEdgeToolbarHooks();
    HRESULT appearance = StopEdgeAppearanceHooks();
    if (SUCCEEDED(result)) {
        result = toolbar;
    }
    if (SUCCEEDED(result)) {
        result = appearance;
    }
    initializationStatus = S_FALSE;
    nextHookAttempt = 0;
    ReleaseSRWLockExclusive(&edgeHookLock);
    return result;
#else
    return S_OK;
#endif
}

/// Keeps the shared MinHook allocator alive whenever a browser thread may still use its trampolines.
bool RetainsEdgeHooks() {
#ifdef _WIN64
    AcquireSRWLockShared(&edgeHookLock);
    bool result = hooksRetained || RetainsEdgeToolbarHooks() || RetainsEdgeAppearanceHooks();
    ReleaseSRWLockShared(&edgeHookLock);
    return result;
#else
    return false;
#endif
}
