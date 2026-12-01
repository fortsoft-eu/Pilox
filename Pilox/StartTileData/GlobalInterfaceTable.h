/**
 * Modifications for Pilox.
 **
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 ExplorerPatcher Developers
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
 * Last modified for version 1.0.0.0
 */

#pragma once

class GlobalInterfaceTable {
public:
    static const UINT c_InvalidCookie = 0;

    static HRESULT Marshal(IUnknown* punk, REFGUID riid, DWORD* pdwCookie) {
        *pdwCookie = c_InvalidCookie;
        IGlobalInterfaceTable* table = nullptr;
        HRESULT hr = s_Retrieve(&table);
        if (SUCCEEDED(hr)) {
            hr = table->RegisterInterfaceInGlobal(punk, riid, pdwCookie);
        }
        return hr;
    }

    static HRESULT Unmarshal(DWORD dwCookie, REFGUID riid, void** ppv) {
        *ppv = nullptr;
        IGlobalInterfaceTable* table = nullptr;
        HRESULT hr = s_Retrieve(&table);
        if (SUCCEEDED(hr)) {
            hr = table->GetInterfaceFromGlobal(dwCookie, riid, ppv);
        }
        return hr;
    }

    static void Revoke(DWORD dwCookie) {
        if (dwCookie != c_InvalidCookie) {
            IGlobalInterfaceTable* table = nullptr;
            HRESULT hr = s_Retrieve(&table);
            if (SUCCEEDED(hr)) {
                table->RevokeInterfaceFromGlobal(dwCookie);
            }
        }
    }

private:
    static HRESULT s_Retrieve(_COM_Outptr_ IGlobalInterfaceTable** table) {
        *table = static_cast<IGlobalInterfaceTable*>(InterlockedCompareExchangePointer(
            reinterpret_cast<PVOID volatile*>(&s_pGlobalInterfaceTable), nullptr, nullptr));
        if (*table) {
            return S_OK;
        }
        Microsoft::WRL::ComPtr<IGlobalInterfaceTable> candidate;
        HRESULT hr = CoCreateInstance(CLSID_StdGlobalInterfaceTable, nullptr, CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(&candidate));
        if (SUCCEEDED(hr)) {
            *table = static_cast<IGlobalInterfaceTable*>(InterlockedCompareExchangePointer(
                reinterpret_cast<PVOID volatile*>(&s_pGlobalInterfaceTable), candidate.Get(), nullptr));
            if (!*table) {
                *table = candidate.Detach();
            }
        }
        return hr;
    }

    inline static IGlobalInterfaceTable* s_pGlobalInterfaceTable = nullptr;
};
