/**
 * Modifications for Pilox.
 * Original source: Simple Window Switcher (see README.md).
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of version 2 of the GNU General Public License
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. See license.txt.
 **
 * Last modified for version 1.0.0.0
 */

#include "IconPainter.h"
#include "WindowSwitcher.h"

/// Drawing coordinates, background and native resources shared by icon rendering functions.
typedef struct sws_IconPainter_DrawContext {
    HDC dc;
    HICON icon;
    void* graphics;
    INT x;
    INT y;
    INT width;
    INT height;
    DWORD pixelBytes;
    RGBQUAD background;
    BOOL fillBackground;
} sws_IconPainter_DrawContext;

static const INT sws_IconPainter_ArgbPixelFormat = 10 | 32 << 8 | 0x00040000 | 0x00020000 | 0x00200000;

static void CALLBACK _sws_IconPainter_Callback(HWND hWnd, UINT uMsg, ULONG_PTR data, LRESULT result);

/// Fills the requested icon rectangle with its supplied background color.
static void _sws_IconPainter_FillBackground(const sws_IconPainter_DrawContext* context) {
    BITMAPINFO info = { 0 };
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = 1;
    info.bmiHeader.biHeight = 1;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    StretchDIBits(context->dc, context->x, context->y, context->width, context->height, 0, 0, 1, 1,
        &context->background, &info, DIB_RGB_COLORS, SRCCOPY);
}

/// Checks whether every captured pixel still has the background alpha value.
static BOOL _sws_IconPainter_HasBackgroundAlpha(const BYTE* bits, DWORD bytes, BYTE alpha) {
    for (DWORD offset = 3; offset < bytes; offset += 4) {
        if (bits[offset] != alpha) {
            return FALSE;
        }
    }
    return TRUE;
}

/// Redraws an icon through its native bitmap when the initial image has no useful alpha.
static void _sws_IconPainter_DrawIconBitmap(const sws_IconPainter_DrawContext* context) {
    if (context->fillBackground) {
        _sws_IconPainter_FillBackground(context);
    }
    void* bitmap = NULL;
    GdipCreateBitmapFromHICON(context->icon, &bitmap);
    if (!bitmap) {
        return;
    }
    GdipDrawImageRectI(context->graphics, bitmap, context->x, context->y, context->width, context->height);
    GdipDisposeImage(bitmap);
}

/// Captures the drawn pixels and repairs the icon while the capture resources remain selected.
static void _sws_IconPainter_CheckDrawnPixels(const sws_IconPainter_DrawContext* context, HDC memory,
        HBITMAP bitmap) {
    BOOL copied = BitBlt(memory, 0, 0, context->width, context->height, context->dc, context->x, context->y,
        SRCCOPY);
    if (!copied) {
        return;
    }
    BITMAPINFO info = { 0 };
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = context->width;
    info.bmiHeader.biHeight = -context->height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    info.bmiHeader.biSizeImage = context->pixelBytes;
    BYTE* bits = malloc(context->pixelBytes);
    if (!bits) {
        return;
    }
    INT rows = GetDIBits(memory, bitmap, 0, context->height, bits, &info, DIB_RGB_COLORS);
    BOOL repaint = rows == context->height
        && _sws_IconPainter_HasBackgroundAlpha(bits, context->pixelBytes, context->background.rgbReserved);
    if (repaint) {
        _sws_IconPainter_DrawIconBitmap(context);
    }
    free(bits);
}

/// Owns the temporary capture DC and bitmap for checking the drawn icon's alpha channel.
static void _sws_IconPainter_RepairAlpha(const sws_IconPainter_DrawContext* context) {
    HDC memory = CreateCompatibleDC(context->dc);
    if (!memory) {
        return;
    }
    HBITMAP bitmap = CreateCompatibleBitmap(context->dc, context->width, context->height);
    if (!bitmap) {
        DeleteDC(memory);
        return;
    }
    HGDIOBJ previous = SelectObject(memory, bitmap);
    if (previous) {
        _sws_IconPainter_CheckDrawnPixels(context, memory, bitmap);
        SelectObject(memory, previous);
    }
    DeleteObject(bitmap);
    DeleteDC(memory);
}

