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
 * Last modified for version 1.2.2.0
 */

#include "SettingsStorage.h"
#include <shlobj.h>
#include <shlwapi.h>
#include <xmllite.h>
#include <cerrno>
#include <cwchar>
#include <string>
#include <vector>

#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "XmlLite.lib")

/// Serialized setting name, registry type and raw value.
struct StoredSetting {
    std::wstring name;
    DWORD type = REG_NONE;
    std::vector<BYTE> data;
};

/// Settings registry path, XML hexadecimal digits and file-size limit.
static constexpr wchar_t RegistryPath[] = L"Software\\FortSoft\\Pilox";
static constexpr wchar_t HexDigits[] = L"0123456789ABCDEF";
static constexpr DWORD MaximumSettingsBytes = 32 * 1024 * 1024;

/// Appearance and preference bits stored in the settings value.
constexpr DWORD StandardHeaderFlag = 0x80000;
constexpr DWORD ClassicHeaderFlag = 0x100000;
constexpr DWORD UnthemedHeaderFlag = 0x200000;
constexpr DWORD DisableUnsavedWarningFlag = 0x400000;
constexpr DWORD SharpCornersFlag = 0x01;
constexpr DWORD BasicFramesFlag = 0x02;
constexpr DWORD ClassicFlag = 0x04;
constexpr DWORD HideDotFilesFlag = 0x10;
constexpr DWORD Windows2000Flag = 0x40;
constexpr DWORD Windows2000ControlsFlag = 0x80;
constexpr DWORD CompactTaskbarFlag = 0x100;
constexpr DWORD CompactStartFlag = 0x200;
constexpr DWORD ClassicSwitcherFlag = 0x400;
constexpr DWORD ClassicExplorerFlag = 0x800;
constexpr DWORD ModernVolumeFlag = 0x1000;
constexpr DWORD HideExplorerTitleIconFlag = 0x4000;

/// Selected application language.
AppLanguage appLanguage = LANG_EN_US;

/// Selects a supported language from the Windows UI language, defaulting to US English.
static void SelectSystemLanguage() {
    LANGID systemLanguage = GetUserDefaultUILanguage();
    switch (PRIMARYLANGID(systemLanguage)) {
        case LANG_CZECH:
            appLanguage = LANG_CS;
            break;
        case LANG_ENGLISH:
            if (SUBLANGID(systemLanguage) == SUBLANG_ENGLISH_UK) {
                appLanguage = LANG_EN_GB;
            } else if (SUBLANGID(systemLanguage) == SUBLANG_ENGLISH_AUS) {
                appLanguage = LANG_EN_AU;
            } else {
                appLanguage = LANG_EN_US;
            }
            break;
        case LANG_GERMAN:
            appLanguage = LANG_DE;
            break;
        case LANG_FRENCH:
            appLanguage = LANG_FR;
            break;
        case LANG_SPANISH:
            appLanguage = LANG_ES;
            break;
        case LANG_ITALIAN:
            appLanguage = LANG_IT;
            break;
        case LANG_POLISH:
            appLanguage = LANG_PL;
            break;
        case LANG_SLOVAK:
            appLanguage = LANG_SK;
            break;
        case LANG_PORTUGUESE:
            appLanguage = LANG_PT;
            break;
        case LANG_NORWEGIAN:
            appLanguage = LANG_NB;
            break;
        case LANG_SWEDISH:
            appLanguage = LANG_SV;
            break;
        case LANG_FINNISH:
            appLanguage = LANG_FI;
            break;
        case LANG_DANISH:
            appLanguage = LANG_DA;
            break;
        case LANG_ICELANDIC:
            appLanguage = LANG_IS;
            break;
        case LANG_TURKISH:
            appLanguage = LANG_TR;
            break;
        case LANG_CROATIAN:
            switch (SUBLANGID(systemLanguage)) {
                case SUBLANG_BOSNIAN_BOSNIA_HERZEGOVINA_LATIN:
                case SUBLANG_BOSNIAN_BOSNIA_HERZEGOVINA_CYRILLIC:
                    appLanguage = LANG_BS;
                    break;
                case SUBLANG_SERBIAN_MONTENEGRO_LATIN:
                case SUBLANG_SERBIAN_MONTENEGRO_CYRILLIC:
                    appLanguage = LANG_CNR;
                    break;
                case SUBLANG_SERBIAN_LATIN:
                case SUBLANG_SERBIAN_CYRILLIC:
                case SUBLANG_SERBIAN_BOSNIA_HERZEGOVINA_LATIN:
                case SUBLANG_SERBIAN_BOSNIA_HERZEGOVINA_CYRILLIC:
                case SUBLANG_SERBIAN_SERBIA_LATIN:
                case SUBLANG_SERBIAN_SERBIA_CYRILLIC:
                    appLanguage = LANG_SR;
                    break;
                default:
                    appLanguage = LANG_HR;
                    break;
            }
            break;
        case LANG_ESTONIAN:
            appLanguage = LANG_ET;
            break;
        case LANG_IRISH:
            appLanguage = LANG_GA;
            break;
        case LANG_LITHUANIAN:
            appLanguage = LANG_LT;
            break;
        case LANG_LATVIAN:
            appLanguage = LANG_LV;
            break;
        case LANG_HUNGARIAN:
            appLanguage = LANG_HU;
            break;
        case LANG_MALTESE:
            appLanguage = LANG_MT;
            break;
        case LANG_DUTCH:
            appLanguage = LANG_NL;
            break;
        case LANG_ROMANIAN:
            appLanguage = LANG_RO;
            break;
        case LANG_GREEK:
            appLanguage = LANG_EL;
            break;
        case LANG_SLOVENIAN:
            appLanguage = LANG_SL;
            break;
        case LANG_BELARUSIAN:
            appLanguage = LANG_BE;
            break;
        case LANG_BULGARIAN:
            appLanguage = LANG_BG;
            break;
        case LANG_MACEDONIAN:
            appLanguage = LANG_MK;
            break;
        case LANG_UKRAINIAN:
            appLanguage = LANG_UK;
            break;
        case LANG_RUSSIAN:
            appLanguage = LANG_RU;
            break;
        default:
            appLanguage = LANG_EN_US;
            break;
    }
}

