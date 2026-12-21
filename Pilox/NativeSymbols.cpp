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

#include "NativeSymbols.h"
#include <winver.h>
#include <vector>
#include <cstdio>

/// Microsoft public symbol server.
constexpr wchar_t SymbolServer[] = L"msdl.microsoft.com";

/// Builds the Microsoft symbol-server key from the module's PDB signature and age.
static std::wstring SymbolKey(const TaskbarModuleIdentity& identity) {
    wchar_t key[64]{};
    const GUID& id = identity.signature;
    swprintf_s(key, L"%08lX%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X%lX", id.Data1, id.Data2, id.Data3,
        id.Data4[0], id.Data4[1], id.Data4[2], id.Data4[3], id.Data4[4], id.Data4[5], id.Data4[6],
        id.Data4[7], identity.age);
    return key;
}

/// Writes a successful HTTP response to the symbol file and observes shutdown requests.
static HRESULT DownloadResponse(HINTERNET request, const wchar_t* destination, HANDLE stop,
        DownloadProgress& progress, ULONGLONG& completed, ULONGLONG total) {
    HANDLE file = CreateFileW(destination, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    std::vector<BYTE> buffer(65536);
    while (true) {
        if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) {
            result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
            break;
        }
        DWORD read = 0;
        if (!WinHttpReadData(request, buffer.data(), static_cast<DWORD>(buffer.size()), &read)) {
            result = HRESULT_FROM_WIN32(GetLastError());
            break;
        }
        if (!read) {
            break;
        }
        DWORD written = 0;
        BOOL saved = WriteFile(file, buffer.data(), read, &written, nullptr);
        if (!saved || written != read) {
            result = HRESULT_FROM_WIN32(saved ? ERROR_WRITE_FAULT : GetLastError());
            break;
        }
        completed += written;
        result = progress.Update(completed, total);
        if (FAILED(result)) {
            break;
        }
    }
    CloseHandle(file);
    return result;
}

/// Builds the download User-Agent from the executable's four-part product version.
static HRESULT GetUserAgent(std::wstring& userAgent) {
    std::wstring path(32768, L'\0');
    HMODULE module = nullptr;
    DWORD flags = GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT;
    if (!GetModuleHandleExW(flags, reinterpret_cast<LPCWSTR>(GetUserAgent), &module)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD length = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
    if (!length) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (length >= path.size()) {
        return HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER);
    }
    path.resize(length);
    DWORD ignored = 0;
    DWORD size = GetFileVersionInfoSizeW(path.c_str(), &ignored);
    if (!size) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::vector<BYTE> data(size);
    if (!GetFileVersionInfoW(path.c_str(), 0, size, data.data())) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    VS_FIXEDFILEINFO* information = nullptr;
    UINT informationSize = 0;
    BOOL queried = VerQueryValueW(data.data(), L"\\", reinterpret_cast<void**>(&information),
        &informationSize);
    if (!queried
            || !information
            || informationSize < sizeof(VS_FIXEDFILEINFO)
            || information->dwSignature != VS_FFI_SIGNATURE) {
        return HRESULT_FROM_WIN32(ERROR_RESOURCE_DATA_NOT_FOUND);
    }
    wchar_t agent[48]{};
    swprintf_s(agent, L"Pilox/%u.%u.%u.%u",
        HIWORD(information->dwProductVersionMS),
        LOWORD(information->dwProductVersionMS),
        HIWORD(information->dwProductVersionLS),
        LOWORD(information->dwProductVersionLS));
    userAgent = agent;
    return S_OK;
}

