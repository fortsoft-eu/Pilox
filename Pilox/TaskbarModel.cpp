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
#include <string>
#include <wincodec.h>
#include <winrt/Windows.Storage.Streams.h>
#include <robuffer.h>
#include <wrl/client.h>
#include <cstring>

/// WinRT bitmap type used for native shell icon pixels.
using winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap;

/// Mapping from shell icon identifiers to library resources.
struct ShellIconMapping {
    UINT identifier;
    UINT group;
};

/// Native shell icon resource mappings.
static constexpr ShellIconMapping iconMappings[]{
    ShellIconMapping{ 3020, 3 },
    ShellIconMapping{ 3021, 4 },
    ShellIconMapping{ 3022, 5 },
    ShellIconMapping{ 3023, 6 },
    ShellIconMapping{ 3024, 7 },
    ShellIconMapping{ 3025, 8 },
    ShellIconMapping{ 3027, 9 },
    ShellIconMapping{ 3028, 10 },
    ShellIconMapping{ 3029, 11 },
    ShellIconMapping{ 3030, 12 },
    ShellIconMapping{ 3031, 13 },
    ShellIconMapping{ 3032, 14 },
    ShellIconMapping{ 3048, 15 },
    ShellIconMapping{ 3051, 16 },
    ShellIconMapping{ 3066, 17 },
    ShellIconMapping{ 3067, 18 },
    ShellIconMapping{ 3091, 19 },
    ShellIconMapping{ 3092, 20 },
    ShellIconMapping{ 3093, 21 },
    ShellIconMapping{ 3094, 22 },
    ShellIconMapping{ 3095, 23 },
    ShellIconMapping{ 3096, 24 },
    ShellIconMapping{ 3200, 25 },
    ShellIconMapping{ 3201, 26 },
    ShellIconMapping{ 3202, 27 },
    ShellIconMapping{ 3203, 28 },
    ShellIconMapping{ 3204, 29 },
    ShellIconMapping{ 3205, 30 },
    ShellIconMapping{ 3210, 31 },
    ShellIconMapping{ 3211, 32 },
    ShellIconMapping{ 3212, 33 },
    ShellIconMapping{ 3213, 34 },
    ShellIconMapping{ 3214, 35 },
    ShellIconMapping{ 3215, 36 },
    ShellIconMapping{ 3220, 19 },
    ShellIconMapping{ 3221, 37 },
    ShellIconMapping{ 3222, 38 },
    ShellIconMapping{ 3223, 39 },
    ShellIconMapping{ 3224, 40 },
    ShellIconMapping{ 3225, 41 },
    ShellIconMapping{ 3230, 42 },
    ShellIconMapping{ 3231, 43 },
    ShellIconMapping{ 3300, 44 },
    ShellIconMapping{ 20101, 45 },
    ShellIconMapping{ 20102, 46 },
    ShellIconMapping{ 20103, 47 },
    ShellIconMapping{ 20104, 48 }
};

