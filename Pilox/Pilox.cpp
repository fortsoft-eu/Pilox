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

#include "SettingsStorage.h"
#include "ShellController.h"
#include "SettingsBackup.h"
#include "WindowAppearance.h"
#include "Pilox.h"
#include "ModernPrintDialog.h"
#include "Localization.h"
#include "SettingsForm.h"
#include "EdgeSettingsController.h"
#include "resource.h"
#include "NativePlatform.h"
#include "StartupRegistration.h"
#include <commctrl.h>
#include <shellapi.h>
#include <shlobj.h>
#include <cwchar>
#include <string>
#include "AboutForm.h"
#include "HelpForm.h"
#include "SystemDialogTemplate.h"
#include <algorithm>
#include <uxtheme.h>
#include <vssym32.h>
#include <vector>
#include "FindForm.h"
#include "PrintSettings.h"
#include <cwctype>
#include "TaskbarConnection.h"
#include <cstdio>
#include <cstring>
#include "PackedResource.h"
#include <memory>

/// Command-line options, information-process startup and embedded Start-menu files.
struct CommandLineOptions {
    bool all = false;
    bool startup = false;
};

struct InformationStartup {
    DWORD ownerProcess = 0;
    wchar_t registryPath[32768]{};
};

struct StartPayloadEntry {
    int id;
    const wchar_t* name;
};

struct OperationError {
    HRESULT result;
    TextId action;
};

/// Controller commands exchanged with the application instance.
constexpr WPARAM ApplyCommand = 1;
constexpr WPARAM RestoreCommand = 2;
constexpr WPARAM ExitCommand = 3;
constexpr WPARAM BasicThemeCommand = 4;
constexpr WPARAM RestoreThemeCommand = 5;
constexpr WPARAM DisableVisualStylesCommand = 6;
constexpr WPARAM RestoreVisualStylesCommand = 7;
constexpr WPARAM HideDotFilesCommand = 9;
constexpr WPARAM ShowDotFilesCommand = 10;
constexpr WPARAM Windows2000Command = 12;
constexpr WPARAM Windows2000ControlsCommand = 13;
constexpr WPARAM CompactTaskbarCommand = 14;
constexpr WPARAM RestoreTaskbarCommand = 15;
constexpr WPARAM SettingsCommand = 16;
constexpr WPARAM CompactStartCommand = 17;
constexpr WPARAM RestoreStartCommand = 18;
constexpr WPARAM ClassicSwitcherCommand = 19;
constexpr WPARAM RestoreSwitcherCommand = 20;
constexpr WPARAM ClassicExplorerCommand = 21;
constexpr WPARAM RestoreExplorerCommand = 22;
constexpr WPARAM ReloadStartCommand = 23;
constexpr WPARAM ApplyPreferencesCommand = 24;
constexpr WPARAM AllOptionsCommand = 25;
constexpr WPARAM ReloadStartupCommand = 26;

/// Information-form commands.
constexpr WPARAM AboutInformation = 1;
constexpr WPARAM HelpInformation = 2;
constexpr WPARAM RefreshInformation = 3;
constexpr WPARAM CloseInformation = 4;

/// Window classes, instance mutex and application settings.
constexpr wchar_t WindowClassName[] = L"Pilox.Controller";
constexpr wchar_t MutexName[] = L"Local\\Pilox.Instance";
constexpr wchar_t SettingsPath[] = L"Software\\FortSoft\\Pilox";
constexpr wchar_t InformationClass[] = L"Pilox.InformationProcess";

/// Product name and website.
const wchar_t PRODUCT_NAME[] = L"Pilox";
const wchar_t WEBSITE_URL[] = L"https://fortsoft.eu/pilox/";

/// Private messages.
constexpr UINT TrayMessage = WM_APP + 1;
constexpr UINT ControlMessage = WM_APP + 2;
constexpr UINT ShellMessage = WM_APP + 3;
static constexpr UINT printCompleteMessage = WM_APP + 62;
static constexpr UINT modernPrintCompleteMessage = WM_APP + 63;
constexpr UINT InformationMessage = WM_APP + 124;

/// Timer, subclass and menu identifiers.
constexpr UINT_PTR RefreshTimer = 1;
const UINT_PTR INFORMATION_TEXT_SUBCLASS_ID = 1;
static constexpr UINT_PTR COMBO_BOX_DROPDOWN_SUBCLASS_ID = 0xF505;
static constexpr UINT_PTR informationCommandsSubclassId = 10;
static constexpr UINT_PTR ID_MENU_SETTINGS = IDM_SETTINGS;
static constexpr UINT_PTR ID_MENU_HELP = IDM_HELP;
static constexpr UINT_PTR ID_MENU_ABOUT = IDM_ABOUT;
static constexpr UINT_PTR ID_MENU_EXIT = IDM_EXIT;

static constexpr int COMBO_BOX_MAX_VISIBLE_ITEMS = 13;

/// Embedded files required by the Start-menu implementation.
constexpr StartPayloadEntry StartPayloadEntries[]{
    StartPayloadEntry{ IDR_START_PROXY, L"wincorlib.dll" },
    StartPayloadEntry{ IDR_START_TILES, L"PiloxStartTileData.dll" },
    StartPayloadEntry{ IDR_START_RUNTIME, L"PiloxStartRuntime.dll" },
    StartPayloadEntry{ IDR_START_UI, L"PiloxStartMenu.dll" },
    StartPayloadEntry{ IDR_START_JUMP, L"PiloxJumpView.dll" },
    StartPayloadEntry{ IDR_START_PRI, L"Resources.pri" },
    StartPayloadEntry{ IDR_START_OFFICE_LARGE, L"officehub150x150.png" },
    StartPayloadEntry{ IDR_START_OFFICE_SMALL, L"officehub71x71.png" },
    StartPayloadEntry{ IDR_START_ONENOTE_LARGE, L"onenote150x150.png" },
    StartPayloadEntry{ IDR_START_ONENOTE_SMALL, L"onenote71x71.png" },
    StartPayloadEntry{ IDR_START_FONT_MDL, L"mdl2bitlocker.ttf" },
    StartPayloadEntry{ IDR_START_FONT_SKYPE, L"mdl2surfacehub.ttf" }
};

/// Windows used by the controller, information forms and search.
HWND controllerWindow = nullptr;
static HWND informationOwner = nullptr;
static HWND searchWindow = nullptr;

/// Application icon, instance and print thread.
HICON trayIcon = nullptr;
static HINSTANCE hInstance = nullptr;
static HANDLE printThread = nullptr;

/// Shell notifications and requested application options.
UINT taskbarCreatedMessage = 0;
bool trayAdded = false;
bool disableSmoothScroll = true;
bool alwaysShowScrollBars = true;
bool showStartSettingsIcon = true;
bool alwaysShowStartFileLocation = true;
bool animateTrayChevron = true;
bool classicMicrophone = true;
bool startWithWindows = false;
bool startupRegistered = false;
bool startupPreferenceChanged = false;
bool allOptions = false;
bool automaticStartup = false;
static bool edgeInstalled = false;
static bool compactExplorer = false;
static bool blueTitle = false;

/// Information-form placement, process and printing flags.
static bool savePlacement = false;
static bool separateInformationProcess = false;
static bool informationClosing = false;
static bool printDialogOpen = false;

/// Last results of appearance, settings and shell operations.
HRESULT cornerError = S_OK;
HRESULT basicThemeError = S_OK;
HRESULT visualStylesError = S_OK;
HRESULT headerError = S_OK;
HRESULT dotFilesError = S_OK;
HRESULT settingsError = S_OK;
HRESULT startupError = S_OK;
HRESULT shellError = S_OK;
HRESULT startError = S_OK;
HRESULT switcherError = S_OK;
HRESULT explorerError = S_OK;
HRESULT compactExplorerError = S_OK;
HRESULT blueTitleError = S_OK;
HRESULT edgeError = S_OK;

/// Active print job and modern print dialog.
static PrintJob* activePrintJob = nullptr;
static ModernPrintDialog* modernPrint = nullptr;

/// Appearance preferences and controllers, in initialization order.
AppearanceSettings appearancePreferences;
CornerController cornerController;
BasicThemeController basicThemeController;
VisualStylesController visualStylesController;

/// The backup must outlive both controllers because their destructors can restore settings.
SettingsBackup settingsBackup;
ShellController shellController(settingsBackup);
StartMenuController startMenuController;
WindowSwitcherController windowSwitcherController;
ExplorerAppearanceController explorerAppearanceController;
SettingsForm settingsForm;
EdgeSettingsController edgeSettingsController(settingsBackup);
StartupRegistration startupRegistration;

/// Information forms, placement storage and print state, in initialization order.
static AboutForm aboutForm;
static HelpForm helpForm;
static AppSettings informationSettings;
static PersistWindowState helpWindowState;
static PersistWindowState aboutWindowState;
static InformationWordBreakState informationWordBreakState;
static std::wstring informationRegistryPath;
static InformationProcess informationProcess;
static FindForm find;
static PrintSettings printSettings;

/// Application, information-process and printing callbacks.
static HRESULT LoadStartupPreference(bool* pathChanged = nullptr);
static BOOL CALLBACK ApplyAppearanceWindow(HWND window, LPARAM parameter);
static AppearanceSettings ReadCurrentAppearance();
static HRESULT WriteStartupPreference(bool enabled);
static void SettingsLanguageChanged();
static bool RestoreInformationFindPlacement(HWND window);
static void PrintReport();

static PrintJob* ChooseReportPrinter(HWND owner, HWND edit, const wchar_t* title, PrintSettings& settings,
    wchar_t* error, int errorCapacity);

static bool PrintReportPages(PrintJob* job);
static DWORD WINAPI PrintDocument(void* parameter);
static void CompletePrint(PrintJob* job);
static void CompleteModernPrint(ModernPrintDialog* completed);
static LRESULT CALLBACK InformationProcessProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);

/// Returns the currently selected application language.
AppLanguage GetApplicationLanguage() {
    return appLanguage;
}

/// Returns a borrowed localized UI string in the current application language.
const wchar_t* T(TextId id) {
    return GetLocalizedText(appLanguage, id);
}

/// Recognizes the approved /all, -all, /startup and -startup options.
static bool ParseCommandLineOptions(int count, const wchar_t* const* arguments, CommandLineOptions& options) {
    options = CommandLineOptions{};
    for (int index = 1; index < count; ++index) {
        if (lstrcmpiW(arguments[index], L"/all") == 0 || lstrcmpiW(arguments[index], L"-all") == 0) {
            options.all = true;
        } else if (lstrcmpiW(arguments[index], L"/startup") == 0
                || lstrcmpiW(arguments[index], L"-startup") == 0) {
            options.startup = true;
        } else {
            return false;
        }
    }
    return true;
}

/// Returns the first recorded failure among the active appearance features and settings.
static OperationError GetOperationError() {
    if (FAILED(cornerError)) {
        return OperationError{ cornerError, TXT_SHARP_CORNERS };
    }
    if (FAILED(basicThemeError)) {
        return OperationError{ basicThemeError, TXT_BASIC_THEME };
    }
    if (FAILED(visualStylesError)) {
        return OperationError{ visualStylesError, TXT_NATIVE_STYLES };
    }
    if (FAILED(dotFilesError)) {
        return OperationError{ dotFilesError, TXT_HIDE_DOTFILES };
    }
    if (FAILED(headerError)) {
        return OperationError{ headerError, TXT_VISUAL_STYLES_GROUP };
    }
    if (FAILED(shellError)) {
        return OperationError{ shellError, TXT_TASKBAR_TAB };
    }
    HRESULT explorerMenusError = visualStylesController.GetExplorerMenusError();
    if (FAILED(explorerMenusError)) {
        return OperationError{ explorerMenusError, TXT_CLASSIC_EXPLORER };
    }
    if (FAILED(startError)) {
        return OperationError{ startError, TXT_COMPACT_START };
    }
    if (FAILED(switcherError)) {
        return OperationError{ switcherError, TXT_CLASSIC_SWITCHER };
    }
    if (FAILED(explorerError)) {
        return OperationError{ explorerError, TXT_HIDE_EXPLORER_TITLE_ICON };
    }
    if (FAILED(compactExplorerError)) {
        return OperationError{ compactExplorerError, TXT_COMPACT_EXPLORER };
    }
    if (FAILED(blueTitleError)) {
        return OperationError{ blueTitleError, TXT_BLUE_TITLE };
    }
    if (FAILED(edgeError)) {
        return OperationError{ edgeError, TXT_EDGE_TAB };
    }
    return OperationError{ settingsError, TXT_SETTINGS };
}

/// Adds or updates the native notification-area icon with the fixed Pilox tooltip.
static void UpdateTray() {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = controllerWindow;
    data.uID = 1;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = TrayMessage;
    data.hIcon = trayIcon;
    wcscpy_s(data.szTip, L"Pilox");
    if (!trayAdded) {
        trayAdded = Shell_NotifyIconW(NIM_ADD, &data) != FALSE;
        if (trayAdded) {
            data.uVersion = NOTIFYICON_VERSION_4;
            Shell_NotifyIconW(NIM_SETVERSION, &data);
        }
    } else {
        Shell_NotifyIconW(NIM_MODIFY, &data);
    }
}

/// Reports an operation failure through the notification-area icon.
static void ShowError(const wchar_t* action, HRESULT result) {
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = controllerWindow;
    data.uID = 1;
    data.uFlags = NIF_INFO;
    wcscpy_s(data.szInfoTitle, L"Pilox");
    wchar_t systemMessage[256]{};
    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr,
        static_cast<DWORD>(result), 0, systemMessage, ARRAYSIZE(systemMessage), nullptr);
    data.dwInfoFlags = NIIF_WARNING;
    if (result == ShellHookPausedStatus) {
        wcsncpy_s(data.szInfo, T(TXT_SHELL_HOOK_PAUSED), _TRUNCATE);
    } else {
        swprintf_s(data.szInfo, L"%s\n0x%08lX\n%.160s", action, result, systemMessage);
    }
    OutputDebugStringW(data.szInfo);
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

/// Updates the sharp-corner preference and starts or stops corner management.
static void SetEnabled(bool enabled) {
    appearancePreferences.sharpCorners = enabled;
    if (enabled) {
        DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_DEFAULT;
        cornerError = DwmGetWindowAttribute(controllerWindow, DWMWA_WINDOW_CORNER_PREFERENCE, &preference,
            sizeof(preference));
        if (SUCCEEDED(cornerError)) {
            cornerError = cornerController.Start();
            if (SUCCEEDED(cornerError)) {
                cornerError = cornerController.GetLastError();
            }
        }
    } else {
        cornerError = cornerController.Stop();
    }
    UpdateTray();
    if (FAILED(cornerError)) {
        ShowError(T(TXT_SHARP_CORNERS), cornerError);
    }
}

/// Selects the requested caption-only appearance and applies the current preferences.
static void SetWindowHeaderStyle(WindowHeaderStyle style) {
    appearancePreferences.headerStyle = style;
    headerError = visualStylesController.SetHeaderStyle(controllerWindow, style);
    UpdateTray();
    if (FAILED(headerError)) {
        ShowError(T(TXT_VISUAL_STYLES_GROUP), headerError);
    }
}

/// Updates the Windows Basic frame preference and applies the current preferences.
static void SetBasicThemeEnabled(bool enabled) {
    appearancePreferences.basicFrames = enabled;
    if (enabled) {
        SetWindowHeaderStyle(WindowHeaderStyle::System);
        if (FAILED(headerError)) {
            basicThemeError = headerError;
            return;
        }
        basicThemeError = basicThemeController.Start();
        if (SUCCEEDED(basicThemeError)) {
            basicThemeError = basicThemeController.GetLastError();
        }
    } else {
        basicThemeError = basicThemeController.Stop();
    }
    UpdateTray();
    if (FAILED(basicThemeError)) {
        ShowError(T(TXT_BASIC_THEME), basicThemeError);
    }
}

/// Selects the requested experimental visual-style mode and applies supported preferences.
static void SetVisualStylesDisabled(bool disabled, ClassicMode mode = ClassicMode::Standard) {
    appearancePreferences.classic = disabled;
    if (disabled) {
        appearancePreferences.headerStyle = WindowHeaderStyle::System;
    }
    appearancePreferences.windows2000 = disabled && mode != ClassicMode::Standard;
    appearancePreferences.windows2000Controls = disabled && mode == ClassicMode::Windows2000Controls;
    if (disabled) {
        visualStylesError = visualStylesController.Start(controllerWindow, mode);
    } else {
        visualStylesError = visualStylesController.Stop();
    }
    if (basicThemeController.IsRunning()) {
        basicThemeController.Refresh();
    }
    shellError = shellController.RefreshFonts();
    UpdateTray();
    if (FAILED(visualStylesError)) {
        ShowError(T(TXT_NATIVE_STYLES), visualStylesError);
    }
}

/// Updates dot-file filtering and records its activation result.
static void SetDotFilesHidden(bool enabled) {
    appearancePreferences.hideDotFiles = enabled;
    dotFilesError = visualStylesController.SetDotFilesHidden(controllerWindow, enabled);
    UpdateTray();
    if (FAILED(dotFilesError)) {
        ShowError(T(TXT_HIDE_DOTFILES), dotFilesError);
    }
}

/// Updates compact taskbar and volume preferences and applies the current appearance settings.
static void SetCompactTaskbar(bool enabled, bool classicVolume = shellController.UsesClassicVolume()) {
    appearancePreferences.compactTaskbar = enabled;
    appearancePreferences.classicVolume = classicVolume;
    cornerController.SetShellOwnership(enabled, startMenuController.IsEnabled());
    cornerError = cornerController.GetLastError();
    shellError = shellController.SetEnabled(controllerWindow, ShellMessage, enabled,
        shellController.UsesClassicExplorer(), classicVolume);
    UpdateTray();
    if (FAILED(shellError)) {
        ShowError(T(TXT_TASKBAR_TAB), shellError);
    }
}

/// Updates the compact Start-menu preference and applies the current preferences.
static void SetCompactStart(bool enabled) {
    appearancePreferences.compactStart = enabled;
    startError = startMenuController.SetEnabled(enabled);
    cornerController.SetShellOwnership(shellController.UsesCompactTaskbar(), enabled);
    cornerError = cornerController.GetLastError();
    UpdateTray();
    if (FAILED(startError)) {
        ShowError(T(TXT_COMPACT_START), startError);
    }
}

/// Updates the Windows 10-style switcher preference and applies the current preferences.
static void SetClassicSwitcher(bool enabled) {
    appearancePreferences.classicSwitcher = enabled;
    switcherError = windowSwitcherController.SetEnabled(enabled);
    UpdateTray();
    if (FAILED(switcherError)) {
        ShowError(T(TXT_CLASSIC_SWITCHER), switcherError);
    }
}

