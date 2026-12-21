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

#include "DownloadProgress.h"
#include <cstdio>
#include <cwchar>
#include <string>

/// Time for displaying a completed progress bar before the dialog closes.
constexpr DWORD DownloadFinishDelay = 300;

/// Reads the parent-supplied download message from the worker's shared-memory mapping.
static HRESULT ReadDownloadMessage(std::wstring& text) {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Download", GetCurrentProcessId());
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, name);
    if (!mapping) {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND) {
            return S_FALSE;
        }
        return HRESULT_FROM_WIN32(error);
    }
    const wchar_t* message = static_cast<const wchar_t*>(MapViewOfFile(mapping,
        FILE_MAP_READ, 0, 0, DownloadMessageCharacters * sizeof(wchar_t)));
    HRESULT result = S_OK;
    if (!message) {
        result = HRESULT_FROM_WIN32(GetLastError());
    } else {
        size_t length = wcsnlen_s(message, DownloadMessageCharacters);
        if (!length || length == DownloadMessageCharacters) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
        } else {
            text.assign(message, length);
        }
        UnmapViewOfFile(message);
    }
    CloseHandle(mapping);
    return result;
}

/// Closes any remaining progress dialog and releases its COM interface.
DownloadProgress::~DownloadProgress() {
    Stop();
}

/// Opens the native progress dialog only when a parent-supplied message is available.
HRESULT DownloadProgress::Start() {
    if (dialog) {
        return S_FALSE;
    }
    std::wstring text;
    HRESULT result = ReadDownloadMessage(text);
    if (result != S_OK) {
        return result;
    }
    result = CoCreateInstance(CLSID_ProgressDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
    if (SUCCEEDED(result)) {
        result = dialog->SetTitle(L"Pilox");
    }
    if (SUCCEEDED(result)) {
        result = dialog->SetLine(1, text.c_str(), FALSE, nullptr);
    }
    if (SUCCEEDED(result)) {
        result = dialog->StartProgressDialog(nullptr, nullptr,
            PROGDLG_AUTOTIME | PROGDLG_NOCANCEL, nullptr);
    }
    if (SUCCEEDED(result)) {
        result = dialog->SetProgress64(0, 1);
    }
    if (FAILED(result)) {
        Stop();
    }
    return result;
}

/// Updates the native byte-based progress while reserving completion for successful startup.
HRESULT DownloadProgress::Update(ULONGLONG completed, ULONGLONG total) {
    if (!dialog) {
        return S_FALSE;
    }
    if (!total) {
        return E_INVALIDARG;
    }
    if (completed >= total) {
        completed = total - 1;
    }
    return dialog->SetProgress64(completed, total);
}

/// Displays full completion briefly before closing the native progress dialog.
void DownloadProgress::Finish() {
    if (!dialog) {
        return;
    }
    HRESULT result = dialog->SetProgress64(1, 1);
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox could not complete its download progress dialog: 0x%08lX\n", result);
        OutputDebugStringW(message);
    } else {
        Sleep(DownloadFinishDelay);
    }
    Stop();
}

/// Closes the progress dialog, reports a closing failure and releases the owned interface.
void DownloadProgress::Stop() {
    if (!dialog) {
        return;
    }
    HRESULT result = dialog->StopProgressDialog();
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox could not close its download progress dialog: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
    dialog->Release();
    dialog = nullptr;
}
