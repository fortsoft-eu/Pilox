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
 * Last modified for version 1.0.0.0
 */

#pragma once

#include <Windows.h>
#include <wrl/client.h>

class AgileGitPtr {

public:
    HRESULT Initialize(AgileReferenceOptions aro, REFIID riid, IUnknown* punk) {
        HRESULT hr = S_OK;
        Microsoft::WRL::ComPtr<IAgileReference> newRef;
        if (punk)
            hr = RoGetAgileReference(aro, riid, punk, newRef.ReleaseAndGetAddressOf());
        newRef.Swap(m_agileRef);
        return hr;
    }
    bool IsInitialized() const {
        return m_agileRef.Get() != nullptr;
    }
    HRESULT CopyLocal(REFIID riid, void** ppv) const {
        if (!IsInitialized()) {
            *ppv = nullptr;
            return E_INVALIDARG;
        }
        return m_agileRef.CopyTo(riid, (IUnknown**)ppv);
    }
    template <typename T>
    HRESULT CopyLocal(Microsoft::WRL::Details::ComPtrRef<Microsoft::WRL::ComPtr<T>> ptr) const {
        return CopyLocal(__uuidof(T), ptr);
    }
    HRESULT Revoke() {
        m_agileRef.Swap(nullptr);
        return S_OK;
    }
    Microsoft::WRL::AgileRef m_agileRef;
};
