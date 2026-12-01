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

#include "WindowHeader.h"
#include "NativePlatform.h"
#include "SystemDialogTemplate.h"
#include "VisualStylesHook.h"
#include <commctrl.h>
#include <windowsx.h>
#include <algorithm>
#include <dwmapi.h>
#include <uxtheme.h>
#include <cstring>
#include <cwchar>
#include <new>
#include <memory>
#include <string>

/// Optional DPI-aware window and system-metric entry points.
using WindowDpiFunction = UINT(WINAPI*)(HWND window);
using DpiMetricFunction = int(WINAPI*)(int index, UINT dpi);

/// Caption subclass, native nonclient paint messages and DPI notification.
constexpr UINT_PTR HeaderSubclassId = 0x504C5848;
constexpr UINT WM_NCUAHDRAWCAPTION = 0x00AE;
constexpr UINT WM_NCUAHDRAWFRAME = 0x00AF;
constexpr UINT WindowDpiChangedMessage = 0x02E0;

/// Caption button hit tests and native caption-color indices.
constexpr int CAPTION_HITS[]{ HTCLOSE, HTMAXBUTTON, HTMINBUTTON };
constexpr int HeaderColorIndices[]{
    COLOR_ACTIVECAPTION,
    COLOR_GRADIENTACTIVECAPTION,
    COLOR_CAPTIONTEXT,
    COLOR_INACTIVECAPTION,
    COLOR_GRADIENTINACTIVECAPTION,
    COLOR_INACTIVECAPTIONTEXT
};

/// Records the target, controller and selected caption style for a window.
WindowHeader::WindowHeader(HWND target, HWND controller, WindowHeaderStyle selected)
        : window(target),
        owner(controller),
        headerStyle(selected) {
    VisualStylesWindowStates.fetch_add(1, std::memory_order_acq_rel);
    active = GetActiveWindow() == window;
}

/// Releases the caption font and window-region handles owned by this appearance state.
WindowHeader::~WindowHeader() {
    CancelPress();
    if (captionFont) {
        DeleteObject(captionFont);
    }
    if (originalRegion) {
        DeleteObject(originalRegion);
    }
    if (appliedRegion) {
        DeleteObject(appliedRegion);
    }
    VisualStylesWindowStates.fetch_sub(1, std::memory_order_acq_rel);
}

/// Deletes caption state after the installed subclass and its last callback have released it.
void WindowHeader::Release(WindowHeader* header) {
    DWORD previousError = GetLastError();
    if (!--header->references) {
        delete header;
    }
    SetLastError(previousError);
}

/// Installs, refreshes or removes caption-only appearance on the selected window.
HRESULT WindowHeader::Apply(HWND window, HWND owner, WindowHeaderStyle style) {
    DWORD_PTR reference = 0;
    WindowHeader* header = nullptr;
    if (GetWindowSubclass(window, Procedure, HeaderSubclassId, &reference)) {
        header = reinterpret_cast<WindowHeader*>(reference);
    }
    if (style == WindowHeaderStyle::System) {
        bool restoreFrame = GetPropW(window, VisualStylesFrameOverrideProperty) == owner
            && !GetPropW(owner, VisualStylesEnabledProperty);
        if (!header && !restoreFrame) {
            return S_FALSE;
        }
        RECT client = {};
        GetClientRect(window, &client);
        if (header) {
            if (!RemoveWindowSubclass(window, Procedure, HeaderSubclassId)) {
                return E_FAIL;
            }
            HRESULT restored = header->RestoreRegion();
            if (FAILED(restored)) {
                if (!SetWindowSubclass(window, Procedure, HeaderSubclassId,
                        reinterpret_cast<DWORD_PTR>(header))) {
                    Release(header);
                }
                return restored;
            }
            Release(header);
        }
        if (restoreFrame) {
            DWMNCRENDERINGPOLICY policy = DWMNCRP_ENABLED;
            HRESULT restored = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY,
                &policy, sizeof(policy));
            if (FAILED(restored)) {
                return restored;
            }
            RemovePropW(window, VisualStylesFrameOverrideProperty);
        }
        RecalculateFrame(window, client);
        return S_OK;
    }
    RECT client = {};
    GetClientRect(window, &client);
    if (!header) {
        header = new (std::nothrow) WindowHeader(window, owner, style);
        if (!header) {
            return E_OUTOFMEMORY;
        }
        HRESULT result = header->Refresh();
        if (SUCCEEDED(result)) {
            result = header->CaptureRegion();
        }
        if (FAILED(result)) {
            delete header;
            return result;
        }
        result = RetainVisualStylesHook(owner);
        if (FAILED(result)) {
            delete header;
            return result;
        }
        if (!SetWindowSubclass(window, Procedure, HeaderSubclassId, reinterpret_cast<DWORD_PTR>(header))) {
            delete header;
            return E_FAIL;
        }
    } else {
        bool changed = header->headerStyle != style;
        header->owner = owner;
        header->headerStyle = style;
        HRESULT result = header->Refresh();
        if (FAILED(result)) {
            return result;
        }
        if (!changed && result == S_FALSE) {
            return S_FALSE;
        }
    }
    BOOL rendering = FALSE;
    HRESULT policyRead = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED,
        &rendering, sizeof(rendering));
    if (FAILED(policyRead)) {
        Apply(window, owner, WindowHeaderStyle::System);
        return policyRead;
    }
    if (rendering) {
        if (!SetPropW(window, VisualStylesFrameOverrideProperty, owner)) {
            DWORD error = GetLastError();
            Apply(window, owner, WindowHeaderStyle::System);
            return HRESULT_FROM_WIN32(error);
        }
        DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED;
        HRESULT disabled = DwmSetWindowAttribute(window, DWMWA_NCRENDERING_POLICY,
            &policy, sizeof(policy));
        if (FAILED(disabled)) {
            Apply(window, owner, WindowHeaderStyle::System);
            return disabled;
        }
    }
    RecalculateFrame(window, client);
    HRESULT region = header->UpdateRegion();
    if (FAILED(region)) {
        HRESULT restored = Apply(window, owner, WindowHeaderStyle::System);
        if (FAILED(restored)) {
            OutputDebugStringW(L"Pilox: Could not restore the window region after header "
                L"initialization.\r\n");
        }
        return region;
    }
    header->Paint();
    return S_OK;
}