/// Maps supported registry paths to the corresponding settings-storage names.
static bool SettingsPath(const wchar_t* path, std::wstring& relative) {
    if (!path) {
        return false;
    }
    if (_wcsicmp(path, RegistryPath) == 0) {
        relative.clear();
        return true;
    }
    const wchar_t* child = L"Software\\FortSoft\\Pilox\\WindowSwitcher";
    size_t length = wcslen(child);
    if (_wcsnicmp(path, child, length) == 0 && (!path[length] || path[length] == L'\\')) {
        relative = path + wcslen(RegistryPath) + 1;
        relative += L'\\';
        return true;
    }
    return false;
}

/// Returns the automatic XML path, creating its application directory when requested.
static std::wstring AutomaticXmlSettingsPath(bool createDirectory) {
    wchar_t appData[MAX_PATH] = {};
    int folderId = CSIDL_APPDATA | (createDirectory ? CSIDL_FLAG_CREATE : 0);
    if (SHGetFolderPathW(nullptr, folderId, nullptr, SHGFP_TYPE_CURRENT, appData) != S_OK) {
        return L"";
    }
    std::wstring vendorDirectory = std::wstring(appData) + L"\\FortSoft";
    if (createDirectory
            && !CreateDirectoryW(vendorDirectory.c_str(), nullptr)
            && GetLastError() != ERROR_ALREADY_EXISTS) {
        return L"";
    }
    std::wstring directory = vendorDirectory + L"\\Pilox";
    if (createDirectory
            && !CreateDirectoryW(directory.c_str(), nullptr)
            && GetLastError() != ERROR_ALREADY_EXISTS) {
        return L"";
    }
    return directory + L"\\settings.xml";
}

/// Checks whether the supported settings path currently uses the automatic XML file.
BOOL SettingsUseXml(const wchar_t* path) {
    std::wstring relative;
    if (!SettingsPath(path, relative)) {
        return FALSE;
    }
    std::wstring xml = AutomaticXmlSettingsPath(false);
    return !xml.empty() && GetFileAttributesW(xml.c_str()) != INVALID_FILE_ATTRIBUTES;
}

/// Acquires the file lock that serializes settings-file access between processes.
static LSTATUS LockSettings(HANDLE& file) {
    wchar_t temporary[MAX_PATH] = {};
    DWORD length = GetTempPathW(ARRAYSIZE(temporary), temporary);
    if (!length || length >= ARRAYSIZE(temporary)) {
        return ERROR_PATH_NOT_FOUND;
    }
    std::wstring path = std::wstring(temporary) + L"FortSoft.Pilox.Settings.lock";
    file = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_TEMPORARY, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return GetLastError();
    }
    OVERLAPPED position = {};
    if (!LockFileEx(file, LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &position)) {
        DWORD error = GetLastError();
        CloseHandle(file);
        file = INVALID_HANDLE_VALUE;
        return error;
    }
    return ERROR_SUCCESS;
}

/// Releases the settings-file lock, reports failures and closes its handle.
static void UnlockSettings(HANDLE file) {
    OVERLAPPED position = {};
    if (!UnlockFileEx(file, 0, 1, 0, &position)) {
        wchar_t diagnostic[112] = {};
        swprintf_s(diagnostic, L"Pilox: Releasing the settings file lock failed: %lu.\r\n", GetLastError());
        OutputDebugStringW(diagnostic);
    }
    CloseHandle(file);
}

/// Reads a named XML attribute and restores the reader to the containing element.
static bool XmlAttribute(IXmlReader* reader, const wchar_t* name, std::wstring& text) {
    if (reader->MoveToAttributeByName(name, nullptr) != S_OK) {
        return false;
    }
    const wchar_t* value = nullptr;
    UINT length = 0;
    HRESULT result = reader->GetValue(&value, &length);
    bool valid = SUCCEEDED(result) && value != nullptr;
    if (valid) {
        text.assign(value, length);
    }
    reader->MoveToElement();
    return valid;
}

/// Parses a nonnegative DWORD value and rejects malformed or overflowing text.
static bool ParseNumber(const std::wstring& text, DWORD& value) {
    if (text.empty() || text[0] < L'0' || text[0] > L'9') {
        return false;
    }
    wchar_t* end = nullptr;
    errno = 0;
    unsigned long parsed = wcstoul(text.c_str(), &end, 10);
    if (errno == ERANGE || !end || *end) {
        return false;
    }
    value = parsed;
    return true;
}

/// Decodes an XML setting into its validated registry-type representation.
static bool DecodeSetting(StoredSetting& entry, const std::wstring& value) {
    if (entry.type == REG_DWORD) {
        DWORD number = 0;
        if (!ParseNumber(value, number)) {
            return false;
        }
        entry.data.resize(sizeof(number));
        CopyMemory(entry.data.data(), &number, sizeof(number));
    } else if (entry.type == REG_SZ || entry.type == REG_EXPAND_SZ) {
        entry.data.resize((value.size() + 1) * sizeof(wchar_t));
        CopyMemory(entry.data.data(), value.c_str(), entry.data.size());
    } else {
        if (value.size() % 2 != 0) {
            return false;
        }
        for (size_t index = 0; index < value.size(); index += 2) {
            const wchar_t* high = wcschr(HexDigits, value[index]);
            const wchar_t* low = wcschr(HexDigits, value[index + 1]);
            if (!high || !low) {
                return false;
            }
            entry.data.push_back(static_cast<BYTE>((high - HexDigits) * 16 + low - HexDigits));
        }
    }
    return true;
}