/// Locks the color bitmap, draws its scan buffer and releases the lock after alpha repair.
static void _sws_IconPainter_DrawColorBitmap(const sws_IconPainter_DrawContext* context, void* bitmap) {
    INT rectangle[4] = { 0, 0, 0, 0 };
    GdipGetImageWidth(bitmap, (UINT*)(rectangle + 2));
    GdipGetImageHeight(bitmap, (UINT*)(rectangle + 3));
    INT format = 0;
    GdipGetImagePixelFormat(bitmap, &format);
    INT locked[100] = { 0 };
    GdipBitmapLockBits(bitmap, rectangle, 0, format, locked);
    BYTE* pixels = *(BYTE**)(locked + 4);
    if (!pixels) {
        return;
    }
    void* image = NULL;
    GdipCreateBitmapFromScan0(locked[0], locked[1], locked[2], sws_IconPainter_ArgbPixelFormat, pixels,
        &image);
    if (image) {
        GdipDrawImageRectI(context->graphics, image, context->x, context->y, context->width, context->height);
        GdipDisposeImage(image);
        _sws_IconPainter_RepairAlpha(context);
    }
    GdipBitmapUnlockBits(bitmap, locked);
}

/// Owns the icon's source bitmaps and GDI+ image for the complete drawing operation.
static void _sws_IconPainter_DrawGdiPlusIcon(const sws_IconPainter_DrawContext* context) {
    ICONINFO info = { 0 };
    if (!GetIconInfo(context->icon, &info)) {
        return;
    }
    void* bitmap = NULL;
    GdipCreateBitmapFromHBITMAP(info.hbmColor, NULL, &bitmap);
    if (bitmap) {
        _sws_IconPainter_DrawColorBitmap(context, bitmap);
        GdipDisposeImage(bitmap);
    }
    DeleteObject(info.hbmColor);
    DeleteObject(info.hbmMask);
}

/// Draws a window icon using the selected GDI or GDI+ rendering path.
void sws_IconPainter_DrawIcon(HICON hIcon, HDC hDC, HBRUSH hBrush, void* pGdipGraphics, INT x, INT y, INT w,
        INT h, RGBQUAD bkcol, BOOL bShouldFillBackground) {
    if (hIcon == NULL || hDC == NULL || w <= 0 || h <= 0) {
        return;
    }
    if ((SIZE_T)w > MAXDWORD / sizeof(DWORD) / (SIZE_T)h) {
        return;
    }
    DWORD pixelBytes = (DWORD)((SIZE_T)w * h * sizeof(DWORD));
    sws_IconPainter_DrawContext context = {
        hDC,
        hIcon,
        pGdipGraphics,
        x,
        y,
        w,
        h,
        pixelBytes,
        bkcol,
        bShouldFillBackground
    };
    if (bShouldFillBackground) {
        _sws_IconPainter_FillBackground(&context);
    }
    if (pGdipGraphics) {
        _sws_IconPainter_DrawGdiPlusIcon(&context);
    } else if (bShouldFillBackground) {
        DrawIconEx(hDC, x, y, hIcon, w, h, 0, hBrush, DI_NORMAL);
    } else {
        DrawIcon(hDC, x, y, hIcon);
    }
}

/// Extracts an executable's shell icon and releases the process handle after reading its path.
static HICON _sws_IconPainter_LoadWindowIcon(DWORD processId) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (!process) {
        return NULL;
    }
    wchar_t path[MAX_PATH] = { 0 };
    GetModuleFileNameExW(process, NULL, path, MAX_PATH);
    CharLowerW(path);
    SHFILEINFOW info = { 0 };
    SHGetFileInfoW(path, FILE_ATTRIBUTE_NORMAL, &info, sizeof(info), SHGFI_ICON);
    CloseHandle(process);
    return info.hIcon;
}

/// Obtains the UWP application's image factory from its AppUserModelID property.
static IShellItemImageFactory* _sws_IconPainter_GetImageFactory(HWND window) {
    IPropertyStore* store = NULL;
    HRESULT result = SHGetPropertyStoreForWindow(window, &__uuidof_IPropertyStore, &store);
    if (FAILED(result)) {
        return NULL;
    }
    PROPERTYKEY key;
    key.fmtid = __uuidof_AppUserModelIdProperty;
    key.pid = 5;
    PROPVARIANT property = { 0 };
    store->lpVtbl->GetValue(store, &key, &property);
    store->lpVtbl->Release(store);
    IShellItemImageFactory* factory = NULL;
    if (property.bstrVal) {
        SHCreateItemInKnownFolder(&FOLDERID_AppsFolder, KF_FLAG_DONT_VERIFY, property.bstrVal,
            &__uuidof_IShellItemImageFactory, &factory);
    }
    PropVariantClear(&property);
    return factory;
}

