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

#ifndef _H_SWS_ICONPAINTER_
#define _H_SWS_ICONPAINTER_
#include <Windows.h>

typedef struct _sws_IconPainter_CallbackParams {
    long long timestamp;
    HWND hWnd;
    int index;
    BOOL bIsDesktop;
    BOOL bUseApplicationIcon;
} sws_IconPainter_CallbackParams;

void sws_IconPainter_DrawIcon(HICON hIcon, HDC hDC, HBRUSH hBrush, void* pGdipGraphics, INT x, INT y, INT w,
    INT h, RGBQUAD bkcol, BOOL bShouldFillBackground);

BOOL sws_IconPainter_ExtractAndDrawIconAsync(HWND hWnd, sws_IconPainter_CallbackParams* params);
#endif
