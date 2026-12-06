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
 * Last modified for version 1.2.1.0
 */

#include "WindowSwitcherLayout.h"

/// Coordinates and paging state shared by the layout computation stages.
typedef struct sws_LayoutComputeState {
    unsigned int initialLeft;
    unsigned int initialTop;
    unsigned int left;
    unsigned int top;
    unsigned int maxWidth;
    unsigned int limit;
    int startIndex;
    int target;
    int count;
    BOOL hasTarget;
    BOOL widthComputed;
    BOOL finished;
} sws_LayoutComputeState;

static BOOL CALLBACK _sws_WindowSwitcherLayout_EnumWindowsCallback(_In_ HWND hWnd,
    _In_ sws_WindowSwitcherLayout* _this);

static BOOL CALLBACK _sws_WindowSwitcherLayout_EnumWindowsCallback(_In_ HWND hWnd,
        _In_ sws_WindowSwitcherLayout* _this) {
    if (sws_WindowHelpers_IsAltTabWindow(hWnd)
            || _this->bIncludeWallpaper && !_this->bWallpaperAlwaysLast && hWnd == _this->hWndWallpaper) {
        sws_WindowSwitcherLayoutWindow swsLayoutWindow;
        sws_WindowSwitcherLayoutWindow_Initialize(&swsLayoutWindow, hWnd, NULL);
        sws_vector_PushBack(&_this->pWindowList, &swsLayoutWindow);
        DWORD band;
        _sws_GetWindowBand(hWnd, &band);
        if (band != ZBID_DESKTOP) {
            _this->numTopMost++;
        }
    }
    return TRUE;
}

sws_error_t sws_WindowSwitcherLayout_InvalidateLayout(sws_WindowSwitcherLayout* _this) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    for (int iCurrentWindow = _this->pWindowList.cbSize - 1; iCurrentWindow >= 0; iCurrentWindow--) {
        sws_WindowSwitcherLayoutWindow_Erase(&pWindowList[iCurrentWindow]);
    }
    return rv;
}

static inline unsigned int _sws_WindowSwitcherLayout_GetInitialLeft(sws_WindowSwitcherLayout* _this) {
    return _this->cbElementLeftPadding + _this->cbLeftPadding;
}

static inline unsigned int _sws_WindowSwitcherLayout_GetRightIncrement(sws_WindowSwitcherLayout* _this) {
    return _this->cbRightPadding + _this->cbElementRightPadding
        + _sws_WindowSwitcherLayout_GetInitialLeft(_this);
}

static inline unsigned int _sws_WindowSwitcherLayout_GetInitialTop(sws_WindowSwitcherLayout* _this) {
    return _this->cbElementTopPadding
        + (_this->cbTopPadding + _this->cbRowTitleHeight + _this->cbVDividerPadding);
}

static inline unsigned int _sws_WindowSwitcherLayout_GetBottomIncrement(sws_WindowSwitcherLayout* _this) {
    return _this->cbThumbnailAvailableHeight + _this->cbBottomPadding + _this->cbElementBottomPadding
        + _sws_WindowSwitcherLayout_GetInitialTop(_this);
}

/// Finds the next page start without changing the existing row-selection order.
static int _sws_WindowSwitcherLayout_ForwardStart(sws_WindowSwitcherLayout* _this) {
    if (_this->iIndex == _this->pWindowList.cbSize - 1) {
        return _this->iIndex;
    }
    sws_WindowSwitcherLayoutWindow* windows = _this->pWindowList.pList;
    int index = _this->pWindowList.cbSize - 1;
    int top = 0;
    BOOL found = FALSE;
    for (; index >= 0; index--) {
        if (!found && windows[index].hThumbnail) {
            top = windows[index].rcThumbnail.top;
            found = TRUE;
        } else if (found && top != windows[index].rcThumbnail.top) {
            break;
        }
    }
    return index;
}

/// Initializes paging and invalidates the previous thumbnail layout when required.
static void _sws_WindowSwitcherLayout_PrepareDirection(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int direction) {
    if (direction == SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_INITIAL) {
        return;
    }
    if (direction == SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_BACKWARD) {
        state->hasTarget = TRUE;
        state->startIndex = _this->pWindowList.cbSize - 1;
    } else if (direction == SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_FORWARD) {
        state->startIndex = _sws_WindowSwitcherLayout_ForwardStart(_this);
    }
    sws_WindowSwitcherLayout_InvalidateLayout(_this);
}

