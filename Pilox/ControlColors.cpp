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
 * Last modified for version 1.4.0.0
 */

#include "ControlColors.h"
#include "NativePlatform.h"
#include "VisualStylesHook.h"
#include <memory>
#include <commctrl.h>
#include <new>

/// Control subclass and Windows Classic palette.
constexpr UINT_PTR ControlColorsSubclassId = 1;
constexpr COLORREF FaceColor = RGB(192, 192, 192);
constexpr COLORREF BackgroundColor = RGB(255, 255, 255);
constexpr COLORREF TextColor = RGB(0, 0, 0);
constexpr COLORREF DisabledTextColor = RGB(128, 128, 128);
constexpr COLORREF SelectionColor = RGB(0, 0, 128);

/// Native color messages and their corresponding replacement colors.
constexpr UINT ListViewGetMessages[]{ LVM_GETBKCOLOR, LVM_GETTEXTCOLOR, LVM_GETTEXTBKCOLOR };
constexpr UINT ListViewSetMessages[]{ LVM_SETBKCOLOR, LVM_SETTEXTCOLOR, LVM_SETTEXTBKCOLOR };
constexpr UINT TreeViewGetMessages[]{ TVM_GETBKCOLOR, TVM_GETTEXTCOLOR, TVM_GETLINECOLOR };
constexpr UINT TreeViewSetMessages[]{ TVM_SETBKCOLOR, TVM_SETTEXTCOLOR, TVM_SETLINECOLOR };
constexpr UINT ProgressGetMessages[]{ PBM_GETBKCOLOR, PBM_GETBARCOLOR };
constexpr UINT ProgressSetMessages[]{ PBM_SETBKCOLOR, PBM_SETBARCOLOR };
constexpr COLORREF ListViewColors[]{ BackgroundColor, TextColor, BackgroundColor };
constexpr COLORREF TreeViewColors[]{ BackgroundColor, TextColor, DisabledTextColor };
constexpr COLORREF ProgressColors[]{ FaceColor, SelectionColor };
constexpr int ControlColorIndices[]{
    COLOR_SCROLLBAR,
    COLOR_MENU,
    COLOR_WINDOW,
    COLOR_WINDOWFRAME,
    COLOR_MENUTEXT,
    COLOR_WINDOWTEXT,
    COLOR_APPWORKSPACE,
    COLOR_HIGHLIGHT,
    COLOR_HIGHLIGHTTEXT,
    COLOR_BTNFACE,
    COLOR_BTNSHADOW,
    COLOR_GRAYTEXT,
    COLOR_BTNTEXT,
    COLOR_BTNHIGHLIGHT,
    COLOR_3DDKSHADOW,
    COLOR_3DLIGHT,
    COLOR_INFOTEXT,
    COLOR_INFOBK,
    COLOR_HOTLIGHT,
    COLOR_MENUHILIGHT,
    COLOR_MENUBAR
};

constexpr COLORREF ControlColors[]{
    FaceColor,
    FaceColor,
    BackgroundColor,
    TextColor,
    TextColor,
    TextColor,
    DisabledTextColor,
    SelectionColor,
    BackgroundColor,
    FaceColor,
    DisabledTextColor,
    DisabledTextColor,
    TextColor,
    BackgroundColor,
    TextColor,
    FaceColor,
    TextColor,
    RGB(255, 255, 225),
    RGB(0, 0, 128),
    SelectionColor,
    FaceColor
};

/// Prevents recursive recoloring on the current thread.
thread_local bool recoloringControls = false;

/// Converts a COLORREF value to the RGB byte order used by a 32-bit DIB pixel.
static DWORD BitmapColor(COLORREF color) {
    return static_cast<DWORD>(GetRValue(color)) << 16
        | static_cast<DWORD>(GetGValue(color)) << 8
        | GetBValue(color);
}

/// Records the target and controlling window and creates the owned classic background brushes.
ClassicControlColors::ClassicControlColors(HWND targetWindow, HWND controller)
        : window(targetWindow),
        owner(controller) {
    VisualStylesWindowStates.fetch_add(1, std::memory_order_acq_rel);
    faceBrush = CreateSolidBrush(FaceColor);
    backgroundBrush = CreateSolidBrush(BackgroundColor);
}

