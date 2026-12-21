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

#include "StartTileCompatibility.h"
#include "StartFileLocationVerb.h"
#include "StartSymbols.h"
#include "SettingsStorage.h"
#include <cstdio>
#include "StartMenuHook.h"
#include <roapi.h>
#include "MinHook/MinHook.h"
#include <cstring>
#include <string>
#include <winrt/base.h>
#include <wrl/wrappers/corewrappers.h>

/// COM smart-pointer and string-reference types.
using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HStringReference;

/// Native collection functions and tile-hook descriptors.
struct StartCollectionFunctions {
    void* initialize;
    void* create;
};

struct StartTileHook {
    BYTE* target;
    const char* exportPrefix;
};

/// Native class-factory, tile-pinning and collection-query entry points.
using StartClassFactoryExport = HRESULT(WINAPI*)(REFCLSID clsid, REFIID iid, void** result);
using StartPinProvider = HRESULT(*)(void* provider, IStartNativeUnifiedTile* tile, IInspectable* manager,
    IInspectable* arguments, IStartNativeVerbVector* verbs);
using StartVerbSource = HRESULT(*)(void* source, IInspectable* arguments, IStartNativeVerbVector** verbs);
using FindCollection = const StartCollectionFunctions* (*)(std::wstring name);

/// Native pin context and curated tile-collection runtime class.
constexpr GUID PinContextClass{
    0x470C0EBD,
    0x5D73,
    0x4D58,
    { 0x9C, 0xED, 0xE9, 0x1E, 0x22, 0xE2, 0x32, 0x82 }
};

constexpr wchar_t StartCollectionManager[] = L"WindowsInternal.Shell.UnifiedTile.CuratedTileCollections."
    L"CuratedTileCollectionManager";

/// Original and replacement tile-pinning and class-factory entry points.
StartPinProvider originalStartPinProvider = nullptr;
StartVerbSource originalStartVerbSource = nullptr;
thread_local ComPtr<IInspectable>* currentStartIdentifier = nullptr;
StartClassFactoryExport originalStartClassFactory = nullptr;
StartClassFactoryExport replacementStartClassFactory = nullptr;

/// Resolves the supported Start extension used by tile compatibility.
static HRESULT WINAPI GetStartExtension(HSTRING name, REFIID iid, void** result) {
    if (iid == __uuidof(IStartExtensionFactory)) {
        Microsoft::WRL::ComPtr<StartExtensionFactory> factory = Microsoft::WRL::Make<StartExtensionFactory>();
        if (factory) {
            return factory.CopyTo(iid, result);
        }
        return E_OUTOFMEMORY;
    }
    return RoGetActivationFactory(name, iid, result);
}

/// Obtains a class factory from the selected Start-menu module.
static HRESULT WINAPI GetStartClassFactory(REFCLSID clsid, REFIID iid, void** result) {
    if (clsid == PinContextClass) {
        return replacementStartClassFactory(clsid, iid, result);
    }
    return originalStartClassFactory(clsid, iid, result);
}

/// Builds compatible pin or unpin commands for the selected Start item.
static HRESULT BuildStartPinVerbs(void* provider, IStartNativeUnifiedTile* tile, IInspectable* manager,
        IInspectable* arguments, IStartNativeVerbVector* verbs) {
    HRESULT status = originalStartPinProvider(provider, tile, manager, arguments, verbs);
    if (FAILED(status)) {
        return status;
    }
    Microsoft::WRL::ComPtr<IInspectable> identifier;
    status = tile->get_Id(&identifier);
    if (SUCCEEDED(status) && currentStartIdentifier) {
        *currentStartIdentifier = identifier;
    }
    UINT count = 0;
    if (SUCCEEDED(status)) {
        status = verbs->get_Size(&count);
    }
    for (UINT index = 0; SUCCEEDED(status) && index < count; ++index) {
        Microsoft::WRL::ComPtr<IStartNativeTileVerb> original;
        status = verbs->GetAt(index, &original);
        HSTRING name = nullptr;
        if (SUCCEEDED(status)) {
            status = original->get_CanonicalName(&name);
        }
        PCWSTR text = WindowsGetStringRawBuffer(name, nullptr);
        bool replace = wcscmp(text, L"StartPin") == 0 || wcscmp(text, L"StartUnpin") == 0;
        WindowsDeleteString(name);
        if (SUCCEEDED(status) && replace) {
            Microsoft::WRL::ComPtr<StartTileVerb> replacement;
            status = Microsoft::WRL::MakeAndInitialize<StartTileVerb>(&replacement, original.Get(),
                identifier.Get());
            if (SUCCEEDED(status)) {
                status = verbs->SetAt(index, replacement.Get());
            }
        }
    }
    return status;
}