/// Opens a required symbol response and reads its size before any file is transferred.
static HRESULT OpenNativeSymbolDownload(HINTERNET connection, NativeSymbolDownload& download) {
    std::wstring path = L"/download/symbols/" + std::wstring(download.name) + L"/"
        + SymbolKey(download.identity) + L"/" + download.name;
    download.request = WinHttpOpenRequest(connection, L"GET", path.c_str(), nullptr, WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!download.request) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    BOOL sent = WinHttpSendRequest(download.request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
        WINHTTP_NO_REQUEST_DATA, 0, 0, 0);
    if (!sent || !WinHttpReceiveResponse(download.request, nullptr)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD status = 0;
    DWORD size = sizeof(status);
    DWORD flags = WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER;
    BOOL queried = WinHttpQueryHeaders(download.request, flags, WINHTTP_HEADER_NAME_BY_INDEX, &status, &size,
        WINHTTP_NO_HEADER_INDEX);
    if (!queried) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (status != HTTP_STATUS_OK) {
        return MAKE_HRESULT(SEVERITY_ERROR, FACILITY_HTTP, status);
    }
    ULONGLONG length = 0;
    size = sizeof(length);
    flags = WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER64;
    queried = WinHttpQueryHeaders(download.request, flags, WINHTTP_HEADER_NAME_BY_INDEX, &length, &size,
        WINHTTP_NO_HEADER_INDEX);
    download.size = download.identity.imageSize;
    if (queried) {
        if (length) {
            download.size = length;
        }
    } else {
        DWORD error = GetLastError();
        if (error != ERROR_WINHTTP_HEADER_NOT_FOUND) {
            return HRESULT_FROM_WIN32(error);
        }
    }
    return S_OK;
}

/// Saves and validates a symbol file while retaining the existing cache-replacement behavior.
static HRESULT SaveNativeSymbolDownload(NativeSymbolDownload& download, HANDLE stop, void* targets,
        DownloadProgress& progress, ULONGLONG& completed, ULONGLONG total) {
    std::filesystem::path path = download.destination;
    HRESULT result = S_OK;
    if (download.required) {
        path.replace_extension(L".partial.pdb");
        result = DownloadResponse(download.request, path.c_str(), stop, progress, completed, total);
    }
    if (SUCCEEDED(result)) {
        result = download.resolve(download.identity, path.c_str(), targets);
    }
    if (download.required) {
        if (SUCCEEDED(result)) {
            BOOL moved = MoveFileExW(path.c_str(), download.destination.c_str(),
                MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
            if (!moved) {
                result = HRESULT_FROM_WIN32(GetLastError());
            }
        }
        if (FAILED(result) && !DeleteFileW(path.c_str()) && GetLastError() != ERROR_FILE_NOT_FOUND) {
            OutputDebugStringW(L"Pilox could not remove its temporary symbol download.\n");
        }
    }
    return result;
}

/// Downloads missing symbol files with one combined byte total and closes every HTTP handle.
static HRESULT DownloadSymbols(NativeSymbolDownload* downloads, size_t count, HANDLE stop, void* targets,
        DownloadProgress& progress) {
    std::wstring userAgent;
    HRESULT result = GetUserAgent(userAgent);
    if (FAILED(result)) {
        return result;
    }
    HINTERNET session = WinHttpOpen(userAgent.c_str(), WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!session) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HINTERNET connection = nullptr;
    if (!WinHttpSetTimeouts(session, 10000, 10000, 15000, 30000)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        connection = WinHttpConnect(session, SymbolServer, INTERNET_DEFAULT_HTTPS_PORT, 0);
        if (!connection) {
            result = HRESULT_FROM_WIN32(GetLastError());
        }
    }
    ULONGLONG total = 0;
    for (size_t index = 0; index < count && SUCCEEDED(result); ++index) {
        NativeSymbolDownload& download = downloads[index];
        if (download.required) {
            if (stop && WaitForSingleObject(stop, 0) == WAIT_OBJECT_0) {
                result = HRESULT_FROM_WIN32(ERROR_CANCELLED);
                break;
            }
            result = OpenNativeSymbolDownload(connection, download);
            if (SUCCEEDED(result)) {
                total += download.size;
            }
        }
    }
    if (SUCCEEDED(result)) {
        result = progress.Start();
    }
    if (SUCCEEDED(result)) {
        result = progress.Update(0, total);
    }
    ULONGLONG completed = 0;
    for (size_t index = 0; index < count && SUCCEEDED(result); ++index) {
        result = SaveNativeSymbolDownload(downloads[index], stop, targets, progress, completed, total);
    }
    for (size_t index = 0; index < count; ++index) {
        if (downloads[index].request) {
            WinHttpCloseHandle(downloads[index].request);
        }
    }
    if (connection) {
        WinHttpCloseHandle(connection);
    }
    WinHttpCloseHandle(session);
    return result;
}

/// Reuses matching cached files and replaces only missing or invalid native symbols.
HRESULT CacheNativeSymbols(NativeSymbolDownload* downloads, size_t count, HANDLE stop, void* targets,
        DownloadProgress& progress) {
    bool pending = false;
    for (size_t index = 0; index < count; ++index) {
        NativeSymbolDownload& download = downloads[index];
        HRESULT cached = HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        if (GetFileAttributesW(download.destination.c_str()) != INVALID_FILE_ATTRIBUTES) {
            cached = download.resolve(download.identity, download.destination.c_str(), targets);
        }
        download.required = cached == HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH)
            || cached == HRESULT_FROM_WIN32(ERROR_BAD_EXE_FORMAT)
            || cached == HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
        if (!download.required && FAILED(cached)) {
            return cached;
        }
        pending = pending || download.required;
    }
    if (!pending) {
        return S_OK;
    }
    return DownloadSymbols(downloads, count, stop, targets, progress);
}