/// Loads the serialized settings tree from XML and validates its entries.
static LSTATUS ReadXmlSettings(const std::wstring& path, std::vector<StoredSetting>& values) {
    WIN32_FILE_ATTRIBUTE_DATA attributes = {};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attributes)) {
        return GetLastError();
    }
    if (attributes.nFileSizeHigh || attributes.nFileSizeLow > MaximumSettingsBytes) {
        return ERROR_INVALID_DATA;
    }
    IStream* stream = nullptr;
    HRESULT result = SHCreateStreamOnFileEx(path.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE,
        FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, &stream);
    IXmlReader* reader = nullptr;
    if (SUCCEEDED(result)) {
        result = CreateXmlReader(__uuidof(IXmlReader), reinterpret_cast<void**>(&reader), nullptr);
    }
    if (SUCCEEDED(result)) {
        result = reader->SetProperty(XmlReaderProperty_DtdProcessing, DtdProcessing_Prohibit);
    }
    if (SUCCEEDED(result)) {
        result = reader->SetInput(stream);
    }
    bool root = false;
    bool complete = false;
    XmlNodeType node = XmlNodeType_None;
    while (SUCCEEDED(result) && (result = reader->Read(&node)) == S_OK) {
        if (node == XmlNodeType_Element) {
            const wchar_t* name = nullptr;
            UINT length = 0;
            result = reader->GetLocalName(&name, &length);
            if (FAILED(result)) {
                break;
            }
            if (!name) {
                result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
                break;
            }
            std::wstring element(name, length);
            if (!root) {
                std::wstring version;
                root = element == L"PiloxSettings"
                    && XmlAttribute(reader, L"version", version)
                    && version == L"1";
                if (!root) {
                    result = E_INVALIDARG;
                } else if (reader->IsEmptyElement()) {
                    complete = true;
                }
            } else if (element == L"Setting" && !complete) {
                StoredSetting entry;
                std::wstring type;
                std::wstring value;
                if (!XmlAttribute(reader, L"name", entry.name)
                        || !XmlAttribute(reader, L"type", type)
                        || !ParseNumber(type, entry.type)
                        || !XmlAttribute(reader, L"value", value)
                        || !DecodeSetting(entry, value)) {
                    result = E_INVALIDARG;
                    break;
                }
                for (const StoredSetting& previous : values) {
                    if (_wcsicmp(previous.name.c_str(), entry.name.c_str()) == 0) {
                        result = E_INVALIDARG;
                        break;
                    }
                }
                if (SUCCEEDED(result)) {
                    values.push_back(entry);
                }
            } else {
                result = E_INVALIDARG;
            }
        } else if (node == XmlNodeType_EndElement) {
            const wchar_t* name = nullptr;
            result = reader->GetLocalName(&name, nullptr);
            if (SUCCEEDED(result) && !name) {
                result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
            }
            if (SUCCEEDED(result) && wcscmp(name, L"PiloxSettings") == 0) {
                complete = true;
            }
        }
    }
    if (reader) {
        reader->Release();
    }
    if (stream) {
        stream->Release();
    }
    if (SUCCEEDED(result) && root && complete) {
        return ERROR_SUCCESS;
    }
    if (FAILED(result)
            && (HRESULT_FACILITY(result) == FACILITY_WIN32 || HRESULT_FACILITY(result) == FACILITY_STORAGE)) {
        return HRESULT_CODE(result);
    }
    return ERROR_INVALID_DATA;
}

/// Starts a UTF-8 XML stream with its BOM and configures the native writer without emitting another mark.
static HRESULT CreateUtf8XmlWriter(IStream* stream, IXmlWriter** writer) {
    const BYTE bom[] = { 0xEF, 0xBB, 0xBF };
    ULONG written = 0;
    HRESULT result = stream->Write(bom, sizeof(bom), &written);
    if (FAILED(result)) {
        return result;
    }
    if (written != sizeof(bom)) {
        return STG_E_WRITEFAULT;
    }
    result = CreateXmlWriter(__uuidof(IXmlWriter), reinterpret_cast<void**>(writer), nullptr);
    if (SUCCEEDED(result)) {
        result = (*writer)->SetOutput(stream);
    }
    if (SUCCEEDED(result)) {
        result = (*writer)->SetProperty(XmlWriterProperty_ByteOrderMark, FALSE);
    }
    if (SUCCEEDED(result)) {
        result = (*writer)->SetProperty(XmlWriterProperty_Indent, TRUE);
    }
    return result;
}

/// Converts a typed setting into the text used by XML storage.
static std::wstring EncodeSetting(const StoredSetting& entry) {
    if (entry.type == REG_DWORD && entry.data.size() == sizeof(DWORD)) {
        DWORD number = 0;
        CopyMemory(&number, entry.data.data(), sizeof(number));
        return std::to_wstring(number);
    }
    if ((entry.type == REG_SZ || entry.type == REG_EXPAND_SZ)
            && entry.data.size() >= sizeof(wchar_t)
            && entry.data.size() % sizeof(wchar_t) == 0) {
        const wchar_t* text = reinterpret_cast<const wchar_t*>(entry.data.data());
        size_t length = entry.data.size() / sizeof(wchar_t);
        if (text[length - 1] == L'\0') {
            return std::wstring(text, length - 1);
        }
    }
    std::wstring result;
    for (BYTE value : entry.data) {
        result += HexDigits[value >> 4];
        result += HexDigits[value & 0x0F];
    }
    return result;
}

