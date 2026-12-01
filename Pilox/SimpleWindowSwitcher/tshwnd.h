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

#ifndef _H_SWS_TSHWND_
#define _H_SWS_TSHWND_
#include <Windows.h>
#include "def.h"
#include "error.h"

typedef struct _sws_tshwnd {
    HWND hWnd;
    FILETIME ft;
    BOOL bFlash;
    double cbFlashAnimationState;
    DWORD dwFlashAnimationState;
} sws_tshwnd;

void sws_tshwnd_ModifyTimestamp(sws_tshwnd* _this, FILETIME ft);
void sws_tshwnd_UpdateTimestamp(sws_tshwnd* _this);
int CALLBACK sws_tshwnd_CompareTimestamp(void* first, void* second, LPARAM flags);
int CALLBACK sws_tshwnd_CompareHWND(void* first, void* second, LPARAM flags);
BOOL sws_tshwnd_GetFlashState(sws_tshwnd* _this);
void sws_tshwnd_SetFlashState(sws_tshwnd* _this, BOOL bFlash);
sws_error_t sws_tshwnd_Initialize(sws_tshwnd* _this, HWND hWnd);
#endif
