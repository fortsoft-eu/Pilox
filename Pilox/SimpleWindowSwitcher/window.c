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

#include "window.h"

void sws_window_Clear(sws_window* _this) {
    if (_this->hWnd) {
        _this->hWnd = NULL;
        _this->dwProcessId = 0;
        ZeroMemory(_this->wszPath, MAX_PATH);
        _this->bIsApplicationFrameHost = FALSE;
        _this->pNextWindow = NULL;
    }
    if (_this->wszAUMID) {
        CoTaskMemFree(_this->wszAUMID);
        _this->wszAUMID = NULL;
    }
}

sws_error_t sws_window_Initialize(sws_window* _this, HWND hWnd) {
    sws_error_t rv = SWS_ERROR_SUCCESS;
    if (!rv) {
        ZeroMemory(_this->wszPath, MAX_PATH);
        _this->hWnd = hWnd;
    }
    if (!rv) {
        HWND hWndOfInterest = _sws_HungWindowFromGhostWindow(hWnd);
        if (!hWndOfInterest) {
            hWndOfInterest = hWnd;
        }
        if (!GetWindowThreadProcessId(hWndOfInterest, &(_this->dwProcessId))) {
            rv = sws_error_GetFromWin32Error(GetLastError());
        }
    }
    if (!rv) {
        HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, _this->dwProcessId);
        if (hProcess) {
            GetModuleFileNameExW(hProcess, NULL, _this->wszPath, MAX_PATH);
            CloseHandle(hProcess);
        }
    }
    if (!rv) {
        _this->bIsApplicationFrameHost = sws_IsShellFrameWindow(hWnd);
        _this->tshWnd = NULL;
        _this->pNextWindow = NULL;
    }
    if (!rv) {
        _this->wszAUMID = sws_WindowHelpers_GetAUMIDForHWND(_this->hWnd);
    }
    return rv;
}
