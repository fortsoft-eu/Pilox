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

#include "EdgeSymbols.h"
#include "NativeSymbols.h"
#include <dbghelp.h>
#include <shlobj.h>
#include <atomic>
#include <cstring>
#include <filesystem>
#include <exception>
#include <memory>
#include <new>

struct EdgeSymbolSearch {
    DWORD64 base;
    DWORD size;
    EdgeSymbolTargets* targets;
};

struct EdgeSymbolWork {
    HMODULE module;
    TaskbarModuleIdentity identity;
    std::filesystem::path destination;
    HANDLE stop;
};

static SRWLOCK edgeSymbolsLock = SRWLOCK_INIT;
static EdgeSymbolTargets resolvedEdgeSymbols;
static HANDLE edgeSymbolsThread = nullptr;
static HANDLE edgeSymbolsStop = nullptr;
static HRESULT edgeSymbolsResult = S_FALSE;
static ULONGLONG nextEdgeSymbolsAttempt = 0;
static ULONGLONG nextEdgeCacheCheck = 0;
static std::atomic<DWORD> edgeSymbolsGeneration{ 0 };
static std::atomic<bool> edgeSymbolsPending{ false };

static void AssignEdgeSymbol(DWORD& destination, DWORD offset) {
    if (!destination || destination == offset) {
        destination = offset;
    } else {
        destination = MAXDWORD;
    }
}

static bool EdgeSymbolArguments(const char* name, const char* method, unsigned expected) {
    const char* start = std::strstr(name, method);
    if (!start) {
        return false;
    }
    start += std::strlen(method);
    if (*start == ')' || std::strncmp(start, "void)", 5) == 0) {
        return expected == 0;
    }
    unsigned count = 1;
    unsigned templates = 0;
    unsigned parentheses = 1;
    for (const char* current = start; *current; ++current) {
        if (*current == '<') {
            ++templates;
        } else if (*current == '>' && templates) {
            --templates;
        } else if (*current == '(') {
            ++parentheses;
        } else if (*current == ')') {
            if (--parentheses == 0) {
                return count == expected;
            }
        } else if (*current == ',' && !templates && parentheses == 1) {
            ++count;
        }
    }
    return false;
}

static BOOL CALLBACK FoundEdgeSymbol(PSYMBOL_INFO symbol, ULONG size, void* context) {
    UNREFERENCED_PARAMETER(size);
    EdgeSymbolSearch& search = *static_cast<EdgeSymbolSearch*>(context);
    if (symbol->Address <= search.base || symbol->Address - search.base >= search.size) {
        return TRUE;
    }
    char name[4096]{};
    if (!UnDecorateSymbolName(symbol->Name, name, sizeof(name), UNDNAME_COMPLETE)) {
        return TRUE;
    }
    DWORD offset = static_cast<DWORD>(symbol->Address - search.base);
    EdgeSymbolTargets& targets = *search.targets;
    bool view = std::strstr(name, "basic_string_view<char")
        && (std::strstr(name, "std::__Cr::") || std::strstr(name, "std::__1::"));
    if (EdgeSymbolArguments(name, "MaybeSetCanSpawnNtp(", 3)
            && std::strstr(name, "Browser")
            && std::strstr(name, "content::WebContents")
            && std::strstr(name, "OnceCallback")) {
        AssignEdgeSymbol(targets.prepare, offset);
    } else if (EdgeSymbolArguments(name, "GURL::GURL(", 1) && view) {
        AssignEdgeSymbol(targets.construct, offset);
    } else if (EdgeSymbolArguments(name, "EdgeSpawnNtpOwner::GetOrCreateForBrowser(", 1)
            && std::strstr(name, "Browser")) {
        AssignEdgeSymbol(targets.owner, offset);
    } else if (EdgeSymbolArguments(name, "EdgeSpawnNtpOwner::GetCanSpawnNtp(", 0)
            || EdgeSymbolArguments(name, "EdgeSpawnNtpOwner::CanSpawnNtp(", 0)) {
        AssignEdgeSymbol(targets.spawnGet, offset);
    } else if (std::strstr(name, "EdgeSpawnNtpOwner::SetCanSpawnNtp(bool)")) {
        AssignEdgeSymbol(targets.spawnSet, offset);
    } else if (EdgeSymbolArguments(name, "PrefService::GetBoolean(", 1) && view) {
        AssignEdgeSymbol(targets.readBoolean, offset);
    } else if (EdgeSymbolArguments(name, "PrefService::SetBoolean(", 2) && view) {
        AssignEdgeSymbol(targets.writeBoolean, offset);
    } else if (EdgeSymbolArguments(name, "PrefService::FindPreference(", 1) && view) {
        AssignEdgeSymbol(targets.findPreference, offset);
    } else if (std::strstr(symbol->Name, "?IsEnabled@FeatureList@base@@SA_NAEBUFeature@2@@Z")) {
        AssignEdgeSymbol(targets.featureQuery, offset);
    }
    return TRUE;
}

