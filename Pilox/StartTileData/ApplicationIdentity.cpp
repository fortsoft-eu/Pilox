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

#include "pch.h"
#include "ApplicationIdentity.h"
#include "memsafe.h"

HRESULT ParseAppUserModelId(const WCHAR* pszAppUserModelId, WCHAR* pszPackageFamilyName,
        size_t cchPackageFamilyName, WCHAR* pszPackageRelativeApplicationId,
        size_t cchPackageRelativeApplicationId) {
    if (pszPackageFamilyName && cchPackageFamilyName) {
        *pszPackageFamilyName = 0;
    }
    if (pszPackageRelativeApplicationId && cchPackageRelativeApplicationId) {
        *pszPackageRelativeApplicationId = 0;
    }
    WCHAR szAppUserModelId[130];
    HRESULT hr = StringCchCopyW(szAppUserModelId, ARRAYSIZE(szAppUserModelId), pszAppUserModelId);
    if (FAILED(hr)) {
        if (hr != HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER)) {
            return hr;
        }
        return E_INVALIDARG;
    }
    WCHAR* delim = wcsrchr(szAppUserModelId, '!');
    if (szAppUserModelId[0] == '!') {
        return E_INVALIDARG;
    }
    if (!delim) {
        return E_INVALIDARG;
    }
    const WCHAR* pszPackageRelativeApplicationIdOffset = delim + 1;
    if (!*pszPackageRelativeApplicationIdOffset) {
        return E_INVALIDARG;
    }
    hr = S_FALSE;
    *delim = 0;
    if (SUCCEEDED(hr) && pszPackageFamilyName) {
        hr = StringCchCopyW(pszPackageFamilyName, cchPackageFamilyName, szAppUserModelId);
    }
    if (SUCCEEDED(hr) && pszPackageRelativeApplicationId) {
        hr = StringCchCopyW(pszPackageRelativeApplicationId, cchPackageRelativeApplicationId,
            pszPackageRelativeApplicationIdOffset);
    }
    return hr;
}

HRESULT ParseAppUserModelId(const WCHAR* pszAppUserModelId, PWSTR* ppszPackageFamilyName,
        WCHAR** ppszPackageRelativeApplicationId) {
    WCHAR szPackageRelativeApplicationId[65];
    WCHAR szPackageFamilyName[65];
    if (ppszPackageFamilyName) {
        *ppszPackageFamilyName = nullptr;
    }
    if (ppszPackageRelativeApplicationId) {
        *ppszPackageRelativeApplicationId = nullptr;
    }
    HRESULT hr = ParseAppUserModelId(pszAppUserModelId, szPackageFamilyName, ARRAYSIZE(szPackageFamilyName),
        szPackageRelativeApplicationId, ARRAYSIZE(szPackageRelativeApplicationId));
    if (ppszPackageFamilyName && SUCCEEDED(hr)) {
        hr = CoAllocString(szPackageFamilyName, ppszPackageFamilyName);
    }
    if (ppszPackageRelativeApplicationId && SUCCEEDED(hr)) {
        hr = CoAllocString(szPackageRelativeApplicationId, ppszPackageRelativeApplicationId);
        if (FAILED(hr)) {
            if (ppszPackageFamilyName) {
                CoTaskMemFree(*ppszPackageFamilyName);
                *ppszPackageFamilyName = nullptr;
            }
        }
    }
    return hr;
}
