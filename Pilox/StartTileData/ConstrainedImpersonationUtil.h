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

#include "usermgr.h"

class ConstrainedImpersonateLoggedOnUser {

public:
    ConstrainedImpersonateLoggedOnUser(ABI::Windows::System::IUser* userObject)
            : m_impersonating(false),
            m_userObject(userObject),
            m_contextToken(0) {}

    ConstrainedImpersonateLoggedOnUser(const ConstrainedImpersonateLoggedOnUser&) = delete;

    ~ConstrainedImpersonateLoggedOnUser() {
        Revert();
    }

    void Revert() {
        if (m_impersonating) {
            FAIL_FAST_IF_WIN32_BOOL_FALSE(RevertToSelf()); // 73
            m_impersonating = false;
        }
    }

    HRESULT DuplicateImpersonationToken(HANDLE* pImpersonationToken) {
        *pImpersonationToken = nullptr;
        RETURN_IF_FAILED(GenerateImpersonationToken()); // 86
        if (m_userTokenHandle.is_valid()) {
            RETURN_IF_WIN32_BOOL_FALSE(DuplicateHandle(GetCurrentProcess(), m_userTokenHandle.get(),
                GetCurrentProcess(), pImpersonationToken, 0, FALSE, DUPLICATE_SAME_ACCESS)); // 91
        }
        return S_OK;
    }

    ConstrainedImpersonateLoggedOnUser& operator=(const ConstrainedImpersonateLoggedOnUser&) = delete;

private:
    HRESULT GenerateImpersonationToken() {
        if (m_userObject != nullptr && !m_userTokenHandle.is_valid()) {
            Microsoft::WRL::ComPtr<ABI::Windows::System::Internal::ISignInStateManager> factory;
            RETURN_IF_FAILED(Windows::Foundation::GetActivationFactory(Microsoft::WRL::Wrappers::
                HStringReference(RuntimeClass_Windows_System_Internal_UserManager).Get(), &factory)); // 129
            RETURN_IF_FAILED(factory->GetHandleForUser(m_userObject.Get(), &m_contextToken)); // 131
            RETURN_IF_FAILED(UMgrGetConstrainedUserToken(nullptr, m_contextToken, nullptr,
                &m_userTokenHandle)); // 133
        }
        return S_OK;
    }

    bool m_impersonating;
    wil::unique_handle m_userTokenHandle;
    Microsoft::WRL::ComPtr<ABI::Windows::System::IUser> m_userObject;
    UINT64 m_contextToken;
};
