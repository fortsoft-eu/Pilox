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

#include "TaskbarSettings.h"
#include "SettingsBackup.h"
#include <cstdio>

/// The widget policy uses 0 and 1. Its machine-wide backup reserves 2 for an absent policy.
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

/// Saves the original widget policy once so later refreshes cannot replace it with an intermediate value.
static HRESULT ApplyCompactWidgetPolicy() {
    if (widgetPolicyDenied) {
        return S_FALSE;
    }
    DWORD previous = 0;
    LSTATUS result = ReadWidgetPolicy(previous);
    if (result != ERROR_SUCCESS || previous == 0) {
        return HRESULT_FROM_WIN32(result);
    }
    DWORD saved = 0;
    result = ReadMachineTaskbarValue(WidgetStatePath, WidgetStateValue, saved);
    bool firstChange = result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND;
    if (firstChange) {
        result = WriteMachineTaskbarValue(WidgetStatePath, WidgetStateValue, &previous);
    } else if (result == ERROR_SUCCESS && saved > MissingWidgetPolicy) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    DWORD disabled = 0;
    result = WriteMachineTaskbarValue(WidgetPolicyPath, WidgetPolicyValue, &disabled);
    if (result != ERROR_SUCCESS) {
        if (firstChange) {
            LSTATUS cleared = WriteMachineTaskbarValue(WidgetStatePath, WidgetStateValue, nullptr);
            if (cleared != ERROR_SUCCESS) {
                wchar_t message[128]{};
                swprintf_s(message, L"Pilox could not clear its widgets policy backup: %ld.\n", cleared);
                OutputDebugStringW(message);
            }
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
static HRESULT RestoreCompactTaskbarPolicy() {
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

/// Applies the machine policy separately from the nine user preferences saved in SettingsBackup.xml.
HRESULT ApplyCompactTaskbarSettings(SettingsBackup& backup) {
    HRESULT policy = ApplyCompactWidgetPolicy();
    if (FAILED(policy)) {
        return policy;
    }
    return backup.ApplyAppearance(SettingsGroup::Taskbar, true);
}

/// Attempts both restorations so a failure in user preferences cannot prevent widget policy recovery.
HRESULT RestoreCompactTaskbarSettings(SettingsBackup& backup) {
    HRESULT settings = backup.Restore(SettingsGroup::Taskbar);
    HRESULT policy = RestoreCompactTaskbarPolicy();
    if (FAILED(settings)) {
        return settings;
    }
    return policy;
}
