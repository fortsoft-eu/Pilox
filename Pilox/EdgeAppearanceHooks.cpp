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

#include "EdgeAppearanceHooks.h"
#include "EdgeHook.h"
#include "EdgeSymbols.h"
#include "MinHook/MinHook.h"
#include <algorithm>
#include <atomic>
#include <cstring>
#include <vector>

#ifdef _WIN64

using QueryEdgeFeature = bool(*)(const void* feature, bool bypassCache);
using QuerySingleEdgeFeature = bool(*)(const void* feature);

struct EdgeQueryCandidate {
    BYTE* address;
    unsigned references;
};

constexpr char AppearanceAnchor[] = "msFeatureGroupNewLookAndFeelHoldout";
constexpr const char* SquareFeatures[]{
    "msFeatureGroupNewLookAndFeelHoldout",
    "msSemanticNonColorTokenCentralized",
    "msVisualRejuvConnectedTabs",
    "msOmniboxFocusRingRoundEmphasize",
    "msEdgeInactiveTabRoundedVisualPath"
};

static void* originalFeatureQuery = nullptr;
static bool singleFeatureArgument = false;
static DWORD appearanceSymbolGeneration = 0;
static BYTE* appearanceTarget = nullptr;
static bool appearanceRetained = false;
static HRESULT appearanceStatus = S_FALSE;
static ULONGLONG nextAppearanceAttempt = 0;
static std::atomic<bool> appearanceEnabled{ false };

static IMAGE_NT_HEADERS* AppearanceImageHeader(HMODULE module) {
    if (!module) {
        return nullptr;
    }
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        return nullptr;
    }
    IMAGE_NT_HEADERS* header = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (header->Signature == IMAGE_NT_SIGNATURE) {
        return header;
    }
    return nullptr;
}

static bool AppearanceCodeAddress(HMODULE module, const BYTE* address) {
    MEMORY_BASIC_INFORMATION memory{};
    return address
        && VirtualQuery(address, &memory, sizeof(memory))
        && memory.AllocationBase == module
        && memory.State == MEM_COMMIT
        && memory.Protect & 0xF0;
}

static void FindAppearanceDescriptors(HMODULE module, IMAGE_NT_HEADERS* header,
        std::vector<const BYTE*>& descriptors) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(header);
    const BYTE* name = nullptr;
    for (WORD index = 0; index < header->FileHeader.NumberOfSections; ++index) {
        const IMAGE_SECTION_HEADER& section = sections[index];
        if (!(section.Characteristics & IMAGE_SCN_MEM_READ)
                || !(section.Characteristics & IMAGE_SCN_CNT_INITIALIZED_DATA)) {
            continue;
        }
        const BYTE* first = base + section.VirtualAddress;
        const BYTE* last = first + section.Misc.VirtualSize;
        const BYTE* text = reinterpret_cast<const BYTE*>(AppearanceAnchor);
        const BYTE* found = std::search(first, last, text, text + sizeof(AppearanceAnchor));
        if (found != last) {
            if (name) {
                return;
            }
            name = found;
            if (std::search(found + 1, last, text, text + sizeof(AppearanceAnchor)) != last) {
                return;
            }
        }
    }
    if (!name) {
        return;
    }
    for (WORD index = 0; index < header->FileHeader.NumberOfSections; ++index) {
        const IMAGE_SECTION_HEADER& section = sections[index];
        if (!(section.Characteristics & IMAGE_SCN_MEM_READ)
                || !(section.Characteristics & IMAGE_SCN_CNT_INITIALIZED_DATA)) {
            continue;
        }
        const BYTE* first = base + section.VirtualAddress;
        size_t size = section.Misc.VirtualSize;
        for (size_t offset = 0; offset + sizeof(name) <= size; offset += sizeof(name)) {
            const BYTE* referenced = nullptr;
            std::memcpy(&referenced, first + offset, sizeof(referenced));
            if (referenced == name) {
                descriptors.push_back(first + offset);
            }
        }
    }
}