/// Loads the requested native shell image at the selected pixel size.
HRESULT LoadShellImage(UINT identifier, UINT pixels, HICON& icon) {
    icon = nullptr;
    UINT group = identifier <= 2 ? identifier : 0;
    for (const ShellIconMapping& mapping : iconMappings) {
        if (mapping.identifier == identifier) {
            group = mapping.group;
            break;
        }
    }
    if (!group || !pixels) {
        return E_INVALIDARG;
    }
    HMODULE module = nullptr;
    DWORD flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
    if (!GetModuleHandleExW(flags, reinterpret_cast<LPCWSTR>(&LoadShellImage), &module)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::wstring path(32768, L'\0');
    DWORD length = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
    if (!length || length >= path.size()) {
        return HRESULT_FROM_WIN32(length ? ERROR_INSUFFICIENT_BUFFER : GetLastError());
    }
    path.resize(length);
    size_t separator = path.find_last_of(L'\\');
    if (separator == std::wstring::npos) {
        return HRESULT_FROM_WIN32(ERROR_BAD_PATHNAME);
    }
    path.resize(separator + 1);
    path += L"Resources.dll";
    HMODULE images = LoadLibraryExW(path.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!images) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    icon = static_cast<HICON>(LoadImageW(images, MAKEINTRESOURCEW(group), IMAGE_ICON, pixels, pixels, 0));
    HRESULT result = icon ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    if (!FreeLibrary(images)) {
        result = HRESULT_FROM_WIN32(GetLastError());
        if (icon) {
            DestroyIcon(icon);
            icon = nullptr;
        }
    }
    return result;
}

/// Checks whether an icon group contains an image at the requested exact dimensions.
static bool HasExactIconSize(HMODULE module, LPCWSTR name, UINT pixels) {
    HRSRC resource = FindResourceW(module, name, RT_GROUP_ICON);
    DWORD bytes = resource ? SizeofResource(module, resource) : 0;
    HGLOBAL loaded = resource ? LoadResource(module, resource) : nullptr;
    const BYTE* data = loaded ? static_cast<const BYTE*>(LockResource(loaded)) : nullptr;
    if (!data || bytes < 6) {
        return false;
    }
    WORD count = 0;
    std::memcpy(&count, data + 4, sizeof(count));
    if (count > (bytes - 6) / 14) {
        return false;
    }
    for (WORD index = 0; index < count; ++index) {
        const BYTE* entry = data + 6 + index * 14;
        UINT width = entry[0] ? entry[0] : 256;
        UINT height = entry[1] ? entry[1] : 256;
        if (width == pixels && height == pixels) {
            return true;
        }
    }
    return false;
}

/// Loads an exact-size icon from the resource module identified by the shell.
static HICON LoadExactIconResource(const ICONINFOEXW& information, UINT pixels) {
    if (!information.szModName[0]) {
        return nullptr;
    }
    HMODULE module = LoadLibraryExW(information.szModName, nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!module) {
        return nullptr;
    }
    LPCWSTR name = information.szResName[0] ? information.szResName : MAKEINTRESOURCEW(information.wResID);
    HICON icon = nullptr;
    if (HasExactIconSize(module, name, pixels)) {
        icon = static_cast<HICON>(LoadImageW(module, name, IMAGE_ICON, pixels, pixels, 0));
    }
    FreeLibrary(module);
    return icon;
}

/// Copies an icon at the requested dimensions while preserving exact resource-size selection.
static HICON CopyExactIcon(HICON supplied, UINT pixels) {
    if (!supplied) {
        return nullptr;
    }
    ICONINFOEXW information{};
    information.cbSize = sizeof(information);
    if (!GetIconInfoExW(supplied, &information)) {
        return nullptr;
    }
    BITMAP dimensions{};
    HBITMAP source = information.hbmColor ? information.hbmColor : information.hbmMask;
    int read = source ? GetObjectW(source, sizeof(dimensions), &dimensions) : 0;
    LONG height = information.hbmColor ? dimensions.bmHeight : dimensions.bmHeight / 2;
    HICON icon = nullptr;
    if (read && dimensions.bmWidth == static_cast<LONG>(pixels) && height == static_cast<LONG>(pixels)) {
        icon = CopyIcon(supplied);
    } else {
        icon = LoadExactIconResource(information, pixels);
    }
    if (information.hbmColor) {
        DeleteObject(information.hbmColor);
    }
    if (information.hbmMask) {
        DeleteObject(information.hbmMask);
    }
    return icon;
}

/// Obtains a small native window icon from window, class or shell information.
static HICON ReadSmallWindowIcon(HWND window, UINT pixels) {
    const WPARAM requests[]{ ICON_SMALL2, ICON_SMALL, ICON_BIG };
    for (WPARAM request : requests) {
        DWORD_PTR reply = 0;
        if (SendMessageTimeoutW(window, WM_GETICON, request, GetDpiForWindow(window),
                SMTO_ABORTIFHUNG | SMTO_ERRORONEXIT, 50, &reply)) {
            HICON icon = CopyExactIcon(reinterpret_cast<HICON>(reply), pixels);
            if (icon) {
                return icon;
            }
        }
    }
    const int indexes[]{ GCLP_HICONSM, GCLP_HICON };
    for (int index : indexes) {
        HICON supplied = reinterpret_cast<HICON>(GetClassLongPtrW(window, index));
        HICON icon = CopyExactIcon(supplied, pixels);
        if (icon) {
            return icon;
        }
    }
    return nullptr;
}

/// Converts an icon into an owned pixel buffer using Windows Imaging Component.
static HRESULT ReadSmallIconPixels(HICON icon, UINT pixels, std::vector<BYTE>& data) {
    Microsoft::WRL::ComPtr<IWICImagingFactory> factory;
    HRESULT result = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&factory));
    Microsoft::WRL::ComPtr<IWICBitmap> source;
    if (SUCCEEDED(result)) {
        result = factory->CreateBitmapFromHICON(icon, &source);
    }
    UINT width = 0;
    UINT height = 0;
    if (SUCCEEDED(result)) {
        result = source->GetSize(&width, &height);
    }
    if (SUCCEEDED(result) && (width != pixels || height != pixels)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    Microsoft::WRL::ComPtr<IWICFormatConverter> converter;
    if (SUCCEEDED(result)) {
        result = factory->CreateFormatConverter(&converter);
    }
    if (SUCCEEDED(result)) {
        result = converter->Initialize(source.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
            nullptr, 0, WICBitmapPaletteTypeCustom);
    }
    if (FAILED(result)) {
        return result;
    }
    data.resize(static_cast<size_t>(pixels) * pixels * 4);
    return converter->CopyPixels(nullptr, pixels * 4, static_cast<UINT>(data.size()), data.data());
}