/// Updates the Explorer context-menu preference and applies the current preferences.
static void SetClassicExplorer(bool enabled) {
    appearancePreferences.classicExplorer = enabled;
    shellError = shellController.SetEnabled(controllerWindow, ShellMessage,
        shellController.UsesCompactTaskbar(), enabled, shellController.UsesClassicVolume());
    if (SUCCEEDED(shellError)) {
        shellError = visualStylesController.SetExplorerMenus(controllerWindow, enabled);
    }
    UpdateTray();
    if (FAILED(shellError)) {
        ShowError(T(TXT_CLASSIC_EXPLORER), shellError);
    }
}

/// Updates the Explorer title-and-icon preference and applies the current preferences.
static void SetExplorerTitleHidden(bool enabled) {
    appearancePreferences.hideExplorerTitleIcon = enabled;
    explorerError = explorerAppearanceController.SetEnabled(enabled);
    UpdateTray();
    if (FAILED(explorerError)) {
        ShowError(T(TXT_HIDE_EXPLORER_TITLE_ICON), explorerError);
    }
}

/// Returns the currently selected appearance preferences.
static AppearanceSettings ReadCurrentAppearance() {
    AppearanceSettings settings{
        cornerController.IsRunning(),
        basicThemeController.IsRunning(),
        visualStylesController.IsRunning(),
        visualStylesController.AreDotFilesHidden(),
        visualStylesController.UsesWindows2000Caption(),
        visualStylesController.UsesWindows2000Controls(),
        shellController.UsesCompactTaskbar(),
        startMenuController.IsEnabled(),
        windowSwitcherController.IsEnabled(),
        shellController.UsesClassicExplorer(),
        shellController.UsesClassicVolume(),
        disableSmoothScroll,
        explorerAppearanceController.IsEnabled(),
        alwaysShowScrollBars,
        showStartSettingsIcon,
        alwaysShowStartFileLocation,
        animateTrayChevron,
        classicMicrophone,
        visualStylesController.GetHeaderStyle()
    };
    settings.squareEdgeContent = edgeSettingsController.HasSquareContent();
    settings.simplifyEdge = edgeSettingsController.IsSimplified();
    settings.keepEdgeWindowOpen = edgeSettingsController.KeepsWindowOpen();
    settings.compactExplorer = compactExplorer;
    settings.blueTitle = blueTitle;
    return settings;
}

/// Returns whether application settings currently use XML storage.
static bool ReadXmlPreference() {
    return SettingsUseXml(SettingsPath) != FALSE;
}

/// Switches the settings backend according to the requested XML preference.
static HRESULT WriteXmlPreference(bool enabled) {
    HRESULT result = SetSettingsXml(enabled);
    if (FAILED(result)) {
        ShowError(T(TXT_OPERATION_FAILED), result);
    }
    return result;
}

/// Exports the current application settings to the selected XML file.
static HRESULT ExportPreferences(const wchar_t* path) {
    return ExportSettingsXml(path);
}

/// Closes Settings before replacing its stored preferences through import.
static void CloseSettingsForImport() {
    settingsForm.Close();
}

/// Imports the selected XML file and reloads the application preferences.
static HRESULT ImportPreferences(const wchar_t* path, bool useXml) {
    HRESULT result = ImportSettingsXml(path, useXml, CloseSettingsForImport);
    if (FAILED(result)) {
        return result;
    }
    AppearanceSettings imported;
    result = LoadAppearanceSettings(SettingsPath, imported);
    if (FAILED(result)) {
        return result;
    }
    appearancePreferences = imported;
    LoadApplicationLanguage();
    result = LoadStartupPreference();
    SettingsLanguageChanged();
    return result;
}

/// Returns the requested Windows startup preference.
static bool ReadStartupPreference() {
    return startWithWindows;
}

/// Reads startup registration and detects when the registered executable path changed.
static HRESULT LoadStartupPreference(bool* pathChanged) {
    bool changed = false;
    startupError = startupRegistration.Read(startupRegistered, &changed);
    if (pathChanged) {
        *pathChanged = changed;
    }
    if (FAILED(startupError)) {
        OutputDebugStringW(L"Pilox could not read its Windows startup registration.\r\n");
    }
    startWithWindows = startupRegistered;
    if (changed) {
        return WriteStartupPreference(false);
    }
    DWORD preference = 0;
    DWORD bytes = sizeof(preference);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, SettingsPath, L"StartWithWindows",
        RRF_RT_REG_DWORD, nullptr, &preference, &bytes);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_FALSE;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    if (bytes != sizeof(preference) || preference > 1) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    startWithWindows = preference != 0;
    return S_OK;
}

/// Stores and applies the requested Windows startup registration.
static HRESULT WriteStartupPreference(bool enabled) {
    DWORD value = enabled ? 1 : 0;
    LSTATUS result = WriteSettingsValue(SettingsPath, L"StartWithWindows", REG_DWORD, &value, sizeof(value));
    if (result == ERROR_SUCCESS) {
        startWithWindows = enabled;
        startupPreferenceChanged = true;
    } else {
        ShowError(T(TXT_OPERATION_FAILED), HRESULT_FROM_WIN32(result));
    }
    return HRESULT_FROM_WIN32(result);
}

/// Applies a pending change to the Windows startup registration.
static void ApplyStartupPreference() {
    if (startupPreferenceChanged || startWithWindows != startupRegistered || FAILED(startupError)) {
        startupError = startupRegistration.SetEnabled(startWithWindows, allOptions);
        if (SUCCEEDED(startupError)) {
            startupRegistered = startWithWindows;
            startupPreferenceChanged = false;
        } else {
            ShowError(T(TXT_START_WITH_WINDOWS), startupError);
        }
    }
}

/// Posts a request to apply saved appearance settings outside the Settings command handler.
static void QueueAppearanceActivation() {
    if (!PostMessageW(controllerWindow, ControlMessage, ApplyPreferencesCommand, 0)) {
        ShowError(T(TXT_OPERATION_FAILED), HRESULT_FROM_WIN32(GetLastError()));
    }
}

/// Loads saved preferences and filters the runtime values against supported features.
static AppearanceSettings ReadAppearancePreferences() {
    return appearancePreferences;
}

/// Stores the current appearance preferences and records a storage failure.
static void StoreAppearance() {
    settingsError = SaveAppearanceSettings(SettingsPath, appearancePreferences);
    settingsForm.Refresh();
    UpdateTray();
    if (FAILED(settingsError)) {
        ShowError(T(TXT_SETTINGS), settingsError);
    }
}

/// Saves the supplied preferences independently of subsequent feature activation.
static HRESULT SaveAppearancePreferences(const AppearanceSettings& settings) {
    settingsError = SaveAppearanceSettings(SettingsPath, settings);
    if (FAILED(settingsError)) {
        ShowError(T(TXT_SETTINGS), settingsError);
        return settingsError;
    }
    appearancePreferences = settings;
    return S_OK;
}

/// Applies each option independently and tracks which settings the timer should enforce.
static void ApplyShellAppearance(bool compact, bool blue) {
    compactExplorer = compact;
    blueTitle = blue;
    blueTitleError = settingsBackup.ApplyAppearance(SettingsGroup::Title, blue);
    compactExplorerError = settingsBackup.ApplyAppearance(SettingsGroup::Explorer, compact);
}

/// Applies the saved browser options only while Edge is installed.
static void ApplyEdgePreferences(const AppearanceSettings& requested, bool installed) {
    edgeInstalled = installed;
    settingsForm.SetEdgeInstalled(installed);
    bool square = installed && requested.squareEdgeContent;
    bool simplify = installed && requested.simplifyEdge;
    bool keepOpen = installed && requested.keepEdgeWindowOpen;
    edgeError = edgeSettingsController.SetEnabled(square, simplify, keepOpen);
    if (!installed || SUCCEEDED(edgeError)) {
        HRESULT hookResult = visualStylesController.SetEdgeOptions(controllerWindow, simplify, keepOpen,
            square);
        if (SUCCEEDED(edgeError)) {
            edgeError = hookResult;
        }
    }
}

/// Applies supported preferences to each feature controller and updates recorded failures.
static void ApplyAppearancePreferences() {
    AppearanceSettings requested = appearancePreferences;
    AppearanceSettings settings = AvailableAppearanceSettings(requested, IsWindows11(), allOptions,
        IsWindows8OrLater());
    AppearanceSettings current = ReadCurrentAppearance();
    bool startPreferencesChanged = current.alwaysShowScrollBars != settings.alwaysShowScrollBars
        || current.showStartSettingsIcon != settings.showStartSettingsIcon
        || current.alwaysShowStartFileLocation != settings.alwaysShowStartFileLocation;
    alwaysShowScrollBars = settings.alwaysShowScrollBars;
    showStartSettingsIcon = settings.showStartSettingsIcon;
    alwaysShowStartFileLocation = settings.alwaysShowStartFileLocation;
    if (current.classic != settings.classic
            || current.windows2000 != settings.windows2000
            || current.windows2000Controls != settings.windows2000Controls) {
        ClassicMode mode = ClassicMode::Standard;
        if (settings.windows2000Controls) {
            mode = ClassicMode::Windows2000Controls;
        } else if (settings.windows2000) {
            mode = ClassicMode::Windows2000;
        }
        SetVisualStylesDisabled(settings.classic, mode);
    }
    if (current.basicFrames != settings.basicFrames) {
        SetBasicThemeEnabled(settings.basicFrames);
    }
    if (current.sharpCorners != settings.sharpCorners) {
        SetEnabled(settings.sharpCorners);
    }
    if (current.headerStyle != settings.headerStyle) {
        SetWindowHeaderStyle(settings.headerStyle);
    }
    if (current.hideDotFiles != settings.hideDotFiles) {
        SetDotFilesHidden(settings.hideDotFiles);
    }
    if (current.compactTaskbar != settings.compactTaskbar
            || current.classicVolume != settings.classicVolume) {
        SetCompactTaskbar(settings.compactTaskbar, settings.classicVolume);
    }
    if (current.compactStart != settings.compactStart) {
        SetCompactStart(settings.compactStart);
    }
    if (current.classicSwitcher != settings.classicSwitcher) {
        SetClassicSwitcher(settings.classicSwitcher);
    }
    if (current.classicExplorer != settings.classicExplorer) {
        SetClassicExplorer(settings.classicExplorer);
    }
    if (current.compactExplorer != settings.compactExplorer || current.blueTitle != settings.blueTitle) {
        ApplyShellAppearance(settings.compactExplorer, settings.blueTitle);
        if (FAILED(compactExplorerError)) {
            ShowError(T(TXT_COMPACT_EXPLORER), compactExplorerError);
        }
        if (FAILED(blueTitleError)) {
            ShowError(T(TXT_BLUE_TITLE), blueTitleError);
        }
    }
    if (current.hideExplorerTitleIcon != settings.hideExplorerTitleIcon) {
        SetExplorerTitleHidden(settings.hideExplorerTitleIcon);
    }
    animateTrayChevron = settings.animateTrayChevron;
    classicMicrophone = settings.classicMicrophone;
    disableSmoothScroll = settings.disableSmoothScroll;
    ApplyEdgePreferences(settings, EdgeSettingsController::IsInstalled());
    UpdateTray();
    if (current.animateTrayChevron != settings.animateTrayChevron
            || current.classicMicrophone != settings.classicMicrophone) {
        shellError = shellController.RefreshFonts();
    }
    if (startPreferencesChanged
            && current.compactStart
            && settings.compactStart
            && !PostMessageW(controllerWindow, ControlMessage, ReloadStartCommand, 0)) {
        startError = HRESULT_FROM_WIN32(GetLastError());
    }
    ApplyStartupPreference();
    appearancePreferences = requested;
}

/// Refreshes localized windows and the manually launched download-progress message.
static void SettingsLanguageChanged() {
    shellController.SetDownloadMessage(automaticStartup ? nullptr : T(TXT_DOWNLOADING_FILES));
    RefreshInformationWindows();
    shellError = shellController.RefreshFonts();
    UpdateTray();
}

/// Initializes and opens the application's Settings dialog.
static void ShowSettings() {
    HRESULT result = settingsForm.Show();
    if (FAILED(result)) {
        ShowError(T(TXT_OPERATION_FAILED), result);
    }
}

/// Applies the current appearance controllers to an enumerated window.
static BOOL CALLBACK ApplyAppearanceWindow(HWND window, LPARAM parameter) {
    UNREFERENCED_PARAMETER(parameter);
    if (visualStylesController.IsRunning()
            || visualStylesController.AreDotFilesHidden()
            || visualStylesController.GetHeaderStyle() != WindowHeaderStyle::System) {
        visualStylesController.Apply(window);
    }
    if (basicThemeController.IsRunning()) {
        basicThemeController.Apply(window);
    }
    if (cornerController.IsRunning()) {
        cornerController.Apply(window);
    }
    return TRUE;
}

/// Initializes settings, feature controllers and their initial activation.
static void InitializeAppearance(const AppearanceSettings& requested) {
    shellController.SetDownloadMessage(automaticStartup ? nullptr : T(TXT_DOWNLOADING_FILES));
    appearancePreferences = requested;
    AppearanceSettings settings = AvailableAppearanceSettings(requested, IsWindows11(), allOptions,
        IsWindows8OrLater());
    alwaysShowScrollBars = settings.alwaysShowScrollBars;
    showStartSettingsIcon = settings.showStartSettingsIcon;
    alwaysShowStartFileLocation = settings.alwaysShowStartFileLocation;
    animateTrayChevron = settings.animateTrayChevron;
    classicMicrophone = settings.classicMicrophone;
    disableSmoothScroll = settings.disableSmoothScroll;
    ApplyShellAppearance(settings.compactExplorer, settings.blueTitle);
    ApplyEdgePreferences(settings, EdgeSettingsController::IsInstalled());
    if (settings.classic) {
        ClassicMode mode = ClassicMode::Standard;
        if (settings.windows2000Controls) {
            mode = ClassicMode::Windows2000Controls;
        } else if (settings.windows2000) {
            mode = ClassicMode::Windows2000;
        }
        visualStylesError = visualStylesController.Start(controllerWindow, mode, false);
    }
    if (settings.hideDotFiles) {
        dotFilesError = visualStylesController.SetDotFilesHidden(controllerWindow, true, false);
    }
    if (settings.basicFrames) {
        basicThemeError = basicThemeController.Start(false);
    }
    headerError = visualStylesController.SetHeaderStyle(controllerWindow, settings.headerStyle, false);
    cornerController.SetShellOwnership(settings.compactTaskbar, settings.compactStart);
    if (settings.sharpCorners) {
        cornerError = cornerController.Start(false);
    }
    shellError = shellController.SetEnabled(controllerWindow, ShellMessage, settings.compactTaskbar,
        settings.classicExplorer, settings.classicVolume, automaticStartup);
    if (SUCCEEDED(shellError)) {
        shellError = visualStylesController.SetExplorerMenus(controllerWindow, settings.classicExplorer);
    }
    if (settings.compactStart) {
        startError = startMenuController.SetEnabled(true, automaticStartup);
    } else {
        startError = startMenuController.Recover();
    }
    if (settings.classicSwitcher) {
        switcherError = windowSwitcherController.SetEnabled(true);
    }
    if (settings.hideExplorerTitleIcon) {
        explorerError = explorerAppearanceController.SetEnabled(true);
    } else {
        explorerError = explorerAppearanceController.Recover();
    }
    HRESULT result = EnumWindows(ApplyAppearanceWindow, 0) ? S_OK : HRESULT_FROM_WIN32(GetLastError());
    if (visualStylesController.AreDotFilesHidden()) {
        dotFilesError = visualStylesController.GetDotFilesError();
    }
    if (visualStylesController.IsRunning()) {
        visualStylesController.Refresh();
        visualStylesError = visualStylesController.GetLastError();
    }
    if (basicThemeController.IsRunning()) {
        basicThemeError = basicThemeController.GetLastError();
    }
    if (cornerController.IsRunning()) {
        cornerError = cornerController.GetLastError();
    }
    UpdateTray();
    TextId action = TXT_WINDOWS_TAB;
    if (SUCCEEDED(result)) {
        OperationError error = GetOperationError();
        result = error.result;
        action = error.action;
    }
    if (FAILED(result)) {
        ShowError(T(action), result);
    }
}

/// Displays the native notification-area menu and dispatches its selected command.
static void ShowMenu() {
    HMENU menu = BuildTrayMenu();
    if (menu == nullptr) {
        return;
    }
    POINT point{};
    GetCursorPos(&point);
    SetForegroundWindow(controllerWindow);
    UINT command = TrackPopupMenuEx(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
        point.x, point.y, controllerWindow, nullptr);
    PostMessageW(controllerWindow, WM_NULL, 0, 0);
    DestroyMenu(menu);
    if (command == IDM_SETTINGS) {
        ShowSettings();
    } else if (command == IDM_HELP || command == IDM_ABOUT) {
        ShowInformationWindow(command == IDM_HELP);
    } else if (command == IDM_EXIT) {
        PostMessageW(controllerWindow, WM_CLOSE, 0, 0);
    }
}

/// Checks whether a controller command is applicable on the current Windows version.
static bool IsAppearanceCommandSupported(WPARAM command) {
    if (command == ApplyCommand
            || command == CompactTaskbarCommand
            || command == CompactStartCommand
            || command == ClassicSwitcherCommand
            || command == ClassicExplorerCommand
            || command == ReloadStartCommand) {
        return IsWindows11();
    }
    if (command == BasicThemeCommand
            || command == HideDotFilesCommand
            || command == DisableVisualStylesCommand
            || command == Windows2000Command
            || command == Windows2000ControlsCommand) {
        return IsWindows8OrLater();
    }
    return true;
}