// Easiest way to get an HICON from an HBITMAP
// I have turned the Internet upside down and was unable to find this
// Only a convoluted example using GDI+
// This is from the disassembly of StartIsBack/StartAllBack
/// Converts the shell bitmap into an owned icon and releases the temporary image list.
static BOOL _sws_IconPainter_IconFromBitmap(HBITMAP bitmap, SIZE size, HICON* icon) {
    HIMAGELIST images = ImageList_Create(size.cx, size.cy, ILC_COLOR32, 1, 0);
    if (!images) {
        return FALSE;
    }
    BOOL added = ImageList_Add(images, bitmap, NULL) != -1;
    if (added) {
        *icon = ImageList_GetIcon(images, 0, 0);
    }
    ImageList_Destroy(images);
    return added;
}

/// Retains the UWP icon placement adjustment used by the switcher layout.
static void _sws_IconPainter_UpdateUwpBounds(sws_WindowSwitcherLayoutWindow* window, double factor) {
    window->dwWindowFlags |= SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISUWP;
    INT size = window->rcIcon.right;
    size = (INT)(size * factor);
    size = window->rcIcon.right - size;
    window->rcIcon.left = size / 2;
    window->rcIcon.top = size / 2;
    window->rcIcon.right = window->rcIcon.right + size;
    window->rcIcon.bottom = window->rcIcon.bottom + size;
}

/// Extracts a UWP application icon and applies its existing layout adjustment after successful conversion.
static BOOL _sws_IconPainter_LoadUwpIcon(HWND owner, sws_WindowSwitcherLayoutWindow* window, HICON* icon) {
    IShellItemImageFactory* factory = _sws_IconPainter_GetImageFactory(owner);
    if (!factory) {
        return FALSE;
    }
    double factor = SWS_UWP_ICON_SCALE_FACTOR;
    INT iconSize = (INT)(window->szIcon / factor);
    SIZE size;
    size.cx = iconSize;
    size.cy = iconSize;
    HBITMAP bitmap = NULL;
    HRESULT result = factory->lpVtbl->GetImage(factory, size, SIIGBF_RESIZETOFIT | SIIGBF_ICONBACKGROUND,
        &bitmap);
    BOOL converted = FALSE;
    if (SUCCEEDED(result)) {
        converted = _sws_IconPainter_IconFromBitmap(bitmap, size, icon);
        DeleteObject(bitmap);
    }
    factory->lpVtbl->Release(factory);
    if (converted) {
        _sws_IconPainter_UpdateUwpBounds(window, factor);
    }
    return converted;
}

/// Extracts the desktop icon from the system image resource library.
static HICON _sws_IconPainter_LoadDesktopIcon(void) {
    wchar_t path[MAX_PATH] = { 0 };
    if (!GetSystemDirectoryW(path, MAX_PATH)) {
        return NULL;
    }
    wcscat_s(path, MAX_PATH, L"\\imageres.dll");
    return ExtractIconW(GetModuleHandleW(NULL), path, -110);
}

/// Requests the small window icon and transfers the callback parameters only when queuing succeeds.
static BOOL _sws_IconPainter_RequestSmallIcon(HWND owner, sws_IconPainter_CallbackParams* params,
        sws_WindowSwitcherLayoutWindow* window) {
    window->dwIconSource++;
    BOOL queued = SendMessageCallbackW(owner, WM_GETICON, ICON_SMALL2, 0, _sws_IconPainter_Callback,
        (ULONG_PTR)params);
    if (queued) {
        return TRUE;
    }
    window->hIcon = sws_LegacyDefAppIcon;
    return FALSE;
}

/// Selects the desktop, executable or UWP icon source after the window-icon requests finish.
static BOOL _sws_IconPainter_RequestApplicationIcon(HWND owner, UINT message, DWORD processId,
        sws_IconPainter_CallbackParams* params, sws_WindowSwitcherLayoutWindow* window) {
    window->dwIconSource++;
    HICON icon = NULL;
    BOOL found = FALSE;
    if (params->bIsDesktop) {
        icon = _sws_IconPainter_LoadDesktopIcon();
        found = icon != NULL;
    } else if (sws_WindowHelpers_IsWindowUWP(owner)) {
        found = _sws_IconPainter_LoadUwpIcon(owner, window, &icon);
    } else {
        icon = _sws_IconPainter_LoadWindowIcon(processId);
        found = icon != NULL;
    }
    if (found) {
        _sws_IconPainter_Callback(owner, message, (ULONG_PTR)params, (LRESULT)icon);
        return TRUE;
    }
    window->hIcon = sws_LegacyDefAppIcon;
    return FALSE;
}