/// Writes the typed settings tree to the selected XML file.
static HRESULT WriteXmlSettings(const std::wstring& path, const std::vector<StoredSetting>& values) {
    std::wstring temporary = path + L".tmp";
    IStream* stream = nullptr;
    HRESULT result = SHCreateStreamOnFileEx(temporary.c_str(),
        STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, FILE_ATTRIBUTE_NORMAL, TRUE, nullptr, &stream);
    IXmlWriter* writer = nullptr;
    if (SUCCEEDED(result)) {
        result = CreateUtf8XmlWriter(stream, &writer);
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteStartDocument(XmlStandalone_Omit);
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteStartElement(nullptr, L"PiloxSettings", nullptr);
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteAttributeString(nullptr, L"version", nullptr, L"1");
    }
    for (const StoredSetting& entry : values) {
        if (FAILED(result)) {
            break;
        }
        result = writer->WriteStartElement(nullptr, L"Setting", nullptr);
        if (SUCCEEDED(result)) {
            result = writer->WriteAttributeString(nullptr, L"name", nullptr, entry.name.c_str());
        }
        std::wstring type = std::to_wstring(entry.type);
        if (SUCCEEDED(result)) {
            result = writer->WriteAttributeString(nullptr, L"type", nullptr, type.c_str());
        }
        std::wstring value = EncodeSetting(entry);
        if (SUCCEEDED(result)) {
            result = writer->WriteAttributeString(nullptr, L"value", nullptr, value.c_str());
        }
        if (SUCCEEDED(result)) {
            result = writer->WriteEndElement();
        }
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteEndElement();
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteEndDocument();
    }
    if (SUCCEEDED(result)) {
        result = writer->Flush();
    }
    if (writer) {
        writer->Release();
    }
    if (SUCCEEDED(result)) {
        result = stream->Commit(STGC_DEFAULT);
    }
    if (SUCCEEDED(result)) {
        STATSTG information = {};
        result = stream->Stat(&information, STATFLAG_NONAME);
        if (SUCCEEDED(result) && information.cbSize.QuadPart > MaximumSettingsBytes) {
            result = HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
        }
    }
    if (stream) {
        stream->Release();
    }
    if (SUCCEEDED(result)) {
        BOOL moved = MoveFileExW(temporary.c_str(), path.c_str(),
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (!moved) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    if (FAILED(result) && !DeleteFileW(temporary.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) {
        OutputDebugStringW(L"Pilox: Could not remove the incomplete XML settings file.\r\n");
    }
    return result;
}

/// Collects the supported settings values from the application's registry tree.
static LSTATUS ReadRegistryTree(const std::wstring& path, const std::wstring& prefix,
        std::vector<StoredSetting>& values) {
    HKEY key = nullptr;
    LSTATUS result = RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_READ, &key);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return ERROR_SUCCESS;
    }
    if (result != ERROR_SUCCESS) {
        return result;
    }
    DWORD valueCount = 0;
    DWORD keyCount = 0;
    DWORD maximumName = 0;
    DWORD maximumData = 0;
    result = RegQueryInfoKeyW(key, nullptr, nullptr, nullptr, &keyCount, nullptr, nullptr, &valueCount,
        &maximumName, &maximumData, nullptr, nullptr);
    if (maximumData > MaximumSettingsBytes || valueCount > 65536 || keyCount > 1024) {
        result = ERROR_INVALID_DATA;
    }
    size_t totalSize = 0;
    for (const StoredSetting& entry : values) {
        totalSize += entry.data.size();
    }
    if (prefix.size() > 8192 || values.size() > 4096) {
        result = ERROR_INVALID_DATA;
    }
    std::vector<wchar_t> name(static_cast<size_t>(maximumName) + 1);
    for (DWORD index = 0; result == ERROR_SUCCESS && index < valueCount; ++index) {
        StoredSetting entry;
        DWORD length = static_cast<DWORD>(name.size());
        DWORD size = maximumData;
        entry.data.resize(size);
        result = RegEnumValueW(key, index, name.data(), &length, nullptr, &entry.type,
            entry.data.data(), &size);
        if (result == ERROR_SUCCESS && totalSize + size > MaximumSettingsBytes) {
            result = ERROR_INVALID_DATA;
        }
        if (result == ERROR_SUCCESS) {
            totalSize += size;
            entry.name = prefix + std::wstring(name.data(), length);
            entry.data.resize(size);
            values.push_back(entry);
        }
    }
    for (DWORD index = 0; result == ERROR_SUCCESS && index < keyCount; ++index) {
        wchar_t child[256] = {};
        DWORD length = ARRAYSIZE(child);
        result = RegEnumKeyExW(key, index, child, &length, nullptr, nullptr, nullptr, nullptr);
        if (result == ERROR_SUCCESS) {
            std::wstring childPath = path + L"\\" + child;
            std::wstring childPrefix = prefix + child + L"\\";
            result = ReadRegistryTree(childPath, childPrefix, values);
        }
    }
    RegCloseKey(key);
    return result;
}

/// Writes one typed setting to its registry destination.
static LSTATUS WriteRegistryValue(const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size) {
    HKEY key = nullptr;
    LSTATUS result = RegCreateKeyExW(HKEY_CURRENT_USER, path, 0, nullptr, 0, KEY_SET_VALUE, nullptr,
        &key, nullptr);
    if (result == ERROR_SUCCESS) {
        result = RegSetValueExW(key, name, 0, type, static_cast<const BYTE*>(data), size);
        RegCloseKey(key);
    }
    return result;
}

/// Writes a collection of typed settings into the application's registry tree.
static LSTATUS WriteRegistryTree(const std::vector<StoredSetting>& values) {
    for (const StoredSetting& entry : values) {
        size_t separator = entry.name.find_last_of(L'\\');
        std::wstring path = RegistryPath;
        std::wstring name = entry.name;
        if (separator != std::wstring::npos) {
            path += L"\\" + entry.name.substr(0, separator);
            name = entry.name.substr(separator + 1);
        }
        LSTATUS result = WriteRegistryValue(path.c_str(), name.c_str(), entry.type, entry.data.data(),
            static_cast<DWORD>(entry.data.size()));
        if (result != ERROR_SUCCESS) {
            return result;
        }
    }
    return ERROR_SUCCESS;
}

/// Reads a setting from the selected registry or XML storage backend.
LSTATUS ReadSettingsValue(HKEY root, const wchar_t* path, const wchar_t* name, DWORD flags, DWORD* type,
        void* data, DWORD* size) {
    if (!root) {
        return ERROR_INVALID_HANDLE;
    }
    std::wstring relative;
    if (root != HKEY_CURRENT_USER || !SettingsPath(path, relative)) {
        return RegGetValueW(root, path, name, flags, type, data, size);
    }
    if (!name || !size) {
        return ERROR_INVALID_PARAMETER;
    }
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS result = LockSettings(lock);
    if (result != ERROR_SUCCESS) {
        return result;
    }
    if (!SettingsUseXml(path)) {
        result = RegGetValueW(root, path, name, flags, type, data, size);
        UnlockSettings(lock);
        return result;
    }
    std::vector<StoredSetting> values;
    result = ReadXmlSettings(AutomaticXmlSettingsPath(false), values);
    std::wstring wanted = relative + name;
    if (result == ERROR_SUCCESS) {
        result = ERROR_FILE_NOT_FOUND;
        for (const StoredSetting& entry : values) {
            if (_wcsicmp(entry.name.c_str(), wanted.c_str()) != 0) {
                continue;
            }
            DWORD allowed = flags & RRF_RT_ANY;
            if (allowed && (entry.type >= 16 || !(allowed & 1UL << entry.type))) {
                result = ERROR_UNSUPPORTED_TYPE;
            } else {
                DWORD needed = static_cast<DWORD>(entry.data.size());
                if (type) {
                    *type = entry.type;
                }
                result = data && *size < needed ? ERROR_MORE_DATA : ERROR_SUCCESS;
                if (data && result == ERROR_SUCCESS) {
                    CopyMemory(data, entry.data.data(), needed);
                }
                *size = needed;
            }
            break;
        }
    }
    UnlockSettings(lock);
    return result;
}

/// Updates one typed value in the automatic XML settings tree.
static LSTATUS UpdateXmlSetting(const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size) {
    std::vector<StoredSetting> values;
    LSTATUS result = ReadXmlSettings(AutomaticXmlSettingsPath(false), values);
    if (result != ERROR_SUCCESS) {
        return result;
    }
    std::wstring relative;
    SettingsPath(path, relative);
    std::wstring wanted = relative + name;
    StoredSetting* target = nullptr;
    for (StoredSetting& entry : values) {
        if (_wcsicmp(entry.name.c_str(), wanted.c_str()) == 0) {
            target = &entry;
            break;
        }
    }
    if (!target) {
        StoredSetting entry;
        entry.name = wanted;
        values.push_back(entry);
        target = &values.back();
    }
    target->type = type;
    const BYTE* bytes = static_cast<const BYTE*>(data);
    if (size) {
        target->data.assign(bytes, bytes + size);
    } else {
        target->data.clear();
    }
    HRESULT written = WriteXmlSettings(AutomaticXmlSettingsPath(false), values);
    return SUCCEEDED(written) ? ERROR_SUCCESS : HRESULT_CODE(written);
}

/// Writes a setting through the selected registry or XML storage backend.
LSTATUS WriteSettingsValue(const wchar_t* path, const wchar_t* name, DWORD type, const void* data,
        DWORD size) {
    if (!path || !*path || !name || !data && size != 0 || size > MaximumSettingsBytes) {
        return ERROR_INVALID_PARAMETER;
    }
    std::wstring relative;
    if (!SettingsPath(path, relative)) {
        return WriteRegistryValue(path, name, type, data, size);
    }
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS result = LockSettings(lock);
    if (result != ERROR_SUCCESS) {
        return result;
    }
    if (SettingsUseXml(path)) {
        result = UpdateXmlSetting(path, name, type, data, size);
    } else {
        result = WriteRegistryValue(path, name, type, data, size);
    }
    UnlockSettings(lock);
    return result;
}

/// Loads the selected application language or uses the Windows UI language.
void LoadApplicationLanguage() {
    SelectSystemLanguage();
    DWORD value = 0;
    DWORD size = sizeof(value);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, RegistryPath, L"Language", RRF_RT_REG_DWORD,
        nullptr, &value, &size);
    if (result == ERROR_SUCCESS && size == sizeof(value) && value < LANG_COUNT) {
        appLanguage = static_cast<AppLanguage>(value);
    }
}

