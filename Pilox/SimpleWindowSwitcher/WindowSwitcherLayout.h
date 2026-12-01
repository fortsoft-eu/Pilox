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

#ifndef _H_SWS_WINDOWSWITCHERLAYOUT_H_
#define _H_SWS_WINDOWSWITCHERLAYOUT_H_
#include <Windows.h>
#include <tchar.h>
#include <stdio.h>
#include <dwmapi.h>
#pragma comment(lib, "Dwmapi.lib")
#include <shellscalingapi.h>
#pragma comment(lib, "Shcore.lib")
#include "def.h"
#include "error.h"
#include "vector.h"
#include "window.h"
#include "utility.h"
#include "WindowSwitcherLayoutWindow.h"
#include "WindowHelpers.h"
#include "IconPainter.h"

typedef struct _sws_WindowSwitcherLayout {
    HMONITOR hMonitor;
    HWND hWnd;

    sws_vector pWindowList;
    int iX;
    int iY;
    unsigned int iWidth;
    unsigned int iHeight;
    unsigned int cbDpiX;
    unsigned int cbDpiY;
    int iIndex;
    MONITORINFO mi;
    unsigned int cbMaxHeight;
    unsigned int cbMaxWidth;
    unsigned int cbRowWidth;
    unsigned int cbRowHeight;
    unsigned int cbRowTitleHeight;
    unsigned int cbMasterTopPadding;
    unsigned int cbMasterBottomPadding;
    unsigned int cbMasterLeftPadding;
    unsigned int cbMasterRightPadding;
    unsigned int cbElementTopPadding;
    unsigned int cbElementBottomPadding;
    unsigned int cbElementLeftPadding;
    unsigned int cbElementRightPadding;
    unsigned int cbTopPadding;
    unsigned int cbBottomPadding;
    unsigned int cbLeftPadding;
    unsigned int cbRightPadding;
    unsigned int cbHDividerPadding;
    unsigned int cbVDividerPadding;
    unsigned int cbThumbnailAvailableHeight;
    unsigned int cbMaxTileWidth;
    unsigned int numTopMost;
    BOOL bIncludeWallpaper;
    BOOL bWallpaperAlwaysLast;
    BOOL bWallpaperToggleBehavior;
    HWND hWndWallpaper;
    HFONT hFontRegular;
    HFONT hFontRegular2;
    long long timestamp;
} sws_WindowSwitcherLayout;

sws_error_t sws_WindowSwitcherLayout_InvalidateLayout(sws_WindowSwitcherLayout* _this);
sws_error_t sws_WindowSwitcherLayout_ComputeLayout(sws_WindowSwitcherLayout* _this, int direction,
    HWND hTarget);
void sws_WindowSwitcherLayout_Clear(sws_WindowSwitcherLayout* _this);
sws_error_t sws_WindowSwitcherLayout_Initialize(sws_WindowSwitcherLayout* _this, HMONITOR hMonitor, HWND hWnd,
    DWORD* settings, sws_vector* pHWNDList, HWND hWndTarget, HWND hWndWallpaper);
#endif