HRESULT ResolveEdgeSymbolFile(const TaskbarModuleIdentity& identity, const wchar_t* pdb, void* supplied) {
    if (!pdb || !supplied || !identity.imageSize) {
        return E_INVALIDARG;
    }
    EdgeSymbolTargets& targets = *static_cast<EdgeSymbolTargets*>(supplied);
    targets = EdgeSymbolTargets{};
    std::filesystem::path path(pdb);
    std::wstring folder = path.parent_path().wstring();
    HANDLE process = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!process) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD previous = SymGetOptions();
    DWORD options =
        SYMOPT_DEFERRED_LOADS | SYMOPT_EXACT_SYMBOLS | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_NO_PROMPTS
        | SYMOPT_PUBLICS_ONLY;
    SymSetOptions(options);
    if (!SymInitializeW(process, folder.c_str(), FALSE)) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        SymSetOptions(previous);
        CloseHandle(process);
        return result;
    }
    HRESULT result = S_OK;
    DWORD64 base = SymLoadModuleExW(process, nullptr, pdb, nullptr, 0x180000000, identity.imageSize,
        nullptr, 0);
    IMAGEHLP_MODULE64 information{};
    information.SizeOfStruct = sizeof(information);
    if (!base) {
        DWORD error = GetLastError();
        result = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_DATA);
    } else {
        EdgeSymbolSearch search{ base, identity.imageSize, &targets };
        const char* masks[]{
            "*MaybeSetCanSpawnNtp*",
            "*GURL*",
            "*EdgeSpawnNtpOwner*",
            "*PrefService*",
            "*IsEnabled@FeatureList@base*"
        };
        for (const char* mask : masks) {
            if (!SymEnumSymbols(process, base, mask, FoundEdgeSymbol, &search)) {
                DWORD error = GetLastError();
                result = HRESULT_FROM_WIN32(error ? error : ERROR_PROC_NOT_FOUND);
                break;
            }
        }
        if (SUCCEEDED(result) && !SymGetModuleInfo64(process, base, &information)) {
            DWORD error = GetLastError();
            result = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_DATA);
        }
        if (SUCCEEDED(result)
            && (information.SymType != SymPdb && information.SymType != SymDia
                || information.PdbSig70 != identity.signature
                || information.PdbAge != identity.age)) {
            result = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        }
        DWORD* offsets[]{
            &targets.prepare,
            &targets.construct,
            &targets.owner,
            &targets.spawnGet,
            &targets.spawnSet,
            &targets.readBoolean,
            &targets.writeBoolean,
            &targets.findPreference,
            &targets.featureQuery
        };
        for (DWORD* offset : offsets) {
            if (*offset == MAXDWORD) {
                *offset = 0;
            }
        }
        if (SUCCEEDED(result)) {
            targets.identity = identity;
        } else {
            targets = EdgeSymbolTargets{};
        }
    }
    if (!SymCleanup(process) && SUCCEEDED(result)) {
        DWORD error = GetLastError();
        result = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_DATA);
    }
    SymSetOptions(previous);
    if (!CloseHandle(process) && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    return result;
}