/// Recalculates the native frame while preserving the intended client bounds.
void WindowHeader::RecalculateFrame(HWND window, const RECT& client) {
    SetWindowPos(window, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    if (IsIconic(window) || IsZoomed(window)) {
        return;
    }
    RECT current = {};
    GetClientRect(window, &current);
    int width = client.right - current.right;
    int height = client.bottom - current.bottom;
    if (width || height) {
        RECT bounds = {};
        GetWindowRect(window, &bounds);
        SetWindowPos(window, nullptr, 0, 0, bounds.right - bounds.left + width, bounds.bottom
            - bounds.top + height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

/// Recalculates the native frame while preserving the intended client bounds.
void WindowHeader::RecalculateFrame() const {
    RECT client = {};
    GetClientRect(window, &client);
    RecalculateFrame(window, client);
}

/// Saves the window's preexisting region before applying the replacement frame.
HRESULT WindowHeader::CaptureRegion() {
    BOOL rendering = FALSE;
    HRESULT queried = DwmGetWindowAttribute(window, DWMWA_NCRENDERING_ENABLED, &rendering, sizeof(rendering));
    if (FAILED(queried)) {
        return queried;
    }
    if (rendering) {
        return S_OK;
    }
    HRGN current = CreateRectRgn(0, 0, 0, 0);
    if (!current) {
        return E_OUTOFMEMORY;
    }
    if (GetWindowRgn(window, current) == ERROR) {
        DeleteObject(current);
        current = nullptr;
    }
    if (originalRegion) {
        DeleteObject(originalRegion);
    }
    originalRegion = current;
    return S_OK;
}

/// Updates the replacement frame's clipping region for the current window state.
HRESULT WindowHeader::UpdateRegion() {
    if (changingRegion || IsIconic(window)) {
        return S_FALSE;
    }
    RECT bounds = {};
    GetWindowRect(window, &bounds);
    RECT visible = { 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top };
    if (IsZoomed(window)) {
        MONITORINFO monitor = {};
        monitor.cbSize = sizeof(monitor);
        if (!GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        RECT work = monitor.rcWork;
        OffsetRect(&work, -bounds.left, -bounds.top);
        IntersectRect(&visible, &visible, &work);
    }
    HRGN next = CreateRectRgn(visible.left, visible.top, visible.right, visible.bottom);
    HRGN copy = CreateRectRgn(0, 0, 0, 0);
    if (!next || !copy) {
        if (next) {
            DeleteObject(next);
        }
        if (copy) {
            DeleteObject(copy);
        }
        return E_OUTOFMEMORY;
    }
    if (originalRegion) {
        CombineRgn(next, next, originalRegion, RGN_AND);
    }
    if (appliedRegion && EqualRgn(next, appliedRegion)) {
        DeleteObject(next);
        DeleteObject(copy);
        return S_FALSE;
    }
    CombineRgn(copy, next, nullptr, RGN_COPY);
    changingRegion = true;
    SetLastError(ERROR_SUCCESS);
    int changed = SetWindowRgn(window, next, FALSE);
    DWORD error = GetLastError();
    changingRegion = false;
    if (!changed) {
        DeleteObject(next);
        DeleteObject(copy);
        if (error) {
            return HRESULT_FROM_WIN32(error);
        }
        return E_FAIL;
    }
    if (appliedRegion) {
        DeleteObject(appliedRegion);
    }
    appliedRegion = copy;
    return S_OK;
}

/// Restores the region recorded before the replacement frame was applied.
HRESULT WindowHeader::RestoreRegion() {
    if (!IsWindow(window)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE);
    }
    HRGN restored = nullptr;
    if (originalRegion) {
        restored = CreateRectRgn(0, 0, 0, 0);
        if (!restored) {
            return E_OUTOFMEMORY;
        }
        if (CombineRgn(restored, originalRegion, nullptr, RGN_COPY) == ERROR) {
            DeleteObject(restored);
            return E_FAIL;
        }
    }
    changingRegion = true;
    SetLastError(ERROR_SUCCESS);
    int changed = SetWindowRgn(window, restored, FALSE);
    DWORD error = GetLastError();
    changingRegion = false;
    if (!changed) {
        if (restored) {
            DeleteObject(restored);
        }
        if (error) {
            return HRESULT_FROM_WIN32(error);
        }
        return E_FAIL;
    }
    if (appliedRegion) {
        DeleteObject(appliedRegion);
        appliedRegion = nullptr;
    }
    return S_OK;
}

/// Refreshes frame metrics, caption appearance and clipping for the current window state.
HRESULT WindowHeader::Refresh() {
    UINT previousDpi = dpi;
    int previousWidth = captionWidth;
    bool changed = false;
    NONCLIENTMETRICSW metrics = {};
    HRESULT result = ReadSystemWindowMetrics(metrics);
    if (FAILED(result)) {
        return result;
    }
    HDC context = GetDC(nullptr);
    if (!context) {
        return E_FAIL;
    }
    displayDpi = static_cast<UINT>(GetDeviceCaps(context, LOGPIXELSY));
    ReleaseDC(nullptr, context);
    HMODULE user = GetModuleHandleW(L"user32.dll");
    WindowDpiFunction getDpi = nullptr;
    if (user) {
        getDpi = reinterpret_cast<WindowDpiFunction>(GetProcAddress(user, "GetDpiForWindow"));
    }
    dpi = getDpi ? getDpi(window) : displayDpi;
    if (!dpi || !displayDpi) {
        return E_UNEXPECTED;
    }
    bool smallCaption = GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW;
    LOGFONTW description = smallCaption ? metrics.lfSmCaptionFont : metrics.lfCaptionFont;
    if (headerStyle != WindowHeaderStyle::Unthemed) {
        description.lfHeight = -MulDiv(10, displayDpi, 72);
        description.lfWidth = 0;
        description.lfWeight = FW_BOLD;
        description.lfQuality = ANTIALIASED_QUALITY;
        ZeroMemory(description.lfFaceName, sizeof(description.lfFaceName));
        wcscpy_s(description.lfFaceName, headerStyle == WindowHeaderStyle::WindowsClassic
            ? L"Microsoft Sans Serif"
            : L"Tahoma");
    }
    description.lfHeight = MulDiv(description.lfHeight, dpi, displayDpi);
    description.lfWidth = MulDiv(description.lfWidth, dpi, displayDpi);
    captionWidth = metrics.iCaptionWidth;
    if (!captionFont || memcmp(&description, &fontDescription, sizeof(description)) != 0) {
        HFONT next = CreateFontIndirectW(&description);
        if (!next) {
            return E_OUTOFMEMORY;
        }
        if (captionFont) {
            DeleteObject(captionFont);
        }
        captionFont = next;
        fontDescription = description;
        changed = true;
    }
    if (changed || dpi != previousDpi || captionWidth != previousWidth) {
        return S_OK;
    }
    return S_FALSE;
}

/// Returns the requested system metric scaled for this window's DPI.
int WindowHeader::Metric(int index) const {
    if (index == SM_CXSIZE) {
        return MulDiv(captionWidth, dpi, displayDpi);
    }
    HMODULE user = GetModuleHandleW(L"user32.dll");
    DpiMetricFunction getMetric = nullptr;
    if (user) {
        getMetric = reinterpret_cast<DpiMetricFunction>(GetProcAddress(user, "GetSystemMetricsForDpi"));
    }
    if (getMetric) {
        return getMetric(index, dpi);
    }
    return MulDiv(GetSystemMetrics(index), dpi, displayDpi);
}

/// Calculates the caption, icon, frame and caption-button rectangles.
WindowHeader::Layout WindowHeader::GetLayout() const {
    Layout result;
    GetWindowRect(window, &result.bounds);
    OffsetRect(&result.bounds, -result.bounds.left, -result.bounds.top);
    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    if (IsZoomed(window)) {
        result.borderX = Metric(SM_CXFRAME) + Metric(SM_CXPADDEDBORDER);
        result.borderY = Metric(SM_CYFRAME) + Metric(SM_CXPADDEDBORDER);
    } else {
        result.borderX = Metric(SM_CXFIXEDFRAME);
        result.borderY = Metric(SM_CYFIXEDFRAME);
        if (style & WS_THICKFRAME) {
            int resizeBorder = MulDiv(1, GetSystemDialogDpi(window), GetSystemDialogDpi(nullptr));
            result.borderX += resizeBorder;
            result.borderY += resizeBorder;
        }
    }
    result.caption = RECT{
        result.borderX,
        result.borderY,
        result.bounds.right - result.borderX,
        result.borderY + Metric(SM_CYCAPTION)
    };
    int insetX = Metric(SM_CXEDGE);
    int insetY = Metric(SM_CYEDGE);
    int width = std::max(1, Metric(SM_CXSIZE) - 2 * insetX);
    int height = std::max(1, Metric(SM_CYSIZE) - 2 * insetY);
    LONG right = result.caption.right - insetX;
    for (int index = 0; index < 3; ++index) {
        if (!(style & WS_SYSMENU) || index > 0 && !(style & (WS_MINIMIZEBOX | WS_MAXIMIZEBOX))) {
            continue;
        }
        result.buttons[index] = RECT{
            std::max(result.caption.left, right - width),
            result.caption.top + insetY,
            right,
            result.caption.top + insetY + height
        };
        right -= width;
        if (index == 0) {
            right -= insetX;
        }
    }
    result.icon = result.caption;
    result.icon.right = std::min(result.icon.right, result.icon.left + Metric(SM_CXSMICON) + 2 * insetX);
    return result;
}

/// Returns the selected legacy palette's color for a native color index.
COLORREF WindowHeader::Color(int index) const {
    if (headerStyle == WindowHeaderStyle::Unthemed) {
        return GetSysColor(index);
    }
    const COLORREF* colors = headerStyle == WindowHeaderStyle::WindowsClassic
        ? ClassicCaptionColorsValues
        : StandardCaptionColors;
    for (size_t position = 0; position < ARRAYSIZE(HeaderColorIndices); ++position) {
        if (HeaderColorIndices[position] == index) {
            return colors[position];
        }
    }
    if (index == COLOR_BTNFACE || index == COLOR_3DLIGHT) {
        if (headerStyle == WindowHeaderStyle::WindowsClassic) {
            return RGB(192, 192, 192);
        }
        return RGB(212, 208, 200);
    }
    if (index == COLOR_BTNSHADOW || index == COLOR_GRAYTEXT) {
        return RGB(128, 128, 128);
    }
    if (index == COLOR_3DDKSHADOW) {
        if (headerStyle == WindowHeaderStyle::WindowsClassic) {
            return RGB(0, 0, 0);
        }
        return RGB(64, 64, 64);
    }
    return GetSysColor(index);
}

/// Checks whether the requested native caption-button action is currently available.
bool WindowHeader::ButtonEnabled(int hit) const {
    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    if (!IsWindowEnabled(window)) {
        return false;
    }
    if (hit == HTMINBUTTON) {
        return (style & WS_MINIMIZEBOX) != 0;
    }
    if (hit == HTMAXBUTTON) {
        return (style & WS_MAXIMIZEBOX) != 0;
    }
    if (hit == HTCLOSE) {
        HMENU menu = GetSystemMenu(window, FALSE);
        if (menu == nullptr) {
            return false;
        }
        UINT state = GetMenuState(menu, SC_CLOSE, MF_BYCOMMAND);
        return state != static_cast<UINT>(-1) && !(state & (MF_DISABLED | MF_GRAYED));
    }
    return false;
}

/// Paints the native menu area without changing the window's client controls.
void WindowHeader::PaintMenu(HDC target) const {
    MENUBARINFO menu = {};
    menu.cbSize = sizeof(menu);
    if (!GetMenu(window) || !GetMenuBarInfo(window, OBJID_MENU, 0, &menu) || IsRectEmpty(&menu.rcBar)) {
        return;
    }
    if (target) {
        RECT bounds = {};
        GetWindowRect(window, &bounds);
        OffsetRect(&menu.rcBar, -bounds.left, -bounds.top);
        int saved = SaveDC(target);
        IntersectClipRect(target, menu.rcBar.left, menu.rcBar.top, menu.rcBar.right, menu.rcBar.bottom);
        DefWindowProcW(window, WM_PRINT, reinterpret_cast<WPARAM>(target), PRF_NONCLIENT);
        RestoreDC(target, saved);
    } else {
        HRGN region = CreateRectRgnIndirect(&menu.rcBar);
        if (!region) {
            OutputDebugStringW(L"Pilox: Could not create the native menu painting region.\r\n");
            return;
        }
        DefWindowProcW(window, WM_NCPAINT, reinterpret_cast<WPARAM>(region), 0);
        DeleteObject(region);
    }
}

/// Paints the selected nonclient frame, caption, icon and caption buttons.
void WindowHeader::Paint(HDC target) const {
    if (IsIconic(window)) {
        return;
    }
    bool windows2000Style = headerStyle != WindowHeaderStyle::Unthemed;
    bool windowsClassic = headerStyle == WindowHeaderStyle::WindowsClassic;
    NONCLIENTMETRICSW metrics{};
    metrics.cbSize = sizeof(metrics);
    if (!SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) {
        return;
    }
    LOGFONTW interfaceDescription{};
    if (windows2000Style) {
        HFONT interfaceFont = captionFont;
        if (GetObjectW(interfaceFont, sizeof(interfaceDescription), &interfaceDescription) == 0) {
            return;
        }
    }
    HDC dc = target == nullptr ? GetWindowDC(window) : target;
    if (dc == nullptr) {
        return;
    }
    int saved = SaveDC(dc);
    Layout layout = GetLayout();
    RECT content = layout.bounds;
    InflateRect(&content, -layout.borderX, -layout.borderY);
    content.top = layout.caption.bottom;
    MENUBARINFO menu = {};
    menu.cbSize = sizeof(menu);
    RECT screenBounds = {};
    GetWindowRect(window, &screenBounds);
    if (GetMenu(window) && GetMenuBarInfo(window, OBJID_MENU, 0, &menu)) {
        content.top = std::max(content.top, menu.rcBar.top - screenBounds.top);
    }
    if (GetWindowLongPtrW(window, GWL_STYLE) & (WS_HSCROLL | WS_VSCROLL)) {
        RECT client{};
        RECT bounds{};
        GetClientRect(window, &client);
        GetWindowRect(window, &bounds);
        MapWindowPoints(window, nullptr, reinterpret_cast<POINT*>(&client), 2);
        OffsetRect(&client, -bounds.left, -bounds.top);
        int scrollClip = SaveDC(dc);
        IntersectClipRect(dc, content.left, content.top, content.right, content.bottom);
        ExcludeClipRect(dc, client.left, client.top, client.right, client.bottom);
        if (target == nullptr) {
            HRGN scrollRegion = CreateRectRgn(content.left + bounds.left, content.top + bounds.top,
                content.right + bounds.left, content.bottom + bounds.top);
            HRGN clientRegion = CreateRectRgn(client.left + bounds.left, client.top + bounds.top,
                client.right + bounds.left, client.bottom + bounds.top);
            if (scrollRegion != nullptr && clientRegion != nullptr) {
                if (CombineRgn(scrollRegion, scrollRegion, clientRegion, RGN_DIFF) != ERROR) {
                    DefWindowProcW(window, WM_NCPAINT, reinterpret_cast<WPARAM>(scrollRegion), 0);
                }
            }
            if (clientRegion != nullptr) {
                DeleteObject(clientRegion);
            }
            if (scrollRegion != nullptr) {
                DeleteObject(scrollRegion);
            }
        } else {
            DefWindowProcW(window, WM_PRINT, reinterpret_cast<WPARAM>(dc), PRF_NONCLIENT);
        }
        RestoreDC(dc, scrollClip);
    }
    ExcludeClipRect(dc, content.left, content.top, content.right, content.bottom);
    FillRect(dc, &layout.bounds, GetSysColorBrush(COLOR_3DFACE));
    if (layout.borderX > 0) {
        RECT edge = layout.bounds;
        DrawEdge(dc, &edge, EDGE_RAISED, BF_RECT);
    }
    BOOL gradient = FALSE;
    SystemParametersInfoW(SPI_GETGRADIENTCAPTIONS, 0, &gradient, 0);
    int captionColor = active ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION;
    COLORREF left = GetSysColor(captionColor);
    COLORREF right = GetSysColor(active ? COLOR_GRADIENTACTIVECAPTION : COLOR_GRADIENTINACTIVECAPTION);
    COLORREF textColor = GetSysColor(active ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT);
    if (windows2000Style) {
        gradient = TRUE;
        left = Color(captionColor);
        const int gradientColorIndex = active ? COLOR_GRADIENTACTIVECAPTION : COLOR_GRADIENTINACTIVECAPTION;
        right = Color(gradientColorIndex);
        const int textColorIndex = active ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT;
        textColor = Color(textColorIndex);
    }
    if (gradient) {
        TRIVERTEX vertices[] = {
            {
                layout.caption.left,
                layout.caption.top,
                static_cast<COLOR16>(GetRValue(left) << 8),
                static_cast<COLOR16>(GetGValue(left) << 8),
                static_cast<COLOR16>(GetBValue(left) << 8),
                0
            },
            {
                layout.caption.right,
                layout.caption.bottom,
                static_cast<COLOR16>(GetRValue(right) << 8),
                static_cast<COLOR16>(GetGValue(right) << 8),
                static_cast<COLOR16>(GetBValue(right) << 8),
                0
            }
        };
        GRADIENT_RECT rectangle{ 0, 1 };
        GradientFill(dc, vertices, 2, &rectangle, 1, GRADIENT_FILL_RECT_H);
    } else {
        FillRect(dc, &layout.caption, GetSysColorBrush(captionColor));
    }
    LONG textRight = layout.caption.right;
    for (const RECT& button : layout.buttons) {
        if (!IsRectEmpty(&button)) {
            textRight = std::min(textRight, button.left - Metric(SM_CXEDGE));
        }
    }
    RECT title = layout.caption;
    title.right = std::max(title.left, textRight);
    HICON icon = reinterpret_cast<HICON>(SendMessageW(window, WM_GETICON, ICON_SMALL2, 0));
    if (icon != nullptr && GetWindowLongPtrW(window, GWL_STYLE) & WS_SYSMENU) {
        int iconHeight = Metric(SM_CYSMICON);
        int iconTop = layout.caption.top + (layout.caption.bottom - layout.caption.top - iconHeight) / 2;
        DrawIconEx(dc, layout.icon.left + Metric(SM_CXEDGE), iconTop, icon, Metric(SM_CXSMICON), iconHeight,
            0, nullptr, DI_NORMAL);
        title.left = layout.icon.right;
    } else {
        title.left += Metric(SM_CXEDGE);
    }
    LOGFONTW font = metrics.lfCaptionFont;
    UINT systemDpi = GetSystemDialogDpi(nullptr);
    if (windows2000Style) {
        font.lfHeight = -MulDiv(10, systemDpi, 72);
        font.lfWidth = 0;
        font.lfWeight = FW_BOLD;
        font.lfQuality = interfaceDescription.lfQuality;
        wcscpy_s(font.lfFaceName, windowsClassic ? L"Microsoft Sans Serif" : L"Tahoma");
    }
    font.lfHeight = MulDiv(font.lfHeight, dpi, systemDpi);
    font.lfWidth = MulDiv(font.lfWidth, dpi, systemDpi);
    HFONT caption = CreateFontIndirectW(&font);
    if (caption != nullptr) {
        HGDIOBJ previous = SelectObject(dc, caption);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, textColor);
        int length = GetWindowTextLengthW(window);
        std::wstring text(static_cast<size_t>(length) + 1, L'\0');
        length = GetWindowTextW(window, text.data(), length + 1);
        DrawTextW(dc, text.c_str(), length, &title,
            DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(dc, previous);
        DeleteObject(caption);
    }
    for (int index = 0; index < 3; ++index) {
        RECT button = layout.buttons[index];
        if (IsRectEmpty(&button)) {
            continue;
        }
        UINT state = DFCS_CAPTIONMIN;
        if (index == 0) {
            state = DFCS_CAPTIONCLOSE;
        } else if (index == 1) {
            state = IsZoomed(window) ? DFCS_CAPTIONRESTORE : DFCS_CAPTIONMAX;
        }
        if (!ButtonEnabled(CAPTION_HITS[index])) {
            state |= DFCS_INACTIVE;
        }
        if (pressed == CAPTION_HITS[index] && pressedInside) {
            state |= DFCS_PUSHED;
        }
        DrawFrameControl(dc, &button, DFC_CAPTION, state);
    }
    RestoreDC(dc, saved);
    if (target == nullptr) {
        ReleaseDC(window, dc);
    }
}

/// Maps a screen point to the replacement frame's native hit-test code.
LRESULT WindowHeader::HitTest(POINT point) const {
    RECT screen{};
    GetWindowRect(window, &screen);
    if (!PtInRect(&screen, point)) {
        return HTNOWHERE;
    }
    POINT local{ point.x - screen.left, point.y - screen.top };
    Layout layout = GetLayout();
    DWORD style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
    bool left = local.x < layout.borderX;
    bool right = local.x >= layout.bounds.right - layout.borderX;
    bool top = local.y < layout.borderY;
    bool bottom = local.y >= layout.bounds.bottom - layout.borderY;
    if (left || right || top || bottom) {
        if (!(style & WS_THICKFRAME) || IsZoomed(window)) {
            return HTBORDER;
        }
        if (top) {
            if (left) {
                return HTTOPLEFT;
            } else if (right) {
                return HTTOPRIGHT;
            } else {
                return HTTOP;
            }
        }
        if (bottom) {
            if (left) {
                return HTBOTTOMLEFT;
            } else if (right) {
                return HTBOTTOMRIGHT;
            } else {
                return HTBOTTOM;
            }
        }
        return left ? HTLEFT : HTRIGHT;
    }
    for (int index = 0; index < 3; ++index) {
        if (PtInRect(&layout.buttons[index], local)) {
            return CAPTION_HITS[index];
        }
    }
    if (PtInRect(&layout.caption, local)) {
        return style & WS_SYSMENU && PtInRect(&layout.icon, local) ? HTSYSMENU : HTCAPTION;
    }
    constexpr LONG objects[] = { OBJID_VSCROLL, OBJID_HSCROLL };
    for (LONG object : objects) {
        SCROLLBARINFO scroll{ sizeof(scroll) };
        const bool scrollBarHit = GetScrollBarInfo(window, object, &scroll)
            && !(scroll.rgstate[0] & STATE_SYSTEM_INVISIBLE)
            && PtInRect(&scroll.rcScrollBar, point);
        if (scrollBarHit) {
            return object == OBJID_VSCROLL ? HTVSCROLL : HTHSCROLL;
        }
    }
    return HTCLIENT;
}

/// Selects the native cursor for the requested frame hit-test code.
bool WindowHeader::SetNonClientCursor(int hit) {
    LPCWSTR cursor = IDC_ARROW;
    switch (hit) {
        case HTCLIENT:
        case HTERROR:
        case HTTRANSPARENT:
            return false;
        case HTLEFT:
        case HTRIGHT:
            cursor = IDC_SIZEWE;
            break;
        case HTTOP:
        case HTBOTTOM:
            cursor = IDC_SIZENS;
            break;
        case HTTOPLEFT:
        case HTBOTTOMRIGHT:
        case HTSIZE:
            cursor = IDC_SIZENWSE;
            break;
        case HTTOPRIGHT:
        case HTBOTTOMLEFT:
            cursor = IDC_SIZENESW;
            break;
    }
    SetCursor(LoadCursorW(nullptr, cursor));
    return true;
}

/// Clears caption-button press tracking and releases its capture state.
void WindowHeader::CancelPress() {
    bool captured = pressed != HTNOWHERE && GetCapture() == window;
    pressed = HTNOWHERE;
    pressedInside = false;
    if (captured) {
        ReleaseCapture();
    }
}

/// Handles replacement-frame painting, hit testing, input and native state changes.
LRESULT WindowHeader::HandleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCACTIVATE) {
        active = wParam != FALSE;
    }
    if (message == WM_THEMECHANGED
            || message == WM_SETTINGCHANGE
            || message == WindowDpiChangedMessage
            || message == WM_DWMCOMPOSITIONCHANGED) {
        LRESULT result = DefSubclassProc(window, message, wParam, lParam);
        HRESULT refreshed = Refresh();
        if (FAILED(refreshed)) {
            wchar_t diagnostic[112] = {};
            swprintf_s(diagnostic, L"Pilox: Caption metrics refresh failed, HRESULT=0x%08lX.\r\n", refreshed);
            OutputDebugStringW(diagnostic);
        } else if (refreshed == S_OK) {
            RecalculateFrame();
        }
        Paint();
        return result;
    }
    if (IsIconic(window)) {
        return DefSubclassProc(window, message, wParam, lParam);
    }
    if (message == WM_NCPAINT) {
        Paint();
        return 0;
    }
    if (message == WM_NCUAHDRAWCAPTION || message == WM_NCUAHDRAWFRAME) {
        return 0;
    }
    if (message == WM_SETCURSOR
            && reinterpret_cast<HWND>(wParam) == window
            && SetNonClientCursor(static_cast<short>(LOWORD(lParam)))) {
        return TRUE;
    }
    if (message == WM_NCCALCSIZE) {
        RECT* client = reinterpret_cast<RECT*>(lParam);
        RECT outer = *client;
        DefSubclassProc(window, message, wParam, lParam);
        LONG nativeTop = client->top;
        Layout layout = GetLayout();
        *client = RECT{
            outer.left + layout.borderX,
            outer.top + layout.borderY + Metric(SM_CYCAPTION),
            outer.right - layout.borderX,
            outer.bottom - layout.borderY
        };
        if (GetMenu(window)) {
            client->top = nativeTop;
        }
        DWORD style = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_STYLE));
        DWORD extendedStyle = static_cast<DWORD>(GetWindowLongPtrW(window, GWL_EXSTYLE));
        if (style & WS_VSCROLL) {
            if (extendedStyle & WS_EX_LEFTSCROLLBAR) {
                client->left += Metric(SM_CXVSCROLL);
            } else {
                client->right -= Metric(SM_CXVSCROLL);
            }
        }
        if (style & WS_HSCROLL) {
            client->bottom -= Metric(SM_CYHSCROLL);
        }
        client->right = std::max(client->left, client->right);
        client->bottom = std::max(client->top, client->bottom);
        return 0;
    }
    if (message == WM_NCHITTEST) {
        int hit = static_cast<int>(HitTest(POINT{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) }));
        if (hit != HTCLIENT) {
            return hit;
        }
        return DefSubclassProc(window, message, wParam, lParam);
    }
    if (message == WM_NCLBUTTONDOWN || message == WM_NCLBUTTONDBLCLK) {
        int hit = static_cast<int>(wParam);
        if (hit == HTCLOSE || hit == HTMINBUTTON || hit == HTMAXBUTTON) {
            if (ButtonEnabled(hit)) {
                pressed = hit;
                pressedInside = true;
                SetCapture(window);
                Paint();
            }
            return 0;
        }
    }
    if ((message == WM_MOUSEMOVE || message == WM_LBUTTONUP) && pressed != HTNOWHERE) {
        POINT point{ GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        ClientToScreen(window, &point);
        bool inside = HitTest(point) == pressed;
        if (message == WM_LBUTTONUP) {
            int hit = pressed;
            CancelPress();
            Paint();
            if (inside && ButtonEnabled(hit)) {
                WPARAM command;
                if (hit == HTCLOSE) {
                    command = SC_CLOSE;
                } else if (hit == HTMINBUTTON) {
                    command = SC_MINIMIZE;
                } else if (IsZoomed(window)) {
                    command = SC_RESTORE;
                } else {
                    command = SC_MAXIMIZE;
                }
                PostMessageW(window, WM_SYSCOMMAND, command, MAKELPARAM(point.x, point.y));
            }
        } else if (inside != pressedInside) {
            pressedInside = inside;
            Paint();
        }
        return 0;
    }
    if ((message == WM_CANCELMODE || message == WM_CAPTURECHANGED) && pressed != HTNOWHERE) {
        CancelPress();
        Paint();
    }
    if (message == WM_NCACTIVATE) {
        active = wParam != FALSE;
        LRESULT result = DefSubclassProc(window, message, wParam, -1);
        Paint();
        return result;
    }
    bool printFrame = message == WM_PRINT && lParam & PRF_NONCLIENT;
    LPARAM nativeParameter = printFrame ? lParam & ~PRF_NONCLIENT : lParam;
    LRESULT result = DefSubclassProc(window, message, wParam, nativeParameter);
    if (message == WM_GETTITLEBARINFOEX) {
        TITLEBARINFOEX* information = reinterpret_cast<TITLEBARINFOEX*>(lParam);
        Layout layout = GetLayout();
        RECT bounds{};
        GetWindowRect(window, &bounds);
        information->rcTitleBar = layout.caption;
        OffsetRect(&information->rcTitleBar, bounds.left, bounds.top);
        const int indices[] = { 5, 3, 2 };
        for (int index = 0; index < 3; ++index) {
            int target = indices[index];
            information->rgrect[target] = layout.buttons[index];
            OffsetRect(&information->rgrect[target], bounds.left, bounds.top);
            if (IsRectEmpty(&layout.buttons[index])) {
                information->rgstate[target] = STATE_SYSTEM_INVISIBLE;
            } else if (ButtonEnabled(CAPTION_HITS[index])) {
                information->rgstate[target] = 0;
            } else {
                information->rgstate[target] = STATE_SYSTEM_UNAVAILABLE;
            }
            if (pressed == CAPTION_HITS[index] && pressedInside) {
                information->rgstate[target] |= STATE_SYSTEM_PRESSED;
            }
        }
    } else if (printFrame) {
        Paint(reinterpret_cast<HDC>(wParam));
    } else if (message == WM_SETTEXT
            || message == WM_SETICON
            || message == WM_ENABLE
            || message == WM_SYSCOLORCHANGE
            || message == WM_SIZE) {
        Paint();
    }
    return result;
}