/// Completes the native command list before adding a missing file-location command.
static HRESULT GetStartVerbs(void* source, IInspectable* arguments, IStartNativeVerbVector** verbs) {
    ComPtr<IInspectable> identifier;
    ComPtr<IInspectable>* previous = currentStartIdentifier;
    currentStartIdentifier = &identifier;
    HRESULT status = originalStartVerbSource(source, arguments, verbs);
    currentStartIdentifier = previous;
    if (SUCCEEDED(status) && identifier && verbs && *verbs) {
        DWORD flags = 0;
        HRESULT appended = ReadStartAppearanceFlags(flags);
        if (SUCCEEDED(appended) && (flags & HideStartFileLocationFlag) == 0) {
            appended = EnsureStartFileLocation(identifier.Get(), *verbs);
        }
        if (FAILED(appended)) {
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox Start Open file location failed: 0x%08lX\n", appended);
            OutputDebugStringW(message);
        }
    }
    return status;
}

/// Prepares the native context-command integration for the bundled tile component.
static HRESULT PrepareStartContext(HMODULE native, HMODULE replacement) {
    HMODULE resolver = LoadLibraryExW(L"AppResolver.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!resolver) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    FARPROC original = GetProcAddress(resolver, "DllGetClassObject");
    replacementStartClassFactory =
        reinterpret_cast<StartClassFactoryExport>(GetProcAddress(replacement, "DllGetClassObject"));
    if (!original || !replacementStartClassFactory) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    MH_STATUS hooked = MH_CreateHook(reinterpret_cast<void*>(original),
        reinterpret_cast<void*>(GetStartClassFactory), reinterpret_cast<void**>(&originalStartClassFactory));
    if (hooked != MH_OK) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    HRESULT status = ReplaceStartMenuImport(resolver, "RoGetActivationFactory",
        reinterpret_cast<void*>(GetStartExtension));
    if (SUCCEEDED(status)) {
        status = ReplaceStartMenuImport(native, "RoGetActivationFactory",
            reinterpret_cast<void*>(GetStartExtension));
    }
    return status;
}

/// Resolves the supported native call used by tile compatibility.
static BYTE* StartCall(HMODULE module, std::string_view pattern, int offset) {
    BYTE* match = FindStartMenuPattern(module, ".text", pattern);
    return StartMenuCallTarget(match ? match + offset : nullptr);
}

/// Finds a required export in the bundled tile-data component.
static FARPROC TileExport(HMODULE module, const char* prefix) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    IMAGE_NT_HEADERS* header = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    DWORD address = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress;
    IMAGE_EXPORT_DIRECTORY* directory = reinterpret_cast<IMAGE_EXPORT_DIRECTORY*>(base + address);
    DWORD* names = reinterpret_cast<DWORD*>(base + directory->AddressOfNames);
    FARPROC found = nullptr;
    size_t length = std::strlen(prefix);
    for (DWORD index = 0; index < directory->NumberOfNames; ++index) {
        const char* name = reinterpret_cast<const char*>(base + names[index]);
        if (std::strncmp(name, prefix, length) == 0) {
            if (found) {
                return nullptr;
            }
            found = GetProcAddress(module, name);
        }
    }
    return found;
}

/// Connects a replacement tile-data callback to the corresponding native implementation.
static HRESULT SetTileCallback(HMODULE module, const char* name, void* address) {
    void** destination = reinterpret_cast<void**>(GetProcAddress(module, name));
    if (!destination || !address) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    *destination = address;
    return S_OK;
}

/// Installs a supported tile-data function hook and preserves its original target.
static HRESULT InstallTileHook(HMODULE replacement, const StartTileHook& hook) {
    FARPROC function = TileExport(replacement, hook.exportPrefix);
    if (!hook.target || !function) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    void* previous = nullptr;
    MH_STATUS status = MH_CreateHook(hook.target, reinterpret_cast<void*>(function), &previous);
    if (status == MH_OK) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
}

