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

#include <ocidl.h>
#include <wrl/implements.h>
#include "GlobalInterfaceTable.h"

class CWRLObjectWithSite
        : public Microsoft::WRL::Implements<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        IObjectWithSite> {

public:
    //~ Begin IObjectWithSite Interface
    STDMETHODIMP SetSite(IUnknown* punkSite) override {
        _spunkSite = punkSite;
        return S_OK;
    }

    STDMETHODIMP GetSite(REFIID riid, void** ppvSite) override {
        *ppvSite = nullptr;
        if (_spunkSite.Get()) {
            return _spunkSite.CopyTo(riid, ppvSite);
        }
        return E_FAIL;
    }
    //~ End IObjectWithSite Interface

protected:
    Microsoft::WRL::ComPtr<IUnknown> _spunkSite;
};

class CWRLObjectWithGITSite
        : public Microsoft::WRL::Implements<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        IObjectWithSite> {

public:
    CWRLObjectWithGITSite();

    //~ Begin IObjectWithSite Interface
    STDMETHODIMP SetSite(IUnknown* pUnkSite) override;
    STDMETHODIMP GetSite(REFIID riid, void** ppvSite) override;
    //~ End IObjectWithSite Interface

protected:
    ~CWRLObjectWithGITSite();

    template<typename T> Microsoft::WRL::ComPtr<T> Site();
    Microsoft::WRL::ComPtr<IUnknown> SiteUnk();

    RTL_SRWLOCK _lock;
    DWORD _dwGITCookie;
    Microsoft::WRL::ComPtr<IUnknown> _spunkDirectSite;
};

inline CWRLObjectWithGITSite::CWRLObjectWithGITSite()
        : _lock(),
        _dwGITCookie(GlobalInterfaceTable::c_InvalidCookie) {}

inline bool IsAgile(IUnknown* punk) {
    Microsoft::WRL::ComPtr<IAgileObject> spAgileObject;
    return !punk || SUCCEEDED(punk->QueryInterface(IID_PPV_ARGS(&spAgileObject)));
}

inline HRESULT CWRLObjectWithGITSite::SetSite(IUnknown* pUnkSite) {
    HRESULT hr;
    if (pUnkSite) {
        if (IsAgile(this) && !IsAgile(pUnkSite)) {
            DWORD dwNewGITCookie;
            hr = GlobalInterfaceTable::Marshal(pUnkSite, __uuidof(IUnknown), &dwNewGITCookie);
            if (SUCCEEDED(hr)) {
                AcquireSRWLockExclusive(&_lock);
                DWORD dwOldCookie = _dwGITCookie;
                _dwGITCookie = dwNewGITCookie;
                ReleaseSRWLockExclusive(&_lock);
                if (dwOldCookie != GlobalInterfaceTable::c_InvalidCookie) {
                    GlobalInterfaceTable::Revoke(dwOldCookie);
                }
            }
        } else {
            AcquireSRWLockExclusive(&_lock);
            _spunkDirectSite = pUnkSite;
            ReleaseSRWLockExclusive(&_lock);
            hr = S_OK;
        }
    } else {
        AcquireSRWLockExclusive(&_lock);
        Microsoft::WRL::ComPtr<IUnknown> spunkDirectSite = std::move(_spunkDirectSite);
        DWORD dwOldCookie = _dwGITCookie;
        _dwGITCookie = GlobalInterfaceTable::c_InvalidCookie;
        ReleaseSRWLockExclusive(&_lock);
        if (dwOldCookie != GlobalInterfaceTable::c_InvalidCookie) {
            GlobalInterfaceTable::Revoke(dwOldCookie);
        } else {
            spunkDirectSite.Reset();
        }
        hr = S_OK;
    }
    return hr;
}

inline HRESULT CWRLObjectWithGITSite::GetSite(REFIID riid, void** ppvSite) {
    *ppvSite = nullptr;
    AcquireSRWLockShared(&_lock);
    HRESULT hr;
    DWORD dwCookie;
    if (_spunkDirectSite.Get()) {
        hr = _spunkDirectSite->QueryInterface(riid, ppvSite);
        dwCookie = 0;
    } else {
        hr = E_FAIL;
        dwCookie = _dwGITCookie;
    }
    ReleaseSRWLockShared(&_lock);
    if (dwCookie) {
        hr = GlobalInterfaceTable::Unmarshal(dwCookie, riid, ppvSite);
    }
    return hr;
}

inline CWRLObjectWithGITSite::~CWRLObjectWithGITSite() {
    if (_dwGITCookie != GlobalInterfaceTable::c_InvalidCookie) {
        GlobalInterfaceTable::Revoke(_dwGITCookie);
        _dwGITCookie = GlobalInterfaceTable::c_InvalidCookie;
    }
}

template <typename T>
Microsoft::WRL::ComPtr<T> CWRLObjectWithGITSite::Site() {
    Microsoft::WRL::ComPtr<T> spSite;
    GetSite(IID_PPV_ARGS(&spSite));
    return spSite;
}

inline Microsoft::WRL::ComPtr<IUnknown> CWRLObjectWithGITSite::SiteUnk() {
    return Site<IUnknown>();
}