static DWORD WINAPI PrepareEdgeSymbols(void* parameter) {
    std::unique_ptr<EdgeSymbolWork> work(static_cast<EdgeSymbolWork*>(parameter));
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HRESULT result = initialized;
    EdgeSymbolTargets targets;
    try {
        if (SUCCEEDED(result)) {
            std::error_code error;
            std::filesystem::create_directories(work->destination.parent_path(), error);
            result = error ? HRESULT_FROM_WIN32(error.value()) : S_OK;
        }
        if (SUCCEEDED(result)) {
            NativeSymbolDownload download{
                work->identity,
                L"msedge.dll.pdb",
                work->destination,
                ResolveEdgeSymbolFile
            };
            DownloadProgress progress;
            result = CacheNativeSymbols(&download, 1, work->stop, &targets, progress);
            progress.Finish();
        }
    } catch (const std::bad_alloc&) {
        result = E_OUTOFMEMORY;
        OutputDebugStringW(L"Pilox ran out of memory while preparing Edge symbols.\n");
    } catch (const std::exception& error) {
        result = E_FAIL;
        OutputDebugStringA("Pilox could not prepare Edge symbols: ");
        OutputDebugStringA(error.what());
        OutputDebugStringA("\n");
    }
    if (SUCCEEDED(initialized)) {
        CoUninitialize();
    }
    AcquireSRWLockExclusive(&edgeSymbolsLock);
    edgeSymbolsResult = result;
    if (SUCCEEDED(result)) {
        resolvedEdgeSymbols = targets;
        edgeSymbolsGeneration.fetch_add(1, std::memory_order_release);
    }
    nextEdgeSymbolsAttempt = GetTickCount64() + 60000;
    edgeSymbolsPending.store(false, std::memory_order_release);
    ReleaseSRWLockExclusive(&edgeSymbolsLock);
    return 0;
}

static HRESULT EdgeSymbolDestination(const TaskbarModuleIdentity& identity, std::filesystem::path& path) {
    wchar_t* local = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local);
    if (FAILED(result)) {
        return result;
    }
    const GUID& id = identity.signature;
    wchar_t key[64]{};
    swprintf_s(key, L"%08lX%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X%lX", id.Data1, id.Data2, id.Data3,
        id.Data4[0], id.Data4[1], id.Data4[2], id.Data4[3], id.Data4[4], id.Data4[5], id.Data4[6],
        id.Data4[7], identity.age);
    try {
        path = std::filesystem::path(local) / L"FortSoft" / L"Pilox" / L"EdgeSymbols" / key;
        path /= L"msedge.dll.pdb";
    } catch (...) {
        CoTaskMemFree(local);
        throw;
    }
    CoTaskMemFree(local);
    return S_OK;
}

