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
 * Last modified for version 1.4.1.0
 */

#include "StartSymbols.h"
#include "NativeSymbols.h"
#include <dbghelp.h>
#include <cstring>

/// Native tile-pinning method whose parameters expose the selected tile and mutable verb collection.
constexpr char StartPinSymbol[] = "?AddStartPinUnpinVerbIfApplicable@UnifiedTilePinUnpinVerbProvider@Private@"
    "UnifiedTile@Shell@WindowsInternal@@AEAAJPEAUIUnifiedTile@345@PEAUIUnifiedTileManager@345@PEAUI"
    "VerbEnumerationArgs@345@PEAU?$IVector@PEAVTileVerb@UnifiedTile@Shell@WindowsInternal@@@Collections@"
    "Foundation@Windows@@@Z";

/// Native command enumeration whose completed vector contains all built-in commands.
constexpr char StartVerbsSymbol[] = "?GetVerbs@UnifiedTileVerbSource@UnifiedTile@Shell@WindowsInternal@@"
    "UEAAJPEAUIVerbEnumerationArgs@234@PEAPEAU?$IVector@PEAVTileVerb@UnifiedTile@Shell@WindowsInternal@@@"
    "Collections@Foundation@Windows@@@Z";

/// Resolves the exact native entry point only from a PDB matching the installed DLL.
static HRESULT ResolveStartSymbols(const TaskbarModuleIdentity& identity, const wchar_t* pdb,
        void* suppliedTargets) {
    StartSymbolTargets& targets = *static_cast<StartSymbolTargets*>(suppliedTargets);
    targets = StartSymbolTargets{};
    std::filesystem::path path(pdb);
    std::wstring folder = path.parent_path().wstring();
    HANDLE process = GetCurrentProcess();
    DWORD options =
        SYMOPT_DEFERRED_LOADS | SYMOPT_EXACT_SYMBOLS | SYMOPT_FAIL_CRITICAL_ERRORS | SYMOPT_NO_PROMPTS;
    SymSetOptions(options);
    if (!SymInitializeW(process, folder.c_str(), FALSE)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    DWORD64 base = SymLoadModuleExW(process, nullptr, pdb, nullptr, 0x180000000, identity.imageSize,
        nullptr, 0);
    IMAGEHLP_MODULE64 information{};
    information.SizeOfStruct = sizeof(information);
    SYMBOL_INFO_PACKAGE symbol{};
    symbol.si.SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol.si.MaxNameLen = MAX_SYM_NAME;
    SYMBOL_INFO_PACKAGE verbs{};
    verbs.si.SizeOfStruct = sizeof(SYMBOL_INFO);
    verbs.si.MaxNameLen = MAX_SYM_NAME;
    BOOL resolved = base ? SymFromName(process, StartPinSymbol, &symbol.si) : FALSE;
    if (resolved) {
        resolved = SymFromName(process, StartVerbsSymbol, &verbs.si);
    }
    if (!base || !resolved || !SymGetModuleInfo64(process, base, &information)) {
        DWORD error = GetLastError();
        result = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_DATA);
    } else if (information.SymType != SymPdb && information.SymType != SymDia
            || information.PdbSig70 != identity.signature
            || information.PdbAge != identity.age) {
        result = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    } else if (symbol.si.Address <= base || symbol.si.Address - base >= identity.imageSize
            || verbs.si.Address <= base || verbs.si.Address - base >= identity.imageSize) {
        result = HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    } else {
        targets.identity = identity;
        targets.pinProvider = static_cast<DWORD>(symbol.si.Address - base);
        targets.verbSource = static_cast<DWORD>(verbs.si.Address - base);
    }
    if (!SymCleanup(process) && SUCCEEDED(result)) {
        DWORD error = GetLastError();
        result = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_DATA);
    }
    return result;
}

/// Prepares native Start symbols before its proxy is installed and records their validated identity.
HRESULT PrepareStartSymbols(const wchar_t* cache) {
    HMODULE module = LoadLibraryExW(L"StartTileData.dll", nullptr,
        LOAD_LIBRARY_SEARCH_SYSTEM32 | DONT_RESOLVE_DLL_REFERENCES);
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    TaskbarModuleIdentity identity;
    HRESULT result = ReadTaskbarModuleIdentity(module, identity);
    FreeLibrary(module);
    if (FAILED(result)) {
        return result;
    }
    std::filesystem::path directory(cache);
    std::error_code error;
    std::filesystem::create_directories(directory, error);
    if (error) {
        return HRESULT_FROM_WIN32(error.value());
    }
    NativeSymbolDownload download{
        identity,
        L"StartTileData.pdb",
        directory / L"StartTileData.pdb",
        ResolveStartSymbols
    };
    StartSymbolTargets targets;
    DownloadProgress progress;
    result = CacheNativeSymbols(&download, 1, nullptr, &targets, progress);
    if (SUCCEEDED(result)) {
        HKEY key = nullptr;
        LSTATUS status = RegCreateKeyExW(HKEY_CURRENT_USER, StartSymbolSettings, 0, nullptr, 0,
            KEY_SET_VALUE, nullptr, &key, nullptr);
        if (status == ERROR_SUCCESS) {
            status = RegSetValueExW(key, StartSymbolValue, 0, REG_BINARY,
                reinterpret_cast<const BYTE*>(&targets), sizeof(targets));
            RegCloseKey(key);
        }
        result = HRESULT_FROM_WIN32(status);
    }
    progress.Finish();
    return result;
}
