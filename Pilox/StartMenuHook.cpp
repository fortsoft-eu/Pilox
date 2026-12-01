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

#include "SettingsStorage.h"
#include "StartMenuHook.h"
#include "StartTileCompatibility.h"
#include "StartExperienceFactory.h"
#include "StartFileLocationVerb.h"
#include "MinHook/MinHook.h"
#include <roapi.h>
#include <winstring.h>
#include <wrl/wrappers/corewrappers.h>
#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Core.h>
#include <string>
#include <cstring>
#include <cstdio>
#include <delayimp.h>
#include <windows.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.System.h>
#include <algorithm>
#include <vector>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <atomic>
#include <winrt/Windows.Foundation.Collections.h>

/// COM and WinRT types used by the Start-menu integration.
using Microsoft::WRL::ComPtr;
using Microsoft::WRL::Wrappers::HStringReference;
using winrt::Windows::System::VirtualKeyModifiers;
using winrt::Windows::UI::Xaml::Controls::ScrollMode;
using winrt::Windows::UI::Xaml::Controls::ScrollViewer;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::Input::PointerEventHandler;
using winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::Window;
using winrt::Windows::UI::Xaml::WindowActivatedEventHandler;
using winrt::Windows::UI::Xaml::WindowClosedEventHandler;

/// Native activation, resource, URI and Start-menu entry points.
using NativeArguments = wchar_t** (*)(int* count);
using NativeActivation = HRESULT(*)(PCWSTR name, REFIID iid, void** result);
using ActivationExport = HRESULT(WINAPI*)(HSTRING classId, IActivationFactory** factory);
using ClassExport = HRESULT(WINAPI*)(REFCLSID clsid, REFIID iid, void** result);
using AutoHideScrollBarsFunction = HRESULT(WINAPI*)(IInspectable* settings, boolean* value);
using VisiblePlacesFunction = HRESULT(WINAPI*)(IInspectable* properties, void** result);
using XamlResourceFunction = HRESULT(*)(void* core, void* uri, bool* binary, void** memory,
    StartMenuParserBuffer* buffer, void** physical);
using UserMenuFunction = void (*)(void* view, void* flyout, void* command, int identifier);
using GetCanonical = HRESULT(*)(void* uri, UINT* length, wchar_t* value);
using CloneUri = HRESULT(*)(void* uri, void** result);

/// Weak scroll-viewer reference and its wheel-handler registration.
struct StartScrollState {
    winrt::weak_ref<ScrollViewer> viewer;
    winrt::event_token wheelToken{};
};

/// Start-menu settings, native export names and scroll increment.
constexpr wchar_t StartSettings[] = L"Software\\FortSoft\\Pilox";
constexpr char ActivationName[] = "?GetActivationFactoryByPCWSTR@@YAJPEAXAEAVGuid@Platform@@PEAPEAX@Z";
constexpr char ArgumentsName[] = "?GetCmdArguments@Details@Platform@@YAPEAPEA_WPEAH@Z";
constexpr double NativeScrollLine = 16.0;

/// Native Start application, tile provider, layout and settings-place identifiers.
constexpr GUID DockedApplication{
    0x4C2CAEAD,
    0x9DA8,
    0x30EC,
    { 0xB6, 0xD3, 0xCB, 0xD5, 0x74, 0xED, 0xCB, 0x35 }
};

constexpr GUID LegacyApplication{
    0x1ECDC9E0,
    0xBDB1,
    0x3551,
    { 0x8C, 0xEE, 0x4B, 0x77, 0x54, 0x0C, 0x44, 0xB3 }
};

constexpr GUID LegacyProvider{
    0xF2777C41,
    0xD2CC,
    0x34B6,
    { 0xA7, 0xEA, 0x19, 0xF6, 0xC6, 0x5F, 0x0C, 0x19 }
};

constexpr GUID LayoutFactory{
    0x7BD7AB1C,
    0xF2C5,
    0x60C2,
    { 0x8D, 0x00, 0xC2, 0xE5, 0x03, 0x36, 0xA9, 0x54 }
};

constexpr winrt::guid StartSettingsPlace{
    0x52730886,
    0x51AA,
    0x4243,
    { 0x9F, 0x7B, 0x27, 0x76, 0x58, 0x46, 0x59, 0xD4 }
};

/// Loaded runtime, Start-menu, jump-list and tile-data modules.
HMODULE nativeRuntime = nullptr;
HMODULE startInstance = nullptr;
HMODULE legacyStart = nullptr;
HMODULE legacyJump = nullptr;
HMODULE tileData = nullptr;

/// Original resource, user-menu, scrollbar and visible-place entry points.
XamlResourceFunction originalXamlResource = nullptr;
UserMenuFunction originalUserMenu = nullptr;
static AutoHideScrollBarsFunction originalAutoHideScrollBars = nullptr;
static VisiblePlacesFunction originalVisiblePlaces = nullptr;

