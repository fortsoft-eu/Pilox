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
 * Last modified for version 1.4.3.1
 */

#pragma once

#include <windows.h>

#ifdef __cplusplus
#include "PersistWindowState.h"
#include "Localization.h"

/// Selects the system or Pilox-rendered nonclient appearance without selecting client controls.
enum class WindowHeaderStyle {
    System,
    WindowsStandard,
    WindowsClassic,
    Unthemed
};

/// Stores requested feature choices independently of their availability on the current system.
struct AppearanceSettings {
    bool sharpCorners = true;
    bool basicFrames = false;
    bool classic = false;
    bool hideDotFiles = true;
    bool windows2000 = false;
    bool windows2000Controls = false;
    bool compactTaskbar = true;
    bool compactStart = true;
    bool classicSwitcher = true;
    bool classicExplorer = true;
    bool classicVolume = true;
    bool disableSmoothScroll = true;
    bool hideExplorerTitleIcon = false;
    bool alwaysShowScrollBars = true;
    bool showStartSettingsIcon = true;
    bool alwaysShowStartFileLocation = true;
    bool animateTrayChevron = true;
    bool classicMicrophone = true;
    WindowHeaderStyle headerStyle = WindowHeaderStyle::System;
    bool warnOnUnsavedChanges = true;
    bool squareEdgeContent = true;
    bool simplifyEdge = true;
    bool keepEdgeWindowOpen = true;
    bool compactExplorer = true;
    bool blueTitle = true;
};

/// Selects the full-window appearance mode used by the visual-style hooks.
enum class ClassicMode {
    Standard,
    Windows2000,
    Windows2000Controls
};

/// Feature bits shared with the Start-menu and tray integrations.
constexpr DWORD SmoothStartFlag = 0x2000;
constexpr DWORD AutoHideStartScrollBarsFlag = 0x8000;
constexpr DWORD HideStartSettingsIconFlag = 0x10000;
constexpr DWORD HideStartFileLocationFlag = 0x20000;
constexpr DWORD DisableTrayChevronAnimationFlag = 0x40000;
constexpr DWORD ModernMicrophoneFlag = 0x800000;

/// Windows Standard and Windows Classic caption palettes.
inline constexpr COLORREF StandardCaptionColors[]{
    RGB(10, 36, 106),
    RGB(166, 202, 240),
    RGB(255, 255, 255),
    RGB(128, 128, 128),
    RGB(192, 192, 192),
    RGB(212, 208, 200)
};

inline constexpr COLORREF ClassicCaptionColorsValues[]{
    RGB(0, 0, 128),
    RGB(16, 132, 208),
    RGB(255, 255, 255),
    RGB(128, 128, 128),
    RGB(181, 181, 181),
    RGB(192, 192, 192)
};

/// Selected application language and its persisted preference.
extern AppLanguage appLanguage;
void LoadApplicationLanguage();
HRESULT SetApplicationLanguage(AppLanguage language);

/// Appearance preference loading, saving and availability filtering.
HRESULT LoadAppearanceSettings(const wchar_t* path, AppearanceSettings& settings);
HRESULT SaveAppearanceSettings(const wchar_t* path, const AppearanceSettings& settings);

AppearanceSettings AvailableAppearanceSettings(const AppearanceSettings& requested, bool windows11,
    bool allowAllStyles = true, bool windows8 = true);

extern "C" {
#endif

    LSTATUS ReadSettingsValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD flags, DWORD* type,
        void* data, DWORD* size);
    LSTATUS WriteSettingsValue(const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size);
    BOOL SettingsUseXml(const wchar_t* path);
    HRESULT SetSettingsXml(BOOL enabled);
    HRESULT ExportSettingsXml(const wchar_t* path);
    HRESULT ImportSettingsXml(const wchar_t* path, BOOL useXml, void (*beforeApply)(void));

#ifdef __cplusplus
}

/// Loads the named window's saved placement from the selected settings backend.
HRESULT ReadWindowSettings(const wchar_t* path, const wchar_t* identity, PersistWindowStateData& state);

/// Stores the named window's placement and requested size and state fields.
HRESULT WriteWindowSettings(const wchar_t* path, const wchar_t* identity, const PersistWindowStateData& state,
    bool saveSize = true, bool saveState = true);

#endif
