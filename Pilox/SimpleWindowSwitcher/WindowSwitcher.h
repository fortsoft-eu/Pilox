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
 * Last modified for version 1.3.0.0
 */

#ifndef _H_SWS_WINDOWSWITCHER_H_
#define _H_SWS_WINDOWSWITCHER_H_
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#include <initguid.h>
#include <Windows.h>
#include <windowsx.h>
#include <tchar.h>
#include <Uxtheme.h>
#pragma comment(lib, "Uxtheme.lib")
#include <Shlobj_core.h>
#pragma comment(lib, "Shlwapi.lib")
#include <roapi.h>
#pragma comment(lib, "runtimeobject.lib")
#include <oleacc.h>
#include "def.h"
#include "error.h"
#include "window.h"
#include "utility.h"
#include "WindowSwitcherLayout.h"
#include "RegistryMonitor.h"
#include "tshwnd.h"

typedef struct _sws_WindowSwitcher {
    BOOL bIsDynamic;
    BOOL bWithRegMon;
    HRESULT hrCo;
    HRESULT hrRo;
    HMODULE hinstDLL;
    HWND hWnd;
    UINT msgShellHook;
    UINT msgTaskbarCreated;
    sws_WindowSwitcherLayout layout;

    HBRUSH hContourBrush;
    HBRUSH hBackgroundBrush;
    HBRUSH hCloseButtonBrush;
    HTHEME hTheme;
    BOOL bPartialRedraw;
    ITaskbarList* pTaskList;
    HWND hWndLast;
    BOOL bWasControl;
    sws_RegistryMonitor rm;
    HMONITOR hMonitor;
    INT cwIndex;
    DWORD cwMask;
    HANDLE hEvExit;
    BOOL bIsDarkMode;
    BOOL bIsMouseClicking;
    long long last_change;
    sws_vector pHWNDList;
    HDPA htshwnds;
    BOOL bWallpaperAlwaysLast;
    HWND hWndWallpaper;
    UINT mode;
    HWND lastMiniModehWnd;
    HWINEVENTHOOK global_hook;
    DWORD dwColorScheme;
    DWORD dwTheme;
    DWORD dwCornerPreference;
    DWORD dwShowDelay;
    BOOL bPrimaryOnly;
    sws_IInputSwitchCallback InputSwitchCallback;
    sws_IInputSwitchControl* pInputSwitchControl;
    UINT vkTilde;
    UINT dwOverrideMode;
    UINT opacity;
    HANDLE hShowThread;
    HANDLE hShowSignal;
    BOOL bNoPerApplicationListPrevious;
    BOOL bIsInitialized;
    HWND hWndAccessible;
    IAccPropServices* pAccPropServices;
    HBRUSH hFlashBrush;
    DWORD dwPaintFlags;
    HANDLE hFlashAnimationThread;
    HANDLE hFlashAnimationSignal;
    HDC hdcWindow;
    HDC hdcPaint;
    HPAINTBUFFER hBufferedPaint;
    INT cwOldIndex;
    DWORD cwOldMask;
    HDPA hLastClosedWnds;
    long long lastUpdateTime;
    BOOL bShouldStartFlashTimerWhenShowing;
    DWORD dwOriginalMouseRouting;
    DWORD dwOriginalScrollWheelBehavior;

    DWORD dwRowHeight;
    DWORD dwMaxWP;
    DWORD dwMaxHP;
    DWORD bIncludeWallpaper;
    DWORD bPerMonitor;
    DWORD dwMaxAbsoluteWP;
    DWORD dwMaxAbsoluteHP;
    DWORD bNoPerApplicationList;
    DWORD dwMasterPadding;
    DWORD dwWallpaperSupport;
    DWORD bSwitcherIsPerApplication;
    DWORD bAlwaysUseWindowTitleAndIcon;
    DWORD dwScrollWheelBehavior;
    DWORD bScrollWheelInvert;
} sws_WindowSwitcher;

typedef struct _sws_WindowSwitcher_EndTaskThreadParams {
    HWND hWnd;
    sws_WindowSwitcher* sws;
    HDESK hDesktop;
} sws_WindowSwitcher_EndTaskThreadParams;

sws_error_t sws_WindowSwitcher_RegisterHotkeys(sws_WindowSwitcher* _this, HKL hkl);
void sws_WindowSwitcher_UnregisterHotkeys(sws_WindowSwitcher* _this);
void sws_WindowSwitcher_RefreshTheme(sws_WindowSwitcher* _this);
void _sws_WindowSwitcher_SwitchToSelectedItemAndDismiss(sws_WindowSwitcher* _this);
__declspec(dllexport) sws_error_t sws_WindowSwitcher_RunMessageQueue(sws_WindowSwitcher* _this);
__declspec(dllexport) void sws_WindowSwitcher_Clear(sws_WindowSwitcher* _this);
__declspec(dllexport) sws_error_t sws_WindowSwitcher_Initialize(sws_WindowSwitcher** __this,
    BOOL bWithRegMon);
void sws_WindowSwitcher_Paint(sws_WindowSwitcher* _this, DWORD dwFlags);
void sws_WindowSwitcher_InitializeDefaultSettings(sws_WindowSwitcher* _this);
#endif