/// Window event registrations, initialization result and live Start-menu options.
static winrt::event_token activationToken{};
static winrt::event_token closeToken{};
INIT_ONCE startInitialization = INIT_ONCE_STATIC_INIT;
HRESULT initializationStatus = S_FALSE;
StartMenuParserBuffer emptyStyles{};
static std::atomic<bool> alwaysShowStartScrollBars{ true };
static std::atomic<bool> showStartSettingsIcon{ true };

/// Payload path, observed window and scroll viewers, in initialization order.
std::wstring payloadDirectory;
static winrt::weak_ref<Window> observedWindow;
static std::vector<StartScrollState> startScrollers;

/// Publishes the Start hook's initialization or operation result to its controller.
static void PublishStatus(HRESULT status) {
    DWORD value = static_cast<DWORD>(status);
    LSTATUS written = WriteSettingsValue(StartSettings, L"StartMenuStatus", REG_DWORD, &value, sizeof(value));
    if (written != ERROR_SUCCESS) {
        OutputDebugStringW(L"Pilox Start could not publish its activation result.\r\n");
    }
    HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, L"Local\\Pilox.StartMenu.Ready");
    if (ready) {
        SetEvent(ready);
        CloseHandle(ready);
    }
}

/// Finds an export in the bundled native Start runtime.
static FARPROC NativeExport(const char* name) {
    if (!nativeRuntime) {
        nativeRuntime = LoadLibraryW(L"PiloxStartRuntime.dll");
    }
    if (nativeRuntime) {
        return GetProcAddress(nativeRuntime, name);
    }
    return nullptr;
}

/// Obtains a legacy activation factory from the bundled Start-menu components.
static HRESULT GetLegacyFactory(HMODULE module, PCWSTR name, REFIID iid, void** result) {
    ActivationExport activate = reinterpret_cast<ActivationExport>(GetProcAddress(module,
        "DllGetActivationFactory"));
    if (!activate) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    ComPtr<IActivationFactory> factory;
    HRESULT status = activate(HStringReference(name).Get(), &factory);
    if (SUCCEEDED(status)) {
        return factory.CopyTo(iid, result);
    }
    return status;
}

/// Creates a supported Start-menu object through the selected activation factory.
static HRESULT WINAPI CreateStartObject(REFCLSID clsid, IUnknown* outer, DWORD context, REFIID iid,
        void** result) {
    if (clsid != LayoutFactory) {
        return CoCreateInstance(clsid, outer, context, iid, result);
    }
    ClassExport getClass = reinterpret_cast<ClassExport>(GetProcAddress(tileData, "DllGetClassObject"));
    if (!getClass) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    ComPtr<IClassFactory> factory;
    HRESULT status = getClass(clsid, IID_PPV_ARGS(&factory));
    return SUCCEEDED(status) ? factory->CreateInstance(outer, iid, result) : status;
}

/// Routes the selected activation request through the legacy Start compatibility path.
static HRESULT LegacySystemActivation(PCWSTR name, REFIID iid, void** result) {
    if (legacyJump && wcsncmp(name, L"JumpViewUI.", 11) == 0) {
        return GetLegacyFactory(legacyJump, name, iid, result);
    }
    NativeActivation original = reinterpret_cast<NativeActivation>(NativeExport(ActivationName));
    if (!original) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    HRESULT status = original(name, iid, result);
    if (SUCCEEDED(status)
            && iid == __uuidof(IStartExperienceStatics)
            && wcscmp(name, L"Windows.Internal.Shell.StartUI.StartExperience") == 0) {
        ComPtr<IStartExperienceStatics> inner;
        inner.Attach(static_cast<IStartExperienceStatics*>(*result));
        *result = nullptr;
        ComPtr<StartExperienceFactory> adapter;
        status = Microsoft::WRL::MakeAndInitialize<StartExperienceFactory>(&adapter, inner.Get());
        if (SUCCEEDED(status)) {
            status = adapter.CopyTo(iid, result);
        }
    }
    return status;
}

/// Updates the Start host's native window region.
static int WINAPI SetStartRegion(HWND window, HRGN region, BOOL redraw) {
    try {
        winrt::Windows::UI::Xaml::Window current = winrt::Windows::UI::Xaml::Window::Current();
        if (current) {
            HRESULT scrolling = PrepareStartMenuScrolling(current);
            if (FAILED(scrolling)) {
                wchar_t message[128]{};
                swprintf_s(message, L"Pilox Start scrolling preference failed: 0x%08lX\n", scrolling);
                OutputDebugStringW(message);
            }
            winrt::Windows::UI::Core::CoreWindow core = current.CoreWindow();
            if (core) {
                ShowWindow(window, core.Visible() ? SW_SHOWNOACTIVATE : SW_HIDE);
            }
        }
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start: querying CoreWindow visibility failed.\n");
        OutputDebugStringW(error.message().c_str());
    }
    return SetWindowRgn(window, region, redraw);
}