/// Connects bundled tile-data callbacks, native hooks and context-command compatibility.
HRESULT PrepareStartTileCompatibility(HMODULE replacement) {
    HMODULE native = LoadLibraryExW(L"StartTileData.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!native) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    BYTE* writer = StartCall(native, "48 8B D7 E8 ?? ?? ?? ?? 8B D8 48 8B CF E8 ?? ?? ?? ?? 8B C3", 3);
    BYTE* root = StartCall(native,
        "48 8D 4D ?? E8 ?? ?? ?? ?? 90 48 8D 4D ?? E8 ?? ?? ?? ?? 48 8B ?? 48 89 ?? ?? 48", 4);
    BYTE* provider = StartCall(native, "4C 8D 41 08 48 8B CA E8 ?? ?? ?? ?? 85 C0 79 1A", 7);
    BYTE* shared = StartCall(native, "48 8B D0 ?? 8D ?? 10 E8 ?? ?? ?? ?? 48 8B ?? 24 ?? 48 85 C9 74 06 E8 ??"
        " ?? ?? ?? 90 48 8B ?? 24", -5);
    if (!shared) {
        shared = StartCall(native, "48 8B D0 ?? 8D ?? 10 E8 ?? ?? ?? ?? 48 8B ?? 24 ?? ?? ?? ?? 48 85 C9 74 0"
            "6 E8 ?? ?? ?? ?? 90 48 8B ?? 24", -5);
    }
    BYTE* telemetry = StartCall(native,
        "48 85 C9 74 06 E8 ?? ?? ?? ?? 90 49 8B ?? E8 ?? ?? ?? ?? 33 C0 48 8B 4D ?? 48 33 CC", 14);
    BYTE* collection = StartCall(native,
        "49 8B ?? 48 8D 4D ?? E8 ?? ?? ?? ?? 48 8B C8 E8 ?? ?? ?? ?? 48 85 C0", 15);
    BYTE* taskHelper = StartCall(native,
        "45 85 C0 78 ?? 48 8B 49 08 48 85 C9 75 06 E8 ?? ?? ?? ?? CC E8", 14);
    BYTE* taskWait = StartCall(native, "45 85 C0 78 ?? 48 8B 49 08 48 85 C9 75 06 E8 ?? ?? ?? ?? CC E8", 20);
    if (!writer || !root || !provider || !shared || !telemetry || !collection || !taskHelper || !taskWait) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    FindCollection findCollection = reinterpret_cast<FindCollection>(collection);
    const StartCollectionFunctions* functions = nullptr;
    try {
        functions = findCollection(L"Start.TileGrid");
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start could not obtain the native tile collection callbacks.\n");
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
    if (!functions || !functions->initialize || !functions->create) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    HRESULT status = SetTileCallback(replacement, "g_pfnLogAllTilesActivity_Dtor", telemetry);
    if (SUCCEEDED(status)) {
        status = SetTileCallback(replacement, "g_pfnCreate_StartTileGridCollectionInitializer",
            functions->initialize);
    }
    if (SUCCEEDED(status)) {
        status = SetTileCallback(replacement,
            "g_pfnConcurrency__details___DefaultTaskHelper___NoCallOnDefaultTask_ErrorImpl", taskHelper);
    }
    if (SUCCEEDED(status)) {
        status = SetTileCallback(replacement, "g_pfnConcurrency__details___Task_impl_base___Wait", taskWait);
    }
    if (FAILED(status)) {
        return status;
    }
    StartTileHook hooks[]{
        StartTileHook{ writer, "??$MakeAndInitialize@VCDSStartCollectionWriter@" },
        StartTileHook{ root, "?CreateLayoutInitializationLayoutRoot@" },
        StartTileHook{ provider, "??$MakeAndInitialize@VCDSLayoutProvider@" },
        StartTileHook{ shared, "??$make_shared@VLayoutRootInternal@" },
        StartTileHook{ static_cast<BYTE*>(functions->create), "?Create_StartTileGridCollection@" }
    };
    for (const StartTileHook& hook : hooks) {
        status = InstallTileHook(replacement, hook);
        if (FAILED(status)) {
            return status;
        }
    }
    StartSymbolTargets targets;
    DWORD bytes = sizeof(targets);
    LSTATUS read = RegGetValueW(HKEY_CURRENT_USER, StartSymbolSettings, StartSymbolValue, RRF_RT_REG_BINARY,
        nullptr, &targets, &bytes);
    TaskbarModuleIdentity identity;
    status = ReadTaskbarModuleIdentity(native, identity);
    if (read != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(read);
    }
    if (FAILED(status)) {
        return status;
    }
    if (bytes != sizeof(targets)
            || targets.version != 2
            || targets.identity.signature != identity.signature
            || targets.identity.age != identity.age
            || targets.identity.imageSize != identity.imageSize
            || !targets.pinProvider
            || targets.pinProvider >= identity.imageSize
            || !targets.verbSource
            || targets.verbSource >= identity.imageSize) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    BYTE* pinProvider = reinterpret_cast<BYTE*>(native) + targets.pinProvider;
    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(pinProvider, &memory, sizeof(memory))
            || memory.AllocationBase != native
            || memory.State != MEM_COMMIT
            || !(memory.Protect & 0xF0)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    }
    MH_STATUS pinHook = MH_CreateHook(pinProvider, reinterpret_cast<void*>(BuildStartPinVerbs),
        reinterpret_cast<void**>(&originalStartPinProvider));
    if (pinHook != MH_OK) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    BYTE* verbSource = reinterpret_cast<BYTE*>(native) + targets.verbSource;
    if (!VirtualQuery(verbSource, &memory, sizeof(memory))
            || memory.AllocationBase != native
            || memory.State != MEM_COMMIT
            || !(memory.Protect & 0xF0)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_ADDRESS);
    }
    MH_STATUS verbsHook = MH_CreateHook(verbSource, reinterpret_cast<void*>(GetStartVerbs),
        reinterpret_cast<void**>(&originalStartVerbSource));
    if (verbsHook != MH_OK) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    return PrepareStartContext(native, replacement);
}