/// Reads exact-size pixels from a native window icon or a supplied icon handle.
HRESULT ReadTaskbarSmallIconPixels(HWND window, UINT pixels, std::vector<BYTE>& data) {
    data.clear();
    if (!pixels || pixels > 256) {
        return E_INVALIDARG;
    }
    HICON icon = ReadSmallWindowIcon(window, pixels);
    if (!icon) {
        return S_FALSE;
    }
    HRESULT result = S_OK;
    try {
        result = ReadSmallIconPixels(icon, pixels, data);
    } catch (...) {
        result = winrt::to_hresult();
    }
    DestroyIcon(icon);
    return result;
}

/// Creates a WinRT bitmap from exact-size icon pixels or a native window icon.
HRESULT CreateTaskbarSmallIconBitmap(UINT pixels, const std::vector<BYTE>& data, WriteableBitmap& bitmap) {
    bitmap = nullptr;
    if (!pixels || pixels > 256 || data.size() != static_cast<size_t>(pixels) * pixels * 4) {
        return E_INVALIDARG;
    }
    WriteableBitmap converted(pixels, pixels);
    winrt::Windows::Storage::Streams::IBuffer buffer = converted.PixelBuffer();
    winrt::com_ptr<Windows::Storage::Streams::IBufferByteAccess> access =
        buffer.as<Windows::Storage::Streams::IBufferByteAccess>();
    BYTE* target = nullptr;
    HRESULT result = access->Buffer(&target);
    if (SUCCEEDED(result)) {
        std::memcpy(target, data.data(), data.size());
        converted.Invalidate();
        bitmap = converted;
    }
    return result;
}

/// Creates a WinRT bitmap from exact-size icon pixels or a native window icon.
HRESULT CreateTaskbarSmallIconBitmap(HWND window, UINT pixels, WriteableBitmap& bitmap) {
    bitmap = nullptr;
    std::vector<BYTE> data;
    HRESULT result = ReadTaskbarSmallIconPixels(window, pixels, data);
    if (result == S_OK) {
        return CreateTaskbarSmallIconBitmap(pixels, data, bitmap);
    }
    return result;
}

/// Reads exact-size pixels from a native window icon or a supplied icon handle.
HRESULT ReadTaskbarSmallIconPixels(HICON supplied, UINT pixels, std::vector<BYTE>& data) {
    data.clear();
    HICON icon = CopyExactIcon(supplied, pixels);
    if (!icon) {
        return S_FALSE;
    }
    HRESULT result = S_OK;
    try {
        result = ReadSmallIconPixels(icon, pixels, data);
    } catch (...) {
        result = winrt::to_hresult();
    }
    DestroyIcon(icon);
    return result;
}