/// Registers and measures one thumbnail while preserving the original size corrections.
static unsigned int _sws_WindowSwitcherLayout_MeasureWindow(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int iCurrentWindow, unsigned int* originalWidth) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    DwmRegisterThumbnail(_this->hWnd, pWindowList[iCurrentWindow].hWnd,
        &pWindowList[iCurrentWindow].hThumbnail);
    DwmQueryThumbnailSourceSize(pWindowList[iCurrentWindow].hThumbnail,
        &pWindowList[iCurrentWindow].sizWindow);
    if (pWindowList[iCurrentWindow].sizWindow.cy == 0
            || pWindowList[iCurrentWindow].sizWindow.cx == 0) {
        pWindowList[iCurrentWindow].dwWindowFlags |= SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISEMPTY;
        pWindowList[iCurrentWindow].sizWindow.cy =
            (LONG)(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAIL_HEIGHT
            * (_this->cbDpiY / DEFAULT_DPI_Y));
        pWindowList[iCurrentWindow].sizWindow.cx =
            (LONG)(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAIL_WIDTH
            * (_this->cbDpiX / DEFAULT_DPI_X));
    }
    if (pWindowList[iCurrentWindow].sizWindow.cy
            < SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINHEIGHT * (_this->cbDpiY / DEFAULT_DPI_Y)) {
        pWindowList[iCurrentWindow].dwWindowFlags |=
            SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISTOOSMALLVERTICAL;
        pWindowList[iCurrentWindow].sizWindow.cy =
            (LONG)(SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINHEIGHT
            * (_this->cbDpiY / DEFAULT_DPI_Y));
    }
    if (pWindowList[iCurrentWindow].sizWindow.cx
            < SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINWIDTH * (_this->cbDpiX / DEFAULT_DPI_X)) {
        pWindowList[iCurrentWindow].dwWindowFlags |=
            SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISTOOSMALLHORIZONTAL;
        pWindowList[iCurrentWindow].sizWindow.cx =
            (LONG)(SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINWIDTH * (_this->cbDpiX / DEFAULT_DPI_X));
    }
    if (state->finished) {
        DwmUnregisterThumbnail(pWindowList[iCurrentWindow].hThumbnail);
        pWindowList[iCurrentWindow].hThumbnail = 0;
    }
    unsigned int width = 0;
    unsigned int original_width = 0;
    if (_this->bIncludeWallpaper && pWindowList[iCurrentWindow].hWnd == _this->hWndWallpaper) {
        width = (_this->mi.rcMonitor.right - _this->mi.rcMonitor.left)
            * _this->cbThumbnailAvailableHeight
            / (_this->mi.rcMonitor.bottom - _this->mi.rcMonitor.top);
    } else {
        width = pWindowList[iCurrentWindow].sizWindow.cx * _this->cbThumbnailAvailableHeight
            / pWindowList[iCurrentWindow].sizWindow.cy;
    }
    if (width > _this->cbMaxTileWidth || width > (UINT)pWindowList[iCurrentWindow].sizWindow.cx) {
        original_width = width;
        if (width > _this->cbMaxTileWidth) {
            width = _this->cbMaxTileWidth;
        }
        if (width > (UINT)pWindowList[iCurrentWindow].sizWindow.cx) {
            width = pWindowList[iCurrentWindow].sizWindow.cx;
        }
    }
    if (state->finished) {
        pWindowList[iCurrentWindow].sizWindow.cx = 0;
        pWindowList[iCurrentWindow].sizWindow.cy = 0;
    }
    *originalWidth = original_width;
    return width;
}

/// Checks the final two windows before starting a row that would contain one item.
static BOOL _sws_WindowSwitcherLayout_PreventLastRow(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, unsigned int width) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    HTHUMBNAIL hThumbnail = NULL;
    DwmRegisterThumbnail(_this->hWnd, pWindowList[0].hWnd, &hThumbnail);
    SIZE sz = { 0 };
    sz.cx = 0;
    sz.cy = 0;
    if (hThumbnail) {
        DwmQueryThumbnailSourceSize(hThumbnail, &sz);
        DwmUnregisterThumbnail(hThumbnail);
    }
    if (sz.cy == 0 || sz.cx == 0) {
        sz.cy = (LONG)(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAIL_HEIGHT
            * (_this->cbDpiY / DEFAULT_DPI_Y));
        sz.cx = (LONG)(SWS_WINDOWSWITCHERLAYOUT_EMPTYWINDOW_THUMBNAIL_WIDTH
            * (_this->cbDpiX / DEFAULT_DPI_X));
    }
    if (sz.cy < SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINHEIGHT
            * (_this->cbDpiY / DEFAULT_DPI_Y)) {
        sz.cy = (LONG)(SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINHEIGHT
            * (_this->cbDpiY / DEFAULT_DPI_Y));
    }
    if (sz.cx < SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINWIDTH
            * (_this->cbDpiX / DEFAULT_DPI_X)) {
        sz.cx = (LONG)(SWS_WINDOWSWITCHERLAYOUT_THUMBNAIL_MINWIDTH
            * (_this->cbDpiX / DEFAULT_DPI_X));
    }
    unsigned int next_width = 0;
    if (_this->bIncludeWallpaper && pWindowList[0].hWnd == _this->hWndWallpaper) {
        next_width = (_this->mi.rcMonitor.right - _this->mi.rcMonitor.left)
            * _this->cbThumbnailAvailableHeight
            / (_this->mi.rcMonitor.bottom - _this->mi.rcMonitor.top);
    } else {
        next_width = sz.cx * _this->cbThumbnailAvailableHeight / sz.cy;
    }
    if (next_width > _this->cbMaxTileWidth || next_width > (UINT)sz.cx) {
        if (next_width > _this->cbMaxTileWidth) {
            next_width = _this->cbMaxTileWidth;
        }
        if (next_width > (UINT)sz.cx) {
            next_width = sz.cx;
        }
    }
    unsigned int requiredWidth = state->left + width + next_width
        + _sws_WindowSwitcherLayout_GetRightIncrement(_this) * 2
        - _sws_WindowSwitcherLayout_GetInitialLeft(_this);
    return requiredWidth > state->limit - _this->cbMasterRightPadding;
}