/// Loads the bundled Start-menu resource modules.
static HRESULT LoadStartResources() {
    ComPtr<IStartResourceManagerStatics> statics;
    HRESULT status = RoGetActivationFactory(HStringReference(
        L"Windows.ApplicationModel.Resources.Core.ResourceManager").Get(), IID_PPV_ARGS(&statics));
    ComPtr<IInspectable> manager;
    if (SUCCEEDED(status)) {
        status = statics->GetCurrentResourceManagerForSystemProfile(&manager);
    }
    ComPtr<IStartResourceManagerExtension> extension;
    if (SUCCEEDED(status)) {
        status = manager.As(&extension);
    }
    if (SUCCEEDED(status)) {
        std::wstring path = payloadDirectory + L"\\Resources.pri";
        status = extension->LoadPriFileForSystemUse(path.c_str());
    }
    return status;
}

/// Loads the selected bundled XAML resource into the Start-menu integration.
static HRESULT LoadXamlResource(void* core, void* uri, bool* binary, void** memory,
        StartMenuParserBuffer* buffer, void** physical) {
    void** methods = *static_cast<void***>(uri);
    GetCanonical canonical = reinterpret_cast<GetCanonical>(methods[7]);
    wchar_t text[512]{};
    UINT length = ARRAYSIZE(text);
    HRESULT status = canonical(uri, &length, text);
    if (SUCCEEDED(status)
            && wcscmp(text, L"ms-appx://Windows.UI.ShellCommon/JumpViewUI/RefreshedStyles.xaml") == 0) {
        *binary = true;
        *buffer = emptyStyles;
        if (memory) {
            *memory = nullptr;
        }
        if (physical) {
            CloneUri clone = reinterpret_cast<CloneUri>(methods[3]);
            return clone(uri, physical);
        }
        return S_OK;
    }
    return originalXamlResource(core, uri, binary, memory, buffer, physical);
}

/// Adds the user-menu content used by the compact Start menu.
static void AppendUserMenu(void* view, void* flyout, void* command, int identifier) {
    if (identifier != 4 && identifier != 5) {
        originalUserMenu(view, flyout, command, identifier);
    }
}

/// Creates a native function hook and records its original target.
static HRESULT AddStartHook(BYTE* target, void* replacement, void** original) {
    if (!target) {
        return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }
    MH_STATUS status = MH_CreateHook(target, replacement, original);
    if (status == MH_OK) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
}

/// Reads the stored Start-menu appearance flags.
static HRESULT ReadStartAppearanceFlags(DWORD& flags) {
    flags = 0;
    DWORD size = sizeof(flags);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, StartSettings, L"Options", RRF_RT_REG_DWORD,
        nullptr, &flags, &size);
    if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
        return HRESULT_FROM_WIN32(result);
    }
    return S_OK;
}

/// Returns the compact Start-menu scrollbar behavior selected by Pilox.
static HRESULT WINAPI GetStartAutoHideScrollBars(IInspectable* settings, boolean* value) {
    if (!value) {
        return E_POINTER;
    }
    if (alwaysShowStartScrollBars.load()) {
        *value = false;
        return S_OK;
    }
    return originalAutoHideScrollBars(settings, value);
}

/// Installs the native integration needed for the requested scrollbar behavior.
HRESULT PrepareStartMenuScrollBars(bool alwaysVisible) {
    try {
        winrt::Windows::UI::ViewManagement::UISettings settings;
        winrt::Windows::UI::ViewManagement::IUISettings5 visibility =
            settings.as<winrt::Windows::UI::ViewManagement::IUISettings5>();
        void** table = *reinterpret_cast<void***>(winrt::get_abi(visibility));
        BYTE* target = reinterpret_cast<BYTE*>(table[6]);
        alwaysShowStartScrollBars.store(alwaysVisible);
        HRESULT result = AddStartHook(target, reinterpret_cast<void*>(GetStartAutoHideScrollBars),
            reinterpret_cast<void**>(&originalAutoHideScrollBars));
        if (SUCCEEDED(result) && MH_EnableHook(target) != MH_OK) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
        }
        return result;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start scrollbar preference failed: ");
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
}

/// Returns the Start-menu places selected for the compact menu.
static HRESULT WINAPI GetStartVisiblePlaces(IInspectable* properties, void** result) {
    if (!result) {
        return E_POINTER;
    }
    *result = nullptr;
    try {
        winrt::Windows::Foundation::Collections::IVectorView<winrt::guid> original{ nullptr };
        HRESULT status = originalVisiblePlaces(properties, winrt::put_abi(original));
        if (FAILED(status)) {
            return status;
        }
        std::vector<winrt::guid> places;
        bool found = false;
        bool show = showStartSettingsIcon.load();
        for (const winrt::guid& place : original) {
            if (place != StartSettingsPlace || show && !found) {
                places.push_back(place);
            }
            if (place == StartSettingsPlace) {
                found = true;
            }
        }
        if (show && !found) {
            places.push_back(StartSettingsPlace);
        }
        winrt::Windows::Foundation::Collections::IVectorView<winrt::guid> view =
            winrt::single_threaded_vector<winrt::guid>(std::move(places)).GetView();
        *result = winrt::detach_abi(view);
        return S_OK;
    } catch (...) {
        HRESULT status = winrt::to_hresult();
        wchar_t message[128]{};
        swprintf_s(message, L"Pilox Start Settings icon preference failed: 0x%08lX\n", status);
        OutputDebugStringW(message);
        return status;
    }
}

