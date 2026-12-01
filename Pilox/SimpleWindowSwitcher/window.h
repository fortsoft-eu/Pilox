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

#ifndef _H_SWS_WINDOW_
#define _H_SWS_WINDOW_
#include <Windows.h>
#include <Psapi.h>
#include <Shlwapi.h>
#include "WindowHelpers.h"
#include "error.h"
#include "tshwnd.h"

typedef struct _sws_window {
    HWND hWnd;
    DWORD dwProcessId;
    wchar_t wszPath[MAX_PATH];
    BOOL bIsApplicationFrameHost;
    sws_tshwnd* tshWnd;
    wchar_t* wszAUMID;
    struct _sws_window* pNextWindow;
} sws_window;

void sws_window_Clear(sws_window* _this);
sws_error_t sws_window_Initialize(sws_window* _this, HWND hWnd);
#endif
