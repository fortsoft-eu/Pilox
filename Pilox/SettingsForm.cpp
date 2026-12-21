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

#include "SettingsForm.h"
#include "SettingsStorage.h"
#include "Localization.h"
#include "SystemDialogTemplate.h"
#include "Pilox.h"
#include "resource.h"
#include <commctrl.h>
#include <windowsx.h>
#include <uxtheme.h>
#include <algorithm>
#include <cwchar>
#include <cstring>
#include <string>
#include <shlobj.h>
#include <shobjidl.h>
#include <shlwapi.h>

/// Settings page resources, translated titles and appearance choices.
static constexpr int SettingsPages[] = {
    IDD_SETTINGS_WINDOWS,
    IDD_SETTINGS_TASKBAR,
    IDD_SETTINGS_START,
    IDD_SETTINGS_EXPLORER,
    IDD_SETTINGS_EDGE,
    IDD_SETTINGS_GENERAL
};

static constexpr TextId SettingsPageTitles[] = {
    TXT_WINDOWS_TAB,
    TXT_TASKBAR_TAB,
    TXT_START_TAB,
    TXT_EXPLORER_TAB,
    TXT_EDGE_TAB,
    TXT_GENERAL_TAB
};

constexpr int SettingsStyleControls[] = {
    ID_SETTINGS_CLASSIC,
    ID_SETTINGS_UNTHEMED,
    ID_SETTINGS_BASIC,
    ID_SETTINGS_STANDARD_HEADER,
    ID_SETTINGS_CLASSIC_HEADER,
    ID_SETTINGS_WINDOWS2000,
    ID_SETTINGS_COLORS
};

constexpr int SettingsEdgeControls[]{
    ID_SETTINGS_EDGE_SQUARE,
    ID_SETTINGS_EDGE_SIMPLIFY,
    ID_SETTINGS_EDGE_KEEP_OPEN
};

/// Private layout messages and footer and storage commands.
constexpr UINT SettingsLayoutMessage = WM_APP + 71;
constexpr UINT SettingsDpiChangedMessage = 0x02E0;
constexpr int SettingsFooterControls[]{ IDOK, IDCANCEL, ID_SETTINGS_APPLY };
constexpr int SettingsStorageControls[]{ ID_SETTINGS_IMPORT, ID_SETTINGS_EXPORT };

/// Last directory selected in a settings import or export dialog.
static std::wstring fileDialogDirectory;

/// Stores the accepted XML file dialog directory without applying pending Settings edits.
static void SaveSettingsWithoutAppearancePreviews() {
    DWORD bytes = static_cast<DWORD>((fileDialogDirectory.size() + 1) * sizeof(wchar_t));
    LSTATUS result = WriteSettingsValue(L"Software\\FortSoft\\Pilox", L"FileDialogDirectory", REG_SZ,
        fileDialogDirectory.c_str(), bytes);
    if (result != ERROR_SUCCESS) {
        OutputDebugStringW(L"Pilox: Could not save the selected XML file directory.\r\n");
    }
}

/// Returns the last selected directory, using Documents when no valid directory is stored.
static std::wstring FileDialogInitialDirectory() {
    bool valid = !fileDialogDirectory.empty() && !PathIsRelativeW(fileDialogDirectory.c_str());
    if (valid) {
        DWORD attributes = GetFileAttributesW(fileDialogDirectory.c_str());
        valid = attributes != INVALID_FILE_ATTRIBUTES && attributes & FILE_ATTRIBUTE_DIRECTORY;
    }
    if (valid) {
        return fileDialogDirectory;
    }
    wchar_t documents[MAX_PATH] = {};
    HRESULT result = SHGetFolderPathW(nullptr, CSIDL_PERSONAL, nullptr, SHGFP_TYPE_CURRENT, documents);
    if (FAILED(result)) {
        return std::wstring();
    }
    return documents;
}

/// Remembers the accepted file's directory and persists it without committing pending appearance previews.
static void RememberFileDialogDirectory(const std::wstring& path) {
    size_t separator = path.find_last_of(L"\\/");
    if (separator == std::wstring::npos) {
        return;
    }
    size_t length = separator;
    if (separator == 2 && path[1] == L':') {
        length++;
    }
    std::wstring directory = path.substr(0, length);
    if (directory.empty() || directory == fileDialogDirectory) {
        return;
    }
    fileDialogDirectory = directory;
    SaveSettingsWithoutAppearancePreviews();
}

/// Shows a native file dialog in the shared remembered directory and persists the directory only when saving.
static bool ChooseApplicationFile(HWND owner, bool save, const wchar_t* fileName,
        const COMDLG_FILTERSPEC* filters, UINT filterCount, const wchar_t* title, std::wstring* path) {
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(initialized)) {
        return false;
    }
    IFileDialog* dialog = nullptr;
    const CLSID& classId = save ? CLSID_FileSaveDialog : CLSID_FileOpenDialog;
    HRESULT result = CoCreateInstance(classId, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
    FILEOPENDIALOGOPTIONS options = 0;
    if (SUCCEEDED(result)) {
        result = dialog->GetOptions(&options);
    }
    if (SUCCEEDED(result)) {
        options |= FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR;
        options |= save ? FOS_OVERWRITEPROMPT : FOS_FILEMUSTEXIST;
        result = dialog->SetOptions(options);
    }
    if (SUCCEEDED(result)) {
        result = dialog->SetFileTypes(filterCount, filters);
    }
    if (SUCCEEDED(result)) {
        result = dialog->SetFileName(fileName);
    }
    if (SUCCEEDED(result)) {
        const wchar_t* extension = PathFindExtensionW(fileName);
        if (*extension == L'.') {
            result = dialog->SetDefaultExtension(extension + 1);
        }
    }
    if (SUCCEEDED(result) && title != nullptr) {
        result = dialog->SetTitle(title);
    }
    IShellItem* folder = nullptr;
    if (SUCCEEDED(result)) {
        std::wstring directory = FileDialogInitialDirectory();
        result = SHCreateItemFromParsingName(directory.c_str(), nullptr, IID_PPV_ARGS(&folder));
    }
    if (SUCCEEDED(result)) {
        result = dialog->SetFolder(folder);
    }
    if (folder != nullptr) {
        folder->Release();
    }
    if (SUCCEEDED(result)) {
        result = dialog->Show(owner);
    }
    IShellItem* selected = nullptr;
    if (SUCCEEDED(result)) {
        result = dialog->GetResult(&selected);
    }
    wchar_t* selectedPath = nullptr;
    if (SUCCEEDED(result)) {
        result = selected->GetDisplayName(SIGDN_FILESYSPATH, &selectedPath);
    }
    if (SUCCEEDED(result)) {
        *path = selectedPath;
    }
    CoTaskMemFree(selectedPath);
    if (selected != nullptr) {
        selected->Release();
    }
    if (dialog != nullptr) {
        dialog->Release();
    }
    CoUninitialize();
    if (FAILED(result)) {
        return false;
    }
    if (save) {
        RememberFileDialogDirectory(*path);
    }
    return true;
}

/// Builds a suggested save filename with the current local date and time.
static std::wstring SuggestedSaveFileName(const wchar_t* prefix, const wchar_t* extension) {
    SYSTEMTIME time = {};
    GetLocalTime(&time);
    wchar_t fileName[128] = {};
    swprintf_s(fileName, L"%ls-%04d%02d%02d-%02d%02d%02d.%ls", prefix, time.wYear, time.wMonth, time.wDay,
        time.wHour, time.wMinute, time.wSecond, extension);
    return fileName;
}

/// Shows an XML dialog owned by the caller, sharing the remembered directory and export filename format.
static bool ChooseApplicationXmlFile(HWND owner, bool save, const wchar_t* prefix, std::wstring* path,
        bool allowText) {
    if (path == nullptr) {
        return false;
    }
    const COMDLG_FILTERSPEC filters[] = {
        COMDLG_FILTERSPEC{ T(TXT_XML_FILE_TYPE_LABEL), L"*.xml" },
        COMDLG_FILTERSPEC{ T(TXT_TEXT_FILE_TYPE_LABEL), L"*.txt" }
    };
    std::wstring fileName;
    if (save) {
        fileName = SuggestedSaveFileName(prefix, L"xml");
    }
    UINT filterCount = allowText ? ARRAYSIZE(filters) : 1;
    return ChooseApplicationFile(owner, save, fileName.c_str(), filters, filterCount, nullptr, path);
}

