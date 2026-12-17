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
 * Last modified for version 1.4.1.0
 */

#pragma once

#include "PersistWindowState.h"
#include "SettingsStorage.h"
#include <string>
#include <vector>

/// Retains one settings control rectangle from the dialog resource.
struct SettingsControlLayout {
    int id;
    RECT bounds;
};

/// Connects the settings dialog to preference storage, language and feature activation.
struct SettingsFormCallbacks {
    AppearanceSettings(*read)() = nullptr;
    HRESULT(*save)(const AppearanceSettings& settings) = nullptr;
    void(*languageChanged)() = nullptr;
    bool(*readStartup)() = nullptr;
    HRESULT(*writeStartup)(bool enabled) = nullptr;
    void(*activate)() = nullptr;
    bool(*readXml)() = nullptr;
    HRESULT(*writeXml)(bool enabled) = nullptr;
    HRESULT(*exportXml)(const wchar_t* path) = nullptr;
    HRESULT(*importXml)(const wchar_t* path, bool useXml) = nullptr;
};

/// Owns the tabbed settings dialog, pending changes and persisted window placement.
class SettingsForm {

public:
    SettingsForm() = default;
    ~SettingsForm();
    SettingsForm(const SettingsForm& other) = delete;
    SettingsForm& operator=(const SettingsForm& other) = delete;

    void Initialize(HINSTANCE instance, const wchar_t* registryPath, const SettingsFormCallbacks& callbacks,
        bool windows11, bool allOptions = false, bool windows8 = true);
    void SetAllOptions(bool enabled);
    void SetEdgeInstalled(bool installed);
    HRESULT Show();
    void Refresh();
    bool TranslateMessage(MSG* message);
    void Close() const;
    bool RequestClose();
    HWND GetWindow() const;

private:
    HWND window = nullptr;
    HFONT font = nullptr;
    HINSTANCE instance = nullptr;
    int selectedPage = 0;
    AppLanguage captionLanguage = LANG_COUNT;
    bool dirty = false;
    bool styleChanged = false;
    bool updatingLayout = false;
    bool windows11 = false;
    bool windows8 = false;
    bool edgeInstalled = false;
    bool languageDropdownOpen = false;
    bool languageSelectionAccepted = false;
    LRESULT dropdownInitialLanguage = CB_ERR;
    bool allOptions = false;
    SettingsFormCallbacks callbacks;
    PersistWindowState placement;
    SIZE pageSize = {};
    std::vector<SettingsControlLayout> controls;
    std::vector<LRESULT> initialValues;

    void UpdateCaptions();
    void LoadStoredWindow();
    void LoadControls();
    void LoadEdgeControls(const AppearanceSettings& settings) const;
    void SelectStyle(int identifier);
    void UpdateStyleControls() const;
    void UpdateAvailability();
    AppearanceSettings ReadControls() const;
    HRESULT Apply();
    void UpdateFont(bool forceLayout = false);
    void AlignLanguageRow() const;
    void LayoutButtons() const;
    void UpdateApplyButton();
    bool HandleLanguageNotification(int& notification);
    void LayoutPages();
    HRESULT CreatePages();
    void SelectPage();
    void OnDestroy();

    /// Handles native tab selection notifications and leaves other notifications unhandled.
    INT_PTR HandleNotification(LPARAM lParam);

    /// Handles Settings edits, XML import/export and Save, Cancel and Apply commands.
    INT_PTR HandleCommand(HWND target, WPARAM wParam);
    static INT_PTR CALLBACK Procedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
    static INT_PTR CALLBACK PageProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam);
};

/// Access to controls on the settings dialog and its child pages.
HWND GetSettingsControl(HWND window, int identifier);
bool IsSettingsChecked(HWND window, int identifier);
