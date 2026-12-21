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

#include "SettingsBackup.h"
#include "EdgeSettingsController.h"
#include <shlobj.h>
#include <filesystem>

/// Describes a per-user DWORD preference or, for an empty name, an Explorer adapter's default string.
struct AppearanceValue {
    SettingsGroup group;
    const wchar_t* path;
    const wchar_t* name;
    DWORD value;
};

/// User settings for window colors, Explorer, the taskbar and search.
constexpr wchar_t DwmPath[] = L"Software\\Microsoft\\Windows\\DWM";
constexpr wchar_t ExplorerPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr wchar_t SearchSettings[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Search";
constexpr wchar_t RibbonPath[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Ribbon";

/// The two per-user registrations disable modern Explorer adapters so new windows use the classic ribbon.
/// Pilox accepts only a missing default value or the same single hyphen it would write.
constexpr wchar_t ItemsView[] =
    L"Software\\Classes\\CLSID\\{2AA9162E-C906-4DD9-AD0B-3D24A8EEF5A0}\\InProcServer32";
constexpr wchar_t IslandView[] =
    L"Software\\Classes\\CLSID\\{6480100B-5A83-4D1E-9F69-8AE5A88E9A33}\\InProcServer32";
constexpr wchar_t DisabledAdapter[] = L"-";

/// The ribbon entry precedes item spacing so reverse restoration applies the spacing first.
/// DWM encodes the blue accent #0078D7 as 0xFFD77800 using the 0xAABBGGRR format.
constexpr AppearanceValue AppearanceValues[] = {
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"TaskbarSize", 1 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"TaskbarSi", 0 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"TaskbarSmallIcons", 1 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"IconSizePreference", 0 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"ShowTaskViewButton", 0 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"TaskbarAl", 0 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"TaskbarGlomLevel", 2 },
    AppearanceValue{ SettingsGroup::Taskbar, ExplorerPath, L"MMTaskbarGlomLevel", 2 },
    AppearanceValue{ SettingsGroup::Taskbar, SearchSettings, L"SearchboxTaskbarMode", 0 },
    AppearanceValue{ SettingsGroup::Explorer, ItemsView, L"", 0 },
    AppearanceValue{ SettingsGroup::Explorer, IslandView, L"", 0 },
    AppearanceValue{ SettingsGroup::Explorer, RibbonPath, L"MinimizedStateTabletModeOff", 1 },
    AppearanceValue{ SettingsGroup::Explorer, ExplorerPath, L"UseCompactMode", 1 },
    AppearanceValue{ SettingsGroup::Title, DwmPath, L"AccentColor", 0xFFD77800 },
    AppearanceValue{ SettingsGroup::Title, DwmPath, L"ColorPrevalence", 1 }
};

/// Matches appearance entries by registry location. Other entries still require browser validation.
static SettingsGroup GroupOf(const EdgeRegistryValue& value) {
    if (value.root == HKEY_CURRENT_USER) {
        for (const AppearanceValue& setting : AppearanceValues) {
            if (value.path == setting.path && value.name == setting.name) {
                return setting.group;
            }
        }
    }
    return SettingsGroup::Browser;
}

/// Checks the entire adapter marker, including its terminating null character.
static bool DisabledView(const std::vector<BYTE>& data) {
    return data.size() == sizeof(DisabledAdapter)
        && !memcmp(data.data(), DisabledAdapter, sizeof(DisabledAdapter));
}

/// Validates registry paths and data types and limits key removal to newly created adapter keys.
static bool ValidBackup(const EdgeRegistryValue& value) {
    if (value.createdKeys
        && (GroupOf(value) != SettingsGroup::Explorer
            || !value.name.empty()
            || value.present
            || value.createdKeys > 2)) {
        return false;
    }
    if (GroupOf(value) == SettingsGroup::Browser) {
        return EdgeSettingsController::IsBrowserValue(value);
    }
    if (value.name.empty()) {
        return value.appliedType == REG_SZ
            && DisabledView(value.appliedData)
            && (!value.present || value.type == REG_SZ && DisabledView(value.data));
    }
    return value.appliedType == REG_DWORD
        && value.appliedData.size() == sizeof(DWORD)
        && (!value.present || value.type == REG_DWORD && value.data.size() == sizeof(DWORD));
}

/// Retains the first failed operation while allowing independent updates to finish.
static void RecordFailure(HRESULT& result, HRESULT operation) {
    if (SUCCEEDED(result) && FAILED(operation)) {
        result = operation;
    }
}

/// Reads the 64-bit registry view and distinguishes a missing value from an empty one.
HRESULT SettingsBackup::ReadValue(HKEY root, const wchar_t* path, const wchar_t* name, bool& present,
        DWORD& type, std::vector<BYTE>& data) {
    present = false;
    data.clear();
    HKEY key = nullptr;
    LSTATUS result = RegOpenKeyExW(root, path, 0, KEY_QUERY_VALUE | KEY_WOW64_64KEY, &key);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_OK;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    DWORD size = 0;
    result = RegQueryValueExW(key, name, nullptr, &type, nullptr, &size);
    if (result == ERROR_SUCCESS) {
        data.resize(size);
        result = RegQueryValueExW(key, name, nullptr, &type, data.data(), &size);
    }
    RegCloseKey(key);
    if (result == ERROR_FILE_NOT_FOUND) {
        return S_OK;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    data.resize(size);
    present = true;
    return S_OK;
}

/// Writes a value through the native 64-bit registry view.
static HRESULT SetValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size) {
    HKEY key = nullptr;
    LSTATUS result = RegCreateKeyExW(root, path, 0, nullptr, 0, KEY_SET_VALUE | KEY_WOW64_64KEY,
        nullptr, &key, nullptr);
    if (result == ERROR_SUCCESS) {
        result = RegSetValueExW(key, name, 0, type, static_cast<const BYTE*>(data), size);
        RegCloseKey(key);
    }
    return HRESULT_FROM_WIN32(result);
}

/// Keeps SettingsBackup.xml in the local application data folder regardless of the preferences backend.
HRESULT SettingsBackup::InitializeStorage() {
    wchar_t* local = nullptr;
    HRESULT result = SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &local);
    if (FAILED(result)) {
        return result;
    }
    std::wstring directory = std::wstring(local) + L"\\FortSoft\\Pilox";
    statePath = directory + L"\\SettingsBackup.xml";
    CoTaskMemFree(local);
    int created = SHCreateDirectoryExW(nullptr, directory.c_str(), nullptr);
    if (created != ERROR_SUCCESS && created != ERROR_ALREADY_EXISTS && created != ERROR_FILE_EXISTS) {
        return HRESULT_FROM_WIN32(created);
    }
    return S_OK;
}

