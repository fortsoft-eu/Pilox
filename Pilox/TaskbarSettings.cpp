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
 * Last modified for version 1.4.3.0
 */

#include "TaskbarSettings.h"
#include "SettingsStorage.h"
#include <cstdio>

/// Describes one native Windows preference required by the compact taskbar.
struct NativeTaskbarSetting {
    const wchar_t* path;
    const wchar_t* name;
    DWORD value;
};

constexpr wchar_t AdvancedSettings[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr wchar_t SearchSettings[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Search";
constexpr NativeTaskbarSetting CompactTaskbarSettings[]{
    { AdvancedSettings, L"TaskbarSize", 1 },
    { AdvancedSettings, L"TaskbarSi", 0 },
    { AdvancedSettings, L"TaskbarSmallIcons", 1 },
    { AdvancedSettings, L"IconSizePreference", 0 },
    { AdvancedSettings, L"ShowTaskViewButton", 0 },
    { AdvancedSettings, L"TaskbarAl", 0 },
    { AdvancedSettings, L"TaskbarGlomLevel", 2 },
    { AdvancedSettings, L"MMTaskbarGlomLevel", 2 },
    { SearchSettings, L"SearchboxTaskbarMode", 0 }
};

constexpr wchar_t WidgetPolicyPath[] = L"SOFTWARE\\Policies\\Microsoft\\Dsh";
constexpr wchar_t WidgetPolicyValue[] = L"AllowNewsAndInterests";
constexpr wchar_t WidgetStatePath[] = L"SOFTWARE\\FortSoft\\Pilox";
constexpr wchar_t WidgetStateValue[] = L"TaskbarWidgetsPolicyBefore";
constexpr DWORD MissingWidgetPolicy = 2;

static bool widgetPolicyDenied = false;

/// Notifies native Windows components after an effective device-policy change.
static HRESULT NotifyWidgetPolicy() {
    DWORD_PTR reply = 0;
    SetLastError(ERROR_SUCCESS);
    LRESULT result = SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
        reinterpret_cast<LPARAM>(L"Policy"), SMTO_ABORTIFHUNG, 2000, &reply);
    if (!result) {
        const DWORD error = GetLastError();
        if (error) {
            return HRESULT_FROM_WIN32(error);
        }
        return HRESULT_FROM_WIN32(ERROR_TIMEOUT);
    }
    return S_OK;
}

/// Reads native machine state independently of the portable preference-storage backend.
static LSTATUS ReadMachineTaskbarValue(const wchar_t* path, const wchar_t* name, DWORD& value) {
    HKEY key = nullptr;
    LSTATUS result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE | KEY_WOW64_64KEY, &key);
    if (result != ERROR_SUCCESS) {
        return result;
    }
    DWORD bytes = sizeof(value);
    result = RegGetValueW(key, nullptr, name, RRF_RT_REG_DWORD, nullptr, &value, &bytes);
    LSTATUS closed = RegCloseKey(key);
    if (result == ERROR_SUCCESS) {
        return closed;
    }
    return result;
}

/// Writes or removes one native machine value without changing unrelated policy entries.
static LSTATUS WriteMachineTaskbarValue(const wchar_t* path, const wchar_t* name, const DWORD* value) {
    HKEY key = nullptr;
    LSTATUS result = ERROR_SUCCESS;
    if (value) {
        result = RegCreateKeyExW(HKEY_LOCAL_MACHINE, path, 0, nullptr, 0,
            KEY_SET_VALUE | KEY_WOW64_64KEY, nullptr, &key, nullptr);
    } else {
        result = RegOpenKeyExW(HKEY_LOCAL_MACHINE, path, 0, KEY_SET_VALUE | KEY_WOW64_64KEY, &key);
    }
    if (!value && (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND)) {
        return ERROR_SUCCESS;
    }
    if (result != ERROR_SUCCESS) {
        return result;
    }
    if (value) {
        result = RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(value),
            sizeof(*value));
    } else {
        result = RegDeleteValueW(key, name);
        if (result == ERROR_FILE_NOT_FOUND) {
            result = ERROR_SUCCESS;
        }
    }
    LSTATUS closed = RegCloseKey(key);
    if (result == ERROR_SUCCESS) {
        return closed;
    }
    return result;
}

/// Reads the supported widget policy while preserving a genuinely absent value.
static LSTATUS ReadWidgetPolicy(DWORD& value) {
    LSTATUS result = ReadMachineTaskbarValue(WidgetPolicyPath, WidgetPolicyValue, value);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        value = MissingWidgetPolicy;
        return ERROR_SUCCESS;
    }
    if (result == ERROR_SUCCESS && value > 1) {
        return ERROR_INVALID_DATA;
    }
    return result;
}