/// Shows the native XML import or export file dialog and returns the selected path.
static bool ChooseSettingsXmlFile(HWND owner, bool save, std::wstring& path) {
    std::wstring directory(32768, L'\0');
    DWORD bytes = static_cast<DWORD>(directory.size() * sizeof(wchar_t));
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, L"Software\\FortSoft\\Pilox",
        L"FileDialogDirectory", RRF_RT_REG_SZ, nullptr, directory.data(), &bytes);
    fileDialogDirectory = result == ERROR_SUCCESS ? directory.c_str() : L"";
    return ChooseApplicationXmlFile(owner, save, L"Pilox-settings", &path, false);
}

/// Scrolls overflowing tab headers under the pointer without requiring activation or changing selection
/// or focus. Uses the native scroll-button bounds and handles wheel input only while the scroll buttons
/// are visible, including transparent gaps where native hit testing returns the parent window.
static bool ScrollDialogTabHeaders(HWND window, HWND tabs, WPARAM wParam, LPARAM lParam) {
    int delta = GET_WHEEL_DELTA_WPARAM(wParam);
    if (delta == 0
            || window == nullptr
            || tabs == nullptr
            || !IsWindowEnabled(window)
            || !IsWindowVisible(tabs)) {
        return false;
    }
    int count = TabCtrl_GetItemCount(tabs);
    RECT header = {};
    RECT client = {};
    if (count <= 0 || !TabCtrl_GetItemRect(tabs, 0, &header) || !GetClientRect(tabs, &client)) {
        return false;
    }
    POINT point = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
    HWND hovered = WindowFromPoint(point);
    if (hovered != tabs && hovered != window && !IsChild(tabs, hovered)) {
        return false;
    }
    ScreenToClient(tabs, &point);
    header.left = client.left;
    header.right = client.right;
    if (!PtInRect(&header, point)) {
        return false;
    }
    HWND scrollButtons = FindWindowExW(tabs, nullptr, UPDOWN_CLASSW, nullptr);
    if (scrollButtons == nullptr || !IsWindowVisible(scrollButtons)) {
        return false;
    }
    RECT last = {};
    RECT buttons = {};
    if (!TabCtrl_GetItemRect(tabs, count - 1, &last) || !GetWindowRect(scrollButtons, &buttons)) {
        return true;
    }
    MapWindowPoints(HWND_DESKTOP, tabs, reinterpret_cast<POINT*>(&buttons), 2);
    if (delta < 0 && last.right <= buttons.left) {
        return true;
    }
    int firstVisible = 0;
    for (int index = 0; index < count; index++) {
        RECT item = {};
        if (!TabCtrl_GetItemRect(tabs, index, &item)) {
            return true;
        }
        if (item.left >= 0) {
            firstVisible = index;
            break;
        }
    }
    int direction = delta > 0 ? -1 : 1;
    int position = std::clamp(firstVisible + direction, 0, count - 1);
    SendMessageW(tabs, WM_HSCROLL, MAKEWPARAM(SB_THUMBPOSITION, position), 0);
    SendMessageW(tabs, WM_HSCROLL, MAKEWPARAM(SB_ENDSCROLL, position), 0);
    return true;
}

/// Returns the larger of the minimum pixel width and the native ideal button width. If native measurement
/// is unavailable, measures the caption with its current font and includes the larger of the requested total
/// DLU padding and native text margins, plus the border edges.
static LONG PreferredButtonWidth(HWND button, LONG minimum, int paddingDlu) {
    SIZE ideal = {};
    if (!SendMessageW(button, BCM_GETIDEALSIZE, 0, reinterpret_cast<LPARAM>(&ideal))) {
        HFONT font = reinterpret_cast<HFONT>(SendMessageW(button, WM_GETFONT, 0, 0));
        SIZE units = {};
        HDC dc = GetDC(button);
        if (dc != nullptr) {
            HGDIOBJ previous = font == nullptr ? nullptr : SelectObject(dc, font);
            std::wstring text = GetControlText(button);
            RECT measured = {};
            if (GetDialogFontBaseUnits(font, &units)) {
                DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &measured,
                    DT_CALCRECT | DT_SINGLELINE);
                RECT margins = {};
                SendMessageW(button, BCM_GETTEXTMARGIN, 0, reinterpret_cast<LPARAM>(&margins));
                LONG padding = std::max(static_cast<LONG>(MulDiv(paddingDlu, units.cx, 4)),
                    margins.left + margins.right);
                ideal.cx = measured.right + padding + 2 * GetSystemMetrics(SM_CXEDGE);
            }
            if (previous != nullptr && previous != HGDI_ERROR) {
                SelectObject(dc, previous);
            }
            ReleaseDC(button, dc);
        }
    }
    return std::max(minimum, ideal.cx);
}

/// Finds a Settings control on the main dialog or one of its child pages.
HWND GetSettingsControl(HWND window, int identifier) {
    HWND control = GetDlgItem(window, identifier);
    for (int page : SettingsPages) {
        if (control) {
            break;
        }
        control = GetDlgItem(GetDlgItem(window, page), identifier);
    }
    return control;
}

/// Returns whether the requested Settings checkbox or radio button is checked.
bool IsSettingsChecked(HWND window, int identifier) {
    return SendMessageW(GetSettingsControl(window, identifier), BM_GETCHECK, 0, 0) == BST_CHECKED;
}