/// Routes subclass messages to the window's caption-only appearance state.
LRESULT CALLBACK WindowHeader::Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
        UINT_PTR identifier, DWORD_PTR data) {
    VisualStylesCallback callback;
    WindowHeader* header = reinterpret_cast<WindowHeader*>(data);
    ++header->references;
    std::unique_ptr<WindowHeader, decltype(&Release)> reference(header, Release);
    if (message == VisualStylesDetachMessage()) {
        return SUCCEEDED(Apply(window, header->owner, WindowHeaderStyle::System));
    }
    bool full = GetPropW(header->owner, VisualStylesEnabledProperty) != nullptr;
    bool enabled = IsWindow(header->owner) && GetPropW(header->owner, WindowHeaderStyleProperty) && !full;
    if (message != WM_NCDESTROY && !enabled) {
        HWND owner = header->owner;
        HRESULT restored = Apply(window, owner, WindowHeaderStyle::System);
        if (SUCCEEDED(restored)) {
            if (GetPropW(window, WindowHeaderAppliedProperty) == owner) {
                RemovePropW(window, WindowHeaderAppliedProperty);
            }
        } else {
            SetPropW(owner, WindowHeaderErrorProperty,
                reinterpret_cast<HANDLE>(static_cast<ULONG_PTR>(restored)));
            wchar_t error[112] = {};
            swprintf_s(error, L"Pilox: Could not restore a hidden frame, HRESULT=0x%08lX.\r\n", restored);
            OutputDebugStringW(error);
        }
        return DefSubclassProc(window, message, wParam, lParam);
    }
    if (message == WM_NCDESTROY) {
        LRESULT result = DefSubclassProc(window, message, wParam, lParam);
        if (RemoveWindowSubclass(window, Procedure, identifier)) {
            Release(header);
        }
        return result;
    }
    if (message == WM_NCPAINT) {
        header->PaintMenu();
    } else if (message == WM_PRINT && lParam & PRF_NONCLIENT) {
        header->PaintMenu(reinterpret_cast<HDC>(wParam));
    }
    bool regionChanged = message == WM_SIZE;
    if (message == WM_WINDOWPOSCHANGED) {
        const WINDOWPOS* position = reinterpret_cast<const WINDOWPOS*>(lParam);
        regionChanged = !(position->flags & SWP_NOSIZE) || position->flags & SWP_FRAMECHANGED;
    }
    if (regionChanged) {
        HRESULT clipped = header->UpdateRegion();
        if (FAILED(clipped)) {
            wchar_t diagnostic[112] = {};
            swprintf_s(diagnostic, L"Pilox: Maximized frame clipping failed, HRESULT=0x%08lX.\r\n", clipped);
            OutputDebugStringW(diagnostic);
        }
    }
    return header->HandleMessage(message, wParam, lParam);
}