/// Installs the native integration for the compact Start menu's visible places.
HRESULT PrepareStartMenuPlaces(bool showSettingsIcon) {
    try {
        ComPtr<IStartGlobalPropertiesFactory> factory;
        winrt::check_hresult(RoGetActivationFactory(
            HStringReference(L"WindowsInternal.Shell.CDSProperties.StartGlobalProperties").Get(),
            IID_PPV_ARGS(&factory)));
        winrt::Windows::System::User user = winrt::Windows::System::User::GetDefault();
        ComPtr<IInspectable> object;
        winrt::check_hresult(factory->Create(reinterpret_cast<IInspectable*>(winrt::get_abi(user)), &object));
        ComPtr<IStartGlobalProperties> properties;
        winrt::check_hresult(object.As(&properties));
        void** table = *reinterpret_cast<void***>(properties.Get());
        BYTE* target = reinterpret_cast<BYTE*>(table[20]);
        showStartSettingsIcon.store(showSettingsIcon);
        HRESULT status = AddStartHook(target, reinterpret_cast<void*>(GetStartVisiblePlaces),
            reinterpret_cast<void**>(&originalVisiblePlaces));
        if (SUCCEEDED(status) && MH_EnableHook(target) != MH_OK) {
            status = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
        }
        return status;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start could not prepare the native Settings button: ");
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
}

/// Prepares the adapters required by the bundled Start-menu components.
static HRESULT PrepareStartCompatibility() {
    HRSRC resource = FindResourceW(startInstance, MAKEINTRESOURCEW(4000), RT_RCDATA);
    HGLOBAL loaded = resource ? LoadResource(startInstance, resource) : nullptr;
    const BYTE* bytes = loaded ? static_cast<const BYTE*>(LockResource(loaded)) : nullptr;
    DWORD size = resource ? SizeofResource(startInstance, resource) : 0;
    if (!bytes || !size) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    emptyStyles = StartMenuParserBuffer{ size, 1, bytes };
    BYTE* before = FindStartMenuPattern(legacyStart, ".text",
        "48 83 65 F0 00 48 8B CE E8 ?? ?? ?? ?? 48 8B D8 48 89 45 E8");
    BYTE* after = FindStartMenuPattern(legacyStart, ".text",
        "80 BF ?? ?? 00 00 00 75 2A C6 87 ?? ?? 00 00 01 E8");
    if (!before || !after || !StartMenuCallTarget(before - 5) || !StartMenuCallTarget(after + 16)) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    BYTE unusedCall[]{ 0x90, 0x90, 0x90, 0x90, 0x90 };
    HRESULT status = WriteStartMenuMemory(before - 5, unusedCall, sizeof(unusedCall));
    if (SUCCEEDED(status)) {
        status = WriteStartMenuMemory(after + 16, unusedCall, sizeof(unusedCall));
    }
    if (SUCCEEDED(status)) {
        status = ReplaceStartMenuImport(legacyStart, "CoCreateInstance",
            reinterpret_cast<void*>(CreateStartObject));
    }
    if (SUCCEEDED(status)) {
        status = ReplaceStartMenuImport(legacyStart, "SetWindowRgn", reinterpret_cast<void*>(SetStartRegion));
    }
    if (SUCCEEDED(status)) {
        status = ReplaceStartMenuImport(legacyStart, ActivationName,
            reinterpret_cast<void*>(LegacySystemActivation));
    }
    if (FAILED(status)) {
        return status;
    }
    MH_STATUS initialized = MH_Initialize();
    if (initialized != MH_OK) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    HMODULE xaml = LoadLibraryExW(L"Windows.UI.Xaml.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    BYTE* resourceCall = FindStartMenuPattern(xaml, ".text", "48 8B 45 ?? 49 89 43 C8 E8 ?? ?? ?? ?? 85 C0");
    BYTE* userCall = FindStartMenuPattern(legacyStart, ".text",
        "41 B9 03 00 00 00 4D 8B C4 ?? 8B D6 49 8B CD E8");
    BYTE* resourceTarget = StartMenuCallTarget(resourceCall ? resourceCall + 8 : nullptr);
    status = AddStartHook(resourceTarget, reinterpret_cast<void*>(LoadXamlResource),
        reinterpret_cast<void**>(&originalXamlResource));
    if (SUCCEEDED(status)) {
        BYTE* userTarget = StartMenuCallTarget(userCall ? userCall + 15 : nullptr);
        status = AddStartHook(userTarget, reinterpret_cast<void*>(AppendUserMenu),
            reinterpret_cast<void**>(&originalUserMenu));
    }
    if (SUCCEEDED(status)) {
        status = PrepareStartTileCompatibility(tileData);
    }
    if (SUCCEEDED(status)) {
        DWORD flags = 0;
        status = ReadStartAppearanceFlags(flags);
        if (SUCCEEDED(status)) {
            status = PrepareStartMenuScrollBars((flags & AutoHideStartScrollBarsFlag) == 0);
            if (SUCCEEDED(status)) {
                status = PrepareStartMenuPlaces((flags & HideStartSettingsIconFlag) == 0);
            }
            if (SUCCEEDED(status)) {
                status = PrepareStartFileLocation(GetModuleHandleW(L"StartTileData.dll"),
                    (flags & HideStartFileLocationFlag) == 0);
            }
        }
    }
    if (SUCCEEDED(status) && MH_EnableHook(MH_ALL_HOOKS) != MH_OK) {
        status = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    return status;
}

/// Loads a bundled Start-menu module from the prepared payload directory.
static HRESULT LoadStartModule(const std::wstring& path, HMODULE& module) {
    module = LoadLibraryExW(path.c_str(), nullptr,
        LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    return module ? S_OK : HRESULT_FROM_WIN32(GetLastError());
}

/// Initializes the bundled Start-menu modules, compatibility adapters and requested hooks.
static BOOL CALLBACK InitializeStart(PINIT_ONCE once, void* parameter, void** context) {
    UNREFERENCED_PARAMETER(once);
    UNREFERENCED_PARAMETER(parameter);
    UNREFERENCED_PARAMETER(context);
    DWORD enabled = 0;
    DWORD size = sizeof(enabled);
    LSTATUS loaded = ReadSettingsValue(HKEY_CURRENT_USER, StartSettings, L"StartMenuEnabled",
        RRF_RT_REG_DWORD, nullptr, &enabled, &size);
    if (loaded != ERROR_SUCCESS || !enabled) {
        return TRUE;
    }
    std::wstring directory(32768, L'\0');
    size = static_cast<DWORD>(directory.size() * sizeof(wchar_t));
    loaded = ReadSettingsValue(HKEY_CURRENT_USER, StartSettings, L"StartPayloadPath",
        RRF_RT_REG_SZ, nullptr, directory.data(), &size);
    initializationStatus = HRESULT_FROM_WIN32(loaded);
    if (FAILED(initializationStatus)) {
        PublishStatus(initializationStatus);
        return TRUE;
    }
    payloadDirectory = directory.c_str();
    std::wstring startPath = payloadDirectory + L"\\PiloxStartMenu.dll";
    std::wstring jumpPath = payloadDirectory + L"\\PiloxJumpView.dll";
    std::wstring tilesPath = payloadDirectory + L"\\PiloxStartTileData.dll";
    initializationStatus = LoadStartModule(startPath, legacyStart);
    if (SUCCEEDED(initializationStatus)) {
        initializationStatus = LoadStartModule(jumpPath, legacyJump);
    }
    if (SUCCEEDED(initializationStatus)) {
        initializationStatus = LoadStartModule(tilesPath, tileData);
    }
    if (FAILED(initializationStatus)) {
        PublishStatus(initializationStatus);
        return TRUE;
    }
    initializationStatus = PrepareStartCompatibility();
    BYTE* metadata = FindStartMenuPattern(GetModuleHandleW(nullptr), ".rdata",
        "97 3E 78 D5 62 04 6B 3A AA 60 50 0D B1 1D 3E F6");
    BYTE* experience = FindStartMenuPattern(GetModuleHandleW(nullptr), ".text",
        "40 53 57 48 83 EC 28 E8 ?? ?? ?? ?? 48 8B D8 48 89 44 24 40 48 8B C8");
    if (SUCCEEDED(initializationStatus) && (!metadata || !experience)) {
        initializationStatus = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    if (SUCCEEDED(initializationStatus)) {
        BYTE returnInstruction = 0xC3;
        initializationStatus = WriteStartMenuMemory(experience, &returnInstruction,
            sizeof(returnInstruction));
    }
    if (SUCCEEDED(initializationStatus)) {
        initializationStatus = WriteStartMenuMemory(metadata, &LegacyProvider,
            sizeof(LegacyProvider));
    }
    if (FAILED(initializationStatus)) {
        PublishStatus(initializationStatus);
    }
    return TRUE;
}

/// Handles the Start host's argument request through the proxy runtime entry point.
extern "C" wchar_t** PiloxStartArguments(int* count) {
    InitOnceExecuteOnce(&startInitialization, InitializeStart, nullptr, nullptr);
    NativeArguments original = reinterpret_cast<NativeArguments>(NativeExport(ArgumentsName));
    if (original) {
        return original(count);
    }
    return nullptr;
}

/// Intercepts supported activation requests and forwards the remaining runtime requests.
extern "C" HRESULT PiloxStartActivation(PCWSTR name, REFIID iid, void** result) {
    InitOnceExecuteOnce(&startInitialization, InitializeStart, nullptr, nullptr);
    if (initializationStatus == S_OK) {
        if (wcscmp(name, L"StartDocked.App") == 0 && iid == DockedApplication) {
            HRESULT status = LoadStartResources();
            if (SUCCEEDED(status)) {
                status = GetLegacyFactory(legacyStart, L"StartUI.App", LegacyApplication, result);
            }
            PublishStatus(status);
            return status;
        }
        if (wcscmp(name, L"StartDocked.startdocked_XamlTypeInfo.XamlMetaDataProvider") == 0) {
            return GetLegacyFactory(legacyStart, L"StartUI.startui_XamlTypeInfo.XamlMetaDataProvider",
                iid, result);
        }
        if (wcsncmp(name, L"StartUI.", 8) == 0) {
            return GetLegacyFactory(legacyStart, name, iid, result);
        }
    }
    return LegacySystemActivation(name, iid, result);
}

/// Records the Start proxy module and processes its native load and unload notifications.
BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, void* reserved) {
    UNREFERENCED_PARAMETER(reserved);
    if (reason == DLL_PROCESS_ATTACH) {
        startInstance = instance;
        DisableThreadLibraryCalls(instance);
    }
    return TRUE;
}

/// Validates a module image and returns its native PE headers.
static IMAGE_NT_HEADERS* ImageHeader(HMODULE module) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    if (!module || dos->e_magic != IMAGE_DOS_SIGNATURE) {
        return nullptr;
    }
    IMAGE_NT_HEADERS* header = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return header->Signature == IMAGE_NT_SIGNATURE ? header : nullptr;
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

/// Finds a byte pattern with wildcard support in the requested PE section.
BYTE* FindStartMenuPattern(HMODULE module, const char* section, std::string_view pattern) {
    IMAGE_NT_HEADERS* header = ImageHeader(module);
    if (!header) {
        return nullptr;
    }
    std::vector<int> bytes;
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
                return nullptr;
            }
            bytes.push_back(high * 16 + low);
            index += 2;
        } else {
            return nullptr;
        }
    }
    IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(header);
    BYTE* found = nullptr;
    for (WORD index = 0; index < header->FileHeader.NumberOfSections; ++index) {
        IMAGE_SECTION_HEADER& entry = sections[index];
        if (std::strncmp(reinterpret_cast<const char*>(entry.Name), section, IMAGE_SIZEOF_SHORT_NAME)) {
            continue;
        }
        BYTE* begin = reinterpret_cast<BYTE*>(module) + entry.VirtualAddress;
        SIZE_T size = entry.Misc.VirtualSize;
        for (SIZE_T offset = 0; !bytes.empty() && offset + bytes.size() <= size; ++offset) {
            size_t matched = 0;
            while (matched < bytes.size() && (bytes[matched] < 0
                    || bytes[matched] == begin[offset + matched])) {
                ++matched;
            }
            if (matched == bytes.size()) {
                if (found) {
                    return nullptr;
                }
                found = begin + offset;
            }
        }
    }
    return found;
}

/// Writes the requested native patch while restoring the memory page's original protection.
HRESULT WriteStartMenuMemory(void* destination, const void* source, SIZE_T size) {
    if (!destination || !source || !size) {
        return E_INVALIDARG;
    }
    DWORD protection = 0;
    if (!VirtualProtect(destination, size, PAGE_EXECUTE_READWRITE, &protection)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::memcpy(destination, source, size);
    DWORD ignored = 0;
    BOOL restored = VirtualProtect(destination, size, protection, &ignored);
    DWORD error = restored ? ERROR_SUCCESS : GetLastError();
    if (!FlushInstructionCache(GetCurrentProcess(), destination, size)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    return HRESULT_FROM_WIN32(error);
}

/// Replaces one native import thunk and returns its previous target.
static HRESULT ReplaceThunk(BYTE* base, IMAGE_THUNK_DATA* names, IMAGE_THUNK_DATA* slots, const char* name,
        void* replacement) {
    for (size_t index = 0; names[index].u1.AddressOfData; ++index) {
        if (IMAGE_SNAP_BY_ORDINAL(names[index].u1.Ordinal)) {
            continue;
        }
        IMAGE_IMPORT_BY_NAME* imported = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base
            + names[index].u1.AddressOfData);
        if (std::strcmp(imported->Name, name) == 0) {
            return WriteStartMenuMemory(&slots[index].u1.Function, &replacement, sizeof(replacement));
        }
    }
    return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}

/// Finds and replaces the requested Start-menu module import.
HRESULT ReplaceStartMenuImport(HMODULE module, const char* name, void* replacement) {
    IMAGE_NT_HEADERS* header = ImageHeader(module);
    if (!header) {
        return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
    }
    BYTE* base = reinterpret_cast<BYTE*>(module);
    DWORD imports = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
    IMAGE_IMPORT_DESCRIPTOR* descriptor = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + imports);
    for (; imports && descriptor->Name; ++descriptor) {
        if (!descriptor->OriginalFirstThunk) {
            continue;
        }
        HRESULT result =
            ReplaceThunk(base, reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->OriginalFirstThunk),
                reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->FirstThunk), name, replacement);
        if (result != HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND)) {
            return result;
        }
    }
    DWORD delayed = header->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT].VirtualAddress;
    ImgDelayDescr* delay = reinterpret_cast<ImgDelayDescr*>(base + delayed);
    for (; delayed && delay->rvaDLLName; ++delay) {
        if (!(delay->grAttrs & dlattrRva)) {
            return HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT);
        }
        HRESULT result = ReplaceThunk(base, reinterpret_cast<IMAGE_THUNK_DATA*>(base + delay->rvaINT),
            reinterpret_cast<IMAGE_THUNK_DATA*>(base + delay->rvaIAT), name, replacement);
        if (result != HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND)) {
            return result;
        }
    }
    return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
}