/// Maps authored dialog units and positions a Settings control without activation.
static void PositionSettingsControl(HWND window, const SettingsControlLayout& layout) {
    HWND control = GetSettingsControl(window, layout.id);
    RECT bounds = layout.bounds;
    MapDialogRect(window, &bounds);
    if (layout.id == ID_SETTINGS_IMPORT || layout.id == ID_SETTINGS_EXPORT) {
        SetWindowPos(control, nullptr, bounds.left, bounds.top, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        return;
    }
    RECT height = { 0, 0, 0, layout.bounds.bottom - layout.bounds.top };
    MapDialogRect(window, &height);
    SetWindowPos(control, nullptr, bounds.left, bounds.top,
        bounds.right - bounds.left, height.bottom, SWP_NOZORDER | SWP_NOACTIVATE);
}

/// Shows or hides the requested Settings control.
static void ShowSettingsControl(HWND window, int id, bool visible) {
    UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE;
    flags |= visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW;
    SetWindowPos(GetSettingsControl(window, id), nullptr, 0, 0, 0, 0, flags);
}

/// Disables unsupported controls and clears their displayed checked state.
static void SetSettingsSupported(HWND window, int identifier, bool supported) {
    HWND control = GetSettingsControl(window, identifier);
    EnableWindow(control, supported);
    if (!supported) {
        SendMessageW(control, BM_SETCHECK, BST_UNCHECKED, 0);
    }
}

/// Reads a control's current selection or checked value for change tracking.
static LRESULT SettingsControlValue(HWND window, int identifier) {
    UINT message = identifier == ID_SETTINGS_LANGUAGE ? CB_GETCURSEL : BM_GETCHECK;
    return SendMessageW(GetSettingsControl(window, identifier), message, 0, 0);
}

/// Applies the supplied interface font to an enumerated Settings control.
static BOOL CALLBACK SetSettingsFont(HWND control, LPARAM parameter) {
    SendMessageW(control, WM_SETFONT, static_cast<WPARAM>(parameter), FALSE);
    return TRUE;
}

/// Reuses the first control's RC row height as one rounded pixel distance between every text baseline.
static void AlignSettingsControlRows(HWND window, const int* ids, std::size_t count) {
    HWND reference = GetDlgItem(window, ids[0]);
    RECT bounds{};
    if (!GetWindowRect(reference, &bounds)) {
        return;
    }
    const LONG rowDistance = bounds.bottom - bounds.top;
    for (std::size_t index = 1; index < count; ++index) {
        HWND control = GetDlgItem(window, ids[index]);
        AlignSettingsControl(control, reference, rowDistance);
        reference = control;
    }
}

/// Positions authored control rows using the common rounded pixel row step.
static void LayoutSettingsControlRows(HWND window, bool allOptions) {
    const int windowRows[]{ ID_SETTINGS_SWITCHER, ID_SETTINGS_BLUE_TITLE, ID_SETTINGS_SHARP };
    const int taskbarRows[]{
        ID_SETTINGS_TASKBAR,
        ID_SETTINGS_CHEVRON,
        ID_SETTINGS_MICROPHONE,
        ID_SETTINGS_VOLUME
    };
    const int generalRows[]{ ID_SETTINGS_XML, ID_SETTINGS_AUTOSTART, ID_SETTINGS_WARN_UNSAVED };
    const int startRows[]{
        ID_SETTINGS_START,
        ID_SETTINGS_SMOOTH_SCROLL,
        ID_SETTINGS_SCROLLBARS,
        ID_SETTINGS_FILE_LOCATION,
        ID_SETTINGS_START_ICON
    };
    const int explorerRows[]{
        ID_SETTINGS_EXPLORER,
        ID_SETTINGS_DOTFILES,
        ID_SETTINGS_COMPACT_EXPLORER,
        ID_SETTINGS_EXPLORER_TITLE
    };
    HWND windowsPage = GetDlgItem(window, IDD_SETTINGS_WINDOWS);
    AlignSettingsControlRows(windowsPage, windowRows, ARRAYSIZE(windowRows));
    AlignSettingsControlRows(GetDlgItem(window, IDD_SETTINGS_TASKBAR), taskbarRows, ARRAYSIZE(taskbarRows));
    AlignSettingsControlRows(GetDlgItem(window, IDD_SETTINGS_START), startRows, ARRAYSIZE(startRows));
    AlignSettingsControlRows(GetDlgItem(window, IDD_SETTINGS_EXPLORER), explorerRows,
        ARRAYSIZE(explorerRows));
    AlignSettingsControlRows(GetDlgItem(window, IDD_SETTINGS_EDGE), SettingsEdgeControls,
        ARRAYSIZE(SettingsEdgeControls));
    AlignSettingsControlRows(GetDlgItem(window, IDD_SETTINGS_GENERAL), generalRows, ARRAYSIZE(generalRows));
    HWND group = GetSettingsControl(window, ID_SETTINGS_STYLE_GROUP);
    HWND first = GetSettingsControl(window, ID_SETTINGS_CLASSIC);
    HWND previous = GetSettingsControl(window, ID_SETTINGS_SHARP);
    HWND fullLast = GetSettingsControl(window, ID_SETTINGS_COLORS);
    HWND last = GetSettingsControl(window, allOptions ? ID_SETTINGS_COLORS : ID_SETTINGS_CLASSIC_HEADER);
    RECT groupBounds = {};
    RECT firstBounds = {};
    RECT lastBounds = {};
    GetWindowRect(group, &groupBounds);
    GetWindowRect(first, &firstBounds);
    GetWindowRect(fullLast, &lastBounds);
    LONG bottomInset = groupBounds.bottom - lastBounds.bottom;
    LONG rowDistance = firstBounds.bottom - firstBounds.top;
    AlignSettingsControl(first, previous, 2 * rowDistance);
    AlignSettingsControlRows(windowsPage, SettingsStyleControls, ARRAYSIZE(SettingsStyleControls));
    GetWindowRect(last, &lastBounds);
    TEXTMETRICW metrics = {};
    if (!ReadControlMetrics(group, &metrics)) {
        OutputDebugStringW(L"Pilox could not measure the Settings group caption font.\r\n");
        return;
    }
    LONG top = ControlTextBaseline(previous) + rowDistance - metrics.tmAscent;
    LONG bottom = lastBounds.bottom + bottomInset;
    POINT position = { groupBounds.left, top };
    ScreenToClient(windowsPage, &position);
    SetWindowPos(group, nullptr, position.x, position.y, groupBounds.right - groupBounds.left, bottom - top,
        SWP_NOZORDER | SWP_NOACTIVATE);
}

/// Closes the Settings dialog and releases its owned UI resources.
SettingsForm::~SettingsForm() {
    Close();
}

/// Records callbacks, supported platform features and the Settings placement identity.
void SettingsForm::Initialize(HINSTANCE suppliedInstance, const wchar_t* registryPath,
        const SettingsFormCallbacks& suppliedCallbacks, bool suppliedWindows11, bool suppliedAllOptions,
        bool suppliedWindows8) {
    instance = suppliedInstance;
    callbacks = suppliedCallbacks;
    windows8 = suppliedWindows8;
    windows11 = suppliedWindows11 && windows8;
    allOptions = suppliedAllOptions;
    placement.SetRegistryPath(registryPath);
    placement.SetSavingOptions(PersistWindowStateSavingOptions::None);
    LoadStoredWindow();
    placement.SetDisableSaveSize(true);
    placement.SetDisableSaveWindowState(true);
    if (!registryPath || !*registryPath) {
        placement.SetSingleInstance(false);
    }
}

/// Loads the stored Settings placement through the selected storage backend.
void SettingsForm::LoadStoredWindow() {
    const wchar_t* registryPath = placement.GetRegistryPath();
    PersistWindowStateData saved;
    HRESULT loaded = ReadWindowSettings(registryPath, L"SettingsForm", saved);
    if (loaded == S_OK) {
        placement.Load(saved);
    } else if (FAILED(loaded)) {
        OutputDebugStringW(L"Pilox: Could not load the stored Settings window position.\r\n");
    }
    selectedPage = 0;
    if (registryPath && *registryPath) {
        DWORD selected = 0;
        DWORD size = sizeof(selected);
        LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, registryPath, L"SettingsFormTab",
            RRF_RT_REG_DWORD, nullptr, &selected, &size);
        if (result == ERROR_SUCCESS && size == sizeof(selected)) {
            DWORD identifier = selected;
            if (selected <= 4) {
                if (selected == 4) {
                    identifier = IDD_SETTINGS_GENERAL;
                } else {
                    identifier = SettingsPages[selected];
                }
            }
            for (int index = 0; index < static_cast<int>(ARRAYSIZE(SettingsPages)); ++index) {
                if (identifier == static_cast<DWORD>(SettingsPages[index])) {
                    selectedPage = index;
                    break;
                }
            }
        } else if (result != ERROR_SUCCESS
                && result != ERROR_FILE_NOT_FOUND
                && result != ERROR_PATH_NOT_FOUND) {
            wchar_t diagnostic[128] = {};
            swprintf_s(diagnostic, L"Pilox could not load the selected Settings tab: %ld.\r\n", result);
            OutputDebugStringW(diagnostic);
        }
    }
}

/// Updates visibility and availability of options gated by the approved all switch.
void SettingsForm::SetAllOptions(bool enabled) {
    allOptions = enabled;
    if (window) {
        if (dirty) {
            UpdateAvailability();
        } else {
            LoadControls();
        }
        LayoutPages();
    }
}

/// Updates Edge controls and their change baseline when the browser is installed or removed.
void SettingsForm::SetEdgeInstalled(bool installed) {
    if (edgeInstalled == installed) {
        return;
    }
    edgeInstalled = installed;
    if (!window) {
        return;
    }
    LoadEdgeControls(callbacks.read());
    const int* end = SettingsEdgeControls + ARRAYSIZE(SettingsEdgeControls);
    for (size_t index = 0; index < initialValues.size(); ++index) {
        int identifier = controls[index].id;
        if (std::find(SettingsEdgeControls, end, identifier) != end) {
            initialValues[index] = SettingsControlValue(window, identifier);
        }
    }
}

/// Creates or activates Settings using its authored native dialog template.
HRESULT SettingsForm::Show() {
    if (window) {
        placement.BringToFront();
        return S_FALSE;
    }
    if (!callbacks.read
            || !callbacks.save
            || !callbacks.readStartup
            || !callbacks.writeStartup
            || !callbacks.activate) {
        return E_UNEXPECTED;
    }
    DLGTEMPLATE* definition = LoadSystemDialogTemplate(instance, IDD_SETTINGS, nullptr);
    if (!definition) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    HWND created = CreateDialogIndirectParamW(instance, definition, nullptr, Procedure,
        reinterpret_cast<LPARAM>(this));
    DWORD error = GetLastError();
    HeapFree(GetProcessHeap(), 0, definition);
    if (!created) {
        return HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_WINDOW_HANDLE);
    }
    if (!placement.Attach(window, "SettingsForm")) {
        HRESULT result = HRESULT_FROM_WIN32(placement.GetErrorCode());
        Close();
        return result;
    }
    placement.Show();
    placement.BringToFront();
    return S_OK;
}

/// Updates changed system fonts and recalculates layout only for font, theme or DPI changes.
void SettingsForm::UpdateFont(bool forceLayout) {
    HFONT replacement = CreateSystemDialogFont(window);
    if (!replacement) {
        OutputDebugStringW(L"Pilox could not create the current system font for Settings.\n");
        return;
    }
    LOGFONTW current = {};
    LOGFONTW requested = {};
    bool unchanged = font
        && GetObjectW(font, sizeof(current), &current) == sizeof(current)
        && GetObjectW(replacement, sizeof(requested), &requested) == sizeof(requested)
        && memcmp(&current, &requested, sizeof(current)) == 0;
    if (unchanged) {
        if (!DeleteObject(replacement)) {
            OutputDebugStringW(L"Pilox could not release an unchanged Settings control font.\n");
        }
        if (!forceLayout) {
            return;
        }
    } else {
        SendMessageW(window, WM_SETFONT, reinterpret_cast<WPARAM>(replacement), FALSE);
        EnumChildWindows(window, SetSettingsFont, reinterpret_cast<LPARAM>(replacement));
        HFONT previous = font;
        font = replacement;
        if (previous && !DeleteObject(previous)) {
            OutputDebugStringW(L"Pilox could not release the previous Settings control font.\n");
        }
    }
    LayoutPages();
    UpdateComboBoxDropDownSize(GetSettingsControl(window, ID_SETTINGS_LANGUAGE));
    InvalidateRect(window, nullptr, TRUE);
}

