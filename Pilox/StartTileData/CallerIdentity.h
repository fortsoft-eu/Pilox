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

enum RUNTIMEBROKER_CALLERIDENTITY_CHECK {
    RCC_ASSERT_IF_RUNTIMEBROKER,
    RCC_FAIL_IF_RUNTIMEBROKER,
    RCC_ALLOW_IF_RUNTIMEBROKER,
};

enum PROCESS_UICONTEXT {
    PROCESS_UICONTEXT_DESKTOP = 0,
    PROCESS_UICONTEXT_IMMERSIVE = 1,
    PROCESS_UICONTEXT_IMMERSIVE_BROKER = 2,
    PROCESS_UICONTEXT_IMMERSIVE_BROWSER = 3,
};

enum PROCESS_UI_FLAGS {
    PROCESS_UIF_NONE = 0,
    PROCESS_UIF_AUTHORING_MODE = 0x1,
    PROCESS_UIF_RESTRICTIONS_DISABLED = 0x2,
};

DEFINE_ENUM_FLAG_OPERATORS(PROCESS_UI_FLAGS);

struct PROCESS_UICONTEXT_INFORMATION {
    PROCESS_UICONTEXT processUIContext;
    PROCESS_UI_FLAGS flags;
};

typedef void* HSTATE;

EXTERN_C DECLSPEC_IMPORT HRESULT WINAPI CapabilityCheck(HANDLE token, const WCHAR* capability,
    BOOLEAN* result);
EXTERN_C WINUSERAPI BOOL WINAPI GetProcessUIContextInformation(HANDLE hProcess,
    PROCESS_UICONTEXT_INFORMATION* pProcessUIContextInformation);
EXTERN_C WINBASEAPI HSTATE WINAPI OpenStateExplicit(HANDLE userToken, const WCHAR* packageFamilyName);
EXTERN_C WINBASEAPI BOOL WINAPI GetSystemAppDataKey(HSTATE, HKEY*, const WCHAR*, UINT*);

namespace CallerIdentity {
    HRESULT GetCallingProcessHandle(DWORD dwProcessAccessFlags,
        RUNTIMEBROKER_CALLERIDENTITY_CHECK runtimeBrokerCheck, HANDLE* phProcess);
    HRESULT GetCallingProcessId(RUNTIMEBROKER_CALLERIDENTITY_CHECK runtimeBrokerCheck, DWORD* pdwProcess);
    HRESULT GetCallingProcessType(PROCESS_UICONTEXT* pProcessUIContext);
    HRESULT GetProcessAppId(HANDLE hProcess, WCHAR** ppszAppId);
    HRESULT GetCallingProcessAppId(WCHAR** ppszAppId);
    HRESULT IsProcessAppContainer(HANDLE hProcess, bool* pfAppContainer);

    HRESULT GetStateHandle(const WCHAR* pszPackageFamilyName, HSTATE* phState);
    HRESULT GetStateRegKey(HANDLE hState, const WCHAR* pszSubKey, REGSAM samDesired, HKEY* phKey);

    HRESULT GetImpersonationTokenFromProcess(HANDLE hProcess, DWORD dwExtraTokenAccess, HANDLE* phToken);
    HRESULT CheckCapabilityFromImpersonationToken(HANDLE impersonationToken, const WCHAR* capabilityName,
        bool* capabilityPresent);
    HRESULT CheckCapabilityFromProcessHandle(HANDLE process, const WCHAR* capabilityName,
        bool* capabilityPresent);
    HRESULT CheckCallerCapability(const WCHAR* capabilityName, bool* capabilityPresent);
    bool IsShellExperienceAppId(const WCHAR* callerAppId);
    HRESULT EnsureCallingProcessIsShellExperience();
}