/// Stores the completed row width without changing thumbnail traversal order.
static void _sws_WindowSwitcherLayout_FinishRow(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int iCurrentWindow) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    int t = iCurrentWindow + 1;
    if (t == _this->pWindowList.cbSize) {
        t = 0;
    }
    for (int k = t; k < _this->pWindowList.cbSize; ++k) {
        if (pWindowList[k].iRowMax == -1) {
            pWindowList[k].iRowMax = state->left - _sws_WindowSwitcherLayout_GetInitialLeft(_this);
        } else {
            break;
        }
    }
}

/// Completes a row and advances its coordinates or stops when the existing page limit is reached.
static BOOL _sws_WindowSwitcherLayout_AdvanceRow(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int iCurrentWindow) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    if (!state->finished) {
        _sws_WindowSwitcherLayout_FinishRow(_this, state, iCurrentWindow);
    }
    if (state->left - _sws_WindowSwitcherLayout_GetInitialLeft(_this) > state->maxWidth) {
        state->maxWidth = state->left - _sws_WindowSwitcherLayout_GetInitialLeft(_this);
    }
    if (!state->finished) {
        unsigned int requiredHeight = state->top + _sws_WindowSwitcherLayout_GetBottomIncrement(_this)
            + _sws_WindowSwitcherLayout_GetBottomIncrement(_this)
            - _sws_WindowSwitcherLayout_GetInitialTop(_this);
        if (requiredHeight > _this->cbMaxHeight - _this->cbMasterBottomPadding) {
            HWND hWnd = pWindowList[iCurrentWindow].hWnd;
            sws_WindowSwitcherLayoutWindow_Erase(&pWindowList[iCurrentWindow]);
            state->target = iCurrentWindow + 1;
            if (state->widthComputed) {
                return FALSE;
            } else {
                state->finished = TRUE;
            }
        }
    }
    if (!state->finished) {
        state->top = state->top + _sws_WindowSwitcherLayout_GetBottomIncrement(_this);
    }
    state->left = state->initialLeft;
    return TRUE;
}

/// Applies thumbnail and tile rectangles using the existing scaling arithmetic.
static void _sws_WindowSwitcherLayout_SetBounds(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int iCurrentWindow, unsigned int width, unsigned int original_width) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    long hdiff = 0;
    pWindowList[iCurrentWindow].rcThumbnail.left = state->left;
    pWindowList[iCurrentWindow].rcThumbnail.top = state->top;
    pWindowList[iCurrentWindow].rcThumbnail.right = state->left + width;
    if (pWindowList[iCurrentWindow].dwWindowFlags
            & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISTOOSMALLHORIZONTAL) {
        SIZE sourceSize = { 0 };
        HRESULT result = DwmQueryThumbnailSourceSize(pWindowList[iCurrentWindow].hThumbnail, &sourceSize);
        if (SUCCEEDED(result)) {
            pWindowList[iCurrentWindow].rcThumbnail.right = state->left + sourceSize.cx;
        }
    }
    pWindowList[iCurrentWindow].rcThumbnail.bottom = state->top + _this->cbThumbnailAvailableHeight;
    if (original_width) {
        hdiff = pWindowList[iCurrentWindow].rcThumbnail.bottom;
        pWindowList[iCurrentWindow].rcThumbnail.bottom = (LONG)(state->top
            + width * _this->cbThumbnailAvailableHeight / (original_width * 1.0));
        hdiff -= pWindowList[iCurrentWindow].rcThumbnail.bottom;
    }
    if (pWindowList[iCurrentWindow].dwWindowFlags
            & SWS_WINDOWSWITCHERLAYOUT_WINDOWFLAGS_ISTOOSMALLVERTICAL) {
        SIZE sourceSize = { 0 };
        HRESULT result = DwmQueryThumbnailSourceSize(pWindowList[iCurrentWindow].hThumbnail, &sourceSize);
        if (SUCCEEDED(result)) {
            pWindowList[iCurrentWindow].rcThumbnail.right = state->left + sourceSize.cy;
        }
    }
    pWindowList[iCurrentWindow].rcWindow.left = state->left
        - _sws_WindowSwitcherLayout_GetInitialLeft(_this) + _this->cbElementLeftPadding;
    pWindowList[iCurrentWindow].rcWindow.top = state->top
        - _sws_WindowSwitcherLayout_GetInitialTop(_this) + _this->cbElementTopPadding;
    pWindowList[iCurrentWindow].rcWindow.right = state->left + width
        + _sws_WindowSwitcherLayout_GetRightIncrement(_this)
        - _sws_WindowSwitcherLayout_GetInitialLeft(_this) - _this->cbElementRightPadding;
    pWindowList[iCurrentWindow].rcWindow.bottom = state->top
        + _sws_WindowSwitcherLayout_GetBottomIncrement(_this)
        - _sws_WindowSwitcherLayout_GetInitialTop(_this) - _this->cbElementBottomPadding;
    if (original_width) {
        pWindowList[iCurrentWindow].rcWindow.bottom -= hdiff;
    }
}