/// Refreshes feature controllers, reports a newly observed failure and updates the tray icon.
static void RefreshAppearance(UINT message) {
    OperationError previousError = GetOperationError();
    visualStylesController.RefreshHosts();
    startError = startMenuController.Refresh(message == WM_TIMER);
    switcherError = windowSwitcherController.Refresh();
    bool installed = EdgeSettingsController::IsInstalled();
    if (edgeInstalled != installed) {
        ApplyEdgePreferences(appearancePreferences, installed);
    } else if (installed) {
        edgeError = edgeSettingsController.Refresh();
        if (SUCCEEDED(edgeError)) {
            edgeError = visualStylesController.GetEdgeError();
        }
    }
    if (message == WM_TIMER) {
        if (compactExplorer) {
            compactExplorerError = settingsBackup.ApplyAppearance(SettingsGroup::Explorer, true);
        }
        if (blueTitle) {
            blueTitleError = settingsBackup.ApplyAppearance(SettingsGroup::Title, true);
        }
        explorerError = explorerAppearanceController.GetLastError();
    } else {
        explorerError = explorerAppearanceController.Refresh();
    }
    if (message != WM_TIMER) {
        shellError = shellController.RefreshFonts();
    } else if (shellController.IsEnabled()) {
        shellError = shellController.Refresh();
    }
    if (visualStylesController.AreDotFilesHidden()) {
        dotFilesError = visualStylesController.GetDotFilesError();
    }
    if (cornerController.IsRunning()) {
        cornerController.Refresh();
        cornerError = cornerController.GetLastError();
    }
    if (basicThemeController.IsRunning()) {
        basicThemeController.Refresh();
        basicThemeError = basicThemeController.GetLastError();
    }
    if (visualStylesController.GetHeaderStyle() != WindowHeaderStyle::System) {
        headerError = visualStylesController.GetHeaderError();
    }
    if (visualStylesController.IsRunning()
            || visualStylesController.GetHeaderStyle() != WindowHeaderStyle::System) {
        visualStylesController.Refresh();
        visualStylesError = visualStylesController.GetLastError();
    }
    OperationError error = GetOperationError();
    if (FAILED(error.result)
            && (error.result != previousError.result || error.action != previousError.action)) {
        ShowError(T(error.action), error.result);
    }
    UpdateTray();
}

/// Stops the refresh timer, removes the tray icon and ends the controller message loop.
static void HandleControllerDestroy(HWND window) {
    KillTimer(window, RefreshTimer);
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = window;
    data.uID = 1;
    Shell_NotifyIconW(NIM_DELETE, &data);
    trayAdded = false;
    PostQuitMessage(0);
}

/// Dispatches tray commands, settings activation, system changes and controller shutdown.
static LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (taskbarCreatedMessage && message == taskbarCreatedMessage) {
        trayAdded = false;
        shellError = shellController.ExplorerRestarted();
        UpdateTray();
        if (FAILED(shellError)) {
            ShowError(T(TXT_TASKBAR_TAB), shellError);
        }
        return 0;
    }
    switch (message) {
        case TrayMessage:
            if (LOWORD(lParam) == NIN_BALLOONUSERCLICK && shellController.IsPaused()) {
                int choice = MessageBoxW(controllerWindow, T(TXT_SHELL_HOOK_PAUSED), PRODUCT_NAME,
                    MB_RETRYCANCEL | MB_ICONWARNING | MB_DEFBUTTON2);
                if (choice == IDRETRY) {
                    shellError = shellController.Retry();
                    if (FAILED(shellError)) {
                        ShowError(T(TXT_TASKBAR_TAB), shellError);
                    }
                    UpdateTray();
                }
            } else if (LOWORD(lParam) == WM_CONTEXTMENU) {
                ShowMenu();
            }
            return 0;
        case ShellMessage:
            shellError = shellController.HandleNotification(wParam, lParam);
            settingsForm.Refresh();
            UpdateTray();
            if (FAILED(shellError)) {
                ShowError(T(TXT_TASKBAR_TAB), shellError);
            }
            return 0;
        case WM_SETTINGCHANGE:
            shellError = shellController.RefreshFonts();
            return DefWindowProcW(window, message, wParam, lParam);
        case ControlMessage:
            if (!IsAppearanceCommandSupported(wParam)) {
                return 0;
            }
            if (wParam == AllOptionsCommand) {
                allOptions = lParam != 0;
                settingsForm.SetAllOptions(allOptions);
                ApplyAppearancePreferences();
            } else if (wParam == ReloadStartupCommand) {
                HRESULT loaded = LoadStartupPreference();
                if (FAILED(loaded)) {
                    ShowError(T(TXT_START_WITH_WINDOWS), loaded);
                }
                settingsForm.Refresh();
            } else if (wParam == SettingsCommand) {
                ShowSettings();
            } else if (wParam == ApplyPreferencesCommand) {
                ApplyAppearancePreferences();
            } else if (wParam == ReloadStartCommand) {
                startError = startMenuController.Restart();
                UpdateTray();
                if (FAILED(startError)) {
                    ShowError(T(TXT_COMPACT_START), startError);
                }
            } else if (wParam == ExitCommand) {
                PostMessageW(window, WM_CLOSE, 0, 0);
            } else if (wParam == RestoreCommand) {
                SetCompactStart(false);
                SetClassicSwitcher(false);
                SetClassicExplorer(false);
                appearancePreferences.compactExplorer = false;
                appearancePreferences.blueTitle = false;
                SetExplorerTitleHidden(false);
                SetCompactTaskbar(false);
                SetWindowHeaderStyle(WindowHeaderStyle::System);
                SetDotFilesHidden(false);
                SetVisualStylesDisabled(false);
                SetEnabled(false);
                SetBasicThemeEnabled(false);
                ApplyShellAppearance(false, false);
            } else if (wParam == CompactTaskbarCommand || wParam == RestoreTaskbarCommand) {
                SetCompactTaskbar(wParam == CompactTaskbarCommand);
            } else if (wParam == CompactStartCommand || wParam == RestoreStartCommand) {
                SetCompactStart(wParam == CompactStartCommand);
            } else if (wParam == ClassicSwitcherCommand || wParam == RestoreSwitcherCommand) {
                SetClassicSwitcher(wParam == ClassicSwitcherCommand);
            } else if (wParam == ClassicExplorerCommand || wParam == RestoreExplorerCommand) {
                SetClassicExplorer(wParam == ClassicExplorerCommand);
            } else if (wParam == BasicThemeCommand || wParam == RestoreThemeCommand) {
                SetBasicThemeEnabled(wParam == BasicThemeCommand);
            } else if (wParam == DisableVisualStylesCommand || wParam == RestoreVisualStylesCommand) {
                appearancePreferences.classic = false;
                if (wParam == DisableVisualStylesCommand) {
                    appearancePreferences.basicFrames = false;
                    appearancePreferences.headerStyle = WindowHeaderStyle::Unthemed;
                } else if (appearancePreferences.headerStyle == WindowHeaderStyle::Unthemed) {
                    appearancePreferences.headerStyle = WindowHeaderStyle::System;
                }
                ApplyAppearancePreferences();
            } else if (wParam == Windows2000Command) {
                if (allOptions) {
                    SetVisualStylesDisabled(true, ClassicMode::Windows2000);
                }
            } else if (wParam == Windows2000ControlsCommand) {
                if (allOptions) {
                    SetVisualStylesDisabled(true, ClassicMode::Windows2000Controls);
                }
            } else if (wParam == HideDotFilesCommand || wParam == ShowDotFilesCommand) {
                SetDotFilesHidden(wParam == HideDotFilesCommand);
            } else {
                SetEnabled(true);
            }
            if (wParam != ExitCommand
                    && wParam != SettingsCommand
                    && wParam != ApplyPreferencesCommand
                    && wParam != AllOptionsCommand
                    && wParam != ReloadStartupCommand) {
                StoreAppearance();
            }
            return 0;
        case WM_TIMER:
        case WM_SYSCOLORCHANGE:
        case WM_DWMCOLORIZATIONCOLORCHANGED:
        case WM_DWMCOMPOSITIONCHANGED:
        case WM_THEMECHANGED:
        case WM_DISPLAYCHANGE:
            RefreshAppearance(message);
            return 0;
        case WM_HELP:
            ShowInformationWindow(true);
            return 0;
        case WM_QUERYENDSESSION:
            return TRUE;
        case WM_ENDSESSION:
            if (wParam) {
                settingsForm.Close();
                edgeSettingsController.Stop();
                startMenuController.Stop();
                windowSwitcherController.Stop();
                explorerAppearanceController.Stop();
                shellController.Stop();
                visualStylesController.StopAll();
                basicThemeController.Stop();
                cornerController.Stop();
                ApplyShellAppearance(false, false);
            }
            return 0;
        case WM_CLOSE:
            if (!settingsForm.RequestClose()) {
                return 0;
            }
            ApplyStartupPreference();
            CloseInformationWindows();
            edgeError = edgeSettingsController.Stop();
            startError = startMenuController.Stop();
            switcherError = windowSwitcherController.Stop();
            explorerError = explorerAppearanceController.Stop();
            shellError = shellController.Stop();
            visualStylesError = visualStylesController.StopAll();
            basicThemeError = basicThemeController.Stop();
            cornerError = cornerController.Stop();
            ApplyShellAppearance(false, false);
            if (OperationError error = GetOperationError(); FAILED(error.result)) {
                ShowError(T(error.action), error.result);
            }
            DestroyWindow(window);
            return 0;
        case WM_DESTROY:
            HandleControllerDestroy(window);
            return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

/// Returns the text control belonging to the current information-form search target.
static HWND TextTarget() {
    if (searchWindow == nullptr || !IsWindow(searchWindow)) {
        return nullptr;
    }
    return GetDlgItem(searchWindow, ID_INFO_TEXT);
}

/// Changes the active information form and points the Find form at its text control.
static void UpdateFindTarget(HWND window) {
    searchWindow = window;
    find.SetTarget(TextTarget());
}

/// Routes Help, Find, Print and Page Setup commands to the active information form.
static bool HandleInformationCommand(HWND window, int command) {
    if (command == ID_HELP_CONTENTS) {
        ShowInformationWindow(true);
        return true;
    }
    if (command != ID_EDIT_FIND
            && command != ID_EDIT_FIND_NEXT
            && command != ID_EDIT_FIND_PREVIOUS
            && command != ID_FILE_PRINT
            && command != ID_FILE_PAGE_SETUP) {
        return false;
    }
    UpdateFindTarget(window);
    if (command == ID_EDIT_FIND) {
        find.Show(window);
    } else if (command == ID_EDIT_FIND_NEXT || command == ID_EDIT_FIND_PREVIOUS) {
        find.FindNext(window, command == ID_EDIT_FIND_PREVIOUS);
    } else if (command == ID_FILE_PRINT) {
        PrintReport();
    } else {
        wchar_t error[512] = {};
        if (!printSettings.PageSetup(window, T(TXT_PAGE_SETUP_FAILED), error, ARRAYSIZE(error)) && *error) {
            MessageBoxW(window, error, PRODUCT_NAME, MB_OK | MB_ICONERROR);
        }
    }
    return true;
}

/// Tracks the active information form and forwards its search and print commands.
static LRESULT CALLBACK InformationFormSubclassProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
        UINT_PTR subclassId, DWORD_PTR referenceData) {
    UNREFERENCED_PARAMETER(referenceData);
    if (message == findVisibilityChangedMessage || message == findMatchMessage) {
        return SendMessageW(informationOwner, message, wParam, lParam);
    }
    if (message == WM_ACTIVATE && LOWORD(wParam) != WA_INACTIVE) {
        UpdateFindTarget(window);
    }
    if (message == WM_COMMAND && HandleInformationCommand(window, LOWORD(wParam))) {
        return 0;
    }
    if (message == WM_HELP) {
        ShowInformationWindow(true);
        return 0;
    }
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, InformationFormSubclassProc, subclassId);
        LRESULT result = DefSubclassProc(window, message, wParam, lParam);
        if (searchWindow == window) {
            HWND next = GetInformationWindow(true);
            if (next == nullptr) {
                next = GetInformationWindow(false);
            }
            UpdateFindTarget(next);
        }
        if (!GetInformationWindow(true) && !GetInformationWindow(false)) {
            find.Close();
        }
        return result;
    }
    return DefSubclassProc(window, message, wParam, lParam);
}

