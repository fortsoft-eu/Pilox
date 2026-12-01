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

#include "tshwnd.h"

void sws_tshwnd_ModifyTimestamp(sws_tshwnd* _this, FILETIME ft) {
    _this->ft = ft;
}

void sws_tshwnd_UpdateTimestamp(sws_tshwnd* _this) {
    GetSystemTimeAsFileTime(&(_this->ft));
}

int CALLBACK sws_tshwnd_CompareTimestamp(void* first, void* second, LPARAM flags) {
    sws_tshwnd* p1 = (sws_tshwnd*)first;
    sws_tshwnd* p2 = (sws_tshwnd*)second;
    if (flags & SWS_SORT_DESCENDING) {
        return CompareFileTime(&(p2->ft), &(p1->ft));
    }
    return CompareFileTime(&(p1->ft), &(p2->ft));
}

int CALLBACK sws_tshwnd_CompareHWND(void* first, void* second, LPARAM flags) {
    sws_tshwnd* p1 = (sws_tshwnd*)first;
    sws_tshwnd* p2 = (sws_tshwnd*)second;
    return !(p1 && p2 && p1->hWnd == p2->hWnd);
}

BOOL sws_tshwnd_GetFlashState(sws_tshwnd* _this) {
    return _this->bFlash;
}

void sws_tshwnd_SetFlashState(sws_tshwnd* _this, BOOL bFlash) {
    _this->bFlash = bFlash;
}

sws_error_t sws_tshwnd_Initialize(sws_tshwnd* _this, HWND hWnd) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (!rv && _this) {
        _this->hWnd = hWnd;
        GetSystemTimeAsFileTime(&(_this->ft));
        _this->bFlash = FALSE;
        _this->cbFlashAnimationState = 0;
        _this->dwFlashAnimationState = 0;
    }
    return rv;
}
