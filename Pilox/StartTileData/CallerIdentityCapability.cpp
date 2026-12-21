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
#include "CallerIdentity.h"
#include "ResultUtils.h"
#include <wil/result_macros.h>

namespace CallerIdentity {
    HRESULT GetImpersonationTokenFromProcess(HANDLE hProcess, DWORD dwExtraTokenAccess, HANDLE* phToken) {
        *phToken = nullptr;
        wil::unique_handle shPrimaryToken;
        HRESULT hr = ResultFromWin32Bool(OpenProcessToken(hProcess, dwExtraTokenAccess, &shPrimaryToken));
        if (SUCCEEDED(hr)) {
            hr = ResultFromWin32Bool(DuplicateTokenEx(shPrimaryToken.get(), TOKEN_IMPERSONATE | TOKEN_QUERY,
                nullptr, SecurityImpersonation, TokenImpersonation, phToken));
        }
        return hr;
    }

    HRESULT CheckCapabilityFromImpersonationToken(HANDLE impersonationToken, const WCHAR* capabilityName,
            bool* capabilityPresent) {
        *capabilityPresent = false;
        BOOLEAN present;
        RETURN_IF_NTSTATUS_FAILED(CapabilityCheck(impersonationToken, capabilityName, &present));
        *capabilityPresent = present != 0;
        return S_OK;
    }

    HRESULT CheckCapabilityFromProcessHandle(HANDLE process, const WCHAR* capabilityName,
            bool* capabilityPresent) {
        *capabilityPresent = false;
        wil::unique_handle impersonationToken;
        RETURN_IF_FAILED(GetImpersonationTokenFromProcess(process,
            TOKEN_DUPLICATE | TOKEN_IMPERSONATE | TOKEN_QUERY, &impersonationToken));
        return CheckCapabilityFromImpersonationToken(impersonationToken.get(), capabilityName,
            capabilityPresent);
    }

    HRESULT CheckCallerCapability(const WCHAR* capabilityName, bool* capabilityPresent) {
        *capabilityPresent = false;
        wil::unique_handle callingProcessHandle;
        RETURN_IF_FAILED(GetCallingProcessHandle(0, RCC_ASSERT_IF_RUNTIMEBROKER, &callingProcessHandle));
        return CheckCapabilityFromProcessHandle(callingProcessHandle.get(), capabilityName,
            capabilityPresent);
    }

    bool IsShellExperienceAppId(const WCHAR* callerAppId) {
        const WCHAR* const c_rgAllowedCallers[] = {
            L"Microsoft.Windows.ShellExperienceHost_cw5n1h2txyewy!App",
            L"Microsoft.Windows.StartMenuExperienceHost_cw5n1h2txyewy!App",
            L"5b04b775-356b-4aa0-aaf8-6491ffea5602_6f5w9sgpe6vgt!WP",
            L"StartAppVS_xbqbv2ksdy6ng!App",
            L"Microsoft.Windows.Cortana_cw5n1h2txyewy!ppleae38af2e007f4358a809ac99a64a67c1",
            L"Microsoft.Cortana_8wekyb3d8bbwe!ppleae38af2e007f4358a809ac99a64a67c1",
            L"HoloShell_cw5n1h2txyewy!HoloShell",
        };
        for (UINT i = 0; i < ARRAYSIZE(c_rgAllowedCallers); ++i) {
            if (CompareStringOrdinal(c_rgAllowedCallers[i], -1, callerAppId, -1, TRUE) == CSTR_EQUAL) {
                return true;
            }
        }
        return false;
    }

    /// The names come from twinui.dll build 14393. That build also called GetCallingProcessHandle and
    /// IsProcessAppContainer. This function was absent from build 19041.
    HRESULT EnsureCallingProcessIsShellExperience() {
        bool isCapabilityPresent;
        if (SUCCEEDED(CheckCallerCapability(L"shellExperience", &isCapabilityPresent))
                && isCapabilityPresent) {
            return S_OK;
        }
        wil::unique_cotaskmem_string spszCallerAppID;
        HRESULT hr = GetCallingProcessAppId(&spszCallerAppID);
        if (SUCCEEDED(hr)) {
            hr = IsShellExperienceAppId(spszCallerAppID.get()) ? S_OK : E_ACCESSDENIED;
        }
        return hr;
    }
}