/// Places one window and reports whether the current page can continue.
static BOOL _sws_WindowSwitcherLayout_PlaceWindow(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, int iCurrentWindow) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    if (pWindowList[iCurrentWindow].hWnd == _this->hWnd) {
        return TRUE;
    }
    if (_this->iWidth) {
        state->limit = _this->iWidth;
    } else {
        state->limit = _this->cbMaxWidth;
    }
    if (!state->finished) {
        pWindowList[iCurrentWindow].iRowMax = -1;
    }
    unsigned int original_width = 0;
    unsigned int width = _sws_WindowSwitcherLayout_MeasureWindow(_this, state, iCurrentWindow,
        &original_width);
    BOOL bPreventSingleItemOnLastRow = FALSE;
    if (iCurrentWindow == 1) {
        bPreventSingleItemOnLastRow = _sws_WindowSwitcherLayout_PreventLastRow(_this, state, width);
    }
    if (bPreventSingleItemOnLastRow
            || state->left + width + _sws_WindowSwitcherLayout_GetRightIncrement(_this)
                - _sws_WindowSwitcherLayout_GetInitialLeft(_this)
            > state->limit - _this->cbMasterRightPadding) {
        if (!_sws_WindowSwitcherLayout_AdvanceRow(_this, state, iCurrentWindow)) {
            return FALSE;
        }
    }
    if (!state->finished) {
        _sws_WindowSwitcherLayout_SetBounds(_this, state, iCurrentWindow, width, original_width);
    }
    state->left = state->left + width + _sws_WindowSwitcherLayout_GetRightIncrement(_this);
    state->target = iCurrentWindow;
    state->count++;
    if (state->count == _this->pWindowList.cbSize) {
        return FALSE;
    }
    return TRUE;
}

/// Advances initial layout pages until the target window is represented.
static BOOL _sws_WindowSwitcherLayout_TargetPage(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state, HWND hTarget) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    BOOL bShouldBreak = FALSE;
    int iObtained = 0;
    for (int j = 0; j < _this->pWindowList.cbSize; ++j) {
        if (pWindowList[j].hThumbnail) {
            bShouldBreak = bShouldBreak || pWindowList[j].hWnd == hTarget;
            iObtained = j;
        }
    }
    if (bShouldBreak) {
        return FALSE;
    }
    int iTmpTop = pWindowList[iObtained].rcWindow.top;
    for (int j = iObtained; j >= 0; j--) {
        if (pWindowList[j].rcWindow.top != iTmpTop) {
            iObtained = j;
            break;
        }
    }
    sws_WindowSwitcherLayout_InvalidateLayout(_this);
    state->startIndex = iObtained;
    state->finished = FALSE;
    return TRUE;
}

/// Adjusts backward paging while retaining the existing row-boundary search.
static BOOL _sws_WindowSwitcherLayout_BackwardPage(sws_WindowSwitcherLayout* _this,
        sws_LayoutComputeState* state) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    if (!state->hasTarget) {
        return FALSE;
    }
    int j, h = pWindowList[state->startIndex].rcThumbnail.top;
    if (!state->target) {
        return FALSE;
    }
    for (j = state->startIndex; j >= 0; j--) {
        if (pWindowList[j].rcThumbnail.top != h) {
            j++;
            break;
        }
    }
    if (j == _this->iIndex) {
        return FALSE;
    }
    sws_WindowSwitcherLayout_InvalidateLayout(_this);
    state->startIndex = j - 1;
    return TRUE;
}

/// Centers and publishes one measured thumbnail to the desktop compositor.
static void _sws_WindowSwitcherLayout_PublishThumbnail(sws_WindowSwitcherLayout* _this, int iCurrentWindow,
        int direction) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    if (!pWindowList[iCurrentWindow].iRowMax || !pWindowList[iCurrentWindow].hThumbnail) {
        return;
    }
    UINT rightEdge = _this->iWidth - _this->cbMasterRightPadding;
    UINT diff;
    if (rightEdge < (UINT)pWindowList[iCurrentWindow].iRowMax) {
        diff = 0;
    } else {
        diff = rightEdge - pWindowList[iCurrentWindow].iRowMax;
    }
    pWindowList[iCurrentWindow].rcThumbnail.left += diff / 2;
    pWindowList[iCurrentWindow].rcThumbnail.right += diff / 2;
    pWindowList[iCurrentWindow].rcWindow.left += diff / 2;
    pWindowList[iCurrentWindow].rcWindow.right += diff / 2;
    DWM_THUMBNAIL_PROPERTIES dskThumbProps;
    ZeroMemory(&dskThumbProps, sizeof(DWM_THUMBNAIL_PROPERTIES));
    dskThumbProps.dwFlags =
        DWM_TNP_SOURCECLIENTAREAONLY | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_RECTDESTINATION;
    dskThumbProps.fSourceClientAreaOnly = FALSE;
    dskThumbProps.fVisible = direction;
    dskThumbProps.opacity = 255;
    dskThumbProps.rcDestination = pWindowList[iCurrentWindow].rcThumbnail;
    if (_this->bIncludeWallpaper && pWindowList[iCurrentWindow].hWnd == _this->hWndWallpaper) {
        dskThumbProps.dwFlags |= DWM_TNP_RECTSOURCE;
        dskThumbProps.rcSource.left = _this->mi.rcMonitor.left;
        dskThumbProps.rcSource.right = _this->mi.rcMonitor.right;
        dskThumbProps.rcSource.top = _this->mi.rcMonitor.top;
        dskThumbProps.rcSource.bottom = _this->mi.rcMonitor.bottom;
    }
    HRESULT hr = DwmUpdateThumbnailProperties(pWindowList[iCurrentWindow].hThumbnail, &dskThumbProps);
    if (FAILED(hr)) {
        OutputDebugStringW(L"Window switcher thumbnail update failed.\n");
    }
}