/// Resolves the target of a supported relative native call instruction.
BYTE* StartMenuCallTarget(BYTE* instruction) {
    if (!instruction || *instruction != 0xE8) {
        return nullptr;
    }
    INT32 displacement = 0;
    std::memcpy(&displacement, instruction + 1, sizeof(displacement));
    BYTE* target = instruction + 5 + displacement;
    MEMORY_BASIC_INFORMATION information{};
    if (!VirtualQuery(target, &information, sizeof(information))
            || information.State != MEM_COMMIT
            || !(information.Protect & 0xF0)) {
        return nullptr;
    }
    return target;
}

/// Removes one tracked Start-menu scroller and its event registrations.
static void RemoveStartScroller(const StartScrollState& state) {
    try {
        ScrollViewer viewer = state.viewer.get();
        if (viewer) {
            if (state.wheelToken.value) {
                viewer.PointerWheelChanged(state.wheelToken);
            }
            winrt::com_ptr<IScrollViewerPrivate> native = viewer.as<IScrollViewerPrivate>();
            winrt::check_hresult(native->put_ArePointerWheelEventsIgnored(false));
        }
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start wheel handler removal failed: ");
        OutputDebugStringW(error.message().c_str());
    }
}

/// Removes tracked Start-menu scrolling registrations.
static void ReleaseStartScrolling() {
    for (const StartScrollState& state : startScrollers) {
        RemoveStartScroller(state);
    }
    startScrollers.clear();
}