/// Stores a valid language selection and updates the active application language.
HRESULT SetApplicationLanguage(AppLanguage language) {
    if (language < 0 || language >= LANG_COUNT) {
        return E_INVALIDARG;
    }
    appLanguage = language;
    DWORD value = static_cast<DWORD>(language);
    LSTATUS result = WriteSettingsValue(RegistryPath, L"Language", REG_DWORD, &value, sizeof(value));
    return HRESULT_FROM_WIN32(result);
}

/// Switches the settings backend and removes the previous backend after successful storage.
HRESULT SetSettingsXml(BOOL enabled) {
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS result = LockSettings(lock);
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    HRESULT saved = S_OK;
    bool currentXml = SettingsUseXml(RegistryPath) != FALSE;
    bool requestedXml = enabled != FALSE;
    if (currentXml != requestedXml) {
        std::vector<StoredSetting> values;
        if (enabled) {
            result = ReadRegistryTree(RegistryPath, L"", values);
            std::wstring path = AutomaticXmlSettingsPath(true);
            if (result != ERROR_SUCCESS) {
                saved = HRESULT_FROM_WIN32(result);
            } else if (path.empty()) {
                saved = HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND);
            } else {
                saved = WriteXmlSettings(path, values);
            }
        } else {
            std::wstring path = AutomaticXmlSettingsPath(false);
            result = ReadXmlSettings(path, values);
            if (result == ERROR_SUCCESS) {
                result = WriteRegistryTree(values);
            }
            if (result == ERROR_SUCCESS && !DeleteFileW(path.c_str())) {
                result = GetLastError();
            }
            saved = HRESULT_FROM_WIN32(result);
        }
    }
    if (enabled && SUCCEEDED(saved)) {
        result = RegDeleteTreeW(HKEY_CURRENT_USER, RegistryPath);
        if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
            saved = HRESULT_FROM_WIN32(result);
        }
    }
    UnlockSettings(lock);
    return saved;
}

/// Loads and validates the settings tree selected for import.
LSTATUS ImportSettingsTree(const wchar_t* source, const wchar_t* destination) {
    std::wstring relative;
    if (!SettingsPath(destination, relative) || relative.empty()) {
        return ERROR_INVALID_PARAMETER;
    }
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS result = LockSettings(lock);
    if (result != ERROR_SUCCESS) {
        return result;
    }
    std::vector<StoredSetting> values;
    result = ReadXmlSettings(AutomaticXmlSettingsPath(false), values);
    bool present = false;
    for (const StoredSetting& value : values) {
        present = present || value.name.compare(0, relative.size(), relative) == 0;
    }
    if (result == ERROR_SUCCESS && !present) {
        result = ReadRegistryTree(source, relative, values);
        if (result == ERROR_SUCCESS) {
            StoredSetting marker;
            marker.name = relative;
            values.push_back(marker);
        }
        if (result == ERROR_SUCCESS) {
            HRESULT saved = WriteXmlSettings(AutomaticXmlSettingsPath(false), values);
            result = SUCCEEDED(saved) ? ERROR_SUCCESS : HRESULT_CODE(saved);
        }
    }
    UnlockSettings(lock);
    return result;
}