/// Computes thumbnail pages and final bounds through the existing measurement and paging stages.
sws_error_t sws_WindowSwitcherLayout_ComputeLayout(sws_WindowSwitcherLayout* _this, int direction,
        HWND hTarget) {
    sws_LayoutComputeState value = { 0 };
    sws_LayoutComputeState* state = &value;
    state->initialLeft = _sws_WindowSwitcherLayout_GetInitialLeft(_this) + _this->cbMasterLeftPadding;
    state->initialTop = _sws_WindowSwitcherLayout_GetInitialTop(_this) + _this->cbMasterTopPadding;
    state->left = state->initialLeft;
    state->top = state->initialTop;
    state->target = -1;
    if (_this->iWidth) {
        state->limit = _this->iWidth;
    } else {
        state->limit = _this->cbMaxWidth;
    }
    _sws_WindowSwitcherLayout_PrepareDirection(_this, state, direction);
    state->widthComputed = _this->iWidth != 0;
    while (true) {
        state->count = 0;
        state->initialLeft = _sws_WindowSwitcherLayout_GetInitialLeft(_this) + _this->cbMasterLeftPadding;
        state->initialTop = _sws_WindowSwitcherLayout_GetInitialTop(_this) + _this->cbMasterTopPadding;
        state->left = state->initialLeft;
        state->top = state->initialTop;
        int start = state->startIndex ? state->startIndex : _this->iIndex;
        for (int iCurrentWindow = start; iCurrentWindow >= 0; iCurrentWindow--) {
            if (!_sws_WindowSwitcherLayout_PlaceWindow(_this, state, iCurrentWindow)) {
                break;
            }
        }
        if (hTarget && direction == SWS_WINDOWSWITCHERLAYOUT_COMPUTE_DIRECTION_INITIAL) {
            if (!_sws_WindowSwitcherLayout_TargetPage(_this, state, hTarget)) {
                break;
            }
            continue;
        }
        if (!_sws_WindowSwitcherLayout_BackwardPage(_this, state)) {
            break;
        }
    }
    if (state->left - _sws_WindowSwitcherLayout_GetInitialLeft(_this) > state->maxWidth) {
        state->maxWidth = state->left - _sws_WindowSwitcherLayout_GetInitialLeft(_this);
    }
    _sws_WindowSwitcherLayout_FinishRow(_this, state, -1);

    if (!_this->iWidth) {
        _this->iHeight = state->top + _sws_WindowSwitcherLayout_GetBottomIncrement(_this)
            - _sws_WindowSwitcherLayout_GetInitialTop(_this) + _this->cbMasterBottomPadding;
        _this->iWidth = state->maxWidth + _this->cbMasterRightPadding;
        _this->iX = (_this->mi.rcWork.right - _this->mi.rcWork.left - _this->iWidth) / 2
            + _this->mi.rcWork.left;
        _this->iY = (_this->mi.rcWork.bottom - _this->mi.rcWork.top - _this->iHeight) / 2
            + _this->mi.rcWork.top;
    }
    for (int iCurrentWindow = _this->pWindowList.cbSize - 1; iCurrentWindow >= 0; iCurrentWindow--) {
        _sws_WindowSwitcherLayout_PublishThumbnail(_this, iCurrentWindow, direction);
    }
    return SWS_ERROR_SUCCESS;
}

/// Releases layout fonts and retained window records before resetting the layout state.
void sws_WindowSwitcherLayout_Clear(sws_WindowSwitcherLayout* _this) {
    if (!_this) {
        return;
    }
    DeleteObject(_this->hFontRegular);
    DeleteObject(_this->hFontRegular2);
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    if (pWindowList) {
        for (int iCurrentWindow = 0; iCurrentWindow < _this->pWindowList.cbSize; ++iCurrentWindow) {
            sws_WindowSwitcherLayoutWindow_Clear(&pWindowList[iCurrentWindow]);
        }
        sws_vector_Clear(&_this->pWindowList);
    }
    memset(_this, 0, sizeof(sws_WindowSwitcherLayout));
}

/// Finds the retained window record used to filter an application-specific layout.
static sws_window* _sws_WindowSwitcherLayout_FindTarget(sws_vector* list, HWND target) {
    if (!target) {
        return NULL;
    }
    sws_window* windows = list->pList;
    for (int i = 0; i < list->cbSize; ++i) {
        if (windows[i].hWnd == target) {
            return &windows[i];
        }
    }
    return NULL;
}