/// Determines whether wheel input should move the selected Start scroller horizontally.
static bool StartWheelUsesHorizontal(const ScrollViewer& viewer, bool horizontal) {
    bool verticalUnavailable = viewer.ScrollableHeight() <= 0
        || viewer.VerticalScrollMode() == ScrollMode::Disabled;
    return horizontal || verticalUnavailable && viewer.ScrollableWidth() > 0;
}

/// Applies a wheel delta to the requested axis of a Start-menu scroll viewer.
HRESULT ScrollStartMenuViewer(const ScrollViewer& viewer, int delta, bool horizontal, UINT units,
        bool& handled) {
    handled = false;
    if (!viewer || !delta) {
        return S_FALSE;
    }
    try {
        size_t index = 0;
        while (index < startScrollers.size() && startScrollers[index].viewer.get() != viewer) {
            ++index;
        }
        if (index == startScrollers.size()) {
            return S_FALSE;
        }
        bool effectiveHorizontal = StartWheelUsesHorizontal(viewer, horizontal);
        bool verticalFallback = !horizontal && effectiveHorizontal;
        horizontal = effectiveHorizontal;
        double maximum = horizontal ? viewer.ScrollableWidth() : viewer.ScrollableHeight();
        ScrollMode mode = horizontal ? viewer.HorizontalScrollMode() : viewer.VerticalScrollMode();
        if (maximum <= 0 || mode == ScrollMode::Disabled) {
            return S_FALSE;
        }
        double current = horizontal ? viewer.HorizontalOffset() : viewer.VerticalOffset();
        double viewport = horizontal ? viewer.ViewportWidth() : viewer.ViewportHeight();
        double amount = units == WHEEL_PAGESCROLL ? viewport : units * NativeScrollLine;
        double movement = delta / static_cast<double>(WHEEL_DELTA) * amount;
        double signedMovement = horizontal && !verticalFallback ? movement : -movement;
        double requested = std::clamp(current + signedMovement, 0.0, maximum);
        bool accepted = true;
        if (requested != current) {
            winrt::Windows::Foundation::IReference<double> horizontalOffset{ nullptr };
            winrt::Windows::Foundation::IReference<double> verticalOffset{ nullptr };
            winrt::Windows::Foundation::IReference<double> target(requested);
            if (horizontal) {
                horizontalOffset = target;
            } else {
                verticalOffset = target;
            }
            accepted = viewer.ChangeView(horizontalOffset, verticalOffset, nullptr, true);
            viewer.UpdateLayout();
        }
        handled = accepted;
        if (accepted) {
            return S_OK;
        }
        return HRESULT_FROM_WIN32(ERROR_REQUEST_ABORTED);
    } catch (const winrt::hresult_error& error) {
        return error.code();
    }
}