/// Releases the background brushes owned by this control state.
ClassicControlColors::~ClassicControlColors() {
    DeleteObject(faceBrush);
    DeleteObject(backgroundBrush);
    VisualStylesWindowStates.fetch_sub(1, std::memory_order_acq_rel);
}

/// Deletes control state after its installed subclass and last callback have released it.
void ClassicControlColors::Release(ClassicControlColors* state) {
    DWORD previousError = GetLastError();
    if (!--state->references) {
        delete state;
    }
    SetLastError(previousError);
}

/// Returns the state attached to the window subclass, or null when no state is installed.
ClassicControlColors* ClassicControlColors::Find(HWND window) {
    DWORD_PTR data = 0;
    if (GetWindowSubclass(window, Procedure, ControlColorsSubclassId, &data)) {
        return reinterpret_cast<ClassicControlColors*>(data);
    }
    return nullptr;
}

/// Reuses or installs state on a window owned by the current thread.
/// Retains a releasable callback-module reference and returns null if installation fails.
ClassicControlColors* ClassicControlColors::Attach(HWND window, HWND owner) {
    ClassicControlColors* state = Find(window);
    if (state) {
        state->owner = owner;
        return state;
    }
    if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        return nullptr;
    }
    if (FAILED(RetainVisualStylesHook(owner))) {
        return nullptr;
    }
    state = new (std::nothrow) ClassicControlColors(window, owner);
    if (!state) {
        return nullptr;
    }
    if (!state->faceBrush
            || !state->backgroundBrush
            || !SetPropW(window, ControlColorsAttachedProperty, owner)) {
        delete state;
        return nullptr;
    }
    if (!SetWindowSubclass(window, Procedure, ControlColorsSubclassId, reinterpret_cast<DWORD_PTR>(state))) {
        RemovePropW(window, ControlColorsAttachedProperty);
        delete state;
        return nullptr;
    }
    return state;
}

/// Saves and applies native list, tree or progress colors when enabled.
/// Restores saved values only where the control still uses the colors applied here.
void ClassicControlColors::SetColors(bool enabled) {
    const UINT* getMessages = nullptr;
    const UINT* setMessages = nullptr;
    const COLORREF* colors = nullptr;
    size_t count = 0;
    if (kind == Kind::ListView) {
        getMessages = ListViewGetMessages;
        setMessages = ListViewSetMessages;
        colors = ListViewColors;
        count = ARRAYSIZE(ListViewColors);
    } else if (kind == Kind::TreeView) {
        getMessages = TreeViewGetMessages;
        setMessages = TreeViewSetMessages;
        colors = TreeViewColors;
        count = ARRAYSIZE(TreeViewColors);
    } else if (kind == Kind::Progress) {
        getMessages = ProgressGetMessages;
        setMessages = ProgressSetMessages;
        colors = ProgressColors;
        count = ARRAYSIZE(ProgressColors);
    }
    for (size_t index = 0; index < count; ++index) {
        COLORREF current = static_cast<COLORREF>(SendMessageW(window, getMessages[index], 0, 0));
        if (enabled) {
            previousColors[index] = current;
            SendMessageW(window, setMessages[index], 0, colors[index]);
        } else if (current == colors[index]) {
            SendMessageW(window, setMessages[index], 0, previousColors[index]);
        }
    }
}

/// Enables or removes local classic colors, attaching the parent when needed for color notifications.
/// Sets the caller's change flag when state changes; returns false if installation fails.
bool ClassicControlColors::Apply(HWND window, HWND owner, bool enabled, bool& changed) {
    enabled = enabled && IsClassicWindowAllowed(window, owner) && IsNativeThemeTarget(window);
    if (!enabled) {
        if (Find(window)) {
            Restore(window);
            changed = true;
        }
        return true;
    }
    ClassicControlColors* state = Attach(window, owner);
    if (!state) {
        return false;
    }
    if (state->target) {
        return true;
    }
    HWND parent = GetParent(window);
    if (GetWindowLongPtrW(window, GWL_STYLE) & WS_CHILD) {
        if (!Attach(parent, owner)) {
            Restore(window);
            return false;
        }
    }
    wchar_t className[64]{};
    GetClassNameW(window, className, ARRAYSIZE(className));
    if (lstrcmpiW(className, WC_LISTVIEWW) == 0) {
        state->kind = Kind::ListView;
    } else if (lstrcmpiW(className, WC_TREEVIEWW) == 0) {
        state->kind = Kind::TreeView;
    } else if (lstrcmpiW(className, PROGRESS_CLASSW) == 0) {
        state->kind = Kind::Progress;
    }
    LONG_PTR style = GetWindowLongPtrW(window, GWL_STYLE);
    state->paintTarget = (style & WS_CHILD) != 0 || lstrcmpiW(className, L"ComboLBox") == 0;
    if (lstrcmpiW(className, WC_BUTTONW) == 0) {
        state->paintTarget = state->paintTarget
            && (style & BS_TYPEMASK) != BS_OWNERDRAW
            && !(style & (BS_ICON | BS_BITMAP));
    } else if (lstrcmpiW(className, WC_STATICW) == 0) {
        LONG_PTR type = style & SS_TYPEMASK;
        state->paintTarget = state->paintTarget
            && type != SS_ICON
            && type != SS_BITMAP
            && type != SS_ENHMETAFILE
            && type != SS_OWNERDRAW;
    }
    state->target = true;
    state->SetColors(true);
    changed = true;
    return true;
}