/// Checks whether a setting name belongs to the supported application preferences.
static bool IsPreference(const std::wstring& name) {
    const wchar_t* names[] = {
        L"Options",
        L"Language",
        L"StartWithWindows",
        L"SettingsTab",
        L"SettingsX",
        L"SettingsY",
        L"HelpX",
        L"HelpY",
        L"Help.Size",
        L"Help.State",
        L"AboutX",
        L"AboutY",
        L"FindWindowX",
        L"FindWindowY",
        L"FindWindow.Size"
    };
    for (const wchar_t* candidate : names) {
        if (_wcsicmp(name.c_str(), candidate) == 0) {
            return true;
        }
    }
    return _wcsnicmp(name.c_str(), L"WindowSwitcher\\", 15) == 0;
}

/// Validates the data type and value of a supported preference before import.
static bool ValidPreference(const StoredSetting& value) {
    const wchar_t* property = wcsrchr(value.name.c_str(), L'.');
    bool size = property && _wcsicmp(property, L".Size") == 0;
    if (size) {
        if (value.type != REG_BINARY || value.data.size() != sizeof(POINT)) {
            return false;
        }
        POINT point = {};
        CopyMemory(&point, value.data.data(), sizeof(point));
        return point.x >= 0 && point.x <= 100000 && point.y >= 0 && point.y <= 100000;
    }
    if (_wcsnicmp(value.name.c_str(), L"WindowSwitcher\\", 15) == 0) {
        if (value.type == REG_DWORD) {
            return value.data.size() == sizeof(DWORD);
        }
        if (value.type != REG_NONE || !value.data.empty()) {
            return false;
        }
        return _wcsicmp(value.name.c_str(), L"WindowSwitcher\\") == 0;
    }
    if (value.type != REG_DWORD || value.data.size() != sizeof(DWORD)) {
        return false;
    }
    DWORD number = 0;
    CopyMemory(&number, value.data.data(), sizeof(number));
    if (_wcsicmp(value.name.c_str(), L"Language") == 0) {
        return number < LANG_COUNT;
    }
    if (_wcsicmp(value.name.c_str(), L"StartWithWindows") == 0) {
        return number <= 1;
    }
    if (_wcsicmp(value.name.c_str(), L"SettingsTab") == 0) {
        return number < 5;
    }
    if (property && _wcsicmp(property, L".State") == 0) {
        return LOWORD(number) <= 2 && HIWORD(number) <= 3;
    }
    if (!value.name.empty()
        && (value.name.back() == L'X'
            || value.name.back() == L'x'
            || value.name.back() == L'Y'
            || value.name.back() == L'y')) {
        int coordinate = static_cast<int>(number);
        return coordinate == CW_USEDEFAULT || coordinate >= -100000 && coordinate <= 100000;
    }
    return true;
}

/// Collects the settings currently held by the selected storage backend.
static LSTATUS ReadCurrentSettings(std::vector<StoredSetting>& values) {
    if (SettingsUseXml(RegistryPath)) {
        return ReadXmlSettings(AutomaticXmlSettingsPath(false), values);
    }
    return ReadRegistryTree(RegistryPath, L"", values);
}

/// Exports the current supported settings to a UTF-8 XML file with a byte-order mark.
HRESULT ExportSettingsXml(const wchar_t* path) {
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS status = LockSettings(lock);
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    std::vector<StoredSetting> current;
    status = ReadCurrentSettings(current);
    std::vector<StoredSetting> exported;
    bool automatic = _wcsicmp(path, AutomaticXmlSettingsPath(false).c_str()) == 0;
    for (const StoredSetting& entry : current) {
        if (automatic || IsPreference(entry.name)) {
            exported.push_back(entry);
        }
    }
    HRESULT result;
    if (status == ERROR_SUCCESS) {
        result = WriteXmlSettings(path, exported);
    } else {
        result = HRESULT_FROM_WIN32(status);
    }
    UnlockSettings(lock);
    return result;
}

