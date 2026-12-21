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

#include "EdgeSettingsState.h"
#include <shlwapi.h>
#include <xmllite.h>
#include <wincrypt.h>
#include <cerrno>
#include <cwchar>

#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "XmlLite.lib")

struct EdgeXmlAttribute {
    const wchar_t* name;
    std::wstring value;
};

static constexpr wchar_t StateElement[] = L"PiloxEdgeSettingsBackup";
static constexpr DWORD MaximumStateBytes = 32 * 1024 * 1024;
static constexpr DWORD MaximumStateEntries = 4096;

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

/// Reads one numeric attribute using the settings XML number parser.
static bool ReadNumberAttribute(IXmlReader* reader, const wchar_t* name, DWORD& value) {
    std::wstring text;
    return XmlAttribute(reader, name, text) && ParseNumber(text, value);
}

/// Encodes every original byte, including string terminators and embedded zero bytes.
static HRESULT EncodeData(const std::vector<BYTE>& data, std::wstring& text) {
    if (data.empty()) {
        text.clear();
        return S_OK;
    }
    if (data.size() > MaximumStateBytes) {
        return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
    }
    DWORD length = 0;
    DWORD flags = CRYPT_STRING_BASE64 | CRYPT_STRING_NOCRLF;
    if (!CryptBinaryToStringW(data.data(), static_cast<DWORD>(data.size()), flags, nullptr, &length)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    text.resize(length);
    if (!CryptBinaryToStringW(data.data(), static_cast<DWORD>(data.size()), flags, text.data(), &length)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    text.resize(length);
    if (!text.empty() && text.back() == L'\0') {
        text.pop_back();
    }
    return S_OK;
}

/// Decodes a Base64 attribute without converting the registry value's type or representation.
static bool ReadDataAttribute(IXmlReader* reader, const wchar_t* name, std::vector<BYTE>& data) {
    std::wstring text;
    if (!XmlAttribute(reader, name, text)) {
        return false;
    }
    data.clear();
    if (text.empty()) {
        return true;
    }
    DWORD length = 0;
    DWORD flags = CRYPT_STRING_BASE64 | CRYPT_STRING_STRICT;
    if (!CryptStringToBinaryW(text.c_str(), static_cast<DWORD>(text.size()), flags, nullptr, &length,
            nullptr, nullptr)) {
        return false;
    }
    data.resize(length);
    if (!CryptStringToBinaryW(text.c_str(), static_cast<DWORD>(text.size()), flags, data.data(), &length,
            nullptr, nullptr)) {
        return false;
    }
    data.resize(length);
    return true;
}

/// Loads one complete registry recovery entry before exposing any of its fields.
/// Older backups omit createdKeys, which leaves all existing registry keys in place.
static bool ReadRegistryValue(IXmlReader* reader, EdgeRegistryValue& value) {
    std::wstring root;
    DWORD present = 0;
    if (!XmlAttribute(reader, L"root", root)
            || !ReadNumberAttribute(reader, L"present", present)
            || present > 1
            || !ReadNumberAttribute(reader, L"type", value.type)
            || !ReadNumberAttribute(reader, L"appliedType", value.appliedType)
            || !XmlAttribute(reader, L"path", value.path)
            || !XmlAttribute(reader, L"name", value.name)
            || !ReadDataAttribute(reader, L"data", value.data)
            || !ReadDataAttribute(reader, L"appliedData", value.appliedData)) {
        return false;
    }
    if (root == L"HKEY_CURRENT_USER") {
        value.root = HKEY_CURRENT_USER;
    } else if (root == L"HKEY_LOCAL_MACHINE") {
        value.root = HKEY_LOCAL_MACHINE;
    } else {
        return false;
    }
    std::wstring created;
    if (XmlAttribute(reader, L"createdKeys", created) && !ParseNumber(created, value.createdKeys)) {
        return false;
    }
    value.present = present != 0;
    return true;
}

/// Validates the recovery XML completely before replacing the caller's collections.
static HRESULT ReadStateXml(IXmlReader* reader, std::vector<EdgeRegistryValue>& values,
        std::vector<EdgeShortcutState>& shortcuts) {
    std::vector<EdgeRegistryValue> loadedValues;
    std::vector<EdgeShortcutState> loadedShortcuts;
    bool root = false;
    bool complete = false;
    XmlNodeType node = XmlNodeType_None;
    HRESULT result = S_OK;
    while ((result = reader->Read(&node)) == S_OK) {
        if (node == XmlNodeType_Element || node == XmlNodeType_EndElement) {
            const wchar_t* name = nullptr;
            const wchar_t* space = nullptr;
            UINT depth = 0;
            result = reader->GetLocalName(&name, nullptr);
            if (SUCCEEDED(result)) {
                result = reader->GetNamespaceUri(&space, nullptr);
            }
            if (SUCCEEDED(result)) {
                result = reader->GetDepth(&depth);
            }
            if (FAILED(result)) {
                return result;
            }
            if (!name || space && *space) {
                return E_INVALIDARG;
            }
            if (node == XmlNodeType_EndElement) {
                if (depth != 1 || !root || complete || wcscmp(name, StateElement) != 0) {
                    return E_INVALIDARG;
                }
                complete = true;
            } else if (depth == 0 && !root) {
                std::wstring version;
                if (wcscmp(name, StateElement) != 0
                        || !XmlAttribute(reader, L"version", version)
                        || version != L"1") {
                    return E_INVALIDARG;
                }
                root = true;
                complete = reader->IsEmptyElement() != FALSE;
            } else if (depth == 1 && root && !complete && reader->IsEmptyElement()) {
                if (wcscmp(name, L"RegistryValue") == 0) {
                    EdgeRegistryValue value;
                    if (loadedValues.size() >= MaximumStateEntries || !ReadRegistryValue(reader, value)) {
                        return E_INVALIDARG;
                    }
                    loadedValues.push_back(value);
                } else if (wcscmp(name, L"Shortcut") == 0) {
                    EdgeShortcutState state;
                    if (loadedShortcuts.size() >= MaximumStateEntries
                            || !XmlAttribute(reader, L"path", state.path)
                            || !XmlAttribute(reader, L"arguments", state.arguments)
                            || !XmlAttribute(reader, L"appliedArguments", state.appliedArguments)) {
                        return E_INVALIDARG;
                    }
                    loadedShortcuts.push_back(state);
                } else {
                    return E_INVALIDARG;
                }
            } else {
                return E_INVALIDARG;
            }
        } else if (node == XmlNodeType_Text || node == XmlNodeType_CDATA) {
            return E_INVALIDARG;
        }
    }
    if (FAILED(result)) {
        return result;
    }
    if (!root || !complete) {
        return E_INVALIDARG;
    }
    values = loadedValues;
    shortcuts = loadedShortcuts;
    return S_OK;
}

/// Reads the bounded XML recovery record without applying its contents.
HRESULT ReadEdgeSettingsState(const std::wstring& path, std::vector<EdgeRegistryValue>& values,
        std::vector<EdgeShortcutState>& shortcuts) {
    WIN32_FILE_ATTRIBUTE_DATA attributes = {};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &attributes)) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    if (attributes.nFileSizeHigh || attributes.nFileSizeLow > MaximumStateBytes) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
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
    if (SUCCEEDED(result)) {
        result = ReadStateXml(reader, values, shortcuts);
    }
    if (reader) {
        reader->Release();
    }
    if (stream) {
        stream->Release();
    }
    return result;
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

/// Writes one empty XML element with its escaped attribute values.
static HRESULT WriteElement(IXmlWriter* writer, const wchar_t* name, const EdgeXmlAttribute* attributes,
        size_t count) {
    HRESULT result = writer->WriteStartElement(nullptr, name, nullptr);
    for (size_t index = 0; index < count && SUCCEEDED(result); ++index) {
        result = writer->WriteAttributeString(nullptr, attributes[index].name, nullptr,
            attributes[index].value.c_str());
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteEndElement();
    }
    return result;
}

/// Stores registry metadata and both byte-exact values as Base64.
/// Writes createdKeys only for adapter paths that Pilox needs to create.
static HRESULT WriteRegistryValue(IXmlWriter* writer, const EdgeRegistryValue& value) {
    const wchar_t* root = nullptr;
    if (value.root == HKEY_CURRENT_USER) {
        root = L"HKEY_CURRENT_USER";
    } else if (value.root == HKEY_LOCAL_MACHINE) {
        root = L"HKEY_LOCAL_MACHINE";
    } else {
        return E_INVALIDARG;
    }
    std::wstring data;
    std::wstring appliedData;
    HRESULT result = EncodeData(value.data, data);
    if (SUCCEEDED(result)) {
        result = EncodeData(value.appliedData, appliedData);
    }
    if (FAILED(result)) {
        return result;
    }
    const EdgeXmlAttribute attributes[] = {
        EdgeXmlAttribute{ L"root", root },
        EdgeXmlAttribute{ L"path", value.path },
        EdgeXmlAttribute{ L"name", value.name },
        EdgeXmlAttribute{ L"present", value.present ? L"1" : L"0" },
        EdgeXmlAttribute{ L"type", std::to_wstring(value.type) },
        EdgeXmlAttribute{ L"appliedType", std::to_wstring(value.appliedType) },
        EdgeXmlAttribute{ L"data", data },
        EdgeXmlAttribute{ L"appliedData", appliedData },
        EdgeXmlAttribute{ L"createdKeys", std::to_wstring(value.createdKeys) }
    };
    UINT count = ARRAYSIZE(attributes);
    if (!value.createdKeys) {
        --count;
    }
    return WriteElement(writer, L"RegistryValue", attributes, count);
}

/// Writes the complete registry and shortcut journal before committing its stream.
static HRESULT WriteStateXml(IStream* stream, const std::vector<EdgeRegistryValue>& values,
        const std::vector<EdgeShortcutState>& shortcuts) {
    IXmlWriter* writer = nullptr;
    HRESULT result = CreateUtf8XmlWriter(stream, &writer);
    if (SUCCEEDED(result)) {
        result = writer->WriteStartDocument(XmlStandalone_Omit);
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteStartElement(nullptr, StateElement, nullptr);
    }
    if (SUCCEEDED(result)) {
        result = writer->WriteAttributeString(nullptr, L"version", nullptr, L"1");
    }
    for (const EdgeRegistryValue& value : values) {
        if (FAILED(result)) {
            break;
        }
        result = WriteRegistryValue(writer, value);
    }
    for (const EdgeShortcutState& state : shortcuts) {
        if (FAILED(result)) {
            break;
        }
        const EdgeXmlAttribute attributes[] = {
            EdgeXmlAttribute{ L"path", state.path },
            EdgeXmlAttribute{ L"arguments", state.arguments },
            EdgeXmlAttribute{ L"appliedArguments", state.appliedArguments }
        };
        result = WriteElement(writer, L"Shortcut", attributes, ARRAYSIZE(attributes));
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
    return result;
}

/// Atomically publishes a committed UTF-8 XML recovery record.
HRESULT WriteEdgeSettingsState(const std::wstring& path, const std::vector<EdgeRegistryValue>& values,
        const std::vector<EdgeShortcutState>& shortcuts) {
    if (values.size() > MaximumStateEntries || shortcuts.size() > MaximumStateEntries) {
        return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
    }
    std::wstring temporary = path + L".tmp";
    IStream* stream = nullptr;
    HRESULT result = SHCreateStreamOnFileEx(temporary.c_str(),
        STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, FILE_ATTRIBUTE_NORMAL, TRUE, nullptr, &stream);
    if (SUCCEEDED(result)) {
        result = WriteStateXml(stream, values, shortcuts);
    }
    if (SUCCEEDED(result)) {
        result = stream->Commit(STGC_DEFAULT);
    }
    if (SUCCEEDED(result)) {
        STATSTG information = {};
        result = stream->Stat(&information, STATFLAG_NONAME);
        if (SUCCEEDED(result) && information.cbSize.QuadPart > MaximumStateBytes) {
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
        OutputDebugStringW(L"Pilox: Could not remove the incomplete Edge recovery XML.\r\n");
    }
    return result;
}