/// Removes the subclass, restores eligible saved colors, releases state and requests native repainting.
void ClassicControlColors::Restore(HWND window) {
    ClassicControlColors* state = Find(window);
    if (!state) {
        return;
    }
    if (!RemoveWindowSubclass(window, Procedure, ControlColorsSubclassId)) {
        OutputDebugStringW(L"Pilox could not detach its control-color subclass.\r\n");
        return;
    }
    RemovePropW(window, ControlColorsAttachedProperty);
    if (state->target) {
        state->SetColors(false);
    }
    Release(state);
    RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

/// Supplies classic text and background colors only for targets sharing this controlling window.
/// Returns the original result for other controls; returned custom brushes remain owned by this object.
LRESULT ClassicControlColors::ColorControl(UINT message, WPARAM wParam, LPARAM lParam, LRESULT result) const {
    HWND control = reinterpret_cast<HWND>(lParam);
    ClassicControlColors* state = Find(control);
    if (!state || !state->target || state->owner != owner) {
        return result;
    }
    bool background = message == WM_CTLCOLOREDIT || message == WM_CTLCOLORLISTBOX;
    HDC dc = reinterpret_cast<HDC>(wParam);
    SetBkColor(dc, background ? BackgroundColor : FaceColor);
    SetTextColor(dc, IsWindowEnabled(control) ? TextColor : DisabledTextColor);
    return reinterpret_cast<LRESULT>(background ? backgroundBrush : faceBrush);
}

/// Maps exact native system-color pixels to the classic palette within the current clipping region.
/// Uses window or client coordinates without changing control content, geometry or unrelated pixel colors.
void ClassicControlColors::Recolor(HDC dc, bool nonClient) const {
    if (!dc) {
        return;
    }
    RECT bounds{};
    if (nonClient) {
        GetWindowRect(window, &bounds);
        OffsetRect(&bounds, -bounds.left, -bounds.top);
    } else {
        GetClientRect(window, &bounds);
    }
    RECT clip{};
    if (GetClipBox(dc, &clip) != ERROR) {
        IntersectRect(&bounds, &bounds, &clip);
    }
    int width = bounds.right - bounds.left;
    int height = bounds.bottom - bounds.top;
    if (width <= 0 || height <= 0) {
        return;
    }
    BITMAPINFO information{};
    information.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    information.bmiHeader.biWidth = width;
    information.bmiHeader.biHeight = -height;
    information.bmiHeader.biPlanes = 1;
    information.bmiHeader.biBitCount = 32;
    void* pixels = nullptr;
    HBITMAP bitmap = CreateDIBSection(dc, &information, DIB_RGB_COLORS, &pixels, nullptr, 0);
    HDC memory = CreateCompatibleDC(dc);
    if (bitmap && memory) {
        HGDIOBJ previous = SelectObject(memory, bitmap);
        if (previous && BitBlt(memory, 0, 0, width, height, dc, bounds.left, bounds.top, SRCCOPY)) {
            GdiFlush();
            std::array<DWORD, ARRAYSIZE(ControlColors)> originals{};
            std::array<DWORD, ARRAYSIZE(ControlColors)> desired{};
            for (size_t index = 0; index < originals.size(); ++index) {
                originals[index] = BitmapColor(GetSysColor(ControlColorIndices[index]));
                desired[index] = BitmapColor(ControlColors[index]);
            }
            DWORD* data = static_cast<DWORD*>(pixels);
            size_t count = static_cast<size_t>(width) * height;
            bool changed = false;
            for (size_t pixel = 0; pixel < count; ++pixel) {
                DWORD color = data[pixel] & 0x00FFFFFF;
                for (size_t index = 0; index < originals.size(); ++index) {
                    if (color == originals[index]) {
                        if (color != desired[index]) {
                            data[pixel] = data[pixel] & 0xFF000000 | desired[index];
                            changed = true;
                        }
                        break;
                    }
                }
            }
            if (changed) {
                BitBlt(dc, bounds.left, bounds.top, width, height, memory, 0, 0, SRCCOPY);
            }
        }
        if (previous) {
            SelectObject(memory, previous);
        }
    }
    if (memory) {
        DeleteDC(memory);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
}

/// Preserves native message handling and last-error state while applying enabled local color overrides.
/// Recolors completed painting without recursion and releases subclass state on window destruction.
LRESULT CALLBACK ClassicControlColors::Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
        UINT_PTR subclassId, DWORD_PTR data) {
    UNREFERENCED_PARAMETER(subclassId);
    VisualStylesCallback callback;
    DWORD entryError = GetLastError();
    ClassicControlColors* state = reinterpret_cast<ClassicControlColors*>(data);
    ++state->references;
    std::unique_ptr<ClassicControlColors, decltype(&Release)> reference(state, Release);
    if (message == VisualStylesDetachMessage()) {
        Restore(window);
        return TRUE;
    }
    if (message == WM_NCDESTROY) {
        if (RemoveWindowSubclass(window, Procedure, ControlColorsSubclassId)) {
            RemovePropW(window, ControlColorsAttachedProperty);
            Release(state);
        }
        SetLastError(entryError);
        return DefSubclassProc(window, message, wParam, lParam);
    }
    RECT paintBounds{};
    bool paintRegion = message == WM_PAINT && GetUpdateRect(window, &paintBounds, FALSE);
    SetLastError(entryError);
    LRESULT result = DefSubclassProc(window, message, wParam, lParam);
    DWORD previousError = GetLastError();
    state = Find(window);
    if (state
            && IsWindow(state->owner)
            && GetPropW(state->owner, VisualStylesEnabledProperty)
            && GetPropW(state->owner, VisualStylesControlColorsProperty)) {
        if (message >= WM_CTLCOLORMSGBOX && message <= WM_CTLCOLORSTATIC) {
            result = state->ColorControl(message, wParam, lParam, result);
        }
        bool providedDc = message == WM_PRINT || message == WM_PRINTCLIENT || message == WM_ERASEBKGND;
        bool painted = providedDc
            || message == WM_PAINT
            || message == WM_NCPAINT
            || message == WM_ENABLE
            || message == WM_SETFOCUS
            || message == WM_KILLFOCUS
            || message == BM_SETSTATE
            || message == BM_SETCHECK
            || message == WM_UPDATEUISTATE;
        if (state->paintTarget && painted && !recoloringControls) {
            recoloringControls = true;
            bool nonClient = message == WM_NCPAINT || message == WM_PRINT && lParam & PRF_NONCLIENT;
            HDC dc = nullptr;
            if (providedDc) {
                dc = reinterpret_cast<HDC>(wParam);
            } else if (nonClient) {
                dc = GetWindowDC(window);
            } else {
                dc = GetDC(window);
            }
            int saved = SaveDC(dc);
            if (saved) {
                if (paintRegion) {
                    IntersectClipRect(dc, paintBounds.left, paintBounds.top, paintBounds.right,
                        paintBounds.bottom);
                }
                if (message == WM_NCPAINT) {
                    WINDOWINFO information{ sizeof(information) };
                    GetWindowInfo(window, &information);
                    ExcludeClipRect(dc, information.rcClient.left - information.rcWindow.left,
                        information.rcClient.top - information.rcWindow.top,
                        information.rcClient.right - information.rcWindow.left,
                        information.rcClient.bottom - information.rcWindow.top);
                }
                state->Recolor(dc, nonClient);
                RestoreDC(dc, saved);
            }
            if (!providedDc) {
                ReleaseDC(window, dc);
            }
            recoloringControls = false;
        }
    }
    SetLastError(previousError);
    return result;
}
