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
 * Last modified for version 1.4.0.0
 */

#pragma once

#include "Localization.h"
#include "PersistWindowState.h"
#include <usp10.h>
#include <string>
#include <string_view>
#include <windows.h>
#include <vector>

#ifndef WM_DPICHANGED
constexpr UINT WM_DPICHANGED = 0x02E0;
#endif

/// Stores the independent HelpForm and AboutForm window placements.
struct AppSettings {
    PersistWindowStateData helpWindowState;
    PersistWindowStateData aboutWindowState;
};

/// Stores the selected font's ascent, descent, and spacing for plain UI text.
struct UiTextLine {
    LONG ascent;
    LONG descent;
    LONG gap;
};

/// Retains native Unicode line-break analysis for the last information-edit text.
struct InformationWordBreakState {
    SCRIPT_STRING_ANALYSIS analysis = nullptr;
    std::wstring text;
};

struct PrintJob;

/// Manages the separate process that hosts AboutForm, HelpForm and their commands.
class InformationProcess {

public:
    ~InformationProcess();
    void Initialize(const wchar_t* registryPath);
    HRESULT Show(bool help);
    void Refresh();
    void Close();

private:
    HANDLE process = nullptr;
    std::wstring registryPath;

    HWND Controller() const;
    HRESULT Start();
    HRESULT WaitForController();
};

/// Extracts the shell integration files embedded in the application.
class ShellPayload {

public:
    HRESULT Prepare();
    HRESULT StartWindowSwitcher(_Out_ PROCESS_INFORMATION& child) const;
    const std::wstring& Directory() const;

private:
    std::wstring directory;

    HRESULT Extract(int resourceId, const wchar_t* name) const;
};

/// Extracts the Start-menu integration files embedded in the application.
class StartMenuPayload {

public:
    HRESULT Prepare();
    const std::wstring& Directory() const;

private:
    std::wstring directory;
    HRESULT Extract(int resourceId, const wchar_t* name) const;
};

/// Product constants and shared information-form identifiers.
extern const wchar_t PRODUCT_NAME[];
extern const wchar_t WEBSITE_URL[];
extern const UINT_PTR INFORMATION_TEXT_SUBCLASS_ID;
inline constexpr UINT findVisibilityChangedMessage = WM_APP + 60;
inline constexpr UINT findMatchMessage = WM_APP + 61;
inline constexpr TextId TXT_ABOUT_DESCRIPTION = TXT_DESCRIPTION;
inline constexpr TextId TXT_OPEN_IN_BROWSER = TXT_OPEN_IN_BROWSER_LABEL;
inline constexpr TextId TXT_COPY_URL = TXT_COPY_URL_LABEL;
inline constexpr TextId TXT_COPY_INFORMATION = TXT_COPY_INFORMATION_LABEL;
inline constexpr int ID_MENU_ABOUT_OPEN_LINK = 1100;
inline constexpr int ID_MENU_ABOUT_COPY_URL = 1101;
inline constexpr int ID_MENU_ABOUT_COPY_INFORMATION = 1102;

/// Returns the currently selected application language.
AppLanguage GetApplicationLanguage();

/// Returns a borrowed localized UI string in the current application language.
const wchar_t* T(TextId id);

/// Information-form lifetime, layout, text and command functions.
void InitializeInformationWindows(HINSTANCE instance, const wchar_t* registryPath,
    bool separateProcess = false);

void ShowInformationWindow(bool help);
void RefreshInformationWindows();
void RefreshInformationWindows(HWND owner);
bool TranslateInformationMessage(MSG* message);
void CloseInformationWindows();
HWND GetInformationWindow(bool help);
bool ShouldInhibitScreenSaver();
bool IsUnicodeWhitespace(wchar_t character);
std::wstring GetControlText(HWND control);
std::wstring Mnemonic(AppLanguage language, TextId id);
bool CopyTextToClipboard(HWND owner, const std::wstring& text);
bool GetDialogFontBaseUnits(HFONT font, SIZE* units);
SIZE InformationDialogUnits(HFONT font, int x, int y);
SIZE DialogResourceControlSize(int resourceId, int id, HFONT font);
SIZE InformationButtonSize(HWND window, HFONT font, int resourceId);
int InformationLabelHeight(HWND control, int width);
INT_PTR DrawWrappedTextItem(const DRAWITEMSTRUCT* item);
void PlaceInformationControl(HWND window, int id, int x, int y, int width, int height);
void AlignSettingsControl(HWND control, HWND reference, LONG baselineDistance = 0);
HWND CreateControlTooltip(HWND parent, HWND control, const wchar_t* text);
bool PositionInformationWindowByWindowsDefault(HWND window);
void UpdateInformationWindowsTopmost(HWND owner);
void ResetInformationWordBreak();
int CALLBACK InformationWordBreakProc(wchar_t* text, int position, int length, int code);

