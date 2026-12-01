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

#include "StartFileLocationVerb.h"
#include <winstring.h>
#include <utility>
#include "StartMenuHook.h"
#include "MinHook/MinHook.h"
#include <shlobj.h>
#include <shellapi.h>
#include <propkey.h>
#include <propsys.h>
#include <cstdio>
#include <memory>

/// COM smart-pointer type used by the file-location verb.
using Microsoft::WRL::ComPtr;

/// Native Start-menu verb-source entry point.
using StartVerbSourceFunction = HRESULT (*)(void* source, IInspectable* identifier,
    IStartNativeVerbVector** verbs);

/// Native file-location caption and Pilox verb provider.
constexpr UINT OpenFileLocationString = 8505;
constexpr wchar_t StartFileLocationProvider[] = L"FortSoft.Pilox.FileLocation";

/// Original verb source and resolved tile-identifier offset.
static StartVerbSourceFunction originalStartVerbs = nullptr;
static BYTE startVerbTileOffset = 0;

/// Records the failed Start-menu file-location operation and its result.
static void ReportFileLocationError(HRESULT status) {
    wchar_t message[128]{};
    swprintf_s(message, L"Pilox Start Open file location failed: 0x%08lX\n", status);
    OutputDebugStringW(message);
}

/// Resolves the selected Start item to its file-location target.
HRESULT ResolveStartFileLocation(IInspectable* identifier, StartFileLocationTarget& target) {
    try {
        ComPtr<IStartFileIdentifier> identity;
        winrt::check_hresult(identifier->QueryInterface(IID_PPV_ARGS(&identity)));
        int kind = 0;
        winrt::check_hresult(identity->get_Kind(&kind));
        winrt::hstring appId;
        HSTRING* appValue = reinterpret_cast<HSTRING*>(winrt::put_abi(appId));
        PROPERTYKEY property = PKEY_Link_TargetParsingPath;
        target = StartFileLocationTarget{};
        if (kind == 1) {
            ComPtr<IStartPackagedFileIdentifier> packaged;
            winrt::check_hresult(identifier->QueryInterface(IID_PPV_ARGS(&packaged)));
            winrt::check_hresult(packaged->get_AppUserModelId(appValue));
            winrt::check_hresult(
                PSGetPropertyKeyFromName(L"System.AppUserModel.PackageInstallPath", &property));
            target.folder = true;
        } else if (kind == 2) {
            ComPtr<IStartWin32FileIdentifier> desktop;
            winrt::check_hresult(identifier->QueryInterface(IID_PPV_ARGS(&desktop)));
            winrt::check_hresult(desktop->get_AppResolverAppId(appValue));
        } else {
            return S_FALSE;
        }
        ComPtr<IShellItem2> item;
        winrt::check_hresult(
            SHCreateItemInKnownFolder(FOLDERID_AppsFolder, 0, appId.c_str(), IID_PPV_ARGS(&item)));
        PWSTR path = nullptr;
        HRESULT status = item->GetString(property, &path);
        std::unique_ptr<wchar_t, decltype(&CoTaskMemFree)> memory(path, &CoTaskMemFree);
        if (SUCCEEDED(status) && path && *path) {
            target.path = memory.get();
        }
        winrt::check_hresult(status);
        return target.path.empty() ? HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND) : S_OK;
    } catch (...) {
        return winrt::to_hresult();
    }
}

/// Ensures that the selected Start item exposes the file-location command when applicable.
HRESULT EnsureStartFileLocation(IInspectable* identifier, IStartNativeVerbVector* verbs) {
    UINT count = 0;
    HRESULT status = verbs->get_Size(&count);
    for (UINT index = 0; SUCCEEDED(status) && index < count; ++index) {
        ComPtr<IStartNativeTileVerb> verb;
        status = verbs->GetAt(index, &verb);
        HSTRING name = nullptr;
        if (SUCCEEDED(status)) {
            status = verb->get_CanonicalName(&name);
        }
        bool present = wcscmp(WindowsGetStringRawBuffer(name, nullptr), StartFileLocationCanonicalName) == 0;
        WindowsDeleteString(name);
        if (SUCCEEDED(status) && present) {
            return S_OK;
        }
    }
    if (FAILED(status)) {
        return status;
    }
    StartFileLocationTarget target;
    status = ResolveStartFileLocation(identifier, target);
    if (status != S_OK) {
        return status;
    }
    ComPtr<StartFileLocationVerb> verb;
    status = Microsoft::WRL::MakeAndInitialize<StartFileLocationVerb>(&verb, std::move(target));
    if (status != S_OK) {
        return status;
    }
    return verbs->Append(verb.Get());
}

/// Obtains the command collection associated with a Start item.
static HRESULT GetStartVerbs(void* source, IInspectable* arguments, IStartNativeVerbVector** result) {
    HRESULT status = originalStartVerbs(source, arguments, result);
    if (FAILED(status)) {
        return status;
    }
    IStartNativeUnifiedTile* tile =
        *reinterpret_cast<IStartNativeUnifiedTile**>(static_cast<BYTE*>(source) + startVerbTileOffset);
    ComPtr<IInspectable> identifier;
    HRESULT appended = tile->get_Id(&identifier);
    if (SUCCEEDED(appended)) {
        appended = EnsureStartFileLocation(identifier.Get(), *result);
    }
    if (FAILED(appended)) {
        ReportFileLocationError(appended);
    }
    return status;
}