/// Creates the native child dialogs used as Settings tab pages.
HRESULT SettingsForm::CreatePages() {
    controls.clear();
    initialValues.clear();
    for (int identifier : SettingsPages) {
        DLGTEMPLATE* definition = LoadSystemDialogTemplate(instance, identifier, nullptr);
        if (!definition) {
            return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
        }
        HWND page = CreateDialogIndirectParamW(instance, definition, window, PageProcedure,
            reinterpret_cast<LPARAM>(window));
        DWORD error = GetLastError();
        HeapFree(GetProcessHeap(), 0, definition);
        if (!page) {
            return HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_WINDOW_HANDLE);
        }
        SetWindowLongPtrW(page, GWLP_ID, identifier);
        SIZE units = {};
        HFONT pageFont = reinterpret_cast<HFONT>(SendMessageW(page, WM_GETFONT, 0, 0));
        if (!GetDialogFontBaseUnits(pageFont, &units)) {
            return E_FAIL;
        }
        RECT pageBounds = {};
        GetClientRect(page, &pageBounds);
        if (identifier == IDD_SETTINGS_WINDOWS) {
            pageSize.cx = MulDiv(pageBounds.right, 4, units.cx);
            pageSize.cy = MulDiv(pageBounds.bottom, 8, units.cy);
        }
        for (HWND control = ::GetWindow(page, GW_CHILD);
                control;
                control = ::GetWindow(control, GW_HWNDNEXT)) {
            RECT rectangle = {};
            GetWindowRect(control, &rectangle);
            wchar_t className[32] = {};
            GetClassNameW(control, className, ARRAYSIZE(className));
            if (_wcsicmp(className, WC_COMBOBOXW) == 0) {
                SendMessageW(control, CB_GETDROPPEDCONTROLRECT, 0, reinterpret_cast<LPARAM>(&rectangle));
            }
            MapWindowPoints(HWND_DESKTOP, page, reinterpret_cast<POINT*>(&rectangle), 2);
            LONG left = MulDiv(rectangle.left, 4, units.cx);
            LONG top = MulDiv(rectangle.top, 8, units.cy);
            LONG width = MulDiv(rectangle.right - rectangle.left, 4, units.cx);
            LONG height = MulDiv(rectangle.bottom - rectangle.top, 8, units.cy);
            RECT bounds = { left, top, left + width, top + height };
            controls.push_back(SettingsControlLayout{ GetDlgCtrlID(control), bounds });
        }
    }
    return S_OK;
}

/// Forwards page commands and relevant layout messages to the main Settings dialog.
INT_PTR CALLBACK SettingsForm::PageProcedure(HWND target, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_INITDIALOG) {
        SetWindowLongPtrW(target, DWLP_USER, lParam);
        BufferedPaintInit();
        EnableThemeDialogTexture(target, ETDT_ENABLETAB);
        return TRUE;
    }
    if (message == WM_NCDESTROY) {
        BufferedPaintUnInit();
    }
    if (message == WM_COMMAND || message == WM_HELP) {
        HWND parent = reinterpret_cast<HWND>(GetWindowLongPtrW(target, DWLP_USER));
        return SendMessageW(parent, message, wParam, lParam);
    }
    return FALSE;
}

/// Refreshes the localized captions of Settings pages and controls.
void SettingsForm::UpdateCaptions() {
    AppLanguage language = GetApplicationLanguage();
    if (captionLanguage == language) {
        return;
    }
    captionLanguage = language;
    std::wstring title = L"Pilox — " + std::wstring(T(TXT_SETTINGS));
    SetWindowTextW(window, title.c_str());
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_BLUE_TITLE), T(TXT_BLUE_TITLE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_SHARP), T(TXT_SHARP_CORNERS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_BASIC), T(TXT_BASIC_TITLE_BARS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_UNTHEMED), T(TXT_UNTHEMED_TITLE_BARS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_CLASSIC), T(TXT_NATIVE_STYLES));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_WINDOWS2000), T(TXT_STANDARD_APPEARANCE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_COLORS), T(TXT_CLASSIC_APPEARANCE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_STANDARD_HEADER), T(TXT_STANDARD_TITLE_BARS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_CLASSIC_HEADER), T(TXT_CLASSIC_TITLE_BARS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_DOTFILES), T(TXT_HIDE_DOTFILES));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_TASKBAR), T(TXT_COMPACT_TASKBAR));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_CHEVRON), T(TXT_ANIMATE_TRAY_CHEVRON));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_MICROPHONE), T(TXT_CLASSIC_MICROPHONE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_VOLUME), T(TXT_CLASSIC_VOLUME));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_START), T(TXT_COMPACT_START));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_SMOOTH_SCROLL), T(TXT_DISABLE_SMOOTH_SCROLL));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_SCROLLBARS), T(TXT_ALWAYS_SHOW_SCROLLBARS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_START_ICON), T(TXT_START_SETTINGS_ICON));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_FILE_LOCATION), T(TXT_START_FILE_LOCATION));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_SWITCHER), T(TXT_CLASSIC_SWITCHER));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_COMPACT_EXPLORER), T(TXT_COMPACT_EXPLORER));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EXPLORER), T(TXT_CLASSIC_EXPLORER));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EXPLORER_TITLE), T(TXT_HIDE_EXPLORER_TITLE_ICON));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EDGE_SQUARE), T(TXT_EDGE_SQUARE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EDGE_SIMPLIFY), T(TXT_EDGE_SIMPLIFY));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EDGE_KEEP_OPEN), T(TXT_EDGE_KEEP_OPEN));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_STYLE_GROUP), T(TXT_VISUAL_STYLES_GROUP));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_LANGUAGE_LABEL), T(TXT_LANGUAGE));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_AUTOSTART), T(TXT_START_WITH_WINDOWS));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_XML), T(TXT_XML_STORAGE_LABEL));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_WARN_UNSAVED), T(TXT_WARN_UNSAVED_CHANGES_LABEL));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_IMPORT), T(TXT_IMPORT_SETTINGS_LABEL));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_EXPORT), T(TXT_EXPORT_SETTINGS_LABEL));
    SetWindowTextW(GetSettingsControl(window, IDOK), T(TXT_SAVE));
    SetWindowTextW(GetSettingsControl(window, IDCANCEL), T(TXT_CANCEL));
    SetWindowTextW(GetSettingsControl(window, ID_SETTINGS_APPLY), T(TXT_APPLY));
    for (int index = 0; index < static_cast<int>(ARRAYSIZE(SettingsPageTitles)); ++index) {
        TCITEMW item = {};
        item.mask = TCIF_TEXT;
        item.pszText = const_cast<wchar_t*>(T(SettingsPageTitles[index]));
        SendMessageW(GetSettingsControl(window, ID_SETTINGS_TABS), TCM_SETITEMW, index,
            reinterpret_cast<LPARAM>(&item));
    }
    LayoutPages();
}

/// Selects one mutually exclusive window-appearance radio button.
void SettingsForm::SelectStyle(int selected) {
    for (int identifier : SettingsStyleControls) {
        SendMessageW(GetSettingsControl(window, identifier), BM_SETCHECK,
            identifier == selected ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    styleChanged = true;
}

/// Updates style-control visibility and availability for the current mode.
void SettingsForm::UpdateStyleControls() const {
    SetSettingsSupported(window, ID_SETTINGS_STYLE_GROUP, windows8);
    SetSettingsSupported(window, ID_SETTINGS_EXPLORER_TITLE, windows8);
    SetSettingsSupported(window, ID_SETTINGS_DOTFILES, windows8);
    for (int identifier : SettingsStyleControls) {
        SetSettingsSupported(window, identifier, windows8);
    }
    const int identifiers[] = { ID_SETTINGS_WINDOWS2000, ID_SETTINGS_COLORS };
    for (int identifier : identifiers) {
        ShowSettingsControl(window, identifier, allOptions);
        EnableWindow(GetSettingsControl(window, identifier), windows8 && allOptions);
    }
}

/// Updates dependent and platform-specific controls without changing saved preferences.
void SettingsForm::UpdateAvailability() {
    const int requiredWindows11[] = {
        ID_SETTINGS_BLUE_TITLE,
        ID_SETTINGS_COMPACT_EXPLORER,
        ID_SETTINGS_SHARP,
        ID_SETTINGS_TASKBAR,
        ID_SETTINGS_CHEVRON,
        ID_SETTINGS_MICROPHONE,
        ID_SETTINGS_VOLUME,
        ID_SETTINGS_START,
        ID_SETTINGS_SMOOTH_SCROLL,
        ID_SETTINGS_SCROLLBARS,
        ID_SETTINGS_FILE_LOCATION,
        ID_SETTINGS_START_ICON,
        ID_SETTINGS_SWITCHER,
        ID_SETTINGS_EXPLORER
    };
    for (int identifier : requiredWindows11) {
        SetSettingsSupported(window, identifier, windows11);
    }
    bool taskbar = windows11 && IsSettingsChecked(window, ID_SETTINGS_TASKBAR);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_CHEVRON), taskbar);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_MICROPHONE), taskbar);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_VOLUME), taskbar);
    bool start = windows11 && IsSettingsChecked(window, ID_SETTINGS_START);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_SMOOTH_SCROLL), start);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_SCROLLBARS), start);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_START_ICON), start);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_FILE_LOCATION), start);
    UpdateStyleControls();
}