/// Opens the native Start.TileGrid collection through the collection manager.
static HRESULT OpenStartCollection(IStartNativeCuratedCollection** result) {
    ComPtr<IInspectable> object;
    HRESULT status = RoActivateInstance(HStringReference(StartCollectionManager).Get(), &object);
    ComPtr<IStartNativeCollectionManager> manager;
    if (SUCCEEDED(status)) {
        status = object.As(&manager);
    }
    if (SUCCEEDED(status)) {
        status = manager->GetCollection(HStringReference(L"Start.TileGrid").Get(), result);
    }
    return status;
}

/// Retains the original command and tile identifier and determines pin or unpin state.
HRESULT StartTileVerb::RuntimeClassInitialize(IStartNativeTileVerb* supplied, IInspectable* tileId) {
    original = supplied;
    identifier = tileId;
    ComPtr<IStartNativeCuratedCollection> collection;
    HRESULT status = OpenStartCollection(&collection);
    BOOLEAN contains = FALSE;
    if (SUCCEEDED(status)) {
        status = collection->DoesCollectionContainTile(identifier.Get(), nullptr, &contains);
    }
    pin = contains == FALSE;
    return status;
}

/// Forwards the command-provider identifier from the original tile command.
HRESULT StartTileVerb::get_VerbProviderId(HSTRING* value) {
    return original->get_VerbProviderId(value);
}

/// Forwards the group path from the original tile command.
HRESULT StartTileVerb::get_GroupPath(HSTRING* value) {
    return original->get_GroupPath(value);
}

/// Returns the stable canonical name for the selected pin or unpin operation.
HRESULT StartTileVerb::get_CanonicalName(HSTRING* value) {
    return WindowsCreateString(pin ? L"StartPin" : L"StartUnpin", pin ? 8 : 10, value);
}

/// Loads the localized pin or unpin caption from the tile-data resources.
HRESULT StartTileVerb::get_DisplayName(HSTRING* value) {
    wchar_t text[260]{};
    int length =
        LoadStringW(GetModuleHandleW(L"StartTileData.dll"), pin ? 1007 : 1008, text, ARRAYSIZE(text));
    if (length) {
        return WindowsCreateString(text, static_cast<UINT>(length), value);
    }
    return get_CanonicalName(value);
}

/// Returns the pin or unpin glyph corresponding to the command's current action.
HRESULT StartTileVerb::get_Glyph(HSTRING* value) {
    return WindowsCreateString(pin ? L"\uE718" : L"\uE77A", 1, value);
}

