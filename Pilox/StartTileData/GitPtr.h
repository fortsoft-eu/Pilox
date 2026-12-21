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

#include <wrl/client.h>

template <typename T>
class GitPtrSupportsAgile {

public:
    GitPtrSupportsAgile() {}

    GitPtrSupportsAgile(const GitPtrSupportsAgile&) = default;
    GitPtrSupportsAgile(GitPtrSupportsAgile&&) noexcept = default;

    GitPtrSupportsAgile& operator=(const GitPtrSupportsAgile&) = default;
    GitPtrSupportsAgile& operator=(GitPtrSupportsAgile&&) noexcept = default;

    template <typename TInterface>
    HRESULT Initialize(TInterface* ptr) {
        Revoke();
        HRESULT hr = S_OK;
        if (ptr) {
            Microsoft::WRL::ComPtr<IAgileReference> spAgileReference;
            hr = RoGetAgileReference(AGILEREFERENCE_DEFAULT, __uuidof(TInterface), ptr, &spAgileReference);
            if (SUCCEEDED(hr)) {
                _spAgileReference.Swap(spAgileReference);
            }
        }
        return hr;
    }

    bool IsInitialized() const {
        return _spAgileReference.Get() != nullptr;
    }

    HRESULT CopyLocal(REFIID riid, void** ptr) {
        HRESULT hr;
        Microsoft::WRL::ComPtr<IAgileReference> spAgileReference = _spAgileReference;
        if (spAgileReference.Get()) {
            hr = spAgileReference->Resolve(riid, ptr);
        } else {
            hr = E_INVALIDARG;
            *ptr = nullptr;
        }
        return hr;
    }

    template <typename TDest>
    HRESULT CopyLocal(TDest** ptr) {
        return CopyLocal(__uuidof(TDest), reinterpret_cast<void**>(ptr));
    }

    HRESULT Revoke() {
        _spAgileReference.Reset();
        return S_OK;
    }

protected:
    Microsoft::WRL::ComPtr<IAgileReference> _spAgileReference;
};