LRESULT CALLBACK InformationTextSubclassProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam,
    UINT_PTR subclassId, DWORD_PTR referenceData);

std::wstring InformationHelpText(AppLanguage language, bool applicationMode);
void SaveInformationWindowPositions(const AppSettings& settings);
HICON LoadInformationFormIcon(HINSTANCE instance, int size);
void ApplyInformationFormIcons(HWND window, HINSTANCE instance, int iconIndex = 0);

INT_PTR ShowModalInformationForm(HINSTANCE instance, const DLGTEMPLATE* definition, HWND owner,
    DLGPROC procedure, LPARAM parameter);

/// Native font, dialog-unit, baseline and combo-box measurements.
UINT WindowDpi(HWND window);
HFONT CreateUiFont(HWND window);
SIZE DialogUnits(HFONT font, int x, int y);
SIZE PreferredButtonSize(HWND button, const SIZE& minimum);
RECT ControlRect(HWND window, HWND parent);
void PlaceControl(HWND window, int x, int y, int width, int height);
bool ReadControlMetrics(HWND control, TEXTMETRICW* metrics);
bool ComboBoxTextRect(HWND combo, RECT* rectangle);
void UpdateComboBoxMetrics(HWND combo);
void UpdateComboBoxDropDownSize(HWND combo);
LONG ControlTextBaseline(HWND control);
void AlignControlBaseline(HWND control, HWND reference);
void UpdateEditMetrics(HWND edit, HWND enclosingCombo = nullptr);
wchar_t* CopyControlText(HWND control);
const wchar_t* GetLocalizedText(AppLanguage language, std::string_view key);

/// Information-form search, printing and tray commands.
bool InitializeInformationCommands(HINSTANCE instance);
void CloseInformationCommands();
bool TranslateInformationCommands(MSG* message);
void AttachInformationCommands(HWND window);
HWND GetInformationFindWindow();
void RefreshInformationCommandsLanguage();
PrintJob* CapturePrintJob(HWND owner, HWND edit, const wchar_t* title, const RECT& margins);
HMENU BuildTrayMenu();

/// Information-process entry, elevation and embedded payload preparation.
bool RunInformationProcess(HINSTANCE instance, int& exitCode);
DWORD ElevateApplication(const wchar_t* commandLine);
HRESULT CompareStartFiles(const std::wstring& first, const std::wstring& second);
bool IsStartExplorerPatcherFile(const std::wstring& path);
bool IsStartExplorerPatcherInstalled();
HRESULT ReadPayloadResource(int identifier, std::vector<BYTE>& bytes);
HRESULT ExtractPayloadResource(int identifier, const std::wstring& path);
HRESULT ExtractVisualStylesHook(int identifier, const std::wstring& directory, const wchar_t* name,
    std::wstring& path, HANDLE& imageFile);
HRESULT PreparePayloadDirectory(std::wstring& directory);

/// Loads the Help template with the application's effective initial dialog font.
DLGTEMPLATE* LoadHelpFormTemplate(HINSTANCE instance, HWND owner);

/// Applies application-specific Help icons and native themes.
void ApplyHelpFormStyle(HWND window);

/// Updates the Help captions and text from the owning application's current preferences.
void RefreshHelpForm(HWND window, HWND owner);

/// Attaches the application's Help text behavior and persisted placement.
bool InitializeHelpForm(HWND window, HWND owner, PersistWindowState& placement);

/// Handles application-specific Help messages without changing the shared form's lifetime.
INT_PTR HandleHelpFormMessage(HWND window, HWND owner, PersistWindowState& placement, UINT message,
    WPARAM wParam, LPARAM lParam);

/// Synchronizes application commands after Help is shown or closed.
void HelpFormVisibilityChanged(HWND window, HWND owner);