/// Applies the existing AppUserModelID, process and path rules for the target application.
static BOOL _sws_WindowSwitcherLayout_MatchesTarget(HWND target, const wchar_t* aumid,
        const sws_window* reference, const sws_window* candidate) {
    if (!target || target == candidate->hWnd) {
        return TRUE;
    }
    if (aumid) {
        return candidate->wszAUMID && !wcscmp(aumid, candidate->wszAUMID);
    }
    if (!reference) {
        return FALSE;
    }
    return reference->dwProcessId == candidate->dwProcessId
        || !_wcsicmp(reference->wszPath, candidate->wszPath);
}

/// Distinguishes AppUserModelID groups from the existing process and executable-path groups.
static int _sws_WindowSwitcherLayout_GroupKind(sws_window* windows, int first, int second, DWORD* settings) {
    int kind = 0;
    BOOL hasApplicationIds = sws_WindowHelpers_IsAltTabWindow(windows[second].hWnd)
        && windows[first].wszAUMID
        && windows[second].wszAUMID;
    if (hasApplicationIds) {
        BOOL sameApplicationId = wcscmp(windows[first].wszAUMID, windows[second].wszAUMID) == 0;
        if (!sameApplicationId) {
            return 0;
        }
        kind = 1;
    } else {
        BOOL sameApplication = sws_WindowHelpers_IsAltTabWindow(windows[second].hWnd)
            && (windows[first].dwProcessId == windows[second].dwProcessId
                || !_wcsicmp(windows[first].wszPath, windows[second].wszPath));
        if (!sameApplication) {
            return 0;
        }
        kind = 2;
    }
    BOOL sameMonitor;
    if (settings[4]) {
        sameMonitor = MonitorFromWindow(windows[first].hWnd, MONITOR_DEFAULTTONULL)
            == MonitorFromWindow(windows[second].hWnd, MONITOR_DEFAULTTONULL);
    } else {
        sameMonitor = TRUE;
    }
    if (sameMonitor) {
        return kind;
    }
    return 0;
}

/// Links a matching application window while preserving the original backward group search.
static BOOL _sws_WindowSwitcherLayout_GroupWindow(sws_window* windows, int index, DWORD* settings) {
    for (int j = index - 1; j >= 0; j--) {
        int kind = _sws_WindowSwitcherLayout_GroupKind(windows, index, j, settings);
        if (kind == 1) {
            windows[j].pNextWindow = windows + index;
        }
        if (kind) {
            return TRUE;
        }
    }
    return FALSE;
}

/// Appends a selected window and all of its already-linked application windows.
static void _sws_WindowSwitcherLayout_AddWindow(sws_WindowSwitcherLayout* _this, sws_window* window) {
    sws_WindowSwitcherLayoutWindow value;
    sws_WindowSwitcherLayoutWindow_Initialize(&value, window->hWnd, window->wszPath);
    for (sws_window* current = window; current != NULL; current = current->pNextWindow) {
        sws_WindowSwitcherLayoutWindow_AddGroupedWnd(&value, current->hWnd);
    }
    sws_vector_PushBack(&_this->pWindowList, &value);
}

/// Owns application filtering and grouping while retaining the target AppUserModelID lifetime.
static void _sws_WindowSwitcherLayout_Populate(sws_WindowSwitcherLayout* _this, HMONITOR monitor,
        DWORD* settings, sws_vector* list, HWND target) {
    wchar_t* aumid = sws_WindowHelpers_GetAUMIDForHWND(target);
    sws_window* windows = list->pList;
    sws_window* reference = _sws_WindowSwitcherLayout_FindTarget(list, target);
    WCHAR rundll32[MAX_PATH];
    GetSystemDirectoryW(rundll32, MAX_PATH);
    wcscat_s(rundll32, MAX_PATH, L"\\rundll32.exe");
    for (int i = list->cbSize - 1; i >= 0; i--) {
        BOOL cloaked = FALSE;
        DwmGetWindowAttribute(windows[i].hWnd, DWMWA_CLOAKED, &cloaked, sizeof(BOOL));
        if (cloaked || !_sws_WindowSwitcherLayout_MatchesTarget(target, aumid, reference, &windows[i])) {
            continue;
        }
        BOOL grouped = !target
            && settings[10]
            && _wcsicmp(windows[i].wszPath, rundll32)
            && _sws_WindowSwitcherLayout_GroupWindow(windows, i, settings);
        if (grouped) {
            continue;
        }
        if (settings[4] && monitor != MonitorFromWindow(windows[i].hWnd, MONITOR_DEFAULTTONULL)) {
            continue;
        }
        _sws_WindowSwitcherLayout_AddWindow(_this, &windows[i]);
    }
    if (aumid) {
        CoTaskMemFree(aumid);
    }
}