HRESULT ResolveEdgeAppearanceQuery(HMODULE module, BYTE*& query) {
    query = nullptr;
    singleFeatureArgument = false;
    EdgeSymbolTargets symbols;
    RequestEdgeSymbols(module, false, symbols);
    BYTE* named = EdgeSymbolAddress(module, symbols.featureQuery);
    if (named) {
        query = named;
        singleFeatureArgument = true;
        return S_OK;
    }
    IMAGE_NT_HEADERS* header = AppearanceImageHeader(module);
    if (!header) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    std::vector<const BYTE*> descriptors;
    FindAppearanceDescriptors(module, header, descriptors);
    if (descriptors.empty()) {
        RequestEdgeSymbols(module, true, symbols);
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    std::vector<EdgeQueryCandidate> candidates;
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(header);
    for (WORD index = 0; index < header->FileHeader.NumberOfSections; ++index) {
        const IMAGE_SECTION_HEADER& section = sections[index];
        if (!(section.Characteristics & IMAGE_SCN_MEM_EXECUTE)) {
            continue;
        }
        BYTE* first = base + section.VirtualAddress;
        BYTE* last = first + section.Misc.VirtualSize;
        const BYTE referenceCode[]{ 0x48, 0x8D, 0x0D };
        BYTE* current = first;
        while (last - current >= 16) {
            current = std::search(current, last, referenceCode, referenceCode + sizeof(referenceCode));
            if (last - current < 16) {
                break;
            }
            const BYTE* reference = nullptr;
            INT32 displacement = 0;
            std::memcpy(&displacement, current + 3, sizeof(displacement));
            reference = current + 7 + displacement;
            BYTE* call = current + 7;
            if (std::find(descriptors.begin(), descriptors.end(), reference) != descriptors.end()
                    && (*call == 0xE8 || *call == 0xE9)) {
                INT32 relative = 0;
                std::memcpy(&relative, call + 1, sizeof(relative));
                BYTE* target = call + 5 + relative;
                bool boolean = *call == 0xE9 || call[5] == 0x84 && call[6] == 0xC0;
                if (boolean && AppearanceCodeAddress(module, target)) {
                    bool found = false;
                    for (EdgeQueryCandidate& candidate : candidates) {
                        if (candidate.address == target) {
                            ++candidate.references;
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        candidates.push_back(EdgeQueryCandidate{ target, 1 });
                    }
                }
            }
            current += sizeof(referenceCode);
        }
    }
    for (const EdgeQueryCandidate& candidate : candidates) {
        if (candidate.references >= 2) {
            if (query) {
                return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
            }
            query = candidate.address;
        }
    }
    if (query) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
}

static bool AppearanceFeatureOverride(const void* feature, bool& value) {
    if (appearanceEnabled.load(std::memory_order_acquire) && feature) {
        const char* name = nullptr;
        std::memcpy(&name, feature, sizeof(name));
        if (name) {
            for (const char* disabled : SquareFeatures) {
                if (std::strcmp(name, disabled) == 0) {
                    value = false;
                    return true;
                }
            }
            if (std::strcmp(name, "msForceNoRoundedCornerAndMargin") == 0) {
                value = true;
                return true;
            }
        }
    }
    return false;
}

static bool ReadAppearanceFeature(const void* feature, bool bypassCache) {
    bool value = false;
    if (AppearanceFeatureOverride(feature, value)) {
        return value;
    }
    QueryEdgeFeature original = reinterpret_cast<QueryEdgeFeature>(originalFeatureQuery);
    return original(feature, bypassCache);
}

static bool ReadSingleAppearanceFeature(const void* feature) {
    bool value = false;
    if (AppearanceFeatureOverride(feature, value)) {
        return value;
    }
    QuerySingleEdgeFeature original = reinterpret_cast<QuerySingleEdgeFeature>(originalFeatureQuery);
    return original(feature);
}

#else

HRESULT ResolveEdgeAppearanceQuery(HMODULE module, BYTE*& query) {
    UNREFERENCED_PARAMETER(module);
    query = nullptr;
    return S_FALSE;
}

#endif

HRESULT UpdateEdgeAppearanceHooks(HMODULE module, bool enabled) {
#ifdef _WIN64
    if (!enabled) {
        return StopEdgeAppearanceHooks();
    }
    if (appearanceEnabled.load(std::memory_order_acquire)) {
        return S_OK;
    }
    MH_STATUS status = MH_Initialize();
    if (status != MH_OK && status != MH_ERROR_ALREADY_INITIALIZED) {
        return ReportEdgeHookFailure(L"initialize browser appearance", nullptr, status);
    }
    if (!appearanceRetained) {
        DWORD generation = EdgeSymbolGeneration();
        if (appearanceSymbolGeneration != generation) {
            appearanceStatus = S_FALSE;
            appearanceSymbolGeneration = generation;
        }
        if (appearanceStatus == HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH)
                || FAILED(appearanceStatus) && GetTickCount64() < nextAppearanceAttempt) {
            return appearanceStatus;
        }
        appearanceStatus = ResolveEdgeAppearanceQuery(module, appearanceTarget);
        nextAppearanceAttempt = GetTickCount64() + 1000;
        if (FAILED(appearanceStatus)) {
            return appearanceStatus;
        }
        void* detour = reinterpret_cast<void*>(ReadAppearanceFeature);
        if (singleFeatureArgument) {
            detour = reinterpret_cast<void*>(ReadSingleAppearanceFeature);
        }
        status = MH_CreateHook(appearanceTarget, detour, &originalFeatureQuery);
        if (status != MH_OK) {
            return ReportEdgeHookFailure(L"create browser appearance", appearanceTarget, status);
        }
        HMODULE hookModule = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                reinterpret_cast<LPCWSTR>(ReadAppearanceFeature), &hookModule)) {
            HRESULT failed = HRESULT_FROM_WIN32(GetLastError());
            status = MH_RemoveHook(appearanceTarget);
            if (status != MH_OK) {
                return ReportEdgeHookFailure(L"remove browser appearance", appearanceTarget, status);
            }
            appearanceTarget = nullptr;
            return failed;
        }
        appearanceRetained = true;
    }
    status = MH_EnableHook(appearanceTarget);
    if (status != MH_OK && status != MH_ERROR_ENABLED) {
        return ReportEdgeHookFailure(L"enable browser appearance", appearanceTarget, status);
    }
    appearanceEnabled.store(true, std::memory_order_release);
    return S_OK;
#else
    UNREFERENCED_PARAMETER(module);
    UNREFERENCED_PARAMETER(enabled);
    return S_FALSE;
#endif
}

HRESULT StopEdgeAppearanceHooks() {
#ifdef _WIN64
    appearanceEnabled.store(false, std::memory_order_release);
    if (!appearanceTarget || !appearanceRetained) {
        return S_OK;
    }
    MH_STATUS status = MH_DisableHook(appearanceTarget);
    if (status != MH_OK && status != MH_ERROR_DISABLED) {
        return ReportEdgeHookFailure(L"disable browser appearance", appearanceTarget, status);
    }
    return S_OK;
#else
    return S_OK;
#endif
}

bool RetainsEdgeAppearanceHooks() {
#ifdef _WIN64
    return appearanceRetained;
#else
    return false;
#endif
}