/// Displays saved Edge options only when the browser is available.
void SettingsForm::LoadEdgeControls(const AppearanceSettings& settings) const {
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_EDGE_SQUARE), BM_SETCHECK,
        edgeInstalled && settings.squareEdgeContent ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_EDGE_SIMPLIFY), BM_SETCHECK,
        edgeInstalled && settings.simplifyEdge ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_EDGE_KEEP_OPEN), BM_SETCHECK,
        edgeInstalled && settings.keepEdgeWindowOpen ? BST_CHECKED : BST_UNCHECKED, 0);
    for (int identifier : SettingsEdgeControls) {
        SetSettingsSupported(window, identifier, edgeInstalled);
    }
}

/// Loads saved preferences into supported controls and resets the change baseline.
void SettingsForm::LoadControls() {
    initialValues.clear();
    AppearanceSettings settings = AvailableAppearanceSettings(callbacks.read(),
        windows11, allOptions, windows8);
    if (settings.headerStyle != WindowHeaderStyle::System) {
        settings.basicFrames = false;
    }
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_BLUE_TITLE), BM_SETCHECK,
        settings.blueTitle ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_SHARP), BM_SETCHECK,
        settings.sharpCorners ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_DOTFILES), BM_SETCHECK,
        settings.hideDotFiles ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_TASKBAR), BM_SETCHECK,
        settings.compactTaskbar ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_CHEVRON), BM_SETCHECK,
        settings.animateTrayChevron ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_CHEVRON), settings.compactTaskbar);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_MICROPHONE), BM_SETCHECK,
        settings.classicMicrophone ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_MICROPHONE), settings.compactTaskbar);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_VOLUME), BM_SETCHECK,
        settings.classicVolume ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_VOLUME), settings.compactTaskbar);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_START), BM_SETCHECK,
        settings.compactStart ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_SMOOTH_SCROLL), BM_SETCHECK,
        settings.disableSmoothScroll ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_SMOOTH_SCROLL), settings.compactStart);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_SCROLLBARS), BM_SETCHECK,
        settings.alwaysShowScrollBars ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_SCROLLBARS), settings.compactStart);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_START_ICON), BM_SETCHECK,
        settings.showStartSettingsIcon ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_START_ICON), settings.compactStart);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_FILE_LOCATION), BM_SETCHECK,
        settings.alwaysShowStartFileLocation ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_FILE_LOCATION), settings.compactStart);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_SWITCHER), BM_SETCHECK,
        settings.classicSwitcher ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_COMPACT_EXPLORER), BM_SETCHECK,
        settings.compactExplorer ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_EXPLORER), BM_SETCHECK,
        settings.classicExplorer ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_EXPLORER_TITLE), BM_SETCHECK,
        settings.hideExplorerTitleIcon ? BST_CHECKED : BST_UNCHECKED, 0);
    LoadEdgeControls(settings);
    int selected = ID_SETTINGS_CLASSIC;
    if (settings.classic && !settings.windows2000) {
        selected = ID_SETTINGS_UNTHEMED;
    }
    if (settings.classic && allOptions) {
        if (settings.windows2000Controls) {
            selected = ID_SETTINGS_COLORS;
        } else if (settings.windows2000) {
            selected = ID_SETTINGS_WINDOWS2000;
        }
    }
    if (settings.headerStyle == WindowHeaderStyle::Unthemed) {
        selected = ID_SETTINGS_UNTHEMED;
    } else if (settings.headerStyle == WindowHeaderStyle::WindowsStandard) {
        selected = ID_SETTINGS_STANDARD_HEADER;
    } else if (settings.headerStyle == WindowHeaderStyle::WindowsClassic) {
        selected = ID_SETTINGS_CLASSIC_HEADER;
    } else if (settings.basicFrames
            && (selected == ID_SETTINGS_CLASSIC || selected == ID_SETTINGS_UNTHEMED)) {
        selected = ID_SETTINGS_BASIC;
    }
    for (int identifier : SettingsStyleControls) {
        SendMessageW(GetSettingsControl(window, identifier), BM_SETCHECK,
            identifier == selected ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    styleChanged = false;
    UpdateAvailability();
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_LANGUAGE), CB_SETCURSEL,
        GetApplicationLanguage(), 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_AUTOSTART), BM_SETCHECK,
        callbacks.readStartup() ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_XML), BM_SETCHECK,
        callbacks.readXml && callbacks.readXml() ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_XML), callbacks.writeXml != nullptr);
    SendMessageW(GetSettingsControl(window, ID_SETTINGS_WARN_UNSAVED), BM_SETCHECK,
        settings.warnOnUnsavedChanges ? BST_CHECKED : BST_UNCHECKED, 0);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_IMPORT), callbacks.importXml != nullptr);
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_EXPORT), callbacks.exportXml != nullptr);
    initialValues.reserve(controls.size());
    for (const SettingsControlLayout& control : controls) {
        initialValues.push_back(SettingsControlValue(window, control.id));
    }
    dirty = false;
    EnableWindow(GetSettingsControl(window, ID_SETTINGS_APPLY), FALSE);
}

/// Collects the preferences currently represented by the Settings controls.
AppearanceSettings SettingsForm::ReadControls() const {
    AppearanceSettings settings = callbacks.read();
    settings.warnOnUnsavedChanges = IsSettingsChecked(window, ID_SETTINGS_WARN_UNSAVED);
    if (edgeInstalled) {
        settings.squareEdgeContent = IsSettingsChecked(window, ID_SETTINGS_EDGE_SQUARE);
        settings.simplifyEdge = IsSettingsChecked(window, ID_SETTINGS_EDGE_SIMPLIFY);
        settings.keepEdgeWindowOpen = IsSettingsChecked(window, ID_SETTINGS_EDGE_KEEP_OPEN);
    }
    if (windows11) {
        settings.blueTitle = IsSettingsChecked(window, ID_SETTINGS_BLUE_TITLE);
        settings.sharpCorners = IsSettingsChecked(window, ID_SETTINGS_SHARP);
        settings.compactTaskbar = IsSettingsChecked(window, ID_SETTINGS_TASKBAR);
        settings.animateTrayChevron = IsSettingsChecked(window, ID_SETTINGS_CHEVRON);
        settings.classicMicrophone = IsSettingsChecked(window, ID_SETTINGS_MICROPHONE);
        settings.classicVolume = IsSettingsChecked(window, ID_SETTINGS_VOLUME);
        settings.compactStart = IsSettingsChecked(window, ID_SETTINGS_START);
        settings.disableSmoothScroll = IsSettingsChecked(window, ID_SETTINGS_SMOOTH_SCROLL);
        settings.alwaysShowScrollBars = IsSettingsChecked(window, ID_SETTINGS_SCROLLBARS);
        settings.showStartSettingsIcon = IsSettingsChecked(window, ID_SETTINGS_START_ICON);
        settings.alwaysShowStartFileLocation = IsSettingsChecked(window, ID_SETTINGS_FILE_LOCATION);
        settings.classicSwitcher = IsSettingsChecked(window, ID_SETTINGS_SWITCHER);
        settings.compactExplorer = IsSettingsChecked(window, ID_SETTINGS_COMPACT_EXPLORER);
        settings.classicExplorer = IsSettingsChecked(window, ID_SETTINGS_EXPLORER);
    }
    if (windows8) {
        settings.hideDotFiles = IsSettingsChecked(window, ID_SETTINGS_DOTFILES);
        settings.hideExplorerTitleIcon = IsSettingsChecked(window, ID_SETTINGS_EXPLORER_TITLE);
        if (styleChanged) {
            settings.classic = allOptions
                && (IsSettingsChecked(window, ID_SETTINGS_WINDOWS2000)
                    || IsSettingsChecked(window, ID_SETTINGS_COLORS));
            settings.basicFrames = IsSettingsChecked(window, ID_SETTINGS_BASIC);
            settings.headerStyle = WindowHeaderStyle::System;
            if (IsSettingsChecked(window, ID_SETTINGS_UNTHEMED)) {
                settings.headerStyle = WindowHeaderStyle::Unthemed;
            } else if (IsSettingsChecked(window, ID_SETTINGS_STANDARD_HEADER)) {
                settings.headerStyle = WindowHeaderStyle::WindowsStandard;
            } else if (IsSettingsChecked(window, ID_SETTINGS_CLASSIC_HEADER)) {
                settings.headerStyle = WindowHeaderStyle::WindowsClassic;
            }
            if (allOptions) {
                settings.windows2000Controls = settings.classic
                    && IsSettingsChecked(window, ID_SETTINGS_COLORS);
                settings.windows2000 = settings.classic
                    && (settings.windows2000Controls || IsSettingsChecked(window, ID_SETTINGS_WINDOWS2000));
            }
        }
    }
    return settings;
}