/// Writes the recovery XML for the remaining owned overrides.
HRESULT SettingsBackup::Save() const {
    if (statePath.empty()) {
        return S_OK;
    }
    return WriteEdgeSettingsState(statePath, values, shortcuts);
}

/// Validates the entire backup before restoring any value from a previous session.
HRESULT SettingsBackup::Open() {
    if (!statePath.empty()) {
        return S_OK;
    }
    HRESULT result = InitializeStorage();
    if (SUCCEEDED(result)) {
        result = ReadEdgeSettingsState(statePath, values, shortcuts);
    }
    for (const EdgeRegistryValue& value : values) {
        if (!ValidBackup(value)) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
            break;
        }
    }
    for (const EdgeShortcutState& state : shortcuts) {
        std::filesystem::path path(state.path);
        if (!path.is_absolute() || _wcsicmp(path.extension().c_str(), L".lnk") != 0) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
            break;
        }
    }
    if (FAILED(result)) {
        values.clear();
        shortcuts.clear();
        statePath.clear();
    }
    return result;
}

/// Notifies Windows of title color or taskbar changes. New Explorer windows read the adapter settings.
static HRESULT NotifyAppearanceChange(SettingsGroup group) {
    if (group != SettingsGroup::Title && group != SettingsGroup::Taskbar) {
        return S_OK;
    }
    const wchar_t* name = group == SettingsGroup::Title ? L"ImmersiveColorSet" : L"TraySettings";
    DWORD_PTR reply = 0;
    SetLastError(ERROR_SUCCESS);
    if (!SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
            reinterpret_cast<LPARAM>(name), SMTO_ABORTIFHUNG, 2000, &reply)) {
        DWORD error = GetLastError();
        return HRESULT_FROM_WIN32(error ? error : ERROR_TIMEOUT);
    }
    return S_OK;
}

/// Distinguishes a missing registry key from an existing key that Pilox cannot read.
static bool MissingKey(const std::wstring& path) {
    HKEY key = nullptr;
    LSTATUS opened = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &key);
    if (opened == ERROR_SUCCESS) {
        RegCloseKey(key);
    }
    return opened == ERROR_FILE_NOT_FOUND || opened == ERROR_PATH_NOT_FOUND;
}

