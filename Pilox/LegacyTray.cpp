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

#include "TaskbarModel.h"
#include "LegacyTray.h"
#include <wrl/client.h>
#include <shellapi.h>
#include <cmath>
#include <limits>
#include <cwchar>
#include <atomic>
#include <cstring>
#include <cstdio>
#include <mutex>

/// Function pointer types for the volume policy registry hook.
using VolumeRegistryFunction = LSTATUS(WINAPI*)(HKEY root, LPCWSTR subKey, LPCWSTR valueName, DWORD flags,
    DWORD* type, void* data, DWORD* size);

/// Native volume-provider data and tray rectangle request.
struct LegacyVolumeProvider {
    HWND window = nullptr;
    ULONG_PTR first = 0;
    ULONG_PTR last = 0;
};

struct LegacyTrayRectangleQuery {
    DWORD signature;
    DWORD operation;
    DWORD size;
    DWORD reserved;
    DWORD window;
    DWORD icon;
    GUID identifier;
};

static_assert(sizeof(LegacyTrayRectangleQuery) == 40);

/// Native clock, input-switcher and volume identifiers.
constexpr CLSID LegacyClockClass{
    0xA323554A,
    0x0FE1,
    0x4E49,
    { 0xAE, 0xE1, 0x67, 0x22, 0x46, 0x5D, 0x79, 0x9F }
};

constexpr CLSID LegacyInputSwitchClass{
    0xB9BC2A50,
    0x43C3,
    0x41AA,
    { 0xA0, 0x86, 0x5D, 0xB1, 0x4E, 0x18, 0x4B, 0xAE }
};

constexpr GUID LegacyVolumeIdentifier{
    0x7820AE73,
    0x23E3,
    0x4229,
    { 0x82, 0xC1, 0xE4, 0x1C, 0xB6, 0x7D, 0x5B, 0x9C }
};

/// Window that owns the volume icon and its native rectangle.
static HWND volumeIconOwner = nullptr;
static RECT volumeIconBounds{};

/// Original registry entry point and current volume policy.
static VolumeRegistryFunction volumeRegistryOriginal = RegGetValueW;
static std::atomic<bool> classicVolumePolicy{ true };

/// Per-thread input-switcher control and clock pointer ownership.
static thread_local Microsoft::WRL::ComPtr<ILegacyInputSwitchControl> languageControl;
static thread_local unsigned clockPointerOwners = 0;

/// Serializes access to the volume icon rectangle.
static std::mutex volumeRectangleGate;

/// Records ownership of the native clock pointer used by legacy tray activation.
void RegisterLegacyClockPointer(bool enabled) {
    if (enabled) {
        ++clockPointerOwners;
    } else {
        --clockPointerOwners;
    }
}

/// Clears recorded owners of the legacy clock pointer.
void ResetLegacyClockPointerOwners() {
    clockPointerOwners = 0;
}

/// Consumes a pending native clock pointer for the requested tray action.
HRESULT ConsumeLegacyClockPointer(IInspectable* arguments) {
    if (!clockPointerOwners) {
        return S_FALSE;
    }
    if (!arguments) {
        return E_INVALIDARG;
    }
    Microsoft::WRL::ComPtr<ITrayIconClickArguments> click;
    HRESULT result = arguments->QueryInterface(IID_PPV_ARGS(&click));
    if (FAILED(result)) {
        return result;
    }
    boolean secondary = false;
    INT32 device = 0;
    result = click->get_IsSecondaryAction(&secondary);
    if (SUCCEEDED(result)) {
        result = click->get_InputDeviceKind(&device);
    }
    if (FAILED(result)) {
        return result;
    }
    if (secondary) {
        return S_FALSE;
    }
    if (device != 1 && device != 2 && device != 4) {
        return S_FALSE;
    }
    return click->put_Handled(true);
}