/// Handles Find visibility, match notifications and asynchronous print completion.
static LRESULT CALLBACK InformationCommandWindowProc(HWND window, UINT message, WPARAM wParam,
        LPARAM lParam) {
    if (message == findVisibilityChangedMessage) {
        if (!RestoreInformationFindPlacement(find.GetWindow())) {
            return FALSE;
        }
        UpdateInformationWindowsTopmost(window);
        return TRUE;
    }
    if (message == findMatchMessage) {
        HWND target = reinterpret_cast<HWND>(wParam);
        HWND dialog = reinterpret_cast<HWND>(lParam);
        if (target == GetInformationWindow(true) || target == GetInformationWindow(false)) {
            ShowWindow(target, SW_SHOWNOACTIVATE);
            SetWindowPos(target, dialog, 0, 0, 0, 0,
                SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        }
        return TRUE;
    }
    if (message == printCompleteMessage) {
        CompletePrint(reinterpret_cast<PrintJob*>(lParam));
        return 0;
    }
    if (message == modernPrintCompleteMessage) {
        CompleteModernPrint(reinterpret_cast<ModernPrintDialog*>(lParam));
        return 0;
    }
    if (message == WM_COMMAND && LOWORD(wParam) == ID_HELP_CONTENTS) {
        ShowInformationWindow(true);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

/// Creates the command-routing state for the information forms.
bool InitializeInformationCommands(HINSTANCE instance) {
    if (informationOwner != nullptr) {
        return true;
    }
    WNDCLASSEXW definition = {};
    definition.cbSize = sizeof(definition);
    definition.lpfnWndProc = InformationCommandWindowProc;
    definition.hInstance = instance;
    definition.lpszClassName = L"Pilox.InformationCommands";
    if (!RegisterClassExW(&definition) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return false;
    }
    informationOwner = CreateWindowExW(WS_EX_NOACTIVATE, definition.lpszClassName, nullptr,
        0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, instance, nullptr);
    informationClosing = false;
    return informationOwner != nullptr;
}

/// Installs command routing on an information form.
void AttachInformationCommands(HWND window) {
    if (window != nullptr) {
        if (!SetWindowSubclass(window, InformationFormSubclassProc, informationCommandsSubclassId, 0)) {
            OutputDebugStringW(L"Pilox: Could not attach information-window commands.\r\n");
        }
    }
}

/// Processes keyboard commands for information forms and their Find form.
bool TranslateInformationCommands(MSG* message) {
    HWND root = GetAncestor(message->hwnd, GA_ROOT);
    if (root != nullptr && (root == GetInformationWindow(true) || root == GetInformationWindow(false))) {
        UpdateFindTarget(root);
        if (message->message == WM_KEYDOWN && GetKeyState(VK_MENU) >= 0) {
            bool control = GetKeyState(VK_CONTROL) < 0;
            int command = 0;
            if (control && message->wParam == L'F') {
                command = ID_EDIT_FIND;
            } else if (message->wParam == VK_F3) {
                command = GetKeyState(VK_SHIFT) < 0 ? ID_EDIT_FIND_PREVIOUS : ID_EDIT_FIND_NEXT;
            } else if (control && message->wParam == L'P') {
                command = ID_FILE_PRINT;
            }
            if (command != 0) {
                return HandleInformationCommand(root, command);
            }
        }
    }
    return find.Translate(message);
}

/// Returns the current Find form window.
HWND GetInformationFindWindow() {
    return find.GetWindow();
}

/// Refreshes localized Find captions after the application language changes.
void RefreshInformationCommandsLanguage() {
    find.RefreshLanguage();
}

/// Normalizes a prospective mnemonic key for case-insensitive comparison.
static wchar_t MnemonicKey(wchar_t character) {
    CharUpperBuffW(&character, 1);
    return character;
}

/// Preserves an available preferred mnemonic or assigns an unused character while escaping literal
/// ampersands. Records the chosen key in usedMnemonics.
static std::wstring UniqueMnemonic(const wchar_t* text, std::vector<wchar_t>* usedMnemonics) {
    std::wstring plainText;
    size_t preferredPosition = std::wstring::npos;
    for (size_t index = 0; text[index] != L'\0'; index++) {
        if (text[index] == L'&' && text[index + 1] != L'\0') {
            if (text[index + 1] == L'&') {
                plainText += L'&';
                index++;
            } else if (preferredPosition == std::wstring::npos) {
                preferredPosition = plainText.size();
            }
            continue;
        }
        plainText += text[index];
    }
    size_t mnemonicPosition = std::wstring::npos;
    if (preferredPosition < plainText.size()) {
        wchar_t key = MnemonicKey(plainText[preferredPosition]);
        if (std::iswalnum(plainText[preferredPosition])
                && std::find(usedMnemonics->begin(), usedMnemonics->end(), key) == usedMnemonics->end()) {
            mnemonicPosition = preferredPosition;
        }
    }
    if (mnemonicPosition == std::wstring::npos) {
        for (size_t index = 0; index < plainText.size(); index++) {
            wchar_t key = MnemonicKey(plainText[index]);
            if (std::iswalnum(plainText[index])
                    && std::find(usedMnemonics->begin(), usedMnemonics->end(), key) == usedMnemonics->end()) {
                mnemonicPosition = index;
                break;
            }
        }
    }
    std::wstring result;
    for (size_t index = 0; index < plainText.size(); index++) {
        if (index == mnemonicPosition) {
            result += L'&';
        }
        if (plainText[index] == L'&') {
            result += L'&';
        }
        result += plainText[index];
    }
    if (mnemonicPosition != std::wstring::npos) {
        usedMnemonics->push_back(MnemonicKey(plainText[mnemonicPosition]));
    }
    return result;
}

/// Appends a menu command with a mnemonic unique among the supplied used keys.
static void AppendMenuCommand(HMENU menu, UINT flags, UINT_PTR command, const wchar_t* text,
        std::vector<wchar_t>* usedMnemonics) {
    std::wstring label = UniqueMnemonic(text, usedMnemonics);
    AppendMenuW(menu, flags, command, label.c_str());
}

/// Appends localized Settings, Help, About, and Exit commands with distinct menu mnemonics.
static void AppendApplicationMenuCommands(HMENU menu, AppLanguage language,
        std::vector<wchar_t>* usedMnemonics) {
    AppendMenuCommand(menu, MF_STRING, ID_MENU_SETTINGS,
        GetLocalizedText(language, TXT_SETTINGS), usedMnemonics);
    AppendMenuCommand(menu, MF_STRING, ID_MENU_HELP,
        GetLocalizedText(language, TXT_HELP), usedMnemonics);
    AppendMenuCommand(menu, MF_STRING, ID_MENU_ABOUT,
        GetLocalizedText(language, TXT_ABOUT), usedMnemonics);
    AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
    AppendMenuCommand(menu, MF_STRING, ID_MENU_EXIT,
        GetLocalizedText(language, TXT_EXIT), usedMnemonics);
}

/// Builds the native tray menu and marks Settings as its default command.
HMENU BuildTrayMenu() {
    HMENU menu = CreatePopupMenu();
    if (menu != nullptr) {
        std::vector<wchar_t> usedMnemonics;
        AppendApplicationMenuCommands(menu, GetApplicationLanguage(), &usedMnemonics);
        SetMenuDefaultItem(menu, IDM_SETTINGS, FALSE);
    }
    return menu;
}

/// Returns an owned copy of a control's current Unicode text.
std::wstring GetControlText(HWND control) {
    int length = GetWindowTextLengthW(control);
    std::wstring text(static_cast<size_t>(length) + 1, L'\0');
    int copied = GetWindowTextW(control, text.data(), static_cast<int>(text.size()));
    text.resize(copied);
    return text;
}

/// Recognizes Unicode whitespace for license text and descriptive-text layout.
bool IsUnicodeWhitespace(wchar_t character) {
    WORD type = 0;
    return GetStringTypeW(CT_CTYPE1, &character, 1, &type) && (type & C1_SPACE) != 0;
}

/// Measures font and glyph ascent, descent and line gap for the supplied text.
static UiTextLine GetUiTextLine(HDC dc, const std::wstring& text) {
    TEXTMETRICW metrics = {};
    GetTextMetricsW(dc, &metrics);
    UiTextLine line = { metrics.tmAscent, metrics.tmDescent, metrics.tmExternalLeading };
    UINT size = GetOutlineTextMetricsW(dc, 0, nullptr);
    if (size == 0) {
        return line;
    }
    std::vector<BYTE> data(size);
    OUTLINETEXTMETRICW* outline = reinterpret_cast<OUTLINETEXTMETRICW*>(data.data());
    if (GetOutlineTextMetricsW(dc, size, outline) == 0) {
        return line;
    }
    UiTextLine typographic = {
        outline->otmAscent,
        std::abs(outline->otmDescent),
        static_cast<LONG>(outline->otmLineGap)
    };
    MAT2 transform = {
        FIXED{ 0, 1 },
        FIXED{ 0, 0 },
        FIXED{ 0, 0 },
        FIXED{ 0, 1 }
    };
    for (wchar_t character : text) {
        if (IsUnicodeWhitespace(character)) {
            continue;
        }
        GLYPHMETRICS glyph = {};
        if (GetGlyphOutlineW(dc, character, GGO_METRICS, &glyph, 0, nullptr, &transform) != GDI_ERROR) {
            typographic.ascent = std::max(typographic.ascent, glyph.gmptGlyphOrigin.y);
            typographic.descent = std::max(typographic.descent,
                static_cast<LONG>(glyph.gmBlackBoxY) - glyph.gmptGlyphOrigin.y);
        }
    }
    if (typographic.ascent + typographic.descent + typographic.gap
            < metrics.tmHeight + metrics.tmExternalLeading) {
        line = typographic;
    }
    return line;
}

/// Removes caption mnemonic markers while preserving escaped ampersands.
static std::wstring RemoveCaptionMnemonic(const std::wstring& caption) {
    std::wstring text;
    for (size_t index = 0; index < caption.size(); index++) {
        if (caption[index] != L'&') {
            text += caption[index];
        } else if (index + 1 < caption.size() && caption[index + 1] == L'&') {
            text += L'&';
            index++;
        }
    }
    return text;
}

/// Measures or draws word-wrapped text using the selected font and typographic line metrics.
static int DrawWordWrappedText(HDC dc, const std::wstring& text, const RECT& bounds,
        UINT prefix = DT_NOPREFIX, const UiTextLine* fixedLine = nullptr) {
    TEXTMETRICW metrics = {};
    if (!GetTextMetricsW(dc, &metrics)) {
        return 0;
    }
    UiTextLine layout = fixedLine == nullptr ? GetUiTextLine(dc, text) : *fixedLine;
    int lineHeight = std::max(1L, layout.ascent + layout.descent + layout.gap);
    bool measure = (prefix & DT_CALCRECT) != 0;
    int saved = SaveDC(dc);
    if (!measure) {
        IntersectClipRect(dc, bounds.left, bounds.top, bounds.right, bounds.bottom);
    }
    int maximumWidth = bounds.right - bounds.left;
    int y = bounds.top;
    size_t position = 0;
    std::wstring line;
    while (position < text.size() && (measure || y < bounds.bottom)) {
        if (text[position] == L'\r' || text[position] == L'\n') {
            if (!measure && !line.empty()) {
                RECT lineRect = {
                    bounds.left,
                    y + layout.ascent - metrics.tmAscent,
                    bounds.right,
                    y + layout.ascent + metrics.tmDescent
                };
                DrawTextW(dc, line.c_str(), -1, &lineRect, DT_LEFT | DT_TOP | DT_SINGLELINE | prefix);
            }
            line.clear();
            wchar_t newline = text[position++];
            if (position < text.size() && newline == L'\r' && text[position] == L'\n') {
                position++;
            }
            y += lineHeight;
            continue;
        }
        while (position < text.size()
                && IsUnicodeWhitespace(text[position])
                && text[position] != L'\r'
                && text[position] != L'\n') {
            position++;
        }
        size_t wordStart = position;
        while (position < text.size() && !IsUnicodeWhitespace(text[position])) {
            position++;
        }
        if (wordStart == position) {
            continue;
        }
        std::wstring word = text.substr(wordStart, position - wordStart);
        std::wstring candidate = line.empty() ? word : line + L" " + word;
        SIZE extent = {};
        std::wstring measured = prefix & DT_NOPREFIX ? candidate : RemoveCaptionMnemonic(candidate);
        GetTextExtentPoint32W(dc, measured.c_str(), static_cast<int>(measured.size()), &extent);
        if (!line.empty() && extent.cx > maximumWidth) {
            if (!measure) {
                RECT lineRect = {
                    bounds.left,
                    y + layout.ascent - metrics.tmAscent,
                    bounds.right,
                    y + layout.ascent + metrics.tmDescent
                };
                DrawTextW(dc, line.c_str(), -1, &lineRect, DT_LEFT | DT_TOP | DT_SINGLELINE | prefix);
            }
            y += lineHeight;
            line = word;
        } else {
            line = candidate;
        }
    }
    if (!line.empty() && (measure || y < bounds.bottom)) {
        if (!measure) {
            RECT lineRect = {
                bounds.left,
                y + layout.ascent - metrics.tmAscent,
                bounds.right,
                y + layout.ascent + metrics.tmDescent
            };
            DrawTextW(dc, line.c_str(), -1, &lineRect, DT_LEFT | DT_TOP | DT_SINGLELINE | prefix);
        }
        y += lineHeight;
    }
    RestoreDC(dc, saved);
    return y - bounds.top;
}

/// Draws an information text item over its native themed parent background.
INT_PTR DrawWrappedTextItem(const DRAWITEMSTRUCT* item) {
    int savedState = SaveDC(item->hDC);
    DrawThemeParentBackground(item->hwndItem, item->hDC, nullptr);
    SetBkMode(item->hDC, TRANSPARENT);
    SetTextColor(item->hDC, GetSysColor(IsWindowEnabled(item->hwndItem) ? COLOR_WINDOWTEXT : COLOR_GRAYTEXT));
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(item->hwndItem, WM_GETFONT, 0, 0));
    if (font != nullptr) {
        SelectObject(item->hDC, font);
    }
    std::wstring text = GetControlText(item->hwndItem);
    RECT textRect = item->rcItem;
    UINT prefix = DT_NOPREFIX;
    UiTextLine statusLine = {};
    const UiTextLine* fixedLine = nullptr;
    DrawWordWrappedText(item->hDC, text, textRect, prefix, fixedLine);
    RestoreDC(item->hDC, savedState);
    return TRUE;
}

/// Replaces clipboard contents with Unicode text, transferring the allocation to Windows only on success.
bool CopyTextToClipboard(HWND owner, const std::wstring& text) {
    SIZE_T bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (memory == nullptr) {
        return false;
    }
    void* target = GlobalLock(memory);
    if (target == nullptr) {
        GlobalFree(memory);
        return false;
    }
    CopyMemory(target, text.c_str(), bytes);
    GlobalUnlock(memory);
    if (!OpenClipboard(owner)) {
        GlobalFree(memory);
        return false;
    }
    bool copied = EmptyClipboard() && SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
    if (!copied) {
        GlobalFree(memory);
    }
    CloseClipboard();
    return copied;
}

/// Creates a tooltip attached to a control, destroying it if registration fails.
/// The supplied text must remain valid while the tooltip uses it.
HWND CreateControlTooltip(HWND parent, HWND control, const wchar_t* text) {
    if (parent == nullptr || control == nullptr || text == nullptr) {
        return nullptr;
    }
    HWND tooltip = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE, TOOLTIPS_CLASSW, nullptr,
        WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
        CW_USEDEFAULT, parent, nullptr, hInstance, nullptr);
    if (tooltip == nullptr) {
        return nullptr;
    }
    TOOLINFOW information = {};
    information.cbSize = sizeof(information);
    information.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
    information.hwnd = parent;
    information.uId = reinterpret_cast<UINT_PTR>(control);
    information.lpszText = const_cast<wchar_t*>(text);
    if (!SendMessageW(tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&information))) {
        DestroyWindow(tooltip);
        return nullptr;
    }
    return tooltip;
}

/// Releases cached script analysis and text used by information-edit word breaking.
void ResetInformationWordBreak() {
    if (informationWordBreakState.analysis != nullptr) {
        if (FAILED(ScriptStringFree(&informationWordBreakState.analysis))) {
            OutputDebugStringW(L"Pilox: ScriptStringFree failed while clearing Unicode word-break "
                L"analysis.\r\n");
        }
        informationWordBreakState.analysis = nullptr;
    }
    informationWordBreakState.text.clear();
}

/// Supplies the same native Unicode word and cluster boundaries to the Help and About edits.
int CALLBACK InformationWordBreakProc(wchar_t* text, int position, int length, int code) {
    if (length <= 0) {
        return 0;
    }
    position = std::clamp(position, 0, length);
    if (informationWordBreakState.text.size() != static_cast<size_t>(length)
            || wmemcmp(informationWordBreakState.text.c_str(), text, length) != 0) {
        ResetInformationWordBreak();
        informationWordBreakState.text.assign(text, length);
        HRESULT status = ScriptStringAnalyse(nullptr, informationWordBreakState.text.c_str(), length, 0, -1,
            SSA_BREAK, 0, nullptr, nullptr, nullptr, nullptr, nullptr, &informationWordBreakState.analysis);
        if (FAILED(status)) {
            ResetInformationWordBreak();
            if (code == WB_ISDELIMITER) {
                return position < length && IsUnicodeWhitespace(text[position]);
            }
            if (code == WB_LEFT) {
                return 0;
            }
            return length;
        }
    }
    const SCRIPT_LOGATTR* attributes = ScriptString_pLogAttr(informationWordBreakState.analysis);
    if (code == WB_ISDELIMITER) {
        return position < length && attributes[position].fWhiteSpace;
    }
    if (code == WB_LEFT) {
        if (position == length) {
            position--;
        }
        while (position > 0
            && (!attributes[position].fCharStop
                || !attributes[position].fSoftBreak && !attributes[position - 1].fWhiteSpace)) {
            position--;
        }
    } else if (code == WB_RIGHT) {
        if (position < length) {
            position++;
        }
        while (position < length
            && (!attributes[position].fCharStop
                || !attributes[position].fSoftBreak && !attributes[position - 1].fWhiteSpace)) {
            position++;
        }
    }
    return position;
}

/// Positions an information-window child without activation or Z-order changes, enforcing positive
/// dimensions.
void PlaceInformationControl(HWND window, int id, int x, int y, int width, int height) {
    HWND control = GetDlgItem(window, id);
    int controlWidth = std::max(1, width);
    int controlHeight = std::max(1, height);
    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;
    SetWindowPos(control, nullptr, x, y, controlWidth, controlHeight, flags);
}

/// Measures a label's wrapped height at the requested width using its actual font, or returns zero if a DC is
/// unavailable.
int InformationLabelHeight(HWND control, int width) {
    HDC dc = GetDC(control);
    if (dc == nullptr) {
        return 0;
    }
    std::wstring text = GetControlText(control);
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(control, WM_GETFONT, 0, 0));
    HGDIOBJ oldFont = font == nullptr ? nullptr : SelectObject(dc, font);
    RECT bounds = { 0, 0, std::max(1, width), 0 };
    int height = DrawWordWrappedText(dc, text, bounds, DT_CALCRECT | DT_NOPREFIX);
    if (oldFont != nullptr) {
        SelectObject(dc, oldFont);
    }
    ReleaseDC(control, dc);
    return height;
}

/// Obtains native CW_USEDEFAULT placement from an invisible overlapped window and moves the hidden dialog
/// there.
bool PositionInformationWindowByWindowsDefault(HWND window) {
    RECT bounds = {};
    if (!GetWindowRect(window, &bounds)) {
        return false;
    }
    HWND positionWindow = CreateWindowExW(0, L"STATIC", L"", WS_OVERLAPPED, CW_USEDEFAULT, CW_USEDEFAULT,
        bounds.right - bounds.left, bounds.bottom - bounds.top, nullptr, nullptr, hInstance, nullptr);
    if (positionWindow == nullptr) {
        return false;
    }
    bool positioned = GetWindowRect(positionWindow, &bounds) != FALSE;
    DestroyWindow(positionWindow);
    if (!positioned) {
        return false;
    }
    return SetWindowPos(window, nullptr, bounds.left, bounds.top, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE) != FALSE;
}

/// Returns the effective DPI through the shared system-dialog implementation.
UINT WindowDpi(HWND window) {
    return GetSystemDialogDpi(window);
}

/// Creates an owned system dialog font for the target window's DPI.
HFONT CreateUiFont(HWND window) {
    return CreateSystemDialogFont(window);
}

/// Returns a control's window bounds mapped into its parent's client coordinates.
RECT ControlRect(HWND window, HWND parent) {
    RECT rectangle = RECT{};
    GetWindowRect(window, &rectangle);
    MapWindowPoints(HWND_DESKTOP, parent, reinterpret_cast<POINT*>(&rectangle), 2);
    return rectangle;
}

/// Positions and sizes a control without activation, Z-order changes or copied stale pixels.
void PlaceControl(HWND window, int x, int y, int width, int height) {
    int controlWidth = width > 0 ? width : 1;
    int controlHeight = height > 0 ? height : 1;
    SetWindowPos(window, nullptr, x, y, controlWidth, controlHeight, SWP_NOZORDER | SWP_NOACTIVATE);
}

/// Reads text metrics from the control's current font and reports whether measurement succeeded.
bool ReadControlMetrics(HWND control, TEXTMETRICW* metrics) {
    HDC dc = GetDC(control);
    if (!dc) {
        return false;
    }
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(control, WM_GETFONT, 0, 0));
    HGDIOBJ old = font ? SelectObject(dc, font) : nullptr;
    bool success = GetTextMetricsW(dc, metrics) != FALSE;
    if (old) {
        SelectObject(dc, old);
    }
    ReleaseDC(control, dc);
    return success;
}

/// Returns the native selected-text rectangle used for combo-box baseline alignment.
bool ComboBoxTextRect(HWND combo, RECT* rectangle) {
    COMBOBOXINFO information = {};
    information.cbSize = sizeof(information);
    if (!GetComboBoxInfo(combo, &information)) {
        return false;
    }
    *rectangle = information.rcItem;
    return true;
}

/// Fits native combo selection and list-item heights to its current font and system borders.
void UpdateComboBoxMetrics(HWND combo) {
    LRESULT selectionHeight = SendMessageW(combo, CB_GETITEMHEIGHT, static_cast<WPARAM>(-1), 0);
    TEXTMETRICW metrics = TEXTMETRICW{};
    if (selectionHeight == CB_ERR || !ReadControlMetrics(combo, &metrics)) {
        return;
    }
    LONG height = metrics.tmHeight + 2 * GetSystemMetrics(SM_CYBORDER);
    if (selectionHeight != height) {
        SendMessageW(combo, CB_SETITEMHEIGHT, static_cast<WPARAM>(-1), height);
    }
    if (SendMessageW(combo, CB_GETITEMHEIGHT, 0, 0) != metrics.tmHeight) {
        SendMessageW(combo, CB_SETITEMHEIGHT, 0, metrics.tmHeight);
    }
}

/// Calculates the rendered text baseline in screen coordinates from native control content and font metrics.
LONG ControlTextBaseline(HWND control) {
    RECT rectangle = RECT{};
    GetClientRect(control, &rectangle);
    POINT origin = POINT{};
    ClientToScreen(control, &origin);
    TEXTMETRICW metrics = TEXTMETRICW{};
    ReadControlMetrics(control, &metrics);
    wchar_t name[32];
    GetClassNameW(control, name, 32);
    LONG textTop = 0;
    if (CompareStringOrdinal(name, -1, L"EDIT", -1, TRUE) == CSTR_EQUAL) {
        SendMessageW(control, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&rectangle));
        textTop = rectangle.top;
    } else if (CompareStringOrdinal(name, -1, L"COMBOBOX", -1, TRUE) == CSTR_EQUAL) {
        if (ComboBoxTextRect(control, &rectangle)) {
            textTop = rectangle.top + (rectangle.bottom - rectangle.top - metrics.tmHeight) / 2;
        }
    } else if (CompareStringOrdinal(name, -1, L"BUTTON", -1, TRUE) == CSTR_EQUAL) {
        HTHEME theme = GetWindowTheme(control);
        LONG textHeight = metrics.tmHeight;
        LONG type = GetWindowLongW(control, GWL_STYLE) & BS_TYPEMASK;
        if (!theme) {
            rectangle.bottom -= GetSystemMetrics(SM_CYBORDER);
        } else if (type == BS_PUSHBUTTON || type == BS_DEFPUSHBUTTON) {
            RECT content = RECT{};
            if (SUCCEEDED(GetThemeBackgroundContentRect(theme, nullptr, 1, 1, &rectangle, &content))) {
                rectangle = content;
            }
        } else if (type == BS_CHECKBOX || type == BS_AUTOCHECKBOX) {
            SIZE glyph = SIZE{};
            if (SUCCEEDED(GetThemePartSize(theme, nullptr, 3, 1, nullptr, TS_TRUE, &glyph))
                    && glyph.cy > textHeight) {
                textHeight = glyph.cy;
            }
        }
        textTop = rectangle.top + (rectangle.bottom - rectangle.top - textHeight) / 2;
    } else if (CompareStringOrdinal(name, -1, L"STATIC", -1, TRUE) == CSTR_EQUAL
            && GetWindowLongW(control, GWL_STYLE) & SS_CENTERIMAGE) {
        textTop = (rectangle.bottom - rectangle.top - metrics.tmHeight) / 2;
    }
    return origin.y + textTop + metrics.tmAscent;
}

/// Moves a control vertically to match the reference control's rendered text baseline.
void AlignControlBaseline(HWND control, HWND reference) {
    LONG distance = ControlTextBaseline(reference) - ControlTextBaseline(control);
    if (distance) {
        RECT bounds = ControlRect(control, GetParent(control));
        SetWindowPos(control, nullptr, bounds.left, bounds.top + distance, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);
    }
}