/// Removes only empty adapter keys that Pilox created, starting at InProcServer32 and working upward.
static HRESULT RemoveEmptyKeys(const EdgeRegistryValue& value) {
    std::wstring path = value.path;
    for (DWORD count = 0; count < value.createdKeys; ++count) {
        HKEY key = nullptr;
        LSTATUS result = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_READ | KEY_WOW64_64KEY, &key);
        if (result == ERROR_SUCCESS) {
            DWORD subkeys = 0;
            DWORD entries = 0;
            result = RegQueryInfoKeyW(key, nullptr, nullptr, nullptr, &subkeys, nullptr, nullptr, &entries,
                nullptr, nullptr, nullptr, nullptr);
            RegCloseKey(key);
            if (result == ERROR_SUCCESS && !subkeys && !entries) {
                result = RegDeleteKeyExW(HKEY_CURRENT_USER, path.c_str(), KEY_WOW64_64KEY, 0);
            }
        }
        if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
            return HRESULT_FROM_WIN32(result);
        }
        path.resize(path.rfind(L'\\'));
    }
    return S_OK;
}

/// Persists the original value before applying or updating an owned registry override.
HRESULT SettingsBackup::WriteValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD type,
        const void* data, DWORD size) {
    EdgeRegistryValue current;
    current.root = root;
    current.path = path;
    current.name = name;
    HRESULT result = ReadValue(root, path, name, current.present, current.type, current.data);
    if (FAILED(result)) {
        return result;
    }
    const BYTE* bytes = static_cast<const BYTE*>(data);
    std::vector<BYTE> requested(bytes, bytes + size);
    if (current.present && current.type == type && current.data == requested) {
        return S_OK;
    }
    for (EdgeRegistryValue& value : values) {
        if (value.root == root && value.path == path && value.name == name) {
            value.appliedType = type;
            value.appliedData = requested;
            result = Save();
            if (FAILED(result)) {
                return result;
            }
            return SetValue(root, path, name, type, data, size);
        }
    }
    current.appliedType = type;
    current.appliedData = requested;
    values.push_back(current);
    result = Save();
    if (FAILED(result)) {
        return result;
    }
    return SetValue(root, path, name, type, data, size);
}

/// Saves the entire group before Windows can react to the first change and update related preferences.
HRESULT SettingsBackup::Capture(SettingsGroup group) {
    size_t before = values.size();
    HRESULT result = S_OK;
    for (const AppearanceValue& setting : AppearanceValues) {
        if (setting.group != group) {
            continue;
        }
        bool tracked = false;
        for (const EdgeRegistryValue& value : values) {
            if (value.root == HKEY_CURRENT_USER && value.path == setting.path && value.name == setting.name) {
                tracked = true;
                break;
            }
        }
        if (tracked) {
            continue;
        }
        EdgeRegistryValue value;
        value.root = HKEY_CURRENT_USER;
        value.path = setting.path;
        value.name = setting.name;
        result = ReadValue(value.root, setting.path, setting.name, value.present, value.type, value.data);
        if (FAILED(result)) {
            break;
        }
        if (value.name.empty()) {
            value.appliedType = REG_SZ;
            const BYTE* bytes = reinterpret_cast<const BYTE*>(DisabledAdapter);
            value.appliedData.assign(bytes, bytes + sizeof(DisabledAdapter));
            if (MissingKey(value.path)) {
                std::wstring parent = value.path.substr(0, value.path.rfind(L'\\'));
                value.createdKeys = MissingKey(parent) ? 2 : 1;
            }
        } else {
            value.appliedType = REG_DWORD;
            const BYTE* bytes = reinterpret_cast<const BYTE*>(&setting.value);
            value.appliedData.assign(bytes, bytes + sizeof(setting.value));
        }
        if (!ValidBackup(value)) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
            break;
        }
        values.push_back(value);
    }
    if (SUCCEEDED(result) && before != values.size()) {
        result = Save();
    }
    if (FAILED(result)) {
        values.resize(before);
    }
    return result;
}