/// Routes native pointer-wheel input to the tracked Start-menu scroller.
static void StartPointerWheelChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    try {
        if (arguments.Handled()
                || (arguments.KeyModifiers() & VirtualKeyModifiers::Control) != VirtualKeyModifiers::None) {
            return;
        }
        ScrollViewer viewer = sender.as<ScrollViewer>();
        winrt::Windows::UI::Input::PointerPoint point = arguments.GetCurrentPoint(viewer);
        winrt::Windows::UI::Input::PointerPointProperties properties = point.Properties();
        bool horizontal = properties.IsHorizontalMouseWheel();
        UINT units = 0;
        bool effectiveHorizontal = StartWheelUsesHorizontal(viewer, horizontal);
        UINT setting = effectiveHorizontal ? SPI_GETWHEELSCROLLCHARS : SPI_GETWHEELSCROLLLINES;
        winrt::check_bool(SystemParametersInfoW(setting, 0, &units, 0));
        bool handled = false;
        HRESULT result = ScrollStartMenuViewer(viewer, properties.MouseWheelDelta(), horizontal,
            units, handled);
        winrt::check_hresult(result);
        arguments.Handled(handled);
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start native wheel handling failed: ");
        OutputDebugStringW(error.message().c_str());
    }
}

/// Tracks a Start-menu scroller and installs the required wheel-input handler.
static void RegisterStartScroller(const ScrollViewer& viewer, IScrollViewerPrivate* native) {
    size_t index = startScrollers.size();
    while (index > 0) {
        --index;
        if (!startScrollers[index].viewer.get()) {
            startScrollers.erase(startScrollers.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    for (const StartScrollState& state : startScrollers) {
        if (state.viewer.get() == viewer) {
            return;
        }
    }
    boolean ignored = false;
    winrt::check_hresult(native->get_ArePointerWheelEventsIgnored(&ignored));
    if (ignored) {
        return;
    }
    StartScrollState state;
    state.viewer = winrt::make_weak(viewer);
    startScrollers.push_back(state);
    index = startScrollers.size() - 1;
    try {
        PointerEventHandler handler(StartPointerWheelChanged);
        startScrollers[index].wheelToken = viewer.PointerWheelChanged(handler);
        winrt::check_hresult(native->put_ArePointerWheelEventsIgnored(true));
    } catch (...) {
        RemoveStartScroller(startScrollers[index]);
        startScrollers.erase(startScrollers.begin() + static_cast<ptrdiff_t>(index));
        throw;
    }
}

/// Applies the requested smooth-scrolling behavior to the tracked Start-menu content.
static unsigned ApplyScrolling(const DependencyObject& element, bool disableSmooth,
        unsigned& inertiaEnabled) {
    unsigned count = 0;
    ScrollViewer viewer = element.try_as<ScrollViewer>();
    if (viewer) {
        winrt::com_ptr<IScrollViewerPrivate> native = viewer.as<IScrollViewerPrivate>();
        winrt::check_hresult(native->DisableOverpan());
        if (disableSmooth) {
            RegisterStartScroller(viewer, native.get());
        }
        if (ScrollViewer::GetIsScrollInertiaEnabled(viewer)) {
            ++inertiaEnabled;
        }
        ++count;
    }
    int children = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < children; ++index) {
        DependencyObject child = VisualTreeHelper::GetChild(element, index);
        count += ApplyScrolling(child, disableSmooth, inertiaEnabled);
    }
    return count;
}

/// Updates scrolling behavior for the current Start-menu window.
HRESULT UpdateStartMenuScrolling(const DependencyObject& root, bool disableSmooth) {
    if (!root) {
        return S_FALSE;
    }
    try {
        if (!disableSmooth) {
            ReleaseStartScrolling();
        }
        unsigned inertiaEnabled = 0;
        unsigned count = ApplyScrolling(root, disableSmooth, inertiaEnabled);
        wchar_t message[176]{};
        swprintf_s(message, L"Pilox Start settings: overpanDisabled=%u, originalInertiaEnabled=%u, "
            L"disableSmooth=%d\n", count, inertiaEnabled, disableSmooth);
        OutputDebugStringW(message);
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start overpan setting failed: ");
        OutputDebugStringW(error.message().c_str());
        return error.code();
    } catch (const std::bad_alloc&) {
        OutputDebugStringW(L"Pilox Start smooth-scrolling registration ran out of memory.\n");
        return E_OUTOFMEMORY;
    }
}

/// Releases scrolling state associated with a closed Start-menu window.
static void StartWindowClosed(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Core::CoreWindowEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    ReleaseStartScrolling();
}

/// Refreshes scrolling integration when the Start-menu window is activated.
static void StartWindowActivated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Core::WindowActivatedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    Window window = observedWindow.get();
    if (window) {
        HRESULT result = PrepareStartMenuScrolling(window);
        if (FAILED(result)) {
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox Start activation scrolling update failed: 0x%08lX\n", result);
            OutputDebugStringW(message);
        }
    }
}

/// Registers Start-menu window events and initializes the requested scrolling behavior.
HRESULT PrepareStartMenuScrolling(const Window& window) {
    try {
        Window previous = observedWindow.get();
        if (previous != window) {
            ReleaseStartScrolling();
            if (previous) {
                previous.Activated(activationToken);
                previous.Closed(closeToken);
            }
            WindowActivatedEventHandler handler(StartWindowActivated);
            WindowClosedEventHandler closed(StartWindowClosed);
            activationToken = window.Activated(handler);
            closeToken = window.Closed(closed);
            observedWindow = winrt::make_weak(window);
        }
        DWORD flags = 0;
        HRESULT result = ReadStartAppearanceFlags(flags);
        if (FAILED(result)) {
            return result;
        }
        return UpdateStartMenuScrolling(window.Content(), (flags & SmoothStartFlag) == 0);
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(L"Pilox Start scrolling event registration failed: ");
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
}