/// Fits an edit's text inset and height to current font and theme metrics, including edits inside combo
/// boxes.
void UpdateEditMetrics(HWND edit, HWND enclosingCombo) {
    HWND frameWindow = enclosingCombo ? enclosingCombo : edit;
    RECT bounds = RECT{};
    POINT client = POINT{};
    if (!GetWindowRect(frameWindow, &bounds) || !ClientToScreen(edit, &client)) {
        return;
    }
    TEXTMETRICW metrics = TEXTMETRICW{};
    if (!ReadControlMetrics(edit, &metrics)) {
        return;
    }
    LONG contentLeft = GetSystemMetrics(SM_CXEDGE) + GetSystemMetrics(SM_CXBORDER);
    LONG contentTop = GetSystemMetrics(SM_CYEDGE) + GetSystemMetrics(SM_CYBORDER);
    LONG contentBottom = contentTop;
    if (GetWindowTheme(frameWindow)) {
        HTHEME theme = OpenThemeData(nullptr, L"Combobox");
        if (theme) {
            RECT frame = RECT{ 0, 0, bounds.right - bounds.left, bounds.bottom - bounds.top };
            RECT content = RECT{};
            if (SUCCEEDED(GetThemeBackgroundContentRect(theme, nullptr, 5, 1, &frame, &content))) {
                contentLeft = content.left;
                contentTop = content.top;
                contentBottom = frame.bottom - content.bottom;
            }
            CloseThemeData(theme);
        }
    }
    LONG borderWidth = client.x - bounds.left - (enclosingCombo ? GetSystemMetrics(SM_CXBORDER) : 0);
    LONG leftMargin = contentLeft > borderWidth ? contentLeft - borderWidth : 0;
    DWORD margins = static_cast<DWORD>(SendMessageW(edit, EM_GETMARGINS, 0, 0));
    if (LOWORD(margins) != leftMargin) {
        SendMessageW(edit, EM_SETMARGINS, EC_LEFTMARGIN, MAKELPARAM(leftMargin, 0));
    }
    LONG height = metrics.tmHeight + contentTop + contentBottom + 2 * GetSystemMetrics(SM_CYBORDER);
    if (!enclosingCombo && height != bounds.bottom - bounds.top) {
        SetWindowPos(edit, nullptr, 0, 0, bounds.right - bounds.left, height,
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

/// Returns the native combo box contained in a ComboBoxEx control, or the supplied window otherwise.
static HWND GetSettingsComboBox(HWND window) {
    wchar_t className[32] = {};
    GetClassNameW(window, className, ARRAYSIZE(className));
    if (_wcsicmp(className, WC_COMBOBOXEXW) == 0) {
        return reinterpret_cast<HWND>(SendMessageW(window, CBEM_GETCOMBOCONTROL, 0, 0));
    }
    return window;
}

/// Calculates the button text's client-relative top using native theme, glyph and font metrics.
static LONG GetSettingsButtonTextTop(HWND button, const WINDOWINFO& information, const TEXTMETRICW& metrics) {
    RECT content = {
        0,
        0,
        information.rcClient.right - information.rcClient.left,
        information.rcClient.bottom - information.rcClient.top
    };
    LONG textHeight = metrics.tmHeight;
    HTHEME theme = OpenThemeData(button, L"Button");
    if (theme == nullptr) {
        content.bottom -= GetSystemMetrics(SM_CYBORDER);
    } else {
        LONG_PTR type = GetWindowLongPtrW(button, GWL_STYLE) & BS_TYPEMASK;
        if (type == BS_PUSHBUTTON || type == BS_DEFPUSHBUTTON) {
            RECT themedContent = {};
            if (SUCCEEDED(GetThemeBackgroundContentRect(theme, nullptr, BP_PUSHBUTTON, PBS_NORMAL, &content,
                    &themedContent))) {
                content = themedContent;
            }
        } else if (type == BS_CHECKBOX
                || type == BS_AUTOCHECKBOX
                || type == BS_3STATE
                || type == BS_AUTO3STATE) {
            SIZE glyph = {};
            HRESULT sizeResult = GetThemePartSize(theme, nullptr, BP_CHECKBOX, CBS_UNCHECKEDNORMAL, nullptr,
                TS_TRUE, &glyph);
            if (SUCCEEDED(sizeResult)) {
                textHeight = std::max(textHeight, glyph.cy);
            }
        }
        CloseThemeData(theme);
    }
    return content.top + (content.bottom - content.top - textHeight) / 2;
}

/// Measures one control's rendered text baseline using its own font and native content rectangle.
static bool GetSettingsControlBaseline(HWND control, LONG* baseline) {
    WINDOWINFO information = {};
    information.cbSize = sizeof(information);
    if (control == nullptr || !GetWindowInfo(control, &information)) {
        return false;
    }
    HDC dc = GetDC(control);
    if (dc == nullptr) {
        return false;
    }
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(control, WM_GETFONT, 0, 0));
    HGDIOBJ previousFont = font == nullptr ? nullptr : SelectObject(dc, font);
    TEXTMETRICW metrics = {};
    bool measured = GetTextMetricsW(dc, &metrics) != FALSE;
    if (previousFont != nullptr && previousFont != HGDI_ERROR) {
        SelectObject(dc, previousFont);
    }
    ReleaseDC(control, dc);
    if (!measured) {
        return false;
    }
    wchar_t className[32] = {};
    GetClassNameW(control, className, ARRAYSIZE(className));
    LONG textTop = information.rcClient.top;
    if (_wcsicmp(className, WC_COMBOBOXW) == 0 || _wcsicmp(className, WC_COMBOBOXEXW) == 0) {
        COMBOBOXINFO combo = {};
        combo.cbSize = sizeof(combo);
        if (!GetComboBoxInfo(GetSettingsComboBox(control), &combo)) {
            return false;
        }
        textTop += combo.rcItem.top + (combo.rcItem.bottom - combo.rcItem.top - metrics.tmHeight) / 2;
    } else if (_wcsicmp(className, L"EDIT") == 0) {
        RECT text = {};
        SendMessageW(control, EM_GETRECT, 0, reinterpret_cast<LPARAM>(&text));
        textTop += text.top;
    } else if (_wcsicmp(className, L"BUTTON") == 0) {
        textTop += GetSettingsButtonTextTop(control, information, metrics);
    } else if (_wcsicmp(className, L"STATIC") == 0
            && (GetWindowLongPtrW(control, GWL_STYLE) & SS_CENTERIMAGE) != 0) {
        textTop += (information.rcClient.bottom - information.rcClient.top - metrics.tmHeight) / 2;
    }
    *baseline = textTop + metrics.tmAscent;
    return true;
}

/// Calculates the displacement between independently measured control and reference text baselines.
static LONG GetSettingsControlBaselineAdjustment(HWND control, HWND reference, LONG baselineDistance) {
    LONG controlBaseline = 0;
    LONG referenceBaseline = 0;
    if (!GetSettingsControlBaseline(control, &controlBaseline)
            || !GetSettingsControlBaseline(reference, &referenceBaseline)) {
        return 0;
    }
    return referenceBaseline + baselineDistance - controlBaseline;
}

/// Moves a control vertically without changing its size, activation or Z order.
static void OffsetSettingsControl(HWND control, LONG distance) {
    RECT bounds = {};
    if (distance == 0 || control == nullptr || !GetWindowRect(control, &bounds)) {
        return;
    }
    POINT position = { bounds.left, bounds.top + distance };
    ScreenToClient(GetParent(control), &position);
    SetWindowPos(control, nullptr, position.x, position.y, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);
}

/// Aligns a settings label, edit, combo, push button, or checkbox to adjacent text plus an optional baseline
/// distance. Uses native content rectangles and preserves size, horizontal position, and Z order.
void AlignSettingsControl(HWND control, HWND reference, LONG baselineDistance) {
    OffsetSettingsControl(control,
        GetSettingsControlBaselineAdjustment(control, reference, baselineDistance));
}

/// Measures native dialog base units from the supplied interface font.
bool GetDialogFontBaseUnits(HFONT font, SIZE* units) {
    HDC dc = GetDC(nullptr);
    if (dc == nullptr) {
        return false;
    }
    HGDIOBJ previous = font == nullptr ? nullptr : SelectObject(dc, font);
    SIZE alphabet = {};
    TEXTMETRICW metrics = {};
    constexpr wchar_t alphabetText[] = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    bool measured = GetTextExtentPoint32W(dc, alphabetText, 52, &alphabet) && GetTextMetricsW(dc, &metrics);
    if (measured) {
        units->cx = (alphabet.cx / 26 + 1) / 2;
        units->cy = metrics.tmHeight;
    }
    if (previous != nullptr) {
        SelectObject(dc, previous);
    }
    ReleaseDC(nullptr, dc);
    return measured;
}

/// Converts current information-dialog font units to native pixel dimensions.
SIZE InformationDialogUnits(HFONT font, int x, int y) {
    SIZE units = {};
    if (!GetDialogFontBaseUnits(font, &units)) {
        return SIZE{};
    }
    return SIZE{ MulDiv(x, units.cx, 4), MulDiv(y, units.cy, 8) };
}

/// Skips a native dialog-template string or ordinal resource identifier.
static const WORD* SkipDialogTemplateString(const WORD* value) {
    if (*value == 0xFFFF) {
        return value + 2;
    }
    while (*value != 0) {
        value++;
    }
    return value + 1;
}

/// Scales a control's authored dimensions from its extended dialog resource using the current font.
SIZE DialogResourceControlSize(int resourceId, int id, HFONT font) {
    HRSRC resource = FindResourceW(hInstance, MAKEINTRESOURCEW(resourceId), RT_DIALOG);
    HGLOBAL loaded = resource == nullptr ? nullptr : LoadResource(hInstance, resource);
    const WORD* definition = loaded == nullptr ? nullptr : static_cast<const WORD*>(LockResource(loaded));
    if (definition == nullptr || SizeofResource(hInstance, resource) < 26 || definition[1] != 0xFFFF) {
        return SIZE{};
    }
    WORD count = definition[8];
    const WORD* item = SkipDialogTemplateString(definition + 13);
    item = SkipDialogTemplateString(item);
    item = SkipDialogTemplateString(item);
    if ((definition[6] & DS_SETFONT) != 0) {
        item = SkipDialogTemplateString(item + 3);
    }
    for (WORD index = 0; index < count; index++) {
        item = reinterpret_cast<const WORD*>(reinterpret_cast<UINT_PTR>(item) + 3 & ~UINT_PTR{ 3 });
        int controlId = item[10] | item[11] << 16;
        if (controlId == id) {
            return InformationDialogUnits(font, static_cast<short>(item[8]), static_cast<short>(item[9]));
        }
        item = SkipDialogTemplateString(item + 12);
        item = SkipDialogTemplateString(item);
        WORD bytes = *item++;
        item = reinterpret_cast<const WORD*>(reinterpret_cast<const BYTE*>(item) + bytes);
    }
    return SIZE{};
}

/// Uses the template dimensions and widens the Close button for its current text when necessary.
SIZE InformationButtonSize(HWND window, HFONT font, int resourceId) {
    SIZE button = DialogResourceControlSize(resourceId, ID_INFO_CLOSE, font);
    SIZE ideal = {};
    HWND closeButton = GetDlgItem(window, ID_INFO_CLOSE);
    if (!SendMessageW(closeButton, BCM_GETIDEALSIZE, 0, reinterpret_cast<LPARAM>(&ideal))) {
        HDC dc = GetDC(closeButton);
        if (dc != nullptr) {
            HFONT controlFont = reinterpret_cast<HFONT>(SendMessageW(closeButton, WM_GETFONT, 0, 0));
            HGDIOBJ previous = controlFont == nullptr ? nullptr : SelectObject(dc, controlFont);
            std::wstring text = GetControlText(closeButton);
            RECT bounds = {};
            DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &bounds, DT_CALCRECT | DT_SINGLELINE);
            SIZE padding = InformationDialogUnits(font, 12, 0);
            ideal.cx = bounds.right + padding.cx + 2 * GetSystemMetrics(SM_CXEDGE);
            if (previous != nullptr) {
                SelectObject(dc, previous);
            }
            ReleaseDC(closeButton, dc);
        }
    }
    button.cx = std::max(button.cx, ideal.cx);
    return button;
}

/// Adjusts a dropdown's pending position and size to the monitor work area before it becomes visible.
/// Removes its subclass when the native list window is destroyed.
static LRESULT CALLBACK ComboBoxDropDownSubclassProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam,
        UINT_PTR subclassId, DWORD_PTR referenceData) {
    if (msg == WM_WINDOWPOSCHANGING) {
        WINDOWPOS* position = reinterpret_cast<WINDOWPOS*>(lParam);
        HWND combo = reinterpret_cast<HWND>(referenceData);
        HMONITOR monitor = MonitorFromWindow(combo, MONITOR_DEFAULTTONEAREST);
        MONITORINFO information = {};
        information.cbSize = sizeof(information);
        RECT current = {};
        RECT comboRect = {};
        if (position != nullptr
                && GetMonitorInfoW(monitor, &information)
                && GetWindowRect(window, &current)
                && GetWindowRect(combo, &comboRect)) {
            LONG workWidth = information.rcWork.right - information.rcWork.left;
            if (workWidth > 0) {
                LONG currentWidth;
                if (position->flags & SWP_NOSIZE) {
                    currentWidth = current.right - current.left;
                } else {
                    currentWidth = position->cx;
                }
                LONG minimumWidth = std::max(1L, comboRect.right - comboRect.left);
                LONG width = std::max(minimumWidth, std::min(currentWidth, workWidth));
                LONG left = position->flags & SWP_NOMOVE ? current.left : position->x;
                LONG maximumLeft = information.rcWork.right - width;
                LONG minimumLeft = std::min(information.rcWork.left, maximumLeft);
                LONG fittedLeft = std::clamp(left, minimumLeft, maximumLeft);
                if (width != currentWidth) {
                    position->cx = width;
                    if (position->flags & SWP_NOSIZE) {
                        position->cy = current.bottom - current.top;
                    }
                    position->flags &= ~SWP_NOSIZE;
                }
                if (fittedLeft != left) {
                    position->x = fittedLeft;
                    if (position->flags & SWP_NOMOVE) {
                        position->y = current.top;
                    }
                    position->flags &= ~SWP_NOMOVE;
                }
            }
        }
    } else if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(window, ComboBoxDropDownSubclassProc, subclassId);
    }
    return DefSubclassProc(window, msg, wParam, lParam);
}

/// Measures current items in the dropdown font immediately before opening, adding borders, padding, and
/// scrollbar space. Limits the list to 13 visible items and keeps it at least as wide as its combo within
/// the monitor work area.
void UpdateComboBoxDropDownSize(HWND combo) {
    if (combo == nullptr) {
        return;
    }
    SendMessageW(GetSettingsComboBox(combo), CB_SETMINVISIBLE, COMBO_BOX_MAX_VISIBLE_ITEMS, 0);
    COMBOBOXINFO information = {};
    information.cbSize = sizeof(information);
    HWND list = combo;
    if (GetComboBoxInfo(GetSettingsComboBox(combo), &information) && information.hwndList != nullptr) {
        list = information.hwndList;
        SetWindowSubclass(information.hwndList, ComboBoxDropDownSubclassProc, COMBO_BOX_DROPDOWN_SUBCLASS_ID,
            reinterpret_cast<DWORD_PTR>(combo));
    }
    HDC dc = GetDC(list);
    if (dc == nullptr) {
        return;
    }
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(list, WM_GETFONT, 0, 0));
    if (font == nullptr) {
        font = reinterpret_cast<HFONT>(SendMessageW(combo, WM_GETFONT, 0, 0));
    }
    if (font == nullptr) {
        ReleaseDC(list, dc);
        return;
    }
    HGDIOBJ previousFont = SelectObject(dc, font);
    LONG maximumWidth = 0;
    int count = static_cast<int>(SendMessageW(combo, CB_GETCOUNT, 0, 0));
    for (int index = 0; index < count; index++) {
        int length = static_cast<int>(SendMessageW(combo, CB_GETLBTEXTLEN, index, 0));
        if (length <= 0) {
            continue;
        }
        std::wstring text(length + 1, L'\0');
        if (SendMessageW(combo, CB_GETLBTEXT, index, reinterpret_cast<LPARAM>(text.data())) == CB_ERR) {
            continue;
        }
        SIZE size = {};
        if (GetTextExtentPoint32W(dc, text.c_str(), length, &size)) {
            ABC spacing = {};
            wchar_t lastCharacter = text[length - 1];
            if (GetCharABCWidthsW(dc, lastCharacter, lastCharacter, &spacing)) {
                size.cx += std::max(0, -spacing.abcC);
            }
            maximumWidth = std::max(maximumWidth, size.cx);
        }
    }
    SelectObject(dc, previousFont);
    ReleaseDC(list, dc);
    LONG width = maximumWidth + 2 * GetSystemMetrics(SM_CXEDGE);
    DWORD listStyle = WS_BORDER;
    DWORD listExtendedStyle = 0;
    if (information.hwndList != nullptr) {
        listStyle = static_cast<DWORD>(GetWindowLongPtrW(information.hwndList, GWL_STYLE));
        listExtendedStyle = static_cast<DWORD>(GetWindowLongPtrW(information.hwndList, GWL_EXSTYLE));
    }
    RECT listRect = { 0, 0, width, 1 };
    if (AdjustWindowRectEx(&listRect, listStyle, FALSE, listExtendedStyle)) {
        width = listRect.right - listRect.left;
    } else {
        width += 2 * GetSystemMetrics(SM_CXBORDER);
    }
    width += GetSystemMetrics(SM_CXVSCROLL);
    RECT rect = {};
    if (GetWindowRect(combo, &rect)) {
        width = std::max(width, rect.right - rect.left);
    }
    SendMessageW(combo, CB_SETDROPPEDWIDTH, width, 0);
}