/// Enables Apply after a committed change and retains that state until successful application.
void SettingsForm::UpdateApplyButton() {
    if (!window
            || languageDropdownOpen
            || initialValues.size() != controls.size()
            || !IsWindowEnabled(window)) {
        return;
    }
    bool changed = false;
    styleChanged = false;
    const int* styleEnd = SettingsStyleControls + ARRAYSIZE(SettingsStyleControls);
    for (size_t index = 0; index < controls.size(); ++index) {
        int identifier = controls[index].id;
        if (SettingsControlValue(window, identifier) != initialValues[index]) {
            changed = true;
            if (std::find(SettingsStyleControls, styleEnd, identifier) != styleEnd) {
                styleChanged = true;
            }
        }
    }
    if (changed) {
        dirty = true;
        EnableWindow(GetSettingsControl(window, ID_SETTINGS_APPLY), TRUE);
    }
}

/// Distinguishes committed language changes from an opened or canceled dropdown.
bool SettingsForm::HandleLanguageNotification(int& notification) {
    HWND combo = GetSettingsControl(window, ID_SETTINGS_LANGUAGE);
    if (notification == CBN_DROPDOWN) {
        languageDropdownOpen = true;
        languageSelectionAccepted = false;
        dropdownInitialLanguage = SendMessageW(combo, CB_GETCURSEL, 0, 0);
        UpdateComboBoxDropDownSize(combo);
        return true;
    }
    if (!languageDropdownOpen) {
        return false;
    }
    if (notification == CBN_SELENDOK) {
        languageSelectionAccepted = true;
        return true;
    }
    if (notification == CBN_SELENDCANCEL) {
        languageSelectionAccepted = false;
        return true;
    }
    if (notification == CBN_SELCHANGE) {
        return true;
    }
    if (notification == CBN_CLOSEUP) {
        bool changed = languageSelectionAccepted
            && SendMessageW(combo, CB_GETCURSEL, 0, 0) != dropdownInitialLanguage;
        if (!languageSelectionAccepted) {
            SendMessageW(combo, CB_SETCURSEL, dropdownInitialLanguage, 0);
        }
        languageDropdownOpen = false;
        languageSelectionAccepted = false;
        dropdownInitialLanguage = CB_ERR;
        notification = CBN_SELCHANGE;
        return !changed;
    }
    return false;
}

/// Saves selected preferences, refreshes localization and resets the successful change baseline.
HRESULT SettingsForm::Apply() {
    AppearanceSettings settings = ReadControls();
    HRESULT result = callbacks.save(settings);
    if (FAILED(result)) {
        return result;
    }
    bool startup = IsSettingsChecked(window, ID_SETTINGS_AUTOSTART);
    result = callbacks.writeStartup(startup);
    if (FAILED(result)) {
        return result;
    }
    LRESULT selected = SendMessageW(GetSettingsControl(window, ID_SETTINGS_LANGUAGE), CB_GETCURSEL, 0, 0);
    bool languageChanged = selected != GetApplicationLanguage();
    result = SetApplicationLanguage(static_cast<AppLanguage>(selected));
    if (FAILED(result)) {
        OutputDebugStringW(L"Pilox could not save the language selected in Settings.\n");
        return result;
    }
    const wchar_t* registryPath = placement.GetRegistryPath();
    result = WriteWindowSettings(registryPath, L"SettingsForm", placement.Save(), false, false);
    if (FAILED(result)) {
        return result;
    }
    if (*registryPath) {
        DWORD selectedTab = static_cast<DWORD>(SettingsPages[selectedPage]);
        result = HRESULT_FROM_WIN32(WriteSettingsValue(registryPath, L"SettingsFormTab", REG_DWORD,
            &selectedTab, sizeof(selectedTab)));
        if (FAILED(result)) {
            return result;
        }
    }
    if (callbacks.writeXml) {
        result = callbacks.writeXml(IsSettingsChecked(window, ID_SETTINGS_XML));
        if (FAILED(result)) {
            return result;
        }
    }
    if (languageChanged && callbacks.languageChanged) {
        callbacks.languageChanged();
    }
    LoadControls();
    UpdateCaptions();
    return S_OK;
}