/// Restores a user preference to its original value or removes it if it was absent.
/// Restores browser and adapter entries only while their current data still matches what Pilox wrote.
HRESULT SettingsBackup::RestoreValue(const EdgeRegistryValue& value) {
    bool present = false;
    DWORD type = REG_NONE;
    std::vector<BYTE> data;
    HRESULT result = ReadValue(value.root, value.path.c_str(), value.name.c_str(), present, type, data);
    if (FAILED(result)) {
        return result;
    }
    bool preference = GroupOf(value) != SettingsGroup::Browser && !value.name.empty();
    if (!preference && (!present || type != value.appliedType || data != value.appliedData)) {
        if (!present && value.createdKeys) {
            return RemoveEmptyKeys(value);
        }
        return S_FALSE;
    }
    if (value.present) {
        if (present && value.type == type && value.data == data) {
            return S_FALSE;
        }
        return SetValue(value.root, value.path.c_str(), value.name.c_str(), value.type, value.data.data(),
            static_cast<DWORD>(value.data.size()));
    }
    if (!present) {
        return S_FALSE;
    }
    HKEY key = nullptr;
    LSTATUS opened = RegOpenKeyExW(value.root, value.path.c_str(), 0, KEY_SET_VALUE | KEY_WOW64_64KEY,
        &key);
    if (opened == ERROR_SUCCESS) {
        opened = RegDeleteValueW(key, value.name.c_str());
        RegCloseKey(key);
    }
    if (opened != ERROR_SUCCESS && opened != ERROR_FILE_NOT_FOUND && opened != ERROR_PATH_NOT_FOUND) {
        return HRESULT_FROM_WIN32(opened);
    }
    return RemoveEmptyKeys(value);
}

/// Changing item spacing makes open Explorer windows save their ribbon state asynchronously.
/// Waits up to 500 ms for a registry notification before the original ribbon preference is restored.
HRESULT SettingsBackup::RestoreCompactMode(const EdgeRegistryValue& value) {
    if (!FindWindowW(L"CabinetWClass", nullptr)) {
        return RestoreValue(value);
    }
    HKEY ribbon = nullptr;
    LSTATUS opened = RegOpenKeyExW(HKEY_CURRENT_USER, RibbonPath, 0, KEY_NOTIFY | KEY_WOW64_64KEY, &ribbon);
    if (opened != ERROR_SUCCESS) {
        return RestoreValue(value);
    }
    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    bool watching = changed
        && RegNotifyChangeKeyValue(ribbon, FALSE, REG_NOTIFY_CHANGE_LAST_SET, changed, TRUE) == ERROR_SUCCESS;
    HRESULT result = RestoreValue(value);
    if (watching && result == S_OK) {
        WaitForSingleObject(changed, 500);
    }
    RegCloseKey(ribbon);
    if (changed) {
        CloseHandle(changed);
    }
    return result;
}

/// Restores one group in reverse capture order. Failed entries stay in the backup for a later retry.
HRESULT SettingsBackup::Restore(SettingsGroup group) {
    HRESULT result = S_OK;
    bool changed = false;
    size_t count = values.size();
    for (size_t index = count; index > 0; --index) {
        const EdgeRegistryValue& value = values[index - 1];
        if (GroupOf(value) != group) {
            continue;
        }
        HRESULT restored;
        if (group == SettingsGroup::Explorer && value.path == ExplorerPath) {
            restored = RestoreCompactMode(value);
        } else {
            restored = RestoreValue(value);
        }
        if (SUCCEEDED(restored)) {
            changed = changed || restored == S_OK;
            values.erase(values.begin() + index - 1);
        }
        RecordFailure(result, restored);
    }
    if (count != values.size() || group == SettingsGroup::Browser) {
        RecordFailure(result, Save());
    }
    if (changed) {
        RecordFailure(result, NotifyAppearanceChange(group));
    }
    return result;
}

/// Reapplies changed preferences without replacing the backup or restores the group when disabled.
HRESULT SettingsBackup::ApplyAppearance(SettingsGroup group, bool enabled) {
    HRESULT result = Open();
    if (FAILED(result)) {
        return result;
    }
    if (!enabled) {
        return Restore(group);
    }
    result = Capture(group);
    if (FAILED(result)) {
        return result;
    }
    bool changed = false;
    for (const EdgeRegistryValue& value : values) {
        if (GroupOf(value) != group) {
            continue;
        }
        bool present = false;
        DWORD type = REG_NONE;
        std::vector<BYTE> data;
        HRESULT read = ReadValue(value.root, value.path.c_str(), value.name.c_str(), present, type, data);
        if (FAILED(read)) {
            RecordFailure(result, read);
            continue;
        }
        if (present && type == value.appliedType && data == value.appliedData) {
            continue;
        }
        if (present && value.name.empty()) {
            RecordFailure(result, HRESULT_FROM_WIN32(ERROR_ALREADY_EXISTS));
            continue;
        }
        HRESULT updated = SetValue(value.root, value.path.c_str(), value.name.c_str(), value.appliedType,
            value.appliedData.data(), static_cast<DWORD>(value.appliedData.size()));
        changed = changed || SUCCEEDED(updated);
        RecordFailure(result, updated);
    }
    if (changed) {
        RecordFailure(result, NotifyAppearanceChange(group));
    }
    return result;
}