/// Imports validated settings into the chosen backend and removes the other stored copy.
HRESULT ImportSettingsXml(const wchar_t* path, BOOL useXml, void (*beforeApply)(void)) {
    HANDLE lock = INVALID_HANDLE_VALUE;
    LSTATUS status = LockSettings(lock);
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    std::vector<StoredSetting> imported;
    status = ReadXmlSettings(path, imported);
    bool options = false;
    for (const StoredSetting& entry : imported) {
        if (IsPreference(entry.name) && !ValidPreference(entry)) {
            status = ERROR_INVALID_DATA;
        }
        options = options || _wcsicmp(entry.name.c_str(), L"Options") == 0;
    }
    UnlockSettings(lock);
    if (status != ERROR_SUCCESS || !options) {
        return HRESULT_FROM_WIN32(status == ERROR_SUCCESS ? ERROR_INVALID_DATA : status);
    }
    if (beforeApply) {
        beforeApply();
    }
    status = LockSettings(lock);
    if (status != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(status);
    }
    std::vector<StoredSetting> current;
    status = ReadCurrentSettings(current);
    if (status == ERROR_SUCCESS) {
        for (const StoredSetting& entry : imported) {
            if (!IsPreference(entry.name)) {
                continue;
            }
            bool replaced = false;
            for (StoredSetting& destination : current) {
                if (_wcsicmp(destination.name.c_str(), entry.name.c_str()) == 0) {
                    destination = entry;
                    replaced = true;
                    break;
                }
            }
            if (!replaced) {
                current.push_back(entry);
            }
        }
    }
    HRESULT result = HRESULT_FROM_WIN32(status);
    if (SUCCEEDED(result) && useXml) {
        std::wstring destination = AutomaticXmlSettingsPath(true);
        if (destination.empty()) {
            result = HRESULT_FROM_WIN32(ERROR_PATH_NOT_FOUND);
        } else {
            result = WriteXmlSettings(destination, current);
        }
        if (SUCCEEDED(result)) {
            status = RegDeleteTreeW(HKEY_CURRENT_USER, RegistryPath);
            if (status != ERROR_SUCCESS && status != ERROR_FILE_NOT_FOUND && status != ERROR_PATH_NOT_FOUND) {
                result = HRESULT_FROM_WIN32(status);
            }
        }
    } else if (SUCCEEDED(result)) {
        status = WriteRegistryTree(current);
        result = HRESULT_FROM_WIN32(status);
        if (SUCCEEDED(result)
                && SettingsUseXml(RegistryPath)
                && !DeleteFileW(AutomaticXmlSettingsPath(false).c_str())) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    UnlockSettings(lock);
    return result;
}

/// Filters saved appearance options against the current OS and the approved all-options mode.
AppearanceSettings AvailableAppearanceSettings(const AppearanceSettings& requested, bool windows11,
        bool allowAllStyles, bool windows8) {
    AppearanceSettings settings = requested;
    settings.windows2000Controls = settings.windows2000 && settings.windows2000Controls;
    if (settings.headerStyle != WindowHeaderStyle::System) {
        settings.basicFrames = false;
        settings.classic = false;
        settings.windows2000 = false;
        settings.windows2000Controls = false;
    }
    if (!windows11 || !windows8) {
        settings.sharpCorners = false;
        settings.compactTaskbar = false;
        settings.compactStart = false;
        settings.classicSwitcher = false;
        settings.classicExplorer = false;
        settings.classicVolume = false;
        settings.animateTrayChevron = false;
        settings.classicMicrophone = false;
        settings.disableSmoothScroll = false;
        settings.alwaysShowScrollBars = false;
        settings.showStartSettingsIcon = false;
        settings.alwaysShowStartFileLocation = false;
    }
    if (!windows8) {
        settings.hideDotFiles = false;
        settings.basicFrames = false;
        settings.classic = false;
        settings.windows2000 = false;
        settings.windows2000Controls = false;
        settings.headerStyle = WindowHeaderStyle::System;
        settings.hideExplorerTitleIcon = false;
    }
    if (settings.classic && !settings.windows2000 && !settings.windows2000Controls) {
        if (!settings.basicFrames) {
            settings.headerStyle = WindowHeaderStyle::Unthemed;
        }
        settings.classic = false;
    }
    if (!allowAllStyles || !settings.classic) {
        settings.classic = false;
        settings.windows2000 = false;
        settings.windows2000Controls = false;
    }
    return settings;
}

/// Reads and validates the stored appearance flags without applying them to windows.
HRESULT LoadAppearanceSettings(const wchar_t* path, AppearanceSettings& settings) {
    settings = AppearanceSettings{};
    DWORD flags = 0;
    DWORD size = sizeof(flags);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, path, L"Options",
        RRF_RT_REG_DWORD, nullptr, &flags, &size);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_FALSE;
    }
    if (result != ERROR_SUCCESS) {
        return HRESULT_FROM_WIN32(result);
    }
    if (size != sizeof(flags)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    if (flags & ClassicHeaderFlag) {
        settings.headerStyle = WindowHeaderStyle::WindowsClassic;
    } else if (flags & StandardHeaderFlag) {
        settings.headerStyle = WindowHeaderStyle::WindowsStandard;
    } else if (flags & UnthemedHeaderFlag) {
        settings.headerStyle = WindowHeaderStyle::Unthemed;
    }
    settings.sharpCorners = (flags & SharpCornersFlag) != 0;
    settings.basicFrames = settings.headerStyle == WindowHeaderStyle::System
        && (flags & BasicFramesFlag) != 0;
    settings.classic = (flags & ClassicFlag) != 0;
    settings.windows2000 = (flags & Windows2000Flag) != 0;
    settings.windows2000Controls = settings.windows2000 && (flags & Windows2000ControlsFlag) != 0;
    settings.hideDotFiles = (flags & HideDotFilesFlag) != 0;
    settings.compactTaskbar = (flags & CompactTaskbarFlag) != 0;
    settings.compactStart = (flags & CompactStartFlag) != 0;
    settings.classicSwitcher = (flags & ClassicSwitcherFlag) != 0;
    settings.classicExplorer = (flags & ClassicExplorerFlag) != 0;
    settings.hideExplorerTitleIcon = (flags & HideExplorerTitleIconFlag) != 0;
    settings.classicVolume = (flags & ModernVolumeFlag) == 0;
    settings.disableSmoothScroll = (flags & SmoothStartFlag) == 0;
    settings.alwaysShowScrollBars = (flags & AutoHideStartScrollBarsFlag) == 0;
    settings.showStartSettingsIcon = (flags & HideStartSettingsIconFlag) == 0;
    settings.alwaysShowStartFileLocation = (flags & HideStartFileLocationFlag) == 0;
    settings.animateTrayChevron = (flags & DisableTrayChevronAnimationFlag) == 0;
    settings.classicMicrophone = (flags & ModernMicrophoneFlag) == 0;
    settings.warnOnUnsavedChanges = (flags & DisableUnsavedWarningFlag) == 0;
    return S_OK;
}