/// Aligns the language combo's text baseline to its own page's authored label.
void SettingsForm::AlignLanguageRow() const {
    HWND label = GetSettingsControl(window, ID_SETTINGS_LANGUAGE_LABEL);
    HWND combo = GetSettingsControl(window, ID_SETTINGS_LANGUAGE);
    AlignControlBaseline(combo, label);
    SetWindowPos(combo, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

/// Fits the footer captions while preserving the current native button height.
static SIZE SettingsButtonSize(HWND window) {
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(window, WM_GETFONT, 0, 0));
    SIZE size = {};
    for (int identifier : SettingsFooterControls) {
        HWND button = GetDlgItem(window, identifier);
        SIZE authored = DialogResourceControlSize(IDD_SETTINGS, identifier, font);
        size.cx = PreferredButtonWidth(button, std::max(size.cx, authored.cx), 12);
    }
    RECT bounds = {};
    GetWindowRect(GetDlgItem(window, IDOK), &bounds);
    size.cy = bounds.bottom - bounds.top;
    return size;
}

/// Fits the XML storage captions while preserving the current native button height.
static SIZE SettingsStorageButtonSize(HWND window) {
    HFONT font = reinterpret_cast<HFONT>(SendMessageW(window, WM_GETFONT, 0, 0));
    SIZE size = {};
    for (int identifier : SettingsStorageControls) {
        HWND button = GetSettingsControl(window, identifier);
        SIZE authored = DialogResourceControlSize(IDD_SETTINGS_GENERAL, identifier, font);
        size.cx = PreferredButtonWidth(button, std::max(size.cx, authored.cx), 12);
    }
    RECT bounds = {};
    GetWindowRect(GetSettingsControl(window, ID_SETTINGS_IMPORT), &bounds);
    size.cy = bounds.bottom - bounds.top;
    return size;
}

/// Fits the XML import and export buttons into the available General-page width.
static void LayoutStorageButtons(HWND window) {
    SIZE size = SettingsStorageButtonSize(window);
    RECT gap = { 0, 0, 4, 0 };
    MapDialogRect(window, &gap);
    HWND first = GetSettingsControl(window, ID_SETTINGS_IMPORT);
    RECT bounds = ControlRect(first, GetParent(first));
    LONG left = bounds.left;
    for (int identifier : SettingsStorageControls) {
        SetWindowPos(GetSettingsControl(window, identifier), nullptr, left, bounds.top,
            size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
        left += size.cx + gap.right;
    }
    AlignControlBaseline(GetSettingsControl(window, ID_SETTINGS_EXPORT), first);
}

/// Positions the footer buttons using their current height, authored gaps and native text widths.
void SettingsForm::LayoutButtons() const {
    if (!window) {
        return;
    }
    RECT gap = { 0, 0, 4, 2 };
    RECT inset = { 0, 0, 3, 3 };
    MapDialogRect(window, &gap);
    MapDialogRect(window, &inset);
    HWND tabs = GetDlgItem(window, ID_SETTINGS_TABS);
    RECT display = {};
    RECT bounds = {};
    GetClientRect(tabs, &display);
    SendMessageW(tabs, TCM_ADJUSTRECT, FALSE, reinterpret_cast<LPARAM>(&display));
    MapWindowPoints(tabs, window, reinterpret_cast<POINT*>(&display), 2);
    GetWindowRect(tabs, &bounds);
    MapWindowPoints(HWND_DESKTOP, window, reinterpret_cast<POINT*>(&bounds), 2);
    SIZE size = SettingsButtonSize(window);
    int right = display.right - inset.right;
    int top = bounds.bottom + gap.bottom;
    size_t index = ARRAYSIZE(SettingsFooterControls);
    while (index > 0) {
        --index;
        right -= size.cx;
        SetWindowPos(GetDlgItem(window, SettingsFooterControls[index]), nullptr, right, top,
            size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
        right -= gap.right;
    }
    AlignControlBaseline(GetSettingsControl(window, IDCANCEL), GetSettingsControl(window, IDOK));
    AlignControlBaseline(GetSettingsControl(window, ID_SETTINGS_APPLY), GetSettingsControl(window, IDOK));
}

/// Fits native tab pages and their controls to the current Settings dimensions.
void SettingsForm::LayoutPages() {
    if (!window || updatingLayout || IsIconic(window)) {
        return;
    }
    updatingLayout = true;
    HWND page = GetDlgItem(window, SettingsPages[selectedPage]);
    bool redraw = IsWindowVisible(page) != FALSE;
    if (redraw) {
        SendMessageW(page, WM_SETREDRAW, FALSE, 0);
    }
    HWND tabs = GetDlgItem(window, ID_SETTINGS_TABS);
    RECT bounds = { 0, 0, pageSize.cx, pageSize.cy };
    RECT inset = { 8, 3, 8, 3 };
    RECT footerGap = { 0, 0, 0, 2 };
    MapDialogRect(window, &bounds);
    MapDialogRect(window, &inset);
    MapDialogRect(window, &footerGap);
    LONG authoredWidth = bounds.right;
    for (const SettingsControlLayout& layout : controls) {
        PositionSettingsControl(window, layout);
    }
    HWND label = GetSettingsControl(window, ID_SETTINGS_LANGUAGE_LABEL);
    HWND combo = GetSettingsControl(window, ID_SETTINGS_LANGUAGE);
    RECT labelBounds = ControlRect(label, GetParent(label));
    RECT comboBounds = ControlRect(combo, GetParent(combo));
    LONG languageOffset = std::max(0L, labelBounds.left + PreferredButtonWidth(label, 0, 0)
        - comboBounds.left);
    LONG contentWidth = authoredWidth + languageOffset;
    for (const SettingsControlLayout& layout : controls) {
        if (layout.id == ID_SETTINGS_LANGUAGE || layout.id == ID_SETTINGS_LANGUAGE_LABEL
                || layout.id == ID_SETTINGS_STYLE_GROUP
                || layout.id == ID_SETTINGS_IMPORT
                || layout.id == ID_SETTINGS_EXPORT
                || !allOptions && (layout.id == ID_SETTINGS_WINDOWS2000 || layout.id == ID_SETTINGS_COLORS)) {
            continue;
        }
        RECT control = layout.bounds;
        MapDialogRect(window, &control);
        LONG ideal = PreferredButtonWidth(GetSettingsControl(window, layout.id), 0, 0);
        contentWidth = std::max(contentWidth, control.left + ideal + authoredWidth - control.right);
    }
    SIZE storageButtons = SettingsStorageButtonSize(window);
    RECT storageSpacing = { 3, 0, 4, 0 };
    MapDialogRect(window, &storageSpacing);
    contentWidth = std::max(contentWidth,
        2 * storageButtons.cx + 2 * storageSpacing.left + storageSpacing.right);
    HWND lastControl = GetSettingsControl(window, ID_SETTINGS_STYLE_GROUP);
    RECT authoredLast = ControlRect(lastControl, GetParent(lastControl));
    LONG bottomInset = authoredLast.left;
    LayoutSettingsControlRows(window, allOptions);
    RECT last = {};
    GetWindowRect(lastControl, &last);
    MapWindowPoints(HWND_DESKTOP, GetParent(lastControl), reinterpret_cast<POINT*>(&last), 2);
    bounds.bottom = last.bottom + bottomInset;
    bounds.right = contentWidth;
    SendMessageW(tabs, TCM_ADJUSTRECT, TRUE, reinterpret_cast<LPARAM>(&bounds));
    LONG tabWidth = bounds.right - bounds.left;
    LONG tabHeight = bounds.bottom - bounds.top;
    SIZE button = SettingsButtonSize(window);
    RECT outer = {};
    RECT client = {};
    GetWindowRect(window, &outer);
    GetClientRect(window, &client);
    int width = tabWidth + 2 * inset.left + outer.right - outer.left - client.right;
    int height = inset.top + tabHeight + footerGap.bottom + button.cy + inset.bottom + outer.bottom
        - outer.top - client.bottom;
    if (outer.right - outer.left != width || outer.bottom - outer.top != height) {
        SetWindowPos(window, nullptr, 0, 0, width, height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    SetWindowPos(tabs, HWND_BOTTOM, inset.left, inset.top, tabWidth, tabHeight, SWP_NOACTIVATE);
    RECT display = {};
    GetClientRect(tabs, &display);
    SendMessageW(tabs, TCM_ADJUSTRECT, FALSE, reinterpret_cast<LPARAM>(&display));
    MapWindowPoints(tabs, window, reinterpret_cast<POINT*>(&display), 2);
    for (int identifier : SettingsPages) {
        SetWindowPos(GetDlgItem(window, identifier), nullptr, display.left, display.top,
            display.right - display.left, display.bottom - display.top, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    int extraWidth = display.right - display.left - authoredWidth;
    for (const SettingsControlLayout& layout : controls) {
        HWND control = GetSettingsControl(window, layout.id);
        RECT rectangle = {};
        RECT authored = layout.bounds;
        MapDialogRect(window, &authored);
        GetWindowRect(control, &rectangle);
        SetWindowPos(control, nullptr, 0, 0, authored.right - authored.left + extraWidth,
            rectangle.bottom - rectangle.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    RECT languageBounds = ControlRect(combo, GetParent(combo));
    SetWindowPos(combo, nullptr, languageBounds.left + languageOffset, languageBounds.top,
        languageBounds.right - languageBounds.left - languageOffset,
        languageBounds.bottom - languageBounds.top, SWP_NOZORDER | SWP_NOACTIVATE);
    AlignLanguageRow();
    LayoutStorageButtons(window);
    LayoutButtons();
    if (redraw) {
        SendMessageW(page, WM_SETREDRAW, TRUE, 0);
    }
    updatingLayout = false;
    if (outer.right - outer.left != width) {
        RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    } else if (redraw) {
        RedrawWindow(page, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
}

/// Shows the selected Settings page and hides the remaining child dialogs.
void SettingsForm::SelectPage() {
    HWND tabs = GetDlgItem(window, ID_SETTINGS_TABS);
    selectedPage = std::clamp(TabCtrl_GetCurSel(tabs), 0, static_cast<int>(ARRAYSIZE(SettingsPages)) - 1);
    for (int index = 0; index < static_cast<int>(ARRAYSIZE(SettingsPages)); ++index) {
        ShowSettingsControl(window, SettingsPages[index], selectedPage == index);
    }
}

/// Refreshes localized captions, loaded preferences and control availability.
void SettingsForm::Refresh() {
    if (window) {
        UpdateCaptions();
        if (!dirty && !languageDropdownOpen) {
            LoadControls();
        }
    }
}

/// Routes native dialog keyboard messages to Settings and its child pages.
bool SettingsForm::TranslateMessage(MSG* message) {
    if (window == nullptr) {
        return false;
    }
    HWND tabs = GetDlgItem(window, ID_SETTINGS_TABS);
    if (message->message == WM_MOUSEWHEEL
            && ScrollDialogTabHeaders(window, tabs, message->wParam, message->lParam)) {
        return true;
    }
    bool belongs = message->hwnd == window || IsChild(window, message->hwnd);
    if (!belongs) {
        return false;
    }
    if (message->message == WM_KEYDOWN
            && message->wParam == VK_TAB
            && GetKeyState(VK_CONTROL) < 0) {
        bool backwards = GetKeyState(VK_SHIFT) < 0;
        constexpr int count = static_cast<int>(ARRAYSIZE(SettingsPages));
        selectedPage = (TabCtrl_GetCurSel(tabs) + (backwards ? count - 1 : 1)) % count;
        TabCtrl_SetCurSel(tabs, selectedPage);
        SelectPage();
        SendMessageW(window, WM_CHANGEUISTATE, MAKEWPARAM(UIS_CLEAR, UISF_HIDEFOCUS), 0);
        SendMessageW(window, WM_NEXTDLGCTL, reinterpret_cast<WPARAM>(tabs), TRUE);
        return true;
    }
    return IsDialogMessageW(window, message);
}

/// Handles the unsaved-changes preference before closing Settings.
bool SettingsForm::RequestClose() {
    if (!window) {
        return true;
    }
    if (!IsWindowEnabled(window)) {
        return false;
    }
    HWND language = GetSettingsControl(window, ID_SETTINGS_LANGUAGE);
    SendMessageW(language, CB_SHOWDROPDOWN, FALSE, 0);
    UpdateApplyButton();
    HWND apply = GetSettingsControl(window, ID_SETTINGS_APPLY);
    if (callbacks.read().warnOnUnsavedChanges && IsWindowEnabled(apply)) {
        int response = MessageBoxW(window, T(TXT_UNSAVED_SETTINGS_PROMPT), T(TXT_SETTINGS),
            MB_YESNOCANCEL | MB_ICONWARNING);
        if (response == IDYES) {
            SendMessageW(window, WM_COMMAND, IDOK, 0);
            return window == nullptr;
        }
        if (response != IDNO) {
            return false;
        }
    }
    Close();
    return true;
}

/// Destroys the Settings window when it exists.
void SettingsForm::Close() const {
    if (window) {
        DestroyWindow(window);
    }
}

/// Returns the current Settings window handle.
HWND SettingsForm::GetWindow() const {
    return window;
}

/// Saves placement and the selected tab, then releases Settings-owned state and font resources.
void SettingsForm::OnDestroy() {
    const wchar_t* registryPath = placement.GetRegistryPath();
    if (*registryPath) {
        HRESULT position = WriteWindowSettings(registryPath, L"SettingsForm", placement.Save(), false, false);
        if (FAILED(position)) {
            OutputDebugStringW(L"Pilox: Could not save the Settings window position.\r\n");
        }
        DWORD selected = static_cast<DWORD>(SettingsPages[selectedPage]);
        LSTATUS result = WriteSettingsValue(registryPath, L"SettingsFormTab", REG_DWORD, &selected,
            sizeof(selected));
        if (result != ERROR_SUCCESS) {
            wchar_t diagnostic[128] = {};
            swprintf_s(diagnostic, L"Pilox could not save the selected Settings tab: %ld.\r\n", result);
            OutputDebugStringW(diagnostic);
        }
    }
    placement.Detach();
    window = nullptr;
    if (font) {
        if (!DeleteObject(font)) {
            OutputDebugStringW(L"Pilox could not release the Settings control font.\n");
        }
        font = nullptr;
    }
    dirty = false;
    languageDropdownOpen = false;
    languageSelectionAccepted = false;
    dropdownInitialLanguage = CB_ERR;
    initialValues.clear();
    captionLanguage = LANG_COUNT;
    updatingLayout = false;
}

/// Handles native tab selection notifications and leaves other notifications unhandled.
INT_PTR SettingsForm::HandleNotification(LPARAM lParam) {
    const NMHDR* notification = reinterpret_cast<const NMHDR*>(lParam);
    if (notification->idFrom == ID_SETTINGS_TABS && notification->code == TCN_SELCHANGE) {
        SelectPage();
        return TRUE;
    }
    return FALSE;
}

/// Handles Settings edits, XML import/export and Save, Cancel and Apply commands.
INT_PTR SettingsForm::HandleCommand(HWND target, WPARAM wParam) {
    int id = LOWORD(wParam);
    int notification = HIWORD(wParam);
    if (id == IDCANCEL) {
        RequestClose();
        return TRUE;
    }
    if (id == ID_SETTINGS_IMPORT || id == ID_SETTINGS_EXPORT) {
        bool exporting = id == ID_SETTINGS_EXPORT;
        std::wstring path;
        if (!ChooseSettingsXmlFile(target, exporting, path)) {
            return TRUE;
        }
        HRESULT result = S_OK;
        if (exporting) {
            result = Apply();
            if (SUCCEEDED(result)) {
                callbacks.activate();
                result = callbacks.exportXml(path.c_str());
            }
        } else {
            bool xml = IsSettingsChecked(target, ID_SETTINGS_XML);
            result = callbacks.importXml(path.c_str(), xml);
            if (!window) {
                LoadStoredWindow();
                HRESULT shown = Show();
                if (FAILED(shown)) {
                    OutputDebugStringW(L"Pilox: Could not reopen Settings after XML import.\r\n");
                }
            }
            if (SUCCEEDED(result)) {
                callbacks.activate();
            }
        }
        if (FAILED(result)) {
            TextId failure = exporting ? TXT_SETTINGS_EXPORT_FAILED : TXT_INVALID_SETTINGS_FILE;
            MessageBoxW(window, T(failure), T(TXT_SETTINGS), MB_OK | MB_ICONERROR);
        }
        return TRUE;
    }
    if (id == IDOK || id == ID_SETTINGS_APPLY) {
        HRESULT result = Apply();
        if (SUCCEEDED(result) && id == IDOK) {
            Close();
        }
        if (SUCCEEDED(result)) {
            callbacks.activate();
        }
        return TRUE;
    }
    if (id == ID_SETTINGS_LANGUAGE && HandleLanguageNotification(notification)) {
        return TRUE;
    }
    if (notification == BN_CLICKED || id == ID_SETTINGS_LANGUAGE && notification == CBN_SELCHANGE) {
        if (id == ID_SETTINGS_CLASSIC
                || id == ID_SETTINGS_UNTHEMED
                || id == ID_SETTINGS_BASIC
                || id == ID_SETTINGS_STANDARD_HEADER
                || id == ID_SETTINGS_CLASSIC_HEADER
                || id == ID_SETTINGS_WINDOWS2000
                || id == ID_SETTINGS_COLORS) {
            SelectStyle(id);
        }
        UpdateAvailability();
        UpdateApplyButton();
        return TRUE;
    }
    return FALSE;
}

/// Associates the native Settings dialog with its object and dispatches its window messages.
INT_PTR CALLBACK SettingsForm::Procedure(HWND target, UINT message, WPARAM wParam, LPARAM lParam) {
    SettingsForm* state = reinterpret_cast<SettingsForm*>(GetWindowLongPtrW(target, DWLP_USER));
    if (message == WM_INITDIALOG) {
        state = reinterpret_cast<SettingsForm*>(lParam);
        SetWindowLongPtrW(target, DWLP_USER, lParam);
        state->window = target;
        HRESULT created = state->CreatePages();
        if (FAILED(created)) {
            DestroyWindow(target);
            SetLastError(HRESULT_CODE(created));
            return FALSE;
        }
        for (int index = 0; index < static_cast<int>(ARRAYSIZE(SettingsPageTitles)); ++index) {
            TCITEMW item = {};
            item.mask = TCIF_TEXT;
            item.pszText = const_cast<wchar_t*>(T(SettingsPageTitles[index]));
            SendMessageW(GetSettingsControl(target, ID_SETTINGS_TABS), TCM_INSERTITEMW, index,
                reinterpret_cast<LPARAM>(&item));
        }
        TabCtrl_SetCurSel(GetSettingsControl(target, ID_SETTINGS_TABS), state->selectedPage);
        for (int index = 0; index < LANG_COUNT; ++index) {
            const wchar_t* name = GetLocalizedText(static_cast<AppLanguage>(index), TXT_LANGUAGE_NAME);
            SendMessageW(GetSettingsControl(target, ID_SETTINGS_LANGUAGE), CB_ADDSTRING, 0,
                reinterpret_cast<LPARAM>(name));
        }
        SetWindowPos(GetSettingsControl(target, ID_SETTINGS_STYLE_GROUP), HWND_BOTTOM,
            0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        state->UpdateFont();
        state->UpdateCaptions();
        state->LoadControls();
        state->SelectPage();
        HICON icon = LoadIconW(state->instance, MAKEINTRESOURCEW(IDI_PILOX));
        SendMessageW(target, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(icon));
        SendMessageW(target, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(icon));
        return TRUE;
    }
    if (!state) {
        return FALSE;
    }
    bool scrolled = false;
    switch (message) {
        case WM_MOUSEWHEEL:
            scrolled = ScrollDialogTabHeaders(target, GetSettingsControl(target, ID_SETTINGS_TABS),
                wParam, lParam);
            if (scrolled) {
                return TRUE;
            }
            break;
        case WM_NOTIFY:
            return state->HandleNotification(lParam);
        case WM_SIZE:
            state->LayoutPages();
            return FALSE;
        case WM_HELP:
            ShowInformationWindow(true);
            return TRUE;
        case WM_COMMAND:
            return state->HandleCommand(target, wParam);
        case WM_THEMECHANGED:
            PostMessageW(target, SettingsLayoutMessage, TRUE, 0);
            return FALSE;
        case WM_SETTINGCHANGE:
            PostMessageW(target, SettingsLayoutMessage, FALSE, 0);
            return FALSE;
        case SettingsLayoutMessage:
            state->UpdateFont(wParam != FALSE);
            return FALSE;
        case SettingsDpiChangedMessage:
            PostMessageW(target, SettingsLayoutMessage, TRUE, 0);
            return FALSE;
        case WM_CLOSE:
            state->RequestClose();
            return TRUE;
        case WM_NCDESTROY:
            state->OnDestroy();
            SetWindowLongPtrW(target, DWLP_USER, 0);
            return FALSE;
    }
    return FALSE;
}