/// Converts dialog units to pixels using the supplied font's native base-unit measurements.
SIZE DialogUnits(HFONT font, int x, int y) {
    HDC dc = GetDC(nullptr);
    SIZE extent = SIZE{};
    TEXTMETRICW metrics = TEXTMETRICW{};
    if (!dc) {
        return SIZE{ x, y };
    }
    HGDIOBJ old = SelectObject(dc, font);
    GetTextExtentPoint32W(dc, L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz", 52, &extent);
    GetTextMetricsW(dc, &metrics);
    SelectObject(dc, old);
    ReleaseDC(nullptr, dc);
    int baseX = (extent.cx / 26 + 1) / 2;
    return SIZE{ MulDiv(x, baseX, 4), MulDiv(y, metrics.tmHeight, 8) };
}

/// Copies control text into a null-terminated process-heap buffer owned by the caller.
wchar_t* CopyControlText(HWND control) {
    int length = GetWindowTextLengthW(control);
    wchar_t* text = static_cast<wchar_t*>(
        HeapAlloc(GetProcessHeap(), 0, (static_cast<SIZE_T>(length) + 1) * sizeof(wchar_t)));
    if (text) {
        GetWindowTextW(control, text, length + 1);
    }
    return text;
}

/// Expands a native button only as needed for its current localized text and native padding.
SIZE PreferredButtonSize(HWND button, const SIZE& minimum) {
    SIZE size = SIZE{};
    if (!SendMessageW(button, BCM_GETIDEALSIZE, 0, reinterpret_cast<LPARAM>(&size))) {
        wchar_t* text = CopyControlText(button);
        HDC dc = GetDC(button);
        if (text && dc) {
            HFONT font = reinterpret_cast<HFONT>(SendMessageW(button, WM_GETFONT, 0, 0));
            HGDIOBJ previous = font ? SelectObject(dc, font) : nullptr;
            RECT bounds = RECT{};
            DrawTextW(dc, text, -1, &bounds, DT_CALCRECT | DT_SINGLELINE);
            SIZE padding = DialogUnits(font, 12, 0);
            size.cx = bounds.right + padding.cx + 2 * GetSystemMetrics(SM_CXEDGE);
            size.cy = bounds.bottom + 2 * GetSystemMetrics(SM_CYEDGE);
            if (previous) {
                SelectObject(dc, previous);
            }
        }
        if (dc) {
            ReleaseDC(button, dc);
        }
        if (text) {
            HeapFree(GetProcessHeap(), 0, text);
        }
    }
    if (size.cx < minimum.cx) {
        size.cx = minimum.cx;
    }
    if (size.cy < minimum.cy) {
        size.cy = minimum.cy;
    }
    return size;
}

/// Maps shared regular-expression diagnostic keys to the application's localized messages.
const wchar_t* GetLocalizedText(AppLanguage language, std::string_view key) {
    if (key == "regexInvalid") {
        return GetLocalizedText(language, TXT_REGEX_INVALID);
    }
    if (key == "regexEscape") {
        return GetLocalizedText(language, TXT_REGEX_ESCAPE);
    }
    if (key == "regexBracket") {
        return GetLocalizedText(language, TXT_REGEX_BRACKET);
    }
    if (key == "regexParenthesis") {
        return GetLocalizedText(language, TXT_REGEX_PARENTHESIS);
    }
    if (key == "regexRepeat") {
        return GetLocalizedText(language, TXT_REGEX_REPEAT);
    }
    if (key == "regexRange") {
        return GetLocalizedText(language, TXT_REGEX_RANGE);
    }
    if (key == "regexComplexity") {
        return GetLocalizedText(language, TXT_REGEX_COMPLEXITY);
    }
    return L"";
}

/// Leaves screen-saver inhibition disabled for this document viewer.
bool ShouldInhibitScreenSaver() {
    return false;
}

/// Prefixes a localized caption with its mnemonic marker.
std::wstring Mnemonic(AppLanguage language, TextId id) {
    return L"&" + std::wstring(GetLocalizedText(language, id));
}

/// Loads a shared application icon at the requested size.
HICON LoadInformationFormIcon(HINSTANCE instance, int size) {
    return static_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(IDI_PILOX), IMAGE_ICON,
        size, size, LR_SHARED));
}

/// Sets DPI-appropriate native icons for the information or Find form.
void ApplyInformationFormIcons(HWND window, HINSTANCE instance, int iconIndex) {
    UINT dpi = GetSystemDialogDpi(window);
    int resource = iconIndex == 1 ? IDI_FIND : IDI_PILOX;
    HICON largeIcon = static_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(resource), IMAGE_ICON,
        MulDiv(32, dpi, 96), MulDiv(32, dpi, 96), LR_SHARED));
    HICON smallIcon = static_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(resource), IMAGE_ICON,
        MulDiv(16, dpi, 96), MulDiv(16, dpi, 96), LR_SHARED));
    SendMessageW(window, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(largeIcon));
    SendMessageW(window, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(smallIcon));
}

/// Runs an information form through the native modal dialog loop.
INT_PTR ShowModalInformationForm(HINSTANCE instance, const DLGTEMPLATE* definition, HWND owner,
        DLGPROC procedure, LPARAM parameter) {
    return DialogBoxIndirectParamW(instance, definition, owner, procedure, parameter);
}

/// Returns Pilox Help text in the requested language.
std::wstring InformationHelpText(AppLanguage language, bool applicationMode) {
    UNREFERENCED_PARAMETER(applicationMode);
    return GetLocalizedText(language, TXT_HELP_TEXT);
}

/// Saves About and Help placement through the application's selected settings backend.
void SaveInformationWindowPositions(const AppSettings& settings) {
    helpWindowState.SetSavingOptions(PersistWindowStateSavingOptions::None);
    aboutWindowState.SetSavingOptions(PersistWindowStateSavingOptions::None);
    if (!savePlacement || separateInformationProcess) {
        return;
    }
    HRESULT help = WriteWindowSettings(informationRegistryPath.c_str(), L"HelpForm",
        settings.helpWindowState);
    HRESULT about = WriteWindowSettings(informationRegistryPath.c_str(), L"AboutForm",
        settings.aboutWindowState, false, false);
    if (FAILED(help) || FAILED(about)) {
        OutputDebugStringW(L"Pilox: Could not save the information-window positions.\r\n");
    }
}

/// Saves Find placement after the form reports a placement change.
static void SaveFindWindowState(PersistWindowState* sender, const PersistWindowStateEventArgs& arguments,
        void* context) {
    UNREFERENCED_PARAMETER(arguments);
    UNREFERENCED_PARAMETER(context);
    HRESULT result = WriteWindowSettings(informationRegistryPath.c_str(), L"FindForm",
        sender->GetState(), true, false);
    if (FAILED(result)) {
        OutputDebugStringW(L"Pilox: Could not save the Find window position.\r\n");
    }
}

/// Restores Find form placement and configures its save callback.
static bool RestoreInformationFindPlacement(HWND window) {
    if (!window) {
        return true;
    }
    PersistWindowState* placement = static_cast<PersistWindowState*>(GetPropW(window,
        L"FortSoft.PersistWindowState"));
    if (!placement) {
        OutputDebugStringW(L"Pilox: The Find window has no attached window-state tracker.\r\n");
        return false;
    }
    placement->SetSavingOptions(PersistWindowStateSavingOptions::None);
    PersistWindowStateData saved = placement->GetState();
    HRESULT result = ReadWindowSettings(informationRegistryPath.c_str(), L"FindForm", saved);
    if (result == S_OK) {
        placement->Detach();
        placement->Load(saved);
        if (!placement->Attach(window, "FindForm")) {
            OutputDebugStringW(L"Pilox: Could not apply the Find window placement.\r\n");
            return false;
        }
    } else if (FAILED(result)) {
        OutputDebugStringW(L"Pilox: Could not load the Find window position.\r\n");
    }
    placement->SetSavedHandler(SaveFindWindowState);
    return true;
}

/// Matches information-form topmost state to the owner and attaches command routing.
void UpdateInformationWindowsTopmost(HWND owner) {
    HWND position = GetWindowLongPtrW(owner, GWL_EXSTYLE) & WS_EX_TOPMOST ? HWND_TOPMOST : HWND_NOTOPMOST;
    const HWND windows[] = { helpForm.GetWindow(), aboutForm.GetWindow(), GetInformationFindWindow() };
    for (HWND window : windows) {
        if (window != nullptr) {
            SetWindowPos(window, position, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }
    AttachInformationCommands(helpForm.GetWindow());
    AttachInformationCommands(aboutForm.GetWindow());
}

/// Refreshes information-form placement, localized content and Find captions as applicable.
void RefreshInformationWindows(HWND owner) {
    UNREFERENCED_PARAMETER(owner);
    SaveInformationWindowPositions(informationSettings);
    RefreshInformationWindows();
}

/// Refreshes information-form placement, localized content and Find captions as applicable.
void RefreshInformationWindows() {
    if (separateInformationProcess) {
        informationProcess.Refresh();
        return;
    }
    AppLanguage language = GetApplicationLanguage();
    helpForm.RefreshLanguage();
    aboutForm.Refresh(language);
    RefreshInformationCommandsLanguage();
}

/// Initializes information-form objects, placement identities and optional separate-process hosting.
void InitializeInformationWindows(HINSTANCE instance, const wchar_t* registryPath, bool separateProcess) {
    hInstance = instance;
    separateInformationProcess = separateProcess;
    informationProcess.Initialize(registryPath);
    savePlacement = registryPath != nullptr && *registryPath != L'\0';
    informationRegistryPath = registryPath ? registryPath : L"";
    helpWindowState.SetSavingOptions(PersistWindowStateSavingOptions::None);
    aboutWindowState.SetSavingOptions(PersistWindowStateSavingOptions::None);
    HRESULT help = ReadWindowSettings(registryPath, L"HelpForm", informationSettings.helpWindowState);
    HRESULT about = ReadWindowSettings(registryPath, L"AboutForm", informationSettings.aboutWindowState);
    if (FAILED(help) || FAILED(about)) {
        OutputDebugStringW(L"Pilox: Could not load the information-window positions.\r\n");
    }
    bool helpConfigured = helpWindowState.SetRegistryPath(registryPath);
    bool aboutConfigured = aboutWindowState.SetRegistryPath(registryPath);
    if (!helpConfigured || !aboutConfigured) {
        OutputDebugStringW(L"Pilox: Could not configure AboutForm and HelpForm placement.\r\n");
    }
}

/// Shows the selected About or Help form locally or through the information process.
void ShowInformationWindow(bool help) {
    if (separateInformationProcess) {
        HRESULT result = informationProcess.Show(help);
        if (FAILED(result)) {
            wchar_t error[512] = {};
            swprintf_s(error, L"%s: %s\n0x%08lX", T(help ? TXT_HELP : TXT_ABOUT),
                T(TXT_OPERATION_FAILED), result);
            MessageBoxW(nullptr, error, PRODUCT_NAME, MB_OK | MB_ICONERROR);
        }
        return;
    }
    if (!InitializeInformationCommands(hInstance)) {
        MessageBoxW(nullptr, T(TXT_FIND_FAILED), PRODUCT_NAME, MB_OK | MB_ICONERROR);
        return;
    }
    AppLanguage language = GetApplicationLanguage();
    if (help) {
        helpForm.Show(nullptr, &helpWindowState);
    } else {
        aboutForm.Show(nullptr, hInstance, informationSettings, aboutWindowState, language);
    }
    HWND current = GetInformationWindow(help);
    AttachInformationCommands(current);
}

/// Processes Find shortcuts and native dialog keyboard input for About and Help.
bool TranslateInformationMessage(MSG* message) {
    if (TranslateInformationCommands(message)) {
        return true;
    }
    HWND help = helpForm.GetWindow();
    HWND about = aboutForm.GetWindow();
    return help && IsDialogMessageW(help, message) || about && IsDialogMessageW(about, message);
}

/// Closes the information process, command routing and local About and Help forms.
void CloseInformationWindows() {
    informationProcess.Close();
    CloseInformationCommands();
    helpForm.Close();
    aboutForm.Close();
}

/// Returns the current Help or About window handle.
HWND GetInformationWindow(bool help) {
    if (help) {
        return helpForm.GetWindow();
    }
    return aboutForm.GetWindow();
}

/// Lets information windows handle Enter, Escape and Tab from their read-only text fields.
LRESULT CALLBACK InformationTextSubclassProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam,
        UINT_PTR subclassId, DWORD_PTR referenceData) {
    UNREFERENCED_PARAMETER(referenceData);
    if (msg == WM_GETDLGCODE) {
        LRESULT result = DefSubclassProc(window, msg, wParam, lParam);
        if (wParam == VK_RETURN || wParam == VK_ESCAPE || wParam == VK_TAB) {
            result &= ~DLGC_WANTALLKEYS;
        }
        return result;
    }
    if (msg == WM_NCDESTROY) {
        RemoveWindowSubclass(window, InformationTextSubclassProc, subclassId);
    }
    return DefSubclassProc(window, msg, wParam, lParam);
}

/// Creates the shared startup state used to launch the information-form process.
static HRESULT CreateInformationStartup(DWORD childId, const std::wstring& path, HANDLE& mapping) {
    TaskbarIpcSecurity security;
    HRESULT result = security.Initialize();
    if (FAILED(result)) {
        return result;
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Information.%lu.Startup", childId);
    mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, security.Get(), PAGE_READWRITE, 0,
        sizeof(InformationStartup), name);
    if (!mapping) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    InformationStartup* data = static_cast<InformationStartup*>(
        MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, sizeof(InformationStartup)));
    if (!data) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (path.size() >= ARRAYSIZE(data->registryPath)) {
        result = HRESULT_FROM_WIN32(ERROR_BUFFER_OVERFLOW);
    } else {
        ZeroMemory(data, sizeof(*data));
        data->ownerProcess = GetCurrentProcessId();
        wcscpy_s(data->registryPath, path.c_str());
    }
    UnmapViewOfFile(data);
    return result;
}

/// Closes the information-process connection and its owned handles.
InformationProcess::~InformationProcess() {
    Close();
}

/// Records the module and registry path used for information-form startup.
void InformationProcess::Initialize(const wchar_t* path) {
    registryPath = path ? path : L"";
}

/// Finds the controller window belonging to the information-form process.
HWND InformationProcess::Controller() const {
    if (!process || WaitForSingleObject(process, 0) != WAIT_TIMEOUT) {
        return nullptr;
    }
    std::wstring title = std::to_wstring(GetCurrentProcessId());
    HWND window = FindWindowExW(HWND_MESSAGE, nullptr, InformationClass, title.c_str());
    DWORD identifier = 0;
    GetWindowThreadProcessId(window, &identifier);
    if (identifier == GetProcessId(process)) {
        return window;
    }
    return nullptr;
}

/// Checks that the desktop user can open the switcher's owner-only IPC objects.
static HRESULT CheckSwitcherDesktopUser(HANDLE token) {
    alignas(TOKEN_USER) BYTE owner[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE]{};
    alignas(TOKEN_USER) BYTE desktop[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE]{};
    HANDLE ownerToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &ownerToken)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD bytes = 0;
    BOOL read = GetTokenInformation(ownerToken, TokenUser, owner, sizeof(owner), &bytes);
    DWORD error = read ? ERROR_SUCCESS : GetLastError();
    CloseHandle(ownerToken);
    if (!read) {
        return HRESULT_FROM_WIN32(error);
    }
    if (!GetTokenInformation(token, TokenUser, desktop, sizeof(desktop), &bytes)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    PSID ownerSid = reinterpret_cast<TOKEN_USER*>(owner)->User.Sid;
    PSID desktopSid = reinterpret_cast<TOKEN_USER*>(desktop)->User.Sid;
    if (EqualSid(ownerSid, desktopSid)) {
        return S_OK;
    }
    return E_ACCESSDENIED;
}

/// Starts a suspended Pilox companion on the calling thread's desktop with the shell user's token.
static HRESULT StartDesktopCompanion(const std::wstring& application, const wchar_t* directory,
        bool requireSameUser, _Out_ PROCESS_INFORMATION& child) {
    DWORD shellId = 0;
    GetWindowThreadProcessId(GetShellWindow(), &shellId);
    HANDLE shell = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, shellId);
    if (!shell) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HANDLE token = nullptr;
    BOOL opened = OpenProcessToken(shell, TOKEN_QUERY | TOKEN_DUPLICATE, &token);
    DWORD error = opened ? ERROR_SUCCESS : GetLastError();
    CloseHandle(shell);
    if (!opened) {
        return HRESULT_FROM_WIN32(error);
    }
    if (requireSameUser) {
        HRESULT result = CheckSwitcherDesktopUser(token);
        if (FAILED(result)) {
            CloseHandle(token);
            return result;
        }
    }
    DWORD bytes = 0;
    HANDLE primary = nullptr;
    BOOL duplicated = DuplicateTokenEx(token, MAXIMUM_ALLOWED, nullptr, SecurityImpersonation,
        TokenPrimary, &primary);
    if (duplicated) {
        error = ERROR_SUCCESS;
    } else {
        error = GetLastError();
    }
    CloseHandle(token);
    if (!duplicated) {
        return HRESULT_FROM_WIN32(error);
    }
    std::wstring command = L"\"" + application + L"\"";
    STARTUPINFOW startup = {};
    startup.cb = sizeof(startup);
    wchar_t station[256] = {};
    wchar_t desktop[256] = {};
    if (!GetUserObjectInformationW(GetProcessWindowStation(), UOI_NAME, station, sizeof(station), &bytes)) {
        error = GetLastError();
        CloseHandle(primary);
        return HRESULT_FROM_WIN32(error);
    }
    if (!GetUserObjectInformationW(GetThreadDesktop(GetCurrentThreadId()), UOI_NAME, desktop, sizeof(desktop),
            &bytes)) {
        error = GetLastError();
        CloseHandle(primary);
        return HRESULT_FROM_WIN32(error);
    }
    std::wstring targetDesktop = std::wstring(station) + L"\\" + desktop;
    startup.lpDesktop = targetDesktop.data();
    BOOL created = CreateProcessWithTokenW(primary, 0, application.c_str(), command.data(),
        CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW | CREATE_SUSPENDED, nullptr, directory, &startup,
        &child);
    if (created) {
        error = ERROR_SUCCESS;
    } else {
        error = GetLastError();
    }
    CloseHandle(primary);
    if (!created) {
        return HRESULT_FROM_WIN32(error);
    }
    return S_OK;
}