static HRESULT RequestLockedEdgeSymbols(HMODULE module, bool required, EdgeSymbolTargets& targets) {
    HRESULT result = S_FALSE;
    if (edgeSymbolsThread && WaitForSingleObject(edgeSymbolsThread, 0) == WAIT_OBJECT_0) {
        BOOL threadClosed = CloseHandle(edgeSymbolsThread);
        BOOL stopClosed = CloseHandle(edgeSymbolsStop);
        if (!threadClosed || !stopClosed) {
            OutputDebugStringW(L"Pilox could not close its completed Edge symbol worker handles.\n");
        }
        edgeSymbolsThread = nullptr;
        edgeSymbolsStop = nullptr;
    }
    if (edgeSymbolsResult == S_OK) {
        targets = resolvedEdgeSymbols;
        result = S_OK;
    } else if (edgeSymbolsThread && WaitForSingleObject(edgeSymbolsThread, 0) != WAIT_OBJECT_0) {
        result = S_FALSE;
    } else if (GetTickCount64() >= nextEdgeSymbolsAttempt
            && (required || GetTickCount64() >= nextEdgeCacheCheck)) {
        TaskbarModuleIdentity identity;
        result = ReadTaskbarModuleIdentity(module, identity);
        std::filesystem::path destination;
        if (SUCCEEDED(result)) {
            result = EdgeSymbolDestination(identity, destination);
        }
        bool cached = GetFileAttributesW(destination.c_str()) != INVALID_FILE_ATTRIBUTES;
        if (SUCCEEDED(result) && (required || cached)) {
            edgeSymbolsStop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
            HMODULE self = nullptr;
            DWORD flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN;
            if (!edgeSymbolsStop
                    || !GetModuleHandleExW(flags, reinterpret_cast<LPCWSTR>(RequestEdgeSymbols), &self)) {
                result = HRESULT_FROM_WIN32(GetLastError());
            } else {
                EdgeSymbolWork* work = new EdgeSymbolWork{
                    module,
                    identity,
                    destination,
                    edgeSymbolsStop
                };
                edgeSymbolsPending.store(true, std::memory_order_release);
                edgeSymbolsThread = CreateThread(nullptr, 0, PrepareEdgeSymbols, work, 0, nullptr);
                if (!edgeSymbolsThread) {
                    result = HRESULT_FROM_WIN32(GetLastError());
                    edgeSymbolsPending.store(false, std::memory_order_release);
                    delete work;
                } else {
                    result = S_FALSE;
                }
            }
        } else if (SUCCEEDED(result)) {
            nextEdgeCacheCheck = GetTickCount64() + 10000;
            result = S_FALSE;
        }
    }
    return result;
}

HRESULT RequestEdgeSymbols(HMODULE module, bool required, EdgeSymbolTargets& targets) {
    targets = EdgeSymbolTargets{};
    if (!TryAcquireSRWLockExclusive(&edgeSymbolsLock)) {
        return S_FALSE;
    }
    HRESULT result = S_FALSE;
    try {
        result = RequestLockedEdgeSymbols(module, required, targets);
    } catch (const std::bad_alloc&) {
        result = E_OUTOFMEMORY;
        OutputDebugStringW(L"Pilox ran out of memory while requesting Edge symbols.\n");
    } catch (const std::exception& error) {
        result = E_FAIL;
        OutputDebugStringA("Pilox could not request Edge symbols: ");
        OutputDebugStringA(error.what());
        OutputDebugStringA("\n");
    }
    if (FAILED(result) && !edgeSymbolsThread) {
        if (edgeSymbolsStop && !CloseHandle(edgeSymbolsStop)) {
            OutputDebugStringW(L"Pilox could not close its failed Edge symbol worker event.\n");
        }
        edgeSymbolsStop = nullptr;
        nextEdgeSymbolsAttempt = GetTickCount64() + 15000;
    }
    ReleaseSRWLockExclusive(&edgeSymbolsLock);
    return result;
}

DWORD EdgeSymbolGeneration() {
    return edgeSymbolsGeneration.load(std::memory_order_acquire);
}

bool EdgeSymbolsPending() {
    return edgeSymbolsPending.load(std::memory_order_acquire);
}

void StopEdgeSymbols() {
    AcquireSRWLockExclusive(&edgeSymbolsLock);
    if (edgeSymbolsStop && !SetEvent(edgeSymbolsStop)) {
        OutputDebugStringW(L"Pilox could not cancel its Edge symbol download.\n");
    }
    ReleaseSRWLockExclusive(&edgeSymbolsLock);
}

BYTE* EdgeSymbolAddress(HMODULE module, DWORD offset) {
    if (!offset) {
        return nullptr;
    }
    BYTE* address = reinterpret_cast<BYTE*>(module) + offset;
    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(address, &memory, sizeof(memory))
            || memory.AllocationBase != module
            || memory.State != MEM_COMMIT
            || !(memory.Protect & 0xF0)) {
        return nullptr;
    }
    return address;
}