/// Saves the previous device policy before disabling widgets through the supported Windows setting.
static HRESULT ApplyCompactWidgetPolicy() {
    if (widgetPolicyDenied) {
        return S_FALSE;
    }
    DWORD previous = 0;
    LSTATUS result = ReadWidgetPolicy(previous);
    if (result != ERROR_SUCCESS || previous == 0) {
        return HRESULT_FROM_WIN32(result);
    }
    result = WriteMachineTaskbarValue(WidgetStatePath, WidgetStateValue, &previous);
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    DWORD disabled = 0;
    result = WriteMachineTaskbarValue(WidgetPolicyPath, WidgetPolicyValue, &disabled);
    if (result != ERROR_SUCCESS) {
        LSTATUS cleared = WriteMachineTaskbarValue(WidgetStatePath, WidgetStateValue, nullptr);
        if (cleared != ERROR_SUCCESS) {
            wchar_t message[128]{};
            swprintf_s(message, L"Pilox could not clear its unused widgets policy backup: %ld.\n", cleared);
            OutputDebugStringW(message);
        }
        if (result == ERROR_ACCESS_DENIED) {
            widgetPolicyDenied = true;
            OutputDebugStringW(L"Pilox widgets policy is protected; the taskbar hook hides Widgets.\n");
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(result);
    }
    return NotifyWidgetPolicy();
}

/// Restores only a widget policy still owned by Pilox, including recovery after an interrupted run.
HRESULT RestoreCompactTaskbarPolicy() {
    widgetPolicyDenied = false;
    DWORD previous = 0;
    LSTATUS result = ReadMachineTaskbarValue(WidgetStatePath, WidgetStateValue, previous);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_OK;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    if (previous > MissingWidgetPolicy) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    DWORD current = 0;
    result = ReadWidgetPolicy(current);
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    if (current == 0 && current != previous) {
        const DWORD* restored = previous == MissingWidgetPolicy ? nullptr : &previous;
        result = WriteMachineTaskbarValue(WidgetPolicyPath, WidgetPolicyValue, restored);
        if (result != ERROR_SUCCESS) {
            return HRESULT_FROM_WIN32(result);
        }
        HRESULT notified = NotifyWidgetPolicy();
        if (FAILED(notified)) {
            return notified;
        }
    }
    result = WriteMachineTaskbarValue(WidgetStatePath, WidgetStateValue, nullptr);
    return HRESULT_FROM_WIN32(result);
}

/// Applies native compact-panel preferences and notifies Windows only after an actual change.
HRESULT ApplyCompactTaskbarSettings() {
    HRESULT policy = ApplyCompactWidgetPolicy();
    if (FAILED(policy)) {
        return policy;
    }
    bool changed = false;
    for (const NativeTaskbarSetting& setting : CompactTaskbarSettings) {
        DWORD current = 0;
        DWORD bytes = sizeof(current);
        LSTATUS result = RegGetValueW(HKEY_CURRENT_USER, setting.path, setting.name, RRF_RT_REG_DWORD,
            nullptr, &current, &bytes);
        if (result == ERROR_SUCCESS && current == setting.value) {
            continue;
        }
        if (result != ERROR_SUCCESS
                && result != ERROR_FILE_NOT_FOUND
                && result != ERROR_PATH_NOT_FOUND
                && result != ERROR_UNSUPPORTED_TYPE) {
            return HRESULT_FROM_WIN32(result);
        }
        result = WriteSettingsValue(setting.path, setting.name, REG_DWORD, &setting.value,
            sizeof(setting.value));
        if (result != ERROR_SUCCESS) {
            wchar_t message[160]{};
            swprintf_s(message, L"Pilox could not set the native taskbar preference %s: %ld.\n",
                setting.name, result);
            OutputDebugStringW(message);
            return HRESULT_FROM_WIN32(result);
        }
        changed = true;
    }
    if (changed) {
        DWORD_PTR reply = 0;
        SetLastError(ERROR_SUCCESS);
        if (!SendMessageTimeoutW(HWND_BROADCAST, WM_SETTINGCHANGE, 0,
                reinterpret_cast<LPARAM>(L"TraySettings"), SMTO_ABORTIFHUNG, 2000, &reply)) {
            DWORD error = GetLastError();
            return HRESULT_FROM_WIN32(error ? error : ERROR_TIMEOUT);
        }
    }
    return S_OK;
}