/// Encodes the selected appearance options into the stored flags value.
HRESULT SaveAppearanceSettings(const wchar_t* path, const AppearanceSettings& settings) {
    DWORD flags = 0;
    if (settings.headerStyle == WindowHeaderStyle::WindowsClassic) {
        flags |= ClassicHeaderFlag;
    } else if (settings.headerStyle == WindowHeaderStyle::WindowsStandard) {
        flags |= StandardHeaderFlag;
    } else if (settings.headerStyle == WindowHeaderStyle::Unthemed) {
        flags |= UnthemedHeaderFlag;
    }
    if (settings.sharpCorners) {
        flags |= SharpCornersFlag;
    }
    if (settings.basicFrames) {
        flags |= BasicFramesFlag;
    }
    if (settings.classic) {
        flags |= ClassicFlag;
    }
    if (settings.windows2000) {
        flags |= Windows2000Flag;
        if (settings.windows2000Controls) {
            flags |= Windows2000ControlsFlag;
        }
    }
    if (settings.hideDotFiles) {
        flags |= HideDotFilesFlag;
    }
    if (settings.compactTaskbar) {
        flags |= CompactTaskbarFlag;
    }
    if (settings.compactStart) {
        flags |= CompactStartFlag;
    }
    if (settings.classicSwitcher) {
        flags |= ClassicSwitcherFlag;
    }
    if (settings.classicExplorer) {
        flags |= ClassicExplorerFlag;
    }
    if (settings.hideExplorerTitleIcon) {
        flags |= HideExplorerTitleIconFlag;
    }
    if (!settings.classicVolume) {
        flags |= ModernVolumeFlag;
    }
    if (!settings.disableSmoothScroll) {
        flags |= SmoothStartFlag;
    }
    if (!settings.alwaysShowScrollBars) {
        flags |= AutoHideStartScrollBarsFlag;
    }
    if (!settings.showStartSettingsIcon) {
        flags |= HideStartSettingsIconFlag;
    }
    if (!settings.alwaysShowStartFileLocation) {
        flags |= HideStartFileLocationFlag;
    }
    if (!settings.animateTrayChevron) {
        flags |= DisableTrayChevronAnimationFlag;
    }
    if (!settings.classicMicrophone) {
        flags |= ModernMicrophoneFlag;
    }
    if (!settings.warnOnUnsavedChanges) {
        flags |= DisableUnsavedWarningFlag;
    }
    LSTATUS result = WriteSettingsValue(path, L"Options", REG_DWORD, &flags, sizeof(flags));
    return HRESULT_FROM_WIN32(result);
}

/// Reads a DWORD window coordinate and validates the supported coordinate range.
static HRESULT ReadWindowCoordinate(const wchar_t* path, const std::wstring& name, int& coordinate) {
    DWORD value = 0;
    DWORD bytes = sizeof(value);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, path, name.c_str(),
        RRF_RT_REG_DWORD, nullptr, &value, &bytes);
    if (result == ERROR_FILE_NOT_FOUND || result == ERROR_PATH_NOT_FOUND) {
        return S_FALSE;
    }
    if (result != ERROR_SUCCESS || bytes != sizeof(value)) {
        return HRESULT_FROM_WIN32(result == ERROR_SUCCESS ? ERROR_INVALID_DATA : result);
    }
    int position = static_cast<int>(value);
    if (position != CW_USEDEFAULT && (position < -100000 || position > 100000)) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    coordinate = position;
    return S_OK;
}

/// Loads the named window's saved placement from the selected settings backend.
HRESULT ReadWindowSettings(const wchar_t* path, const wchar_t* identity, PersistWindowStateData& state) {
    if (!path || !*path) {
        return S_FALSE;
    }
    std::wstring name = std::wstring(identity) + L"X";
    HRESULT x = ReadWindowCoordinate(path, name, state.x);
    if (FAILED(x)) {
        return x;
    }
    name = std::wstring(identity) + L"Y";
    HRESULT y = ReadWindowCoordinate(path, name, state.y);
    if (FAILED(y)) {
        return y;
    }
    bool found = x == S_OK || y == S_OK;
    SIZE size = { state.width, state.height };
    DWORD show = 0;
    DWORD bytes = 0;
    LSTATUS result = ERROR_SUCCESS;
    name = std::wstring(identity) + L".Size";
    bytes = sizeof(size);
    result = ReadSettingsValue(HKEY_CURRENT_USER, path, name.c_str(), RRF_RT_REG_BINARY,
        nullptr, &size, &bytes);
    if (result == ERROR_SUCCESS && bytes == sizeof(size)) {
        state.width = size.cx;
        state.height = size.cy;
        found = true;
    } else if (result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
        return HRESULT_FROM_WIN32(result == ERROR_SUCCESS ? ERROR_INVALID_DATA : result);
    }
    name = std::wstring(identity) + L".State";
    bytes = sizeof(show);
    result = ReadSettingsValue(HKEY_CURRENT_USER, path, name.c_str(), RRF_RT_REG_DWORD,
        nullptr, &show, &bytes);
    if (result == ERROR_SUCCESS && bytes == sizeof(show)) {
        state.minimized = LOWORD(show) == 1;
        state.maximized = LOWORD(show) == 2;
        state.topMost = (HIWORD(show) & 0x01) != 0;
        state.restoreMaximized = state.maximized || (HIWORD(show) & 0x02) != 0;
        found = true;
    } else if (result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
        return HRESULT_FROM_WIN32(result == ERROR_SUCCESS ? ERROR_INVALID_DATA : result);
    }
    if (found) {
        return S_OK;
    }
    return S_FALSE;
}

/// Stores the named window's placement and requested size and state fields.
HRESULT WriteWindowSettings(const wchar_t* path, const wchar_t* identity, const PersistWindowStateData& state,
        bool saveSize, bool saveState) {
    if (!path || !*path) {
        return S_FALSE;
    }
    SIZE size = { state.width, state.height };
    DWORD flags = state.topMost ? 0x01 : 0;
    if (state.restoreMaximized) {
        flags |= 0x02;
    }
    DWORD show = 0;
    if (state.minimized) {
        show = 1;
    } else if (state.maximized) {
        show = 2;
    }
    show = MAKELONG(show, flags);
    DWORD x = static_cast<DWORD>(state.x);
    DWORD y = static_cast<DWORD>(state.y);
    std::wstring name = std::wstring(identity) + L"X";
    LSTATUS result = WriteSettingsValue(path, name.c_str(), REG_DWORD, &x, sizeof(x));
    if (result == ERROR_SUCCESS) {
        name = std::wstring(identity) + L"Y";
        result = WriteSettingsValue(path, name.c_str(), REG_DWORD, &y, sizeof(y));
    }
    if (result == ERROR_SUCCESS && saveSize) {
        name = std::wstring(identity) + L".Size";
        result = WriteSettingsValue(path, name.c_str(), REG_BINARY, &size, sizeof(size));
    }
    if (result == ERROR_SUCCESS && saveState) {
        name = std::wstring(identity) + L".State";
        result = WriteSettingsValue(path, name.c_str(), REG_DWORD, &show, sizeof(show));
    }
    return HRESULT_FROM_WIN32(result);
}