/// Starts the information-form process with its shared startup state.
HRESULT InformationProcess::Start() {
    if (process) {
        if (WaitForSingleObject(process, 0) == WAIT_TIMEOUT) {
            return WaitForController();
        }
        CloseHandle(process);
        process = nullptr;
    }
    std::wstring application(32768, L'\0');
    DWORD length = GetModuleFileNameW(nullptr, application.data(), static_cast<DWORD>(application.size()));
    if (!length) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (length >= application.size()) {
        return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    }
    application.resize(length);
    PROCESS_INFORMATION child{};
    HRESULT result = StartDesktopCompanion(application, nullptr, false, child);
    if (FAILED(result)) {
        return result;
    }
    HANDLE mapping = nullptr;
    result = CreateInformationStartup(child.dwProcessId, registryPath, mapping);
    if (SUCCEEDED(result) && ResumeThread(child.hThread) == static_cast<DWORD>(-1)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(child.hThread);
    if (FAILED(result)) {
        if (!TerminateProcess(child.hProcess, ERROR_CANCELLED)) {
            OutputDebugStringW(L"Pilox could not cancel its suspended information process.\n");
        }
        CloseHandle(child.hProcess);
    } else {
        process = child.hProcess;
        result = WaitForController();
    }
    CloseHandle(mapping);
    return result;
}

/// Waits for the information process to publish its controller window.
HRESULT InformationProcess::WaitForController() {
    ULONGLONG started = GetTickCount64();
    while (!Controller()) {
        DWORD wait = WaitForSingleObject(process, 50);
        if (wait == WAIT_FAILED) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        if (wait == WAIT_OBJECT_0) {
            DWORD code = ERROR_PROCESS_ABORTED;
            GetExitCodeProcess(process, &code);
            return HRESULT_FROM_WIN32(code ? code : ERROR_PROCESS_ABORTED);
        }
        if (GetTickCount64() - started >= 5000) {
            return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
        }
    }
    return S_OK;
}

/// Requests the chosen information form from the separate process.
HRESULT InformationProcess::Show(bool help) {
    HWND window = Controller();
    if (!window) {
        HRESULT result = Start();
        if (FAILED(result)) {
            return result;
        }
        window = Controller();
    }
    AllowSetForegroundWindow(GetProcessId(process));
    DWORD_PTR shown = 0;
    WPARAM command = help ? HelpInformation : AboutInformation;
    if (!SendMessageTimeoutW(window, InformationMessage, command, 0, SMTO_ABORTIFHUNG, 5000, &shown)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (shown) {
        return S_OK;
    }
    return E_FAIL;
}

/// Forwards updated application preferences to the information process.
void InformationProcess::Refresh() {
    HWND window = Controller();
    if (window && !PostMessageW(window, InformationMessage, RefreshInformation, 0)) {
        OutputDebugStringW(L"Pilox: Could not refresh the information process.\r\n");
    }
}

/// Requests information-process shutdown and releases the connection handles.
void InformationProcess::Close() {
    if (!process) {
        return;
    }
    HWND window = Controller();
    if (window) {
        if (!PostMessageW(window, InformationMessage, CloseInformation, 0)) {
            OutputDebugStringW(L"Pilox: Could not close the information process.\r\n");
        }
        if (WaitForSingleObject(process, 5000) != WAIT_OBJECT_0) {
            OutputDebugStringW(L"Pilox: The information process has not completed shutdown.\r\n");
        }
    }
    CloseHandle(process);
    process = nullptr;
}

/// Dispatches information-form requests and manages the information process's message loop.
static LRESULT CALLBACK InformationProcessProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == InformationMessage) {
        if (wParam == AboutInformation || wParam == HelpInformation) {
            bool help = wParam == HelpInformation;
            ShowInformationWindow(help);
            return GetInformationWindow(help) != nullptr;
        }
        if (wParam == RefreshInformation) {
            LoadApplicationLanguage();
            RefreshInformationWindows();
            return 1;
        }
        if (wParam == CloseInformation) {
            PostQuitMessage(0);
            return 1;
        }
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

/// Runs information-form hosting when the inherited startup state identifies that role.
bool RunInformationProcess(HINSTANCE instance, int& exitCode) {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Information.%lu.Startup", GetCurrentProcessId());
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, name);
    if (!mapping) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND) {
            return false;
        }
        exitCode = static_cast<int>(error);
        return true;
    }
    const InformationStartup* data = static_cast<const InformationStartup*>(
        MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(InformationStartup)));
    if (!data) {
        exitCode = static_cast<int>(GetLastError());
        CloseHandle(mapping);
        return true;
    }
    DWORD parent = data->ownerProcess;
    size_t length = wcsnlen_s(data->registryPath, ARRAYSIZE(data->registryPath));
    bool valid = parent
        && parent != GetCurrentProcessId()
        && length < ARRAYSIZE(data->registryPath)
        && !IsUserAnAdmin();
    std::wstring path;
    if (valid) {
        path.assign(data->registryPath, length);
    }
    UnmapViewOfFile(data);
    CloseHandle(mapping);
    if (!valid) {
        exitCode = ERROR_INVALID_DATA;
        return true;
    }
    HANDLE owner = OpenProcess(SYNCHRONIZE, FALSE, parent);
    if (!owner) {
        exitCode = static_cast<int>(GetLastError());
        return true;
    }
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) {
        CloseHandle(owner);
        exitCode = static_cast<int>(initialized);
        return true;
    }
    INITCOMMONCONTROLSEX controls{ sizeof(controls), ICC_LINK_CLASS | ICC_STANDARD_CLASSES };
    if (!InitCommonControlsEx(&controls)) {
        exitCode = static_cast<int>(GetLastError());
        CoUninitialize();
        CloseHandle(owner);
        return true;
    }
    LoadApplicationLanguage();
    InitializeInformationWindows(instance, path.c_str());
    WNDCLASSW definition = {};
    definition.lpfnWndProc = InformationProcessProcedure;
    definition.hInstance = instance;
    definition.lpszClassName = InformationClass;
    if (!RegisterClassW(&definition)) {
        exitCode = static_cast<int>(GetLastError());
        CoUninitialize();
        CloseHandle(owner);
        return true;
    }
    std::wstring title = std::to_wstring(parent);
    HWND window = CreateWindowExW(WS_EX_NOACTIVATE, InformationClass, title.c_str(),
        0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, instance, nullptr);
    if (!window) {
        exitCode = static_cast<int>(GetLastError());
    } else {
        exitCode = 0;
        bool running = true;
        while (running) {
            MSG message = {};
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_QUIT) {
                    running = false;
                    break;
                }
                if (!TranslateInformationMessage(&message)) {
                    TranslateMessage(&message);
                    DispatchMessageW(&message);
                }
            }
            if (running) {
                DWORD wait = MsgWaitForMultipleObjects(1, &owner, FALSE, INFINITE, QS_ALLINPUT);
                if (wait == WAIT_FAILED) {
                    exitCode = static_cast<int>(GetLastError());
                    running = false;
                } else if (wait == WAIT_OBJECT_0) {
                    running = false;
                }
            }
        }
        CloseInformationWindows();
        DestroyWindow(window);
    }
    CoUninitialize();
    CloseHandle(owner);
    return true;
}

/// Relaunches the application with the administrator privileges required by its window features.
DWORD ElevateApplication(const wchar_t* commandLine) {
    std::wstring application(32768, L'\0');
    DWORD length = GetModuleFileNameW(nullptr, application.data(), static_cast<DWORD>(application.size()));
    if (!length) {
        return GetLastError();
    }
    if (length >= application.size()) {
        return ERROR_INSUFFICIENT_BUFFER;
    }
    application.resize(length);
    SHELLEXECUTEINFOW execute = {};
    execute.cbSize = sizeof(execute);
    execute.lpVerb = L"runas";
    execute.lpFile = application.c_str();
    execute.lpParameters = commandLine;
    execute.nShow = SW_HIDE;
    if (ShellExecuteExW(&execute)) {
        return ERROR_SUCCESS;
    }
    return GetLastError();
}

/// Calculates the checksum used to compare an embedded payload with its cached file.
static DWORD PayloadCrc(const BYTE* p, DWORD n) {
    DWORD c = ~0UL;
    while (n--) {
        c ^= *p++;
        for (int k = 0; k < 8; k++) {
            c = c >> 1 ^ 0UL - (c & 1) & 0xEDB88320UL;
        }
    }
    return ~c;
}

/// Creates the application directory used for extracted runtime payloads.
HRESULT PreparePayloadDirectory(std::wstring& directory) {
    wchar_t local[MAX_PATH]{};
    HRESULT result = SHGetFolderPathW(nullptr, CSIDL_LOCAL_APPDATA, nullptr, SHGFP_TYPE_CURRENT, local);
    if (FAILED(result)) {
        return result;
    }
    directory = std::wstring(local) + L"\\FortSoft\\Pilox";
    int created = SHCreateDirectoryExW(nullptr, directory.c_str(), nullptr);
    if (created != ERROR_SUCCESS && created != ERROR_ALREADY_EXISTS) {
        directory.clear();
        return HRESULT_FROM_WIN32(created);
    }
    return S_OK;
}

/// Prepares the runtime directory and extracts the shell payloads required by this build.
HRESULT ShellPayload::Prepare() {
    if (!directory.empty()) {
        return S_FALSE;
    }
    HRESULT result = PreparePayloadDirectory(directory);
    if (FAILED(result)) {
        return result;
    }
    result = Extract(IDR_SHELL_HOOK64, L"PiloxShellHook.dll");
    if (SUCCEEDED(result)) {
        result = Extract(IDR_SHELL_HOST64, L"PiloxShellHost.exe");
    }
    if (SUCCEEDED(result)) {
        result = Extract(IDR_SWITCHER_CORE64, L"PiloxWindowSwitcher.dll");
    }
    if (SUCCEEDED(result)) {
        result = Extract(IDR_IMAGE_LIBRARY, L"Resources.dll");
    }
    if (SUCCEEDED(result)) {
        result = Extract(IDR_SWITCHER_HOST64, L"PiloxWindowSwitcher.exe");
    }
    if (FAILED(result)) {
        directory.clear();
    }
    return result;
}

/// Extracts one embedded shell payload to its fixed runtime filename.
HRESULT ShellPayload::Extract(int resourceId, const wchar_t* name) const {
    std::wstring path = directory + L"\\" + name;
    return ExtractPayloadResource(resourceId, path);
}

/// Starts the extracted window switcher in its payload directory.
HRESULT ShellPayload::StartWindowSwitcher(_Out_ PROCESS_INFORMATION& child) const {
    return StartDesktopCompanion(directory + L"\\PiloxWindowSwitcher.exe", directory.c_str(), true, child);
}

/// Returns the prepared shell-payload directory.
const std::wstring& ShellPayload::Directory() const {
    return directory;
}

/// Prepares the runtime directory and extracts the bundled Start-menu payloads.
HRESULT StartMenuPayload::Prepare() {
    if (!directory.empty()) {
        return S_FALSE;
    }
    HRESULT result = PreparePayloadDirectory(directory);
    if (FAILED(result)) {
        return result;
    }
    for (const StartPayloadEntry& entry : StartPayloadEntries) {
        result = Extract(entry.id, entry.name);
        if (FAILED(result)) {
            break;
        }
    }
    if (FAILED(result)) {
        directory.clear();
    }
    return result;
}

/// Extracts one embedded Start-menu payload to its fixed runtime filename.
HRESULT StartMenuPayload::Extract(int resourceId, const wchar_t* name) const {
    std::wstring path = directory + L"\\" + name;
    return ExtractPayloadResource(resourceId, path);
}

/// Returns the prepared Start-menu payload directory.
const std::wstring& StartMenuPayload::Directory() const {
    return directory;
}

/// Reads a Start-menu payload file into the supplied byte buffer.
static HRESULT ReadStartFile(const std::wstring& path, std::vector<BYTE>& bytes) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    LARGE_INTEGER size{};
    HRESULT status = S_OK;
    if (!GetFileSizeEx(file, &size)) {
        status = HRESULT_FROM_WIN32(GetLastError());
    } else if (size.QuadPart <= 0 || size.QuadPart > 64 * 1024 * 1024) {
        status = HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
    } else {
        bytes.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(file, bytes.data(), static_cast<DWORD>(bytes.size()), &read, nullptr)) {
            status = HRESULT_FROM_WIN32(GetLastError());
        } else if (read != bytes.size()) {
            status = HRESULT_FROM_WIN32(ERROR_READ_FAULT);
        }
    }
    CloseHandle(file);
    return status;
}

/// Compares two Start-menu files and reports missing or differing content.
HRESULT CompareStartFiles(const std::wstring& first, const std::wstring& second) {
    std::vector<BYTE> firstBytes;
    std::vector<BYTE> secondBytes;
    HRESULT status = ReadStartFile(first, firstBytes);
    if (SUCCEEDED(status)) {
        status = ReadStartFile(second, secondBytes);
    }
    if (SUCCEEDED(status) && firstBytes != secondBytes) {
        status = HRESULT_FROM_WIN32(ERROR_CRC);
    }
    return status;
}

/// Checks whether a candidate Start-menu integration file belongs to ExplorerPatcher.
bool IsStartExplorerPatcherFile(const std::wstring& path) {
    DWORD ignored = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &ignored);
    if (!size) {
        return false;
    }
    std::vector<BYTE> version(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, version.data())) {
        return false;
    }
    wchar_t* name = nullptr;
    UINT length = 0;
    BOOL queried = VerQueryValueW(version.data(), L"\\StringFileInfo\\040904B0\\ProductName",
        reinterpret_cast<void**>(&name), &length);
    return queried && name && wcscmp(name, L"ExplorerPatcher") == 0;
}

/// Checks for the ExplorerPatcher Start-menu integration relevant to Pilox.
bool IsStartExplorerPatcherInstalled() {
    wchar_t windows[MAX_PATH]{};
    if (!GetWindowsDirectoryW(windows, ARRAYSIZE(windows))) {
        return true;
    }
    std::wstring loader = std::wstring(windows) + L"\\dxgi.dll";
    return IsStartExplorerPatcherFile(loader);
}

/// Releases the decoded payload buffer owned by the extraction path.
static void ReleasePayloadBytes(BYTE* bytes) {
    if (!HeapFree(GetProcessHeap(), 0, bytes)) {
        OutputDebugStringW(L"Pilox could not release its decoded resource buffer.\n");
    }
}

/// Loads and decodes an embedded binary resource into an owned byte buffer.
HRESULT ReadPayloadResource(int identifier, std::vector<BYTE>& bytes) {
    bytes.clear();
    HINSTANCE instance = GetModuleHandleW(nullptr);
    HRSRC resource = FindResourceW(instance, MAKEINTRESOURCEW(identifier), RT_RCDATA);
    HGLOBAL loaded = resource ? LoadResource(instance, resource) : nullptr;
    const BYTE* packed = loaded ? static_cast<const BYTE*>(LockResource(loaded)) : nullptr;
    DWORD packedSize = resource ? SizeofResource(instance, resource) : 0;
    if (!packed || !packedSize) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    BYTE* unpacked = nullptr;
    DWORD size = 0;
    if (!UnpackLibraryBytes(packed, packedSize, &unpacked, &size)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    std::unique_ptr<BYTE, decltype(&ReleasePayloadBytes)> buffer(unpacked, ReleasePayloadBytes);
    bytes.assign(buffer.get(), buffer.get() + size);
    return S_OK;
}

/// Checks whether the fixed cached payload has the expected length and checksum.
static bool CachedPayloadMatches(const std::wstring& path, DWORD size, DWORD checksum) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER length{};
    bool matches = GetFileSizeEx(file, &length) && length.QuadPart == size;
    if (matches) {
        std::vector<BYTE> bytes(size);
        DWORD offset = 0;
        while (matches && offset < size) {
            DWORD received = 0;
            matches = ReadFile(file, bytes.data() + offset, size - offset, &received, nullptr)
                && received != 0;
            offset += received;
        }
        matches = matches && PayloadCrc(bytes.data(), size) == checksum;
    }
    CloseHandle(file);
    return matches;
}