/// Installs the Start-menu integration needed to offer the file-location command.
HRESULT PrepareStartFileLocation(HMODULE module, bool enabled) {
    if (!enabled) {
        return S_OK;
    }
    BYTE* source = FindStartMenuPattern(module, ".text",
        "48 89 5C 24 10 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 D9 48 81 EC 90 00 00 00 4D 8B E0");
    BYTE* tile = FindStartMenuPattern(module, ".text",
        "49 8B 57 ?? 48 8D 05 ?? ?? ?? ?? 4C 8D 4D CF 4C 8B 45 7F 48 8B CB 48 3B F8");
    if (!source || !tile || tile < source || tile - source > 0x400) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    startVerbTileOffset = tile[3];
    MH_STATUS status = MH_CreateHook(source, reinterpret_cast<void*>(GetStartVerbs),
        reinterpret_cast<void**>(&originalStartVerbs));
    return status == MH_OK ? S_OK : HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
}

/// Opens the resolved target's containing folder through the native shell.
HRESULT OpenStartFileLocation(const StartFileLocationTarget& target) {
    HRESULT status = S_OK;
    if (target.folder) {
        SHELLEXECUTEINFOW command{};
        command.cbSize = sizeof(command);
        command.fMask = SEE_MASK_FLAG_NO_UI | SEE_MASK_NOASYNC;
        command.lpVerb = L"open";
        command.lpFile = target.path.c_str();
        command.nShow = SW_SHOWNORMAL;
        if (!ShellExecuteExW(&command)) {
            status = HRESULT_FROM_WIN32(GetLastError());
        }
    } else {
        PIDLIST_ABSOLUTE item = nullptr;
        status = SHParseDisplayName(target.path.c_str(), nullptr, &item, 0, nullptr);
        if (SUCCEEDED(status)) {
            status = SHOpenFolderAndSelectItems(item, 0, nullptr, 0);
        }
        CoTaskMemFree(item);
    }
    if (FAILED(status)) {
        ReportFileLocationError(status);
    }
    return status;
}

/// Takes ownership of the resolved Start-menu file-location target.
HRESULT StartFileLocationVerb::RuntimeClassInitialize(StartFileLocationTarget&& supplied) {
    target = std::move(supplied);
    return S_OK;
}

/// Returns the fixed identifier of Pilox's file-location command provider.
HRESULT StartFileLocationVerb::get_VerbProviderId(HSTRING* value) {
    return WindowsCreateString(StartFileLocationProvider, ARRAYSIZE(StartFileLocationProvider) - 1, value);
}

/// Returns an empty command group path.
HRESULT StartFileLocationVerb::get_GroupPath(HSTRING* value) {
    return WindowsCreateString(nullptr, 0, value);
}

/// Returns the stable canonical name of the file-location command.
HRESULT StartFileLocationVerb::get_CanonicalName(HSTRING* value) {
    return WindowsCreateString(StartFileLocationCanonicalName, ARRAYSIZE(StartFileLocationCanonicalName) - 1,
        value);
}

/// Loads the native localized Open file location caption from AppResolver resources.
HRESULT StartFileLocationVerb::get_DisplayName(HSTRING* value) {
    HMODULE resources = GetModuleHandleW(L"AppResolver.dll");
    if (!resources) {
        return HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
    }
    PCWSTR text = nullptr;
    int length = LoadStringW(resources, OpenFileLocationString, reinterpret_cast<LPWSTR>(&text), 0);
    if (!length) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_NAME_NOT_FOUND);
    }
    return WindowsCreateString(text, length, value);
}

/// Returns no custom glyph for the file-location command.
HRESULT StartFileLocationVerb::get_Glyph(HSTRING* value) {
    return WindowsCreateString(nullptr, 0, value);
}

/// Returns no custom glyph font for the file-location command.
HRESULT StartFileLocationVerb::get_GlyphFontFamily(HSTRING* value) {
    return WindowsCreateString(nullptr, 0, value);
}

/// Returns no explicit access key for the file-location command.
HRESULT StartFileLocationVerb::get_AccessKey(HSTRING* value) {
    return WindowsCreateString(nullptr, 0, value);
}

/// Returns no explicit shortcut label for the file-location command.
HRESULT StartFileLocationVerb::get_ShortcutText(HSTRING* value) {
    return WindowsCreateString(nullptr, 0, value);
}

/// Returns the command flags used for the file-location action.
HRESULT StartFileLocationVerb::get_Flags(int* value) {
    *value = 1;
    return S_OK;
}

/// Opens the stored target's file location synchronously.
HRESULT StartFileLocationVerb::Execute(IInspectable* arguments) {
    UNREFERENCED_PARAMETER(arguments);
    return OpenStartFileLocation(target);
}

/// Opens the stored target's file location and exposes its result as an asynchronous operation.
winrt::Windows::Foundation::IAsyncOperation<bool> StartFileLocationVerb::RunAsync() {
    winrt::check_hresult(OpenStartFileLocation(target));
    co_return true;
}

/// Returns the asynchronous file-location operation through its ABI interface.
HRESULT StartFileLocationVerb::ExecuteAsync(IInspectable* arguments,
        ABI::Windows::Foundation::IAsyncOperation<bool>** result) {
    UNREFERENCED_PARAMETER(arguments);
    winrt::Windows::Foundation::IAsyncOperation<bool> operation = RunAsync();
    *result =
        reinterpret_cast<ABI::Windows::Foundation::IAsyncOperation<bool>*>(winrt::detach_abi(operation));
    return S_OK;
}