/// Maps a supported network glyph to its corresponding native shell icon resource.
UINT TaskbarNetworkResource(wchar_t base, wchar_t underlay, wchar_t overlay) {
    if (base == 0xE839 || base == 0xF8CC) {
        return 3048;
    }
    if (base == 0xE709 || base == 0xEC40 || !base && underlay == 0xE709) {
        return 3300;
    }
    if (base == 0xE774 || base == 0xF8C0) {
        return 3231;
    }
    if (base >= 0xEC3C && base <= 0xEC3F) {
        return 3022 + base - 0xEC3C;
    }
    if (base >= 0xF8C2 && base <= 0xF8C4) {
        return 3023 + base - 0xF8C2;
    }
    if (base >= 0xE872 && base <= 0xE874) {
        return 3022 + base - 0xE872;
    }
    if (base == 0xE701) {
        return 3025;
    }
    if (!base && underlay == 0xEC3F) {
        return 3021;
    }
    UINT level = 0;
    bool cellular = false;
    bool roaming = overlay == 0xEC1E || overlay == 0xE878 || overlay == 0xE879;
    if (base >= 0xE86C && base <= 0xE870) {
        level = 1 + base - 0xE86C;
        cellular = true;
    } else if (base >= 0xEC37 && base <= 0xEC3B) {
        level = 1 + base - 0xEC37;
        cellular = true;
    } else if (base >= 0xF8C5 && base <= 0xF8C8) {
        level = 2 + base - 0xF8C5;
        cellular = true;
    } else if (base >= 0xF8C9 && base <= 0xF8CB) {
        level = 3 + base - 0xF8C9;
        cellular = true;
        roaming = true;
    } else if (!base && underlay == 0xE870) {
        cellular = true;
    }
    if (cellular) {
        if (roaming) {
            return 3200 + level;
        }
        if (overlay == 0xE704 || overlay == 0xE83A) {
            return 3210 + level;
        }
        return 3091 + level;
    }
    return 0;
}

/// Loads a native network icon resource and returns its pixels at the requested size.
HRESULT ReadTaskbarNetworkIconPixels(UINT identifier, UINT pixels, bool light, std::vector<BYTE>& data) {
    HICON icon = nullptr;
    HRESULT result = LoadShellImage(identifier, pixels, icon);
    if (FAILED(result)) {
        return result;
    }
    result = ReadTaskbarSmallIconPixels(icon, pixels, data);
    DestroyIcon(icon);
    if (SUCCEEDED(result) && light) {
        for (size_t position = 0; position < data.size(); position += 4) {
            if (data[position] == data[position + 1] && data[position] == data[position + 2]) {
                BYTE value = static_cast<BYTE>(data[position + 3] - data[position]);
                data[position] = value;
                data[position + 1] = value;
                data[position + 2] = value;
            }
        }
    }
    return result;
}

/// Reads the native tray icon's data model through its view-model configuration.
winrt::Windows::Foundation::IInspectable ReadNativeTrayIconData(
        const winrt::Windows::UI::Xaml::FrameworkElement& element) {
    winrt::Windows::Foundation::IInspectable context = element.DataContext();
    winrt::com_ptr<INativeTrayIconViewModel> model = context.try_as<INativeTrayIconViewModel>();
    if (!model) {
        return nullptr;
    }
    winrt::Windows::Foundation::IInspectable configuration{ nullptr };
    winrt::check_hresult(
        model->get_Configuration(reinterpret_cast<IInspectable**>(winrt::put_abi(configuration))));
    winrt::com_ptr<INativeTrayIconConfiguration> settings =
        configuration.try_as<INativeTrayIconConfiguration>();
    if (!settings) {
        return nullptr;
    }
    winrt::Windows::Foundation::IInspectable data{ nullptr };
    winrt::check_hresult(settings->get_DataModel(reinterpret_cast<IInspectable**>(winrt::put_abi(data))));
    return data;
}

/// Classifies a native tray icon by the supported interfaces exposed by its data model.
NativeTrayIconRole ReadNativeTrayIconRole(const winrt::Windows::UI::Xaml::FrameworkElement& element) {
    winrt::Windows::Foundation::IInspectable data = ReadNativeTrayIconData(element);
    if (data.try_as<INativeTrayPowerDataModel>()) {
        return NativeTrayIconRole::Power;
    }
    if (data.try_as<INativeTrayNetworkDataModel>()) {
        return NativeTrayIconRole::Network;
    }
    if (data.try_as<INativeTrayVolumeDataModel>()) {
        return NativeTrayIconRole::Volume;
    }
    return NativeTrayIconRole::Other;
}
