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

#ifndef _H_SWS_WINDOWSWITCHERLAYOUTWINDOW_
#define _H_SWS_WINDOWSWITCHERLAYOUTWINDOW_
#include <Windows.h>
#include <dwmapi.h>
#pragma comment(lib, "Dwmapi.lib")
#include "error.h"
#include "WindowHelpers.h"
#include "tshwnd.h"

typedef struct _sws_WindowSwitcherLayoutWindow {
    HWND hWnd;
    SIZE sizWindow;
    HTHUMBNAIL hThumbnail;
    RECT rcThumbnail;
    RECT rcWindow;
    int iRowMax;
    HICON hIcon;
    UINT dwIconSource;
    UINT szIcon;
    RECT rcIcon;
    WCHAR wszPath[MAX_PATH];
    sws_tshwnd* tshWnd;
    sws_tshwnd* last_flashing_tshwnd;
    DWORD dwCount;
    DWORD dwWindowFlags;
    WCHAR* wszAUMID;
    HDPA dpaGroupedWnds;
} sws_WindowSwitcherLayoutWindow;

int sws_WindowSwitcherLayoutWindow_AddGroupedWnd(sws_WindowSwitcherLayoutWindow* _this, HWND hWnd);
void sws_WindowSwitcherLayoutWindow_Erase(sws_WindowSwitcherLayoutWindow* _this);
void sws_WindowSwitcherLayoutWindow_Clear(sws_WindowSwitcherLayoutWindow* _this);
sws_error_t sws_WindowSwitcherLayoutWindow_Initialize(sws_WindowSwitcherLayoutWindow* _this, HWND hWnd,
    WCHAR* wszPath);
#endif