/// Opens the legacy clock popup at its tray anchor.
HRESULT ShowLegacyTrayClock(HWND owner, const RECT& anchor) {
    if (!owner || anchor.right <= anchor.left || anchor.bottom <= anchor.top) {
        return E_INVALIDARG;
    }
    HWND existing = FindWindowW(L"ClockFlyoutWindow", nullptr);
    if (existing) {
        if (PostMessageW(existing, WM_CLOSE, 0, 0)) {
            return S_OK;
        }
        return HRESULT_FROM_WIN32(GetLastError());
    }
    Microsoft::WRL::ComPtr<ILegacyWin32Clock> clock;
    HRESULT result = CoCreateInstance(LegacyClockClass, nullptr, CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER,
        IID_PPV_ARGS(&clock));
    if (SUCCEEDED(result)) {
        RECT position = anchor;
        result = clock->Show(owner, &position);
    }
    return result;
}

/// Opens the legacy battery popup at its tray anchor.
HRESULT ShowLegacyTrayBattery(HWND owner, const RECT& anchor) {
    UNREFERENCED_PARAMETER(owner);
    HWND provider = FindWindowW(L"SystemTray_Main", nullptr);
    if (!provider) {
        return S_FALSE;
    }
    POINT position{
        anchor.left + (anchor.right - anchor.left) / 2,
        anchor.top + (anchor.bottom - anchor.top) / 2
    };
    DWORD_PTR reply = 0;
    if (!SendMessageTimeoutW(provider, 0x4C9, MAKELPARAM(position.x, position.y),
            MAKELPARAM(NIN_KEYSELECT, 0x4C9), SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 1000, &reply)) {
        DWORD error = GetLastError();
        if (error) {
            return HRESULT_FROM_WIN32(error);
        }
        return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    return S_OK;
}

/// Opens the native network-connections interface.
HRESULT ShowLegacyNetworkConnections(HWND owner, const RECT& anchor) {
    UNREFERENCED_PARAMETER(anchor);
    SHELLEXECUTEINFOW launch{};
    launch.cbSize = sizeof(launch);
    launch.fMask = SEE_MASK_FLAG_NO_UI;
    launch.hwnd = owner;
    launch.lpVerb = L"open";
    launch.lpFile = L"shell:::{7007ACC7-3202-11D1-AAD2-00805FC1270E}";
    launch.nShow = SW_SHOWNORMAL;
    if (!ShellExecuteExW(&launch)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    return S_OK;
}

/// Calculates the anchor rectangle for the legacy input-language switcher.
RECT CalculateLegacyInputAnchor(const RECT& icon, const RECT& taskbar, const RECT& monitor, UINT dpi,
        UINT profiles) {
    RECT position = icon;
    LONG width = MulDiv(300, static_cast<int>(dpi), 96);
    if (taskbar.right - taskbar.left >= taskbar.bottom - taskbar.top) {
        if (taskbar.top < monitor.top + (monitor.bottom - monitor.top) / 2) {
            LONG height = MulDiv(static_cast<int>(profiles) * 60 + 10, static_cast<int>(dpi), 96);
            position.top = taskbar.bottom + height;
        }
    } else if (taskbar.left < monitor.left + (monitor.right - monitor.left) / 2) {
        position.right = taskbar.right + width;
        position.top = icon.bottom;
    } else {
        position.right -= taskbar.right - taskbar.left;
        position.top = icon.bottom;
    }
    position.right -= width - (position.right - position.left);
    return position;
}

/// Finds the tray-relative anchor rectangle used by a native popup.
HRESULT CalculateTrayPopupAnchor(const ABI::Windows::Foundation::Rect& rectangle, const POINT& origin,
        UINT dpi, RECT& anchor) {
    if (!dpi) {
        return E_INVALIDARG;
    }
    double scale = dpi / 96.0;
    double left = std::floor(rectangle.X * scale + origin.x);
    double top = std::floor(rectangle.Y * scale + origin.y);
    double right = std::ceil((static_cast<double>(rectangle.X) + rectangle.Width) * scale + origin.x);
    double bottom = std::ceil((static_cast<double>(rectangle.Y) + rectangle.Height) * scale + origin.y);
    constexpr double minimum = std::numeric_limits<LONG>::min();
    constexpr double maximum = std::numeric_limits<LONG>::max();
    if (!std::isfinite(left)
            || !std::isfinite(top)
            || !std::isfinite(right)
            || !std::isfinite(bottom)
            || left < minimum
            || top < minimum
            || right > maximum
            || bottom > maximum
            || rectangle.Width <= 0
            || rectangle.Height <= 0
            || right <= left
            || bottom <= top) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    anchor = RECT{ static_cast<LONG>(left), static_cast<LONG>(top), static_cast<LONG>(right),
        static_cast<LONG>(bottom) };
    return S_OK;
}

/// Routes a supported tray click to the corresponding legacy popup.
HRESULT RouteTrayPopupClick(HWND owner, IInspectable* arguments, TrayPopupPresenter presenter) {
    if (!owner || !arguments || !presenter) {
        return E_INVALIDARG;
    }
    Microsoft::WRL::ComPtr<ITrayIconClickArguments> click;
    HRESULT result = arguments->QueryInterface(IID_PPV_ARGS(&click));
    if (FAILED(result)) {
        return result;
    }
    boolean secondary = false;
    result = click->get_IsSecondaryAction(&secondary);
    if (FAILED(result)) {
        return result;
    }
    if (secondary) {
        return S_FALSE;
    }
    ABI::Windows::Foundation::Rect rectangle{};
    result = click->get_IconRectLocation(&rectangle);
    if (FAILED(result)) {
        return result;
    }
    POINT origin{};
    if (!ClientToScreen(owner, &origin)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    RECT anchor{};
    result = CalculateTrayPopupAnchor(rectangle, origin, GetDpiForWindow(owner), anchor);
    if (FAILED(result)) {
        return result;
    }
    result = presenter(owner, anchor);
    if (result == S_OK) {
        result = click->put_Handled(true);
    }
    return result;
}

/// Initializes the interfaces needed to open the legacy input-language switcher.
HRESULT PrepareLegacyInputSwitcher() {
    if (languageControl) {
        return S_OK;
    }
    Microsoft::WRL::ComPtr<ILegacyInputSwitchControl> control;
    HRESULT result = CoCreateInstance(LegacyInputSwitchClass, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&control));
    if (SUCCEEDED(result)) {
        result = control->Init(4);
    }
    if (SUCCEEDED(result)) {
        languageControl = control;
    }
    return result;
}

/// Opens the prepared input-language switcher at the supplied anchor.
HRESULT ShowLegacyInputSwitcher(HWND owner, const RECT& anchor) {
    if (!owner || anchor.right <= anchor.left || anchor.bottom <= anchor.top) {
        return E_INVALIDARG;
    }
    HRESULT result = PrepareLegacyInputSwitcher();
    if (FAILED(result)) {
        return result;
    }
    Microsoft::WRL::ComPtr<ILegacyInputSwitchControl> control = languageControl;
    UINT profiles = 0;
    BOOL imePresent = FALSE;
    result = control->GetProfileCount(&profiles, &imePresent);
    if (FAILED(result)) {
        return result;
    }
    if (profiles < 2) {
        return S_FALSE;
    }
    RECT taskbar{};
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    if (!GetWindowRect(owner, &taskbar)
            || !GetMonitorInfoW(MonitorFromWindow(owner, MONITOR_DEFAULTTONEAREST), &monitor)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    RECT position = CalculateLegacyInputAnchor(anchor, taskbar, monitor.rcMonitor,
        GetDpiForWindow(owner), profiles);
    return control->ShowInputSwitch(&position);
}

/// Closes the input-language switcher and releases its interfaces.
void CloseLegacyInputSwitcher() {
    languageControl.Reset();
}

/// Stores the tray anchor used by the legacy volume popup.
static void StoreLegacyVolumeAnchor(HWND owner, const RECT& anchor) {
    std::lock_guard<std::mutex> guard(volumeRectangleGate);
    volumeIconOwner = owner;
    volumeIconBounds = anchor;
}

/// Handles volume-popup requests using the stored tray anchor.
bool HandleLegacyTrayVolumeQuery(HWND owner, const COPYDATASTRUCT* packet, LRESULT& result) {
    std::lock_guard<std::mutex> guard(volumeRectangleGate);
    if (!packet
            || packet->dwData != 3
            || packet->cbData != sizeof(LegacyTrayRectangleQuery)
            || !packet->lpData
            || owner != volumeIconOwner) {
        return false;
    }
    const LegacyTrayRectangleQuery& query = *static_cast<const LegacyTrayRectangleQuery*>(packet->lpData);
    if (query.signature != 0x34753423 || query.size != 32 || query.identifier != LegacyVolumeIdentifier) {
        return false;
    }
    if (query.operation == 1) {
        result = MAKELONG(volumeIconBounds.left, volumeIconBounds.top);
    } else if (query.operation == 2) {
        result = MAKELONG(volumeIconBounds.right - volumeIconBounds.left,
            volumeIconBounds.bottom - volumeIconBounds.top);
    } else {
        return false;
    }
    OutputDebugStringW(L"Pilox tray supplied the volume rectangle to its native popup.\n");
    return true;
}

/// Reads the volume policy used by the legacy-volume integration.
static LSTATUS WINAPI ReadVolumePolicy(HKEY key, LPCWSTR path, LPCWSTR name, DWORD flags, DWORD* type,
        void* data, DWORD* bytes) {
    if (key == HKEY_LOCAL_MACHINE
            && path
            && name
            && data
            && bytes
            && *bytes >= sizeof(DWORD)
            && _wcsicmp(path, L"Software\\Microsoft\\Windows NT\\CurrentVersion\\MTCUVC") == 0
            && _wcsicmp(name, L"EnableMTCUVC") == 0) {
        DWORD value = classicVolumePolicy.load() ? 0 : 1;
        std::memcpy(data, &value, sizeof(value));
        *bytes = sizeof(value);
        if (type) {
            *type = REG_DWORD;
        }
        return ERROR_SUCCESS;
    }
    return volumeRegistryOriginal(key, path, name, flags, type, data, bytes);
}

/// Finds the registry-query import used by the volume provider.
static void** FindVolumeRegistryImport(HMODULE module) {
    BYTE* base = reinterpret_cast<BYTE*>(module);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    IMAGE_NT_HEADERS* image = reinterpret_cast<IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    DWORD imports = image->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress;
    IMAGE_IMPORT_DESCRIPTOR* descriptor = reinterpret_cast<IMAGE_IMPORT_DESCRIPTOR*>(base + imports);
    for (; imports && descriptor->Name; ++descriptor) {
        if (!descriptor->OriginalFirstThunk) {
            continue;
        }
        IMAGE_THUNK_DATA* names = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->OriginalFirstThunk);
        IMAGE_THUNK_DATA* slots = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->FirstThunk);
        for (size_t index = 0; names[index].u1.AddressOfData; ++index) {
            if (IMAGE_SNAP_BY_ORDINAL(names[index].u1.Ordinal)) {
                continue;
            }
            IMAGE_IMPORT_BY_NAME* imported = reinterpret_cast<IMAGE_IMPORT_BY_NAME*>(base
                + names[index].u1.AddressOfData);
            if (std::strcmp(imported->Name, "RegGetValueW") == 0) {
                return reinterpret_cast<void**>(&slots[index].u1.Function);
            }
        }
    }
    return nullptr;
}

/// Replaces a volume-provider import pointer while restoring its original page protection.
static HRESULT WriteVolumeRegistryImport(void** slot, void* value) {
    DWORD protection = 0;
    if (!VirtualProtect(slot, sizeof(value), PAGE_READWRITE, &protection)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    InterlockedExchangePointer(slot, value);
    DWORD ignored = 0;
    if (VirtualProtect(slot, sizeof(value), protection, &ignored)) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(GetLastError());
}

/// Removes the volume-policy import hook owned by this object.
LegacyTrayVolumePolicy::~LegacyTrayVolumePolicy() {
    HRESULT result = Stop();
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox volume policy restoration failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Installs the volume-policy import hook needed for the legacy volume control.
HRESULT LegacyTrayVolumePolicy::Start(bool classic) {
    if (slot) {
        return E_UNEXPECTED;
    }
    module = LoadLibraryExW(L"SndVolSSO.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    slot = FindVolumeRegistryImport(module);
    if (!slot) {
        FreeLibrary(module);
        module = nullptr;
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    original = *slot;
    volumeRegistryOriginal = reinterpret_cast<VolumeRegistryFunction>(original);
    classicVolumePolicy.store(classic);
    return WriteVolumeRegistryImport(slot, reinterpret_cast<void*>(ReadVolumePolicy));
}

/// Restores the original volume-provider registry-query target.
HRESULT LegacyTrayVolumePolicy::Stop() {
    StoreLegacyVolumeAnchor(nullptr, RECT{});
    if (slot) {
        HRESULT result = WriteVolumeRegistryImport(slot, original);
        if (FAILED(result)) {
            return result;
        }
        slot = nullptr;
        original = nullptr;
    }
    if (module) {
        FreeLibrary(module);
        module = nullptr;
    }
    return S_OK;
}

/// Locates the native provider used to display the volume popup.
static BOOL CALLBACK FindVolumeProvider(HWND window, LPARAM parameter) {
    LegacyVolumeProvider& provider = *reinterpret_cast<LegacyVolumeProvider*>(parameter);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process != GetCurrentProcessId()) {
        return TRUE;
    }
    wchar_t name[64]{};
    GetClassNameW(window, name, ARRAYSIZE(name));
    ULONG_PTR procedure = static_cast<ULONG_PTR>(GetClassLongPtrW(window, GCLP_WNDPROC));
    if (wcsncmp(name, L"ATL:", 4) != 0 || procedure < provider.first || procedure >= provider.last) {
        return TRUE;
    }
    provider.window = window;
    return FALSE;
}

/// Invokes the native volume provider at the supplied tray position.
HRESULT ShowLegacyTrayVolume(HWND owner, const RECT& anchor) {
    if (!owner || anchor.right <= anchor.left || anchor.bottom <= anchor.top) {
        return E_INVALIDARG;
    }
    HMODULE module = GetModuleHandleW(L"SndVolSSO.dll");
    if (!module) {
        return HRESULT_FROM_WIN32(ERROR_MOD_NOT_FOUND);
    }
    const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(module);
    const IMAGE_NT_HEADERS* image =
        reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const BYTE*>(module) + dos->e_lfanew);
    LegacyVolumeProvider provider;
    provider.first = reinterpret_cast<ULONG_PTR>(module);
    provider.last = provider.first + image->OptionalHeader.SizeOfImage;
    EnumWindows(FindVolumeProvider, reinterpret_cast<LPARAM>(&provider));
    if (!provider.window) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE);
    }
    StoreLegacyVolumeAnchor(owner, anchor);
    LONG x = anchor.left + (anchor.right - anchor.left) / 2;
    LONG y = anchor.top + (anchor.bottom - anchor.top) / 2;
    wchar_t trace[160]{};
    swprintf_s(trace, L"Pilox tray volume provider=%p anchor=%ld,%ld,%ld,%ld point=%ld,%ld\n",
        provider.window, anchor.left, anchor.top, anchor.right, anchor.bottom, x, y);
    OutputDebugStringW(trace);
    if (!PostMessageW(provider.window, 0x460, MAKELPARAM(x, y), NIN_KEYSELECT)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    return S_OK;
}