/// Initializes the existing layout settings before monitor limits and DPI scaling are applied.
static void _sws_WindowSwitcherLayout_DefaultMetrics(sws_WindowSwitcherLayout* _this, HMONITOR hMonitor,
        HWND hWnd, DWORD* settings) {
    _this->cbMaxHeight = 0;
    _this->cbMaxWidth = 0;
    _this->cbRowWidth = 0;
    _this->cbRowHeight = SWS_WINDOWSWITCHERLAYOUT_ROWHEIGHT;
    if (settings) {
        _this->cbRowHeight = settings[0];
    }
    _this->cbRowTitleHeight = SWS_WINDOWSWITCHERLAYOUT_ROWTITLEHEIGHT;
    _this->cbMasterTopPadding = SWS_WINDOWSWITCHERLAYOUT_MASTER_PADDING_TOP;
    if (settings) {
        _this->cbMasterTopPadding = settings[8];
    }
    _this->cbMasterBottomPadding = SWS_WINDOWSWITCHERLAYOUT_MASTER_PADDING_BOTTOM;
    if (settings) {
        _this->cbMasterBottomPadding = _this->cbMasterTopPadding;
    }
    _this->cbMasterLeftPadding = SWS_WINDOWSWITCHERLAYOUT_MASTER_PADDING_LEFT;
    if (settings) {
        _this->cbMasterLeftPadding = _this->cbMasterTopPadding;
    }
    _this->cbMasterRightPadding = SWS_WINDOWSWITCHERLAYOUT_MASTER_PADDING_RIGHT;
    if (settings) {
        _this->cbMasterRightPadding = _this->cbMasterTopPadding;
    }
    _this->cbElementTopPadding = SWS_WINDOWSWITCHERLAYOUT_ELEMENT_PADDING_TOP;
    _this->cbElementBottomPadding = SWS_WINDOWSWITCHERLAYOUT_ELEMENT_PADDING_BOTTOM;
    _this->cbElementLeftPadding = SWS_WINDOWSWITCHERLAYOUT_ELEMENT_PADDING_LEFT;
    _this->cbElementRightPadding = SWS_WINDOWSWITCHERLAYOUT_ELEMENT_PADDING_RIGHT;
    _this->cbTopPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_TOP;
    _this->cbBottomPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_BOTTOM;
    _this->cbLeftPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_LEFT;
    _this->cbRightPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_RIGHT;
    _this->cbHDividerPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_DIVIDER_HORIZONTAL;
    _this->cbHDividerPadding = SWS_WINDOWSWITCHERLAYOUT_PADDING_DIVIDER_HORIZONTAL;
    _this->cbMaxTileWidth = (UINT)(_this->cbRowHeight * SWS_WINDOWSWITCHERLAYOUT_MAX_TILE_WIDTH);
    _this->cbThumbnailAvailableHeight = 0;
    _this->hWnd = hWnd;
    _this->hMonitor = hMonitor;
    _this->iIndex = _this->pWindowList.cbSize - 1;
}

