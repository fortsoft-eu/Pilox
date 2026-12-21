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

#include <Windows.System.h>
#include <Windows.System.Internal.h>
#include "ConstrainedImpersonationUtil.h"
#include "UserModelTokenHelpers.h"

EXTERN_C_START

ROAPI _Check_return_ HRESULT WINAPI RoGetActivationFactoryAsUser(_In_ HSTRING activatableClassId,
    _In_ UINT64 userContext, _In_ REFIID iid, _COM_Outptr_ void** factory);

EXTERN_C_END

namespace Windows::Foundation {

    template <typename T>
    HRESULT GetActivationFactoryAsUser(HSTRING activatableClassId, ABI::Windows::System::IUser* user,
            T** factory) {
        *factory = nullptr;
        if (user != nullptr) {
            ConstrainedImpersonateLoggedOnUser impersonator(user);
            wil::unique_handle impersonationHandle;
            RETURN_IF_FAILED(impersonator.DuplicateImpersonationToken(&impersonationHandle)); // 81
            wil::unique_hlocal tokenUser;
            RETURN_IF_FAILED(GetTokenInformationHelper(impersonationHandle.get(), TokenUser, &tokenUser));
            RETURN_IF_FAILED(AddUserToProcessObject(static_cast<TOKEN_USER*>(tokenUser.get())->User.Sid));
            Microsoft::WRL::ComPtr<ABI::Windows::System::Internal::ISignInStateManager> signinMgr;
            RETURN_IF_FAILED(GetActivationFactory(Microsoft::WRL::Wrappers::HStringReference(
                RuntimeClass_Windows_System_Internal_UserManager).Get(), &signinMgr)); // 90
            UINT64 userContext;
            RETURN_IF_FAILED(signinMgr->GetHandleForUser(user, &userContext)); // 93
            RETURN_IF_FAILED(RoGetActivationFactoryAsUser(activatableClassId, userContext,
                IID_PPV_ARGS(factory))); // 95
        } else {
            RETURN_IF_FAILED(RoGetActivationFactory(activatableClassId, IID_PPV_ARGS(factory))); // 99
        }
        return S_OK;
    }
}
