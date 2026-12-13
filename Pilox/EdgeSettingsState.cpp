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

#include "EdgeSettingsState.h"
#include <cstring>

/// Recovery format identity and strict allocation limits for untrusted cached data.
static constexpr DWORD StateSignature = 0x584F4C50;
static constexpr DWORD StateVersion = 1;
static constexpr DWORD MaximumStateBytes = 32 * 1024 * 1024;
static constexpr DWORD MaximumStateEntries = 4096;

/// Appends one native DWORD to the versioned recovery record.
static void AppendNumber(std::vector<BYTE>& target, DWORD number) {
    const BYTE* bytes = reinterpret_cast<const BYTE*>(&number);
    target.insert(target.end(), bytes, bytes + sizeof(number));
}

/// Appends a length-prefixed byte sequence, including an empty value.
static void AppendData(std::vector<BYTE>& target, const void* data, size_t size) {
    AppendNumber(target, static_cast<DWORD>(size));
    if (size != 0) {
        const BYTE* bytes = static_cast<const BYTE*>(data);
        target.insert(target.end(), bytes, bytes + size);
    }
}

/// Stores a UTF-16 string without a terminating null character.
static void AppendText(std::vector<BYTE>& target, const std::wstring& text) {
    AppendData(target, text.data(), text.size() * sizeof(wchar_t));
}

/// Reads one DWORD only when the complete value remains inside the record.
static bool ReadNumber(const std::vector<BYTE>& source, size_t& offset, DWORD& number) {
    if (sizeof(number) > source.size() - offset) {
        return false;
    }
    memcpy(&number, source.data() + offset, sizeof(number));
    offset += sizeof(number);
    return true;
}

/// Reads a length-prefixed byte sequence after validating its bounds.
static bool ReadData(const std::vector<BYTE>& source, size_t& offset, std::vector<BYTE>& data) {
    DWORD size = 0;
    if (!ReadNumber(source, offset, size) || size > source.size() - offset) {
        return false;
    }
    data.assign(source.begin() + offset, source.begin() + offset + size);
    offset += size;
    return true;
}

/// Reads bounded UTF-16 text and rejects embedded null characters.
static bool ReadText(const std::vector<BYTE>& source, size_t& offset, std::wstring& text) {
    DWORD size = 0;
    if (!ReadNumber(source, offset, size)
            || size > source.size() - offset
            || size % sizeof(wchar_t) != 0) {
        return false;
    }
    text.resize(size / sizeof(wchar_t));
    if (size != 0) {
        memcpy(text.data(), source.data() + offset, size);
    }
    offset += size;
    return text.find(L'\0') == std::wstring::npos;
}

/// Loads a bounded recovery file and treats an absent record as an unused session.
static HRESULT LoadStateFile(const std::wstring& path, std::vector<BYTE>& data) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    LARGE_INTEGER size = {};
    HRESULT result = S_OK;
    if (!GetFileSizeEx(file, &size)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else if (size.QuadPart < 4 * sizeof(DWORD) || size.QuadPart > MaximumStateBytes) {
        result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    } else {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(file, data.data(), static_cast<DWORD>(data.size()), &read, nullptr)) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else if (read != data.size()) {
            result = HRESULT_FROM_WIN32(ERROR_READ_FAULT);
        }
    }
    CloseHandle(file);
    return result;
}

/// Validates and decodes the complete recovery record before exposing its entries.
HRESULT ReadEdgeSettingsState(const std::wstring& path, std::vector<EdgeRegistryValue>& values,
        std::vector<EdgeShortcutState>& shortcuts) {
    std::vector<BYTE> source;
    HRESULT result = LoadStateFile(path, source);
    if (result != S_OK) {
        return result;
    }
    size_t offset = 0;
    DWORD signature = 0;
    DWORD version = 0;
    DWORD valueCount = 0;
    DWORD shortcutCount = 0;
    if (!ReadNumber(source, offset, signature) || signature != StateSignature
            || !ReadNumber(source, offset, version) || version != StateVersion
            || !ReadNumber(source, offset, valueCount) || valueCount > MaximumStateEntries
            || !ReadNumber(source, offset, shortcutCount) || shortcutCount > MaximumStateEntries) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    std::vector<EdgeRegistryValue> loadedValues;
    std::vector<EdgeShortcutState> loadedShortcuts;
    for (DWORD index = 0; index < valueCount; ++index) {
        EdgeRegistryValue value;
        DWORD root = 0;
        DWORD present = 0;
        if (!ReadNumber(source, offset, root) || root < 1 || root > 2
                || !ReadNumber(source, offset, present) || present > 1
                || !ReadNumber(source, offset, value.type)
                || !ReadNumber(source, offset, value.appliedType)
                || !ReadText(source, offset, value.path)
                || !ReadText(source, offset, value.name)
                || !ReadData(source, offset, value.data)
                || !ReadData(source, offset, value.appliedData)) {
            return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
        }
        value.root = root == 1 ? HKEY_CURRENT_USER : HKEY_LOCAL_MACHINE;
        value.present = present != 0;
        loadedValues.push_back(value);
    }
    for (DWORD index = 0; index < shortcutCount; ++index) {
        EdgeShortcutState state;
        if (!ReadText(source, offset, state.path)
                || !ReadText(source, offset, state.arguments)
                || !ReadText(source, offset, state.appliedArguments)) {
            return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
        }
        loadedShortcuts.push_back(state);
    }
    if (offset != source.size()) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    values = loadedValues;
    shortcuts = loadedShortcuts;
    return S_OK;
}

/// Atomically publishes a flushed recovery record or removes it when no overrides remain.
HRESULT WriteEdgeSettingsState(const std::wstring& path, const std::vector<EdgeRegistryValue>& values,
        const std::vector<EdgeShortcutState>& shortcuts) {
    std::vector<BYTE> data;
    AppendNumber(data, StateSignature);
    AppendNumber(data, StateVersion);
    AppendNumber(data, static_cast<DWORD>(values.size()));
    AppendNumber(data, static_cast<DWORD>(shortcuts.size()));
    for (const EdgeRegistryValue& value : values) {
        AppendNumber(data, value.root == HKEY_CURRENT_USER ? 1 : 2);
        AppendNumber(data, value.present ? 1 : 0);
        AppendNumber(data, value.type);
        AppendNumber(data, value.appliedType);
        AppendText(data, value.path);
        AppendText(data, value.name);
        AppendData(data, value.data.data(), value.data.size());
        AppendData(data, value.appliedData.data(), value.appliedData.size());
    }
    for (const EdgeShortcutState& state : shortcuts) {
        AppendText(data, state.path);
        AppendText(data, state.arguments);
        AppendText(data, state.appliedArguments);
    }
    if (data.size() > MaximumStateBytes
            || values.size() > MaximumStateEntries
            || shortcuts.size() > MaximumStateEntries) {
        return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
    }
    std::wstring temporary = path + L".tmp";
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD written = 0;
    HRESULT result = S_OK;
    if (!WriteFile(file, data.data(), static_cast<DWORD>(data.size()), &written, nullptr)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else if (written != data.size()) {
        result = HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);
    } else if (!FlushFileBuffers(file)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(file);
    if (SUCCEEDED(result)) {
        BOOL moved = MoveFileExW(temporary.c_str(), path.c_str(),
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (!moved) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    return result;
}
