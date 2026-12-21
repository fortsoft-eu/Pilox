/**
 * Modifications for Pilox.
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 * Copyright (c) 2026 ExplorerPatcher Developers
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

#pragma once

#include <Windows.h>

inline HRESULT ResultFromWin32(__in DWORD dwErr) {
    return HRESULT_FROM_WIN32(dwErr);
}

inline HRESULT ResultFromLastError() {
    return ResultFromWin32(GetLastError());
}

inline HRESULT ResultFromKnownLastError() {
    HRESULT hr = ResultFromLastError();
    if (SUCCEEDED(hr)) {
        return E_FAIL;
    }
    return hr;
}

inline HRESULT ResultFromWin32Bool(BOOL b) {
    if (b) {
        return S_OK;
    }
    return ResultFromKnownLastError();
}

inline HRESULT ResultFromWin32Count(UINT cchResult, UINT cchBuffer) {
    if (cchResult && cchResult <= cchBuffer) {
        return S_OK;
    }
    return ResultFromWin32(ERROR_INSUFFICIENT_BUFFER);
}