/// Forwards the glyph font family from the original tile command.
HRESULT StartTileVerb::get_GlyphFontFamily(HSTRING* value) {
    return original->get_GlyphFontFamily(value);
}

/// Forwards the access key from the original tile command.
HRESULT StartTileVerb::get_AccessKey(HSTRING* value) {
    return original->get_AccessKey(value);
}

/// Forwards the shortcut caption from the original tile command.
HRESULT StartTileVerb::get_ShortcutText(HSTRING* value) {
    return original->get_ShortcutText(value);
}

/// Forwards the flags from the original tile command.
HRESULT StartTileVerb::get_Flags(int* value) {
    return original->get_Flags(value);
}

/// Pins or unpins the stored tile identifier and commits the native collection change.
HRESULT StartTileVerb::Apply() {
    ComPtr<IStartNativeCuratedCollection> collection;
    HRESULT status = OpenStartCollection(&collection);
    ComPtr<IStartNativeTileCollection> tiles;
    if (SUCCEEDED(status)) {
        status = collection.As(&tiles);
    }
    if (SUCCEEDED(status)) {
        status = pin ? tiles->PinToStart(identifier.Get(), 0) : tiles->UnpinFromStart(identifier.Get());
    }
    if (SUCCEEDED(status)) {
        status = collection->Commit();
    }
    return status;
}

/// Initializes COM as needed and executes the tile pin or unpin operation.
HRESULT StartTileVerb::Execute(IInspectable* arguments) {
    UNREFERENCED_PARAMETER(arguments);
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(initialized) && initialized != RPC_E_CHANGED_MODE) {
        return initialized;
    }
    HRESULT status = Apply();
    if (SUCCEEDED(initialized)) {
        CoUninitialize();
    }
    return status;
}

/// Keeps the command alive while executing its action on a background thread.
winrt::Windows::Foundation::IAsyncOperation<bool> StartTileVerb::RunAsync() {
    ComPtr<StartTileVerb> lifetime(this);
    co_await winrt::resume_background();
    co_return SUCCEEDED(Execute(nullptr));
}

/// Returns the background tile operation through its ABI asynchronous interface.
HRESULT StartTileVerb::ExecuteAsync(IInspectable* arguments,
        ABI::Windows::Foundation::IAsyncOperation<bool>** result) {
    UNREFERENCED_PARAMETER(arguments);
    if (!result) {
        return E_POINTER;
    }
    winrt::Windows::Foundation::IAsyncOperation<bool> operation = RunAsync();
    *result =
        reinterpret_cast<ABI::Windows::Foundation::IAsyncOperation<bool>*>(winrt::detach_abi(operation));
    return S_OK;
}

/// Reports that this compatibility factory provides no requested extension.
HRESULT StartExtensionFactory::IsExtensionAvailable(HSTRING app, HSTRING name, bool* available) {
    UNREFERENCED_PARAMETER(app);
    UNREFERENCED_PARAMETER(name);
    if (!available) {
        return E_POINTER;
    }
    *available = false;
    return S_OK;
}

/// Delegates the availability query to the compatibility factory's basic implementation.
HRESULT StartExtensionFactory::IsExtensionAvailableWithOptions(HSTRING app, HSTRING name, int options,
        bool* available) {
    UNREFERENCED_PARAMETER(options);
    return IsExtensionAvailable(app, name, available);
}

/// Returns a successful query with no extension instance.
HRESULT StartExtensionFactory::GetInstance(HSTRING app, HSTRING name, IInspectable** instance) {
    UNREFERENCED_PARAMETER(app);
    UNREFERENCED_PARAMETER(name);
    if (!instance) {
        return E_POINTER;
    }
    *instance = nullptr;
    return S_OK;
}

/// Delegates the instance query while ignoring unsupported extension options.
HRESULT StartExtensionFactory::GetInstanceWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** instance) {
    UNREFERENCED_PARAMETER(options);
    return GetInstance(app, name, instance);
}

/// Returns no extension factory through the common compatibility instance query.
HRESULT StartExtensionFactory::GetFactory(HSTRING app, HSTRING name, IInspectable** factory) {
    return GetInstance(app, name, factory);
}

/// Returns no extension factory through the common compatibility instance query.
HRESULT StartExtensionFactory::GetFactoryWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** factory) {
    UNREFERENCED_PARAMETER(options);
    return GetInstance(app, name, factory);
}