/// Writes and flushes the unpacked bytes before publishing the temporary cache file.
static HRESULT WritePayloadBytes(const wchar_t* path, const std::vector<BYTE>& bytes) {
    HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, nullptr, TRUNCATE_EXISTING, FILE_ATTRIBUTE_NORMAL,
        nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    DWORD size = static_cast<DWORD>(bytes.size());
    DWORD offset = 0;
    while (SUCCEEDED(result) && offset < size) {
        DWORD written = 0;
        if (!WriteFile(file, bytes.data() + offset, size - offset, &written, nullptr)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else if (!written) {
            result = HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);
        }
        offset += written;
    }
    if (SUCCEEDED(result) && !FlushFileBuffers(file)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    if (!CloseHandle(file) && SUCCEEDED(result)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    return result;
}

/// Reads the embedded length and checksum for validating cached payloads.
static HRESULT ReadPayloadIdentity(int identifier, DWORD& size, DWORD& checksum) {
    HINSTANCE instance = GetModuleHandleW(nullptr);
    HRSRC resource = FindResourceW(instance, MAKEINTRESOURCEW(identifier), RT_RCDATA);
    HGLOBAL loaded = resource ? LoadResource(instance, resource) : nullptr;
    const BYTE* packed = loaded ? static_cast<const BYTE*>(LockResource(loaded)) : nullptr;
    DWORD packedSize = resource ? SizeofResource(instance, resource) : 0;
    if (!packed || packedSize <= 12) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    DWORD signature = 0;
    std::memcpy(&signature, packed, sizeof(signature));
    std::memcpy(&size, packed + 4, sizeof(size));
    std::memcpy(&checksum, packed + 8, sizeof(checksum));
    if (signature != 0x4D494450 || !size || size > 128UL * 1024 * 1024) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    return S_OK;
}

/// Installs a complete file or reuses the same payload published concurrently by another session.
static HRESULT InstallCachedPayload(const wchar_t* temporary, const std::wstring& path, DWORD size,
        DWORD checksum) {
    constexpr DWORD flags = MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH;
    if (MoveFileExW(temporary, path.c_str(), flags)) {
        return S_OK;
    }
    DWORD error = GetLastError();
    if (CachedPayloadMatches(path, size, checksum)) {
        return S_FALSE;
    }
    if (error == ERROR_SHARING_VIOLATION
            || error == ERROR_USER_MAPPED_FILE
            || error == ERROR_ACCESS_DENIED) {
        HRESULT released = WaitForModuleRelease(path);
        if (SUCCEEDED(released)) {
            if (MoveFileExW(temporary, path.c_str(), flags)) {
                return S_OK;
            }
            error = GetLastError();
            if (CachedPayloadMatches(path, size, checksum)) {
                return S_FALSE;
            }
        }
    }
    return HRESULT_FROM_WIN32(error);
}

/// Publishes only complete files and accepts a matching image installed by another session.
static HRESULT PublishCachedPayload(int identifier, const std::wstring& path, DWORD size, DWORD checksum) {
    if (CachedPayloadMatches(path, size, checksum)) {
        return S_OK;
    }
    std::vector<BYTE> bytes;
    HRESULT result = ReadPayloadResource(identifier, bytes);
    if (FAILED(result)) {
        return result;
    }
    std::wstring parent = path.substr(0, path.find_last_of(L"\\/"));
    int created = SHCreateDirectoryExW(nullptr, parent.c_str(), nullptr);
    if (created != ERROR_SUCCESS && created != ERROR_ALREADY_EXISTS) {
        return HRESULT_FROM_WIN32(created);
    }
    wchar_t temporary[MAX_PATH]{};
    if (!GetTempFileNameW(parent.c_str(), L"plx", 0, temporary)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    result = WritePayloadBytes(temporary, bytes);
    if (SUCCEEDED(result)) {
        result = InstallCachedPayload(temporary, path, size, checksum);
        if (result == S_OK) {
            return S_OK;
        }
    }
    if (!DeleteFileW(temporary)) {
        wchar_t message[128]{};
        swprintf_s(message, L"Pilox could not remove its temporary payload: 0x%08lX\n", GetLastError());
        OutputDebugStringW(message);
    }
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

/// Reuses a matching cached payload or extracts the embedded resource to the fixed path.
HRESULT ExtractPayloadResource(int identifier, const std::wstring& path) {
    DWORD size = 0;
    DWORD checksum = 0;
    HRESULT result = ReadPayloadIdentity(identifier, size, checksum);
    if (FAILED(result)) {
        return result;
    }
    return PublishCachedPayload(identifier, path, size, checksum);
}

/// Extracts the hook to its fixed filename and keeps it available through host startup.
HRESULT ExtractVisualStylesHook(int identifier, const std::wstring& directory, const wchar_t* name,
        std::wstring& path, HANDLE& imageFile) {
    imageFile = INVALID_HANDLE_VALUE;
    DWORD size = 0;
    DWORD checksum = 0;
    HRESULT result = ReadPayloadIdentity(identifier, size, checksum);
    if (FAILED(result)) {
        return result;
    }
    path = directory + L"\\" + name + L".dll";
    result = PublishCachedPayload(identifier, path, size, checksum);
    if (FAILED(result)) {
        return result;
    }
    imageFile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (imageFile == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (!CachedPayloadMatches(path, size, checksum)) {
        CloseHandle(imageFile);
        imageFile = INVALID_HANDLE_VALUE;
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    return S_OK;
}

/// Captures the active report and attaches the printer selected through the classic print dialog.
static PrintJob* ChooseReportPrinter(HWND owner, HWND edit, const wchar_t* title, PrintSettings& settings,
        wchar_t* error, int errorCapacity) {
    error[0] = 0;
    PrintJob* job = CapturePrintJob(owner, edit, title, settings.GetMargins());
    if (!job) {
        wcsncpy_s(error, errorCapacity, T(TXT_PRINT_FAILED), _TRUNCATE);
        return nullptr;
    }
    job->printer = settings.ChoosePrinter(owner, &job->printToFile, T(TXT_PRINT_FAILED),
        error, errorCapacity);
    if (!job->printer) {
        FreePrintJob(job);
        return nullptr;
    }
    return job;
}

/// Paginates and prints the captured text with its font and margins while honoring cancellation.
static bool PrintReportPages(PrintJob* job) {
    if (job->canceled || !job->fontDpi) {
        return false;
    }
    PrintLayout layout;
    RECT area = PrintContentRect(job->printer, job->margins);
    if (!layout.Initialize(*job, job->printer, area, GetDeviceCaps(job->printer, LOGPIXELSX),
            GetDeviceCaps(job->printer, LOGPIXELSY))) {
        return false;
    }
    DOCINFOW document = DOCINFOW{};
    document.cbSize = sizeof(document);
    document.lpszDocName = job->title;
    document.lpszOutput = job->printToFile ? L"FILE:" : nullptr;
    bool started = !job->canceled && StartDocW(job->printer, &document) > 0;
    bool success = started;
    for (UINT page = 0; page < layout.GetPageCount() && success; ++page) {
        if (job->canceled || StartPage(job->printer) <= 0) {
            success = false;
            break;
        }
        success = layout.DrawPage(job->printer, page) && EndPage(job->printer) > 0;
    }
    if (success && !job->canceled) {
        success = EndDoc(job->printer) > 0;
    } else {
        success = false;
    }
    if (!success) {
        DWORD failure = GetLastError();
        if (failure == ERROR_CANCELLED || failure == ERROR_PRINT_CANCELLED) {
            InterlockedExchange(&job->canceled, 1);
        }
        if (started) {
            AbortDoc(job->printer);
        }
    }
    return success;
}

/// Captures the plain-text edit, its effective font, DPI, title and margins.
PrintJob* CapturePrintJob(HWND owner, HWND edit, const wchar_t* title, const RECT& margins) {
    PrintJob* job = static_cast<PrintJob*>(HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, sizeof(PrintJob)));
    if (job == nullptr) {
        return nullptr;
    }
    job->target = owner;
    job->fontDpi = GetSystemDialogDpi(edit);
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(edit, WM_GETFONT, 0, 0));
    job->report = CopyControlText(edit);
    if (job->report == nullptr || GetObjectW(font, sizeof(job->font), &job->font) != sizeof(job->font)) {
        FreePrintJob(job);
        return nullptr;
    }
    wcsncpy_s(job->title, title, _TRUNCATE);
    job->margins = margins;
    return job;
}

/// Captures immutable text before opening the selected native printing path.
static void PrintReport() {
    if (informationClosing || printThread || modernPrint || printDialogOpen) {
        return;
    }
    HWND edit = TextTarget();
    if (edit == nullptr) {
        return;
    }
    HWND window = GetParent(edit);
    wchar_t title[MAX_PATH] = {};
    GetWindowTextW(window, title, ARRAYSIZE(title));
    if (UseModernPrintDialog()) {
        PrintJob* snapshot = CapturePrintJob(informationOwner, edit, title, printSettings.GetMargins());
        if (snapshot) {
            modernPrint = CreateModernPrint(snapshot, printSettings, modernPrintCompleteMessage);
        } else {
            modernPrint = nullptr;
        }
        HRESULT result;
        if (modernPrint) {
            result = ShowModernPrint(modernPrint, window);
        } else {
            result = E_OUTOFMEMORY;
        }
        if (FAILED(result)) {
            CloseModernPrint(modernPrint);
            modernPrint = nullptr;
            if (result != HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
                MessageBoxW(window, T(TXT_PRINT_FAILED), PRODUCT_NAME, MB_OK | MB_ICONERROR);
            }
        }
        return;
    }
    wchar_t error[512] = {};
    printDialogOpen = true;
    PrintJob* job = ChooseReportPrinter(window, edit, title, printSettings, error, ARRAYSIZE(error));
    printDialogOpen = false;
    if (job == nullptr) {
        if (*error) {
            MessageBoxW(window, error, PRODUCT_NAME, MB_OK | MB_ICONERROR);
        }
        return;
    }
    job->target = informationOwner;
    activePrintJob = job;
    printThread = CreateThread(nullptr, 0, PrintDocument, job, 0, nullptr);
    if (printThread == nullptr) {
        FreePrintJob(job);
        activePrintJob = nullptr;
        MessageBoxW(window, T(TXT_PRINT_FAILED), PRODUCT_NAME, MB_OK | MB_ICONERROR);
    }
}

/// Prints the captured pages and posts completion without accessing the originating edit.
static DWORD WINAPI PrintDocument(void* parameter) {
    PrintJob* job = static_cast<PrintJob*>(parameter);
    job->success = PrintReportPages(job);
    if (!PostMessageW(job->target, printCompleteMessage, 0, reinterpret_cast<LPARAM>(job))) {
        OutputDebugStringW(L"Pilox: posting print completion failed.\n");
    }
    return 0;
}

/// Releases a completed classic print job on the UI thread.
static void CompletePrint(PrintJob* job) {
    if (job != activePrintJob) {
        return;
    }
    WaitForSingleObject(printThread, INFINITE);
    CloseHandle(printThread);
    printThread = nullptr;
    activePrintJob = nullptr;
    bool failed = !job->success && !job->canceled;
    FreePrintJob(job);
    if (failed && !informationClosing) {
        MessageBoxW(informationOwner, T(TXT_PRINT_FAILED), PRODUCT_NAME, MB_OK | MB_ICONERROR);
    }
}

/// Releases the notification reference and any still-active modern print source.
static void CompleteModernPrint(ModernPrintDialog* completed) {
    if (completed != modernPrint) {
        ReleaseModernPrint(completed);
        return;
    }
    bool failed = CloseModernPrint(modernPrint);
    modernPrint = nullptr;
    ReleaseModernPrint(completed);
    if (failed && !informationClosing) {
        MessageBoxW(informationOwner, T(TXT_PRINT_FAILED), PRODUCT_NAME, MB_OK | MB_ICONERROR);
    }
}

/// Closes Find and releases command resources when outstanding printing permits cleanup.
void CloseInformationCommands() {
    informationClosing = true;
    find.Close();
    find.SetTarget(nullptr);
    if (modernPrint != nullptr) {
        CloseModernPrint(modernPrint);
        modernPrint = nullptr;
    }
    if (printThread != nullptr) {
        InterlockedExchange(&activePrintJob->canceled, 1);
        CancelDC(activePrintJob->printer);
        WaitForSingleObject(printThread, INFINITE);
        CloseHandle(printThread);
        FreePrintJob(activePrintJob);
        printThread = nullptr;
        activePrintJob = nullptr;
    }
    if (informationOwner != nullptr) {
        MSG pending = {};
        while (PeekMessageW(&pending, informationOwner, modernPrintCompleteMessage,
                modernPrintCompleteMessage, PM_REMOVE)) {
            ReleaseModernPrint(reinterpret_cast<ModernPrintDialog*>(pending.lParam));
        }
        while (PeekMessageW(&pending, informationOwner, printCompleteMessage, printCompleteMessage,
                PM_REMOVE)) {
            OutputDebugStringW(L"Discarded a completed print notification during shutdown.\r\n");
        }
        DestroyWindow(informationOwner);
    }
    informationOwner = nullptr;
    searchWindow = nullptr;
}

/// Saves captured Help placement through the application's established settings backend.
static void SaveHelpWindowState(PersistWindowState* sender, const PersistWindowStateEventArgs&,
        void* context) {
    AppSettings* settings = static_cast<AppSettings*>(context);
    if (settings != nullptr) {
        settings->helpWindowState = sender->GetState();
        SaveInformationWindowPositions(*settings);
    }
}

/// Applies application-specific Help icons and native themes.
void ApplyHelpFormStyle(HWND window) {
    const int ids[] = { ID_INFO_TEXT, ID_INFO_CLOSE, ID_INFO_SIZE_GRIP };
    for (int id : ids) {
        SetWindowTheme(GetDlgItem(window, id), nullptr, nullptr);
    }
    ApplyInformationFormIcons(window, GetModuleHandleW(nullptr));
}

/// Loads the Help template with the application's effective initial dialog font.
DLGTEMPLATE* LoadHelpFormTemplate(HINSTANCE instance, HWND owner) {
    return LoadSystemDialogTemplate(instance, IDD_HELP, owner);
}

/// Handles application-specific Help messages without changing the shared form's lifetime.
INT_PTR HandleHelpFormMessage(HWND, HWND owner, PersistWindowState& placement, UINT message, WPARAM wParam,
        LPARAM) {
    if (message == WM_HELP) {
        SendMessageW(owner, WM_COMMAND, ID_HELP_CONTENTS, 0);
        return TRUE;
    }
    if (message == WM_SYSCOMMAND && (wParam & 0xFFF0) == SC_SCREENSAVE && ShouldInhibitScreenSaver()) {
        return TRUE;
    }
    if (message == WM_NCDESTROY) {
        ResetInformationWordBreak();
        placement.SetSavedHandler(nullptr);
    }
    return FALSE;
}

/// Synchronizes application commands after Help is shown or closed.
void HelpFormVisibilityChanged(HWND window, HWND owner) {
    if (window != nullptr) {
        UpdateInformationWindowsTopmost(owner);
    }
}

/// Updates the Help captions and text from the owning application's current preferences.
void RefreshHelpForm(HWND window, HWND) {
    AppLanguage language = GetApplicationLanguage();
    std::wstring title = std::wstring(PRODUCT_NAME) + L" — " + GetLocalizedText(language, TXT_HELP);
    SetWindowTextW(window, title.c_str());
    std::wstring text = InformationHelpText(language, true);
    SetDlgItemTextW(window, ID_INFO_TEXT, text.c_str());
    SetDlgItemTextW(window, ID_INFO_CLOSE, Mnemonic(language, TXT_CLOSE).c_str());
}

/// Attaches the application's Help text behavior and persisted placement.
bool InitializeHelpForm(HWND window, HWND owner, PersistWindowState& placement) {
    SetWindowTheme(window, nullptr, nullptr);
    HWND text = GetDlgItem(window, ID_INFO_TEXT);
    SendMessageW(text, EM_SETWORDBREAKPROC, 0, reinterpret_cast<LPARAM>(InformationWordBreakProc));
    if (!SetWindowSubclass(text, InformationTextSubclassProc, INFORMATION_TEXT_SUBCLASS_ID, 0)) {
        return false;
    }
    RefreshHelpForm(window, owner);
    SendMessageW(text, EM_SETSEL, 0, 0);
    placement.SetSavingOptions(PersistWindowStateSavingOptions::None);
    placement.SetDetectionOptions(WindowDetectionOptions::NoDetection);
    placement.SetUseWindowsDefaultLocation(false);
    placement.SetUseWindowsDefaultSize(false);
    placement.Load(informationSettings.helpWindowState);
    placement.SetDisableSaveSize(false);
    placement.SetDisableSaveWindowState(false);
    placement.SetSavedHandler(SaveHelpWindowState, &informationSettings);
    const PersistWindowStateData& saved = placement.GetState();
    bool defaultPosition = saved.x == CW_USEDEFAULT || saved.y == CW_USEDEFAULT;
    if (defaultPosition && !PositionInformationWindowByWindowsDefault(window)
            || !placement.Attach(window, "HelpForm")) {
        return false;
    }
    UpdateInformationWindowsTopmost(owner);
    return true;
}

/// Parses approved startup options, enforces single-instance startup and runs the controller.
int APIENTRY wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE previousInstance, _In_ LPWSTR commandLine,
        _In_ int showCommand) {
    UNREFERENCED_PARAMETER(previousInstance);
    UNREFERENCED_PARAMETER(showCommand);
    int informationResult = 0;
    if (RunInformationProcess(instance, informationResult)) {
        return informationResult;
    }
    int argumentCount = 0;
    wchar_t** arguments = CommandLineToArgvW(GetCommandLineW(), &argumentCount);
    if (!arguments) {
        return ERROR_NOT_ENOUGH_MEMORY;
    }
    CommandLineOptions options;
    bool valid = ParseCommandLineOptions(argumentCount, arguments, options);
    allOptions = options.all;
    automaticStartup = options.startup;
    LocalFree(arguments);
    LoadApplicationLanguage();
    if (!IsWindows8OrLater() && !options.all) {
        MessageBoxW(nullptr, T(TXT_UNSUPPORTED_WINDOWS), L"Pilox", MB_OK | MB_ICONERROR);
        return ERROR_OLD_WIN_VERSION;
    }
    if (!valid) {
        MessageBoxW(nullptr, L"Pilox.exe [/startup | -startup]", L"Pilox", MB_OK | MB_ICONINFORMATION);
        return ERROR_INVALID_PARAMETER;
    }
    if (!IsUserAnAdmin()) {
        return static_cast<int>(ElevateApplication(commandLine));
    }
    INITCOMMONCONTROLSEX controls{
        sizeof(controls),
        ICC_LINK_CLASS | ICC_STANDARD_CLASSES | ICC_TAB_CLASSES
    };
    if (!InitCommonControlsEx(&controls)) {
        return static_cast<int>(GetLastError());
    }
    InitializeInformationWindows(instance, SettingsPath, UseModernPrintDialog());
    bool startupPathChanged = false;
    HRESULT startupRead = LoadStartupPreference(&startupPathChanged);
    SettingsFormCallbacks settingsCallbacks{
        ReadAppearancePreferences,
        SaveAppearancePreferences,
        SettingsLanguageChanged,
        ReadStartupPreference,
        WriteStartupPreference,
        QueueAppearanceActivation,
        ReadXmlPreference,
        WriteXmlPreference,
        ExportPreferences,
        ImportPreferences
    };
    settingsForm.Initialize(instance, SettingsPath, settingsCallbacks, IsWindows11(), allOptions,
        IsWindows8OrLater());
    HWND existingWindow = FindWindowW(WindowClassName, nullptr);
    if (existingWindow) {
        if (startupPathChanged && !PostMessageW(existingWindow, ControlMessage, ReloadStartupCommand, 0)) {
            return static_cast<int>(GetLastError());
        }
        if (options.all && !PostMessageW(existingWindow, ControlMessage, AllOptionsCommand, 1)) {
            return static_cast<int>(GetLastError());
        }
        MessageBoxW(nullptr, T(TXT_ALREADY_RUNNING), L"Pilox", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    HANDLE mutex = CreateMutexW(nullptr, FALSE, MutexName);
    if (!mutex) {
        return static_cast<int>(GetLastError());
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mutex);
        MessageBoxW(nullptr, T(TXT_ALREADY_RUNNING), L"Pilox", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.hInstance = instance;
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.lpszClassName = WindowClassName;
    if (!RegisterClassExW(&windowClass)) {
        DWORD result = GetLastError();
        CloseHandle(mutex);
        return static_cast<int>(result);
    }
    taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    trayIcon = static_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(IDI_PILOX), IMAGE_ICON,
        GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR));
    controllerWindow = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, WindowClassName, L"Pilox",
        WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, instance, nullptr);
    if (!controllerWindow) {
        DWORD result = GetLastError();
        if (trayIcon) {
            DestroyIcon(trayIcon);
        }
        CloseHandle(mutex);
        return static_cast<int>(result);
    }
    UpdateTray();
    if (FAILED(startupRead)) {
        ShowError(T(TXT_OPERATION_FAILED), startupRead);
    }
    if (!SetTimer(controllerWindow, RefreshTimer, 1000, nullptr)) {
        DWORD result = GetLastError();
        DestroyWindow(controllerWindow);
        DestroyIcon(trayIcon);
        CloseHandle(mutex);
        return static_cast<int>(result);
    }
    AppearanceSettings settings;
    settingsError = LoadAppearanceSettings(SettingsPath, settings);
    bool initialSettings = settingsError == S_FALSE;
    InitializeAppearance(settings);
    ApplyStartupPreference();
    if (initialSettings) {
        StoreAppearance();
    }
    MSG message{};
    BOOL result = 0;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        if (!settingsForm.TranslateMessage(&message) && !TranslateInformationMessage(&message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    int exitCode;
    if (result == -1) {
        exitCode = static_cast<int>(GetLastError());
    } else {
        exitCode = static_cast<int>(message.wParam);
    }
    settingsForm.Close();
    edgeSettingsController.Stop();
    startMenuController.Stop();
    windowSwitcherController.Stop();
    explorerAppearanceController.Stop();
    shellController.Stop();
    visualStylesController.StopAll();
    basicThemeController.Stop();
    cornerController.Stop();
    if (compactExplorer || blueTitle) {
        ApplyShellAppearance(false, false);
    }
    CloseInformationWindows();
    if (result == -1) {
        DestroyWindow(controllerWindow);
    }
    DestroyIcon(trayIcon);
    CloseHandle(mutex);
    return exitCode;
}