/// Applies existing monitor limits and DPI arithmetic without changing their evaluation order.
static sws_error_t _sws_WindowSwitcherLayout_ScaleMetrics(sws_WindowSwitcherLayout* _this, HMONITOR hMonitor,
        DWORD* settings) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    int pw = SWS_WINDOWSWITCHERLAYOUT_PERCENTAGEWIDTH;
    if (settings) {
        pw = settings[1];
    }
    _this->cbMaxWidth = (unsigned int)((double)(_this->mi.rcWork.right - _this->mi.rcWork.left)
        * (pw / 100.0));
    if (settings && settings[5] != 0 && _this->cbMaxWidth > settings[5]) {
        _this->cbMaxWidth = settings[5];
    }
    int ph = SWS_WINDOWSWITCHERLAYOUT_PERCENTAGEHEIGHT;
    if (settings) {
        ph = settings[2];
    }
    _this->cbMaxHeight = (unsigned int)((double)(_this->mi.rcWork.bottom - _this->mi.rcWork.top)
        * (ph / 100.0));
    if (settings && settings[6] != 0 && _this->cbMaxHeight > settings[6]) {
        _this->cbMaxHeight = settings[6];
    }
    HRESULT hr = GetDpiForMonitor(hMonitor, MDT_DEFAULT, &_this->cbDpiX, &_this->cbDpiY);
    rv = sws_error_Report(sws_error_GetFromHRESULT(hr), NULL);
    _this->cbRowHeight = (UINT)(_this->cbRowHeight * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbRowTitleHeight = (UINT)(_this->cbRowTitleHeight * (_this->cbDpiY / DEFAULT_DPI_X));
    _this->cbMasterTopPadding = (UINT)(_this->cbMasterTopPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbMasterLeftPadding = (UINT)(_this->cbMasterLeftPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbMasterBottomPadding = (UINT)(_this->cbMasterBottomPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbMasterRightPadding = (UINT)(_this->cbMasterRightPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbTopPadding = (UINT)(_this->cbTopPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbLeftPadding = (UINT)(_this->cbLeftPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbBottomPadding = (UINT)(_this->cbBottomPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbRightPadding = (UINT)(_this->cbRightPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbElementTopPadding = (UINT)(_this->cbElementTopPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbElementLeftPadding = (UINT)(_this->cbElementLeftPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbElementBottomPadding =
        (UINT)(_this->cbElementBottomPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbElementRightPadding = (UINT)(_this->cbElementRightPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbHDividerPadding = (UINT)(_this->cbHDividerPadding * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->cbVDividerPadding = (UINT)(_this->cbVDividerPadding * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbMaxTileWidth = (UINT)(_this->cbMaxTileWidth * (_this->cbDpiX / DEFAULT_DPI_X));
    _this->cbThumbnailAvailableHeight = _this->cbRowHeight - _this->cbRowTitleHeight
        - _this->cbTopPadding - 2 * _this->cbBottomPadding;
    return rv;
}

/// Sets default icon bounds for windows that do not yet have an extracted icon.
static void _sws_WindowSwitcherLayout_InitializeIcons(sws_WindowSwitcherLayout* _this) {
    sws_WindowSwitcherLayoutWindow* pWindowList = _this->pWindowList.pList;
    for (int iCurrentWindow = _this->pWindowList.cbSize - 1; iCurrentWindow >= 0; iCurrentWindow--) {
        if (!pWindowList[iCurrentWindow].hIcon) {
            pWindowList[iCurrentWindow].rcIcon.left = 0;
            pWindowList[iCurrentWindow].rcIcon.top = 0;
            pWindowList[iCurrentWindow].rcIcon.right = (LONG)(_this->cbRowTitleHeight
                * (SWS_WINDOWSWITCHERLAYOUT_PERCENTAGEICON / 100.0));
            pWindowList[iCurrentWindow].rcIcon.bottom = pWindowList[iCurrentWindow].rcIcon.right;
            pWindowList[iCurrentWindow].szIcon = pWindowList[iCurrentWindow].rcIcon.right;
            pWindowList[iCurrentWindow].hIcon = sws_DefAppIcon;
        }
    }
}

/// Creates both existing layout fonts and retains their original error-reporting order.
static sws_error_t _sws_WindowSwitcherLayout_CreateFonts(sws_WindowSwitcherLayout* _this) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    LOGFONT logFont;
    memset(&logFont, 0, sizeof(logFont));
    logFont.lfHeight = (LONG)(SWS_FONT_SIZE * (_this->cbDpiY / DEFAULT_DPI_Y));
    wcscpy_s(logFont.lfFaceName, 32, _T(SWS_FONT_NAME));
    logFont.lfWeight = FW_REGULAR;
    _this->hFontRegular = CreateFontIndirectW(&logFont);
    if (!_this->hFontRegular) {
        rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
    }
    logFont.lfHeight = (LONG)(SWS_FONT_SIZE2 * (_this->cbDpiY / DEFAULT_DPI_Y));
    _this->hFontRegular2 = CreateFontIndirectW(&logFont);
    if (!_this->hFontRegular2) {
        rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
    }
    return rv;
}

/// Initializes window selection, metrics, icons and fonts for the layout.
sws_error_t sws_WindowSwitcherLayout_Initialize(sws_WindowSwitcherLayout* _this, HMONITOR hMonitor,
        HWND hWnd, DWORD* settings, sws_vector* pHWNDList, HWND hWndTarget, HWND hWndWallpaper) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (!rv) {
        if (!_this) {
            rv = sws_error_Report(sws_error_GetFromInternalError(SWS_ERROR_NO_MEMORY), NULL);
        }
        memset(_this, 0, sizeof(sws_WindowSwitcherLayout));
    }
    if (!rv) {
        rv = sws_WindowHelpers_Initialize();
    }
    if (!rv) {
        rv = sws_vector_Initialize(&_this->pWindowList, sizeof(sws_WindowSwitcherLayoutWindow));
    }
    _this->mi.cbSize = sizeof(MONITORINFO);
    if (!rv) {
        if (!GetMonitorInfoW(hMonitor, &_this->mi)) {
            rv = sws_error_Report(sws_error_GetFromWin32Error(GetLastError()), NULL);
        }
    }
    if (!rv) {
        _this->bWallpaperAlwaysLast = SWS_WINDOWSWITCHERLAYOUT_WALLPAPER_ALWAYS_LAST;
        _this->bIncludeWallpaper = SWS_WINDOWSWITCHERLAYOUT_INCLUDE_WALLPAPER;
        if (settings) {
            _this->bIncludeWallpaper = hWndWallpaper && settings[3] && settings[9];
        }
        _this->bWallpaperToggleBehavior = SWS_WINDOWSWITCHERLAYOUT_WALLPAPER_TOGGLE;
        _this->hWndWallpaper = hWndWallpaper;
        if (_this->bIncludeWallpaper && _this->bWallpaperAlwaysLast && !hWndTarget) {
            sws_WindowSwitcherLayoutWindow swsLayoutWindow;
            sws_WindowSwitcherLayoutWindow_Initialize(&swsLayoutWindow, _this->hWndWallpaper, NULL);
            sws_vector_PushBack(&_this->pWindowList, &swsLayoutWindow);
        }
    }
    if (!rv) {
        if (pHWNDList) {
            _sws_WindowSwitcherLayout_Populate(_this, hMonitor, settings, pHWNDList, hWndTarget);
        }
    }
    _sws_WindowSwitcherLayout_DefaultMetrics(_this, hMonitor, hWnd, settings);
    if (!rv) {
        rv = _sws_WindowSwitcherLayout_ScaleMetrics(_this, hMonitor, settings);
    }
    if (!rv) {
        _sws_WindowSwitcherLayout_InitializeIcons(_this);
    }
    if (!rv) {
        rv = _sws_WindowSwitcherLayout_CreateFonts(_this);
    }
    return rv;
}