/// Replaces a completed icon while preserving the original ownership rules for in-process windows.
static void _sws_IconPainter_StoreIcon(sws_WindowSwitcherLayoutWindow* window, DWORD processId, HICON icon) {
    if (window->hIcon
            && sws_DefAppIcon
            && window->hIcon != sws_DefAppIcon && sws_LegacyDefAppIcon
            && window->hIcon != sws_LegacyDefAppIcon) {
        DestroyIcon(window->hIcon);
        window->hIcon = NULL;
    }
    if (processId == GetCurrentProcessId() && window->dwIconSource <= 1) {
        window->hIcon = CopyIcon(icon);
    } else {
        window->hIcon = icon;
    }
}

/// Resolves an icon or advances extraction, returning whether another callback owns the parameters.
static BOOL _sws_IconPainter_ResolveIcon(HWND owner, UINT message, DWORD processId,
        sws_IconPainter_CallbackParams* params, sws_WindowSwitcherLayoutWindow* window, HICON icon) {
    BOOL applicationIcon = params->bUseApplicationIcon && !window->dwIconSource;
    if (icon && !applicationIcon) {
        _sws_IconPainter_StoreIcon(window, processId, icon);
        return FALSE;
    }
    if (applicationIcon) {
        if (icon && processId != GetCurrentProcessId()) {
            DestroyIcon(icon);
        }
        window->dwIconSource = 1;
    }
    switch (window->dwIconSource) {
        case 0:
            return _sws_IconPainter_RequestSmallIcon(owner, params, window);
        case 1:
            return _sws_IconPainter_RequestApplicationIcon(owner, message, processId, params, window);
        default:
            return FALSE;
    }
}

/// Repaints the switcher once all responsive windows have supplied their icons.
static void _sws_IconPainter_PaintIfReady(sws_WindowSwitcher* switcher) {
    sws_WindowSwitcherLayoutWindow* windows = switcher->layout.pWindowList.pList;
    for (UINT i = 0; i < (UINT)switcher->layout.pWindowList.cbSize; ++i) {
        if (windows[i].hIcon == sws_DefAppIcon && !IsHungAppWindow(windows[i].hWnd)) {
            return;
        }
    }
    KillTimer(switcher->hWnd, SWS_WINDOWSWITCHER_TIMER_PAINT);
    SendMessageW(switcher->hWnd, SWS_WINDOWSWITCHER_PAINT_MSG, SWS_WINDOWSWITCHER_PAINTFLAGS_REDRAWENTIRE, 0);
}

/// Receives a requested window icon and frees parameters after extraction or an obsolete request finishes.
static void CALLBACK _sws_IconPainter_Callback(HWND hWnd, UINT uMsg, ULONG_PTR data, LRESULT result) {
    sws_IconPainter_CallbackParams* params = (sws_IconPainter_CallbackParams*)data;
    LONG_PTR pointer = GetWindowLongPtr(params->hWnd, GWLP_USERDATA);
    sws_WindowSwitcher* switcher = (sws_WindowSwitcher*)pointer;
    if (!switcher || switcher->layout.timestamp != params->timestamp) {
        free(params);
        return;
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(hWnd, &processId);
    sws_WindowSwitcherLayoutWindow* windows = switcher->layout.pWindowList.pList;
    BOOL pending = _sws_IconPainter_ResolveIcon(hWnd, uMsg, processId, params, &windows[params->index],
        (HICON)result);
    if (pending) {
        return;
    }
    _sws_IconPainter_PaintIfReady(switcher);
    free(params);
}

/// Starts asynchronous extraction with the large window icon and arms the existing paint timer.
BOOL sws_IconPainter_ExtractAndDrawIconAsync(HWND hWnd, sws_IconPainter_CallbackParams* params) {
    if (IsHungAppWindow(hWnd)) {
        return FALSE;
    }
    SetTimer(params->hWnd, SWS_WINDOWSWITCHER_TIMER_PAINT,
        SWS_WINDOWSWITCHER_TIMER_PAINT_GETICONASYNC_DELAY, NULL);
    return SendMessageCallbackW(hWnd, WM_GETICON, ICON_BIG, 0, _sws_IconPainter_Callback, (ULONG_PTR)params);
}
