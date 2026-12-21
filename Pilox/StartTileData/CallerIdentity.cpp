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
#include "AutoSysAppId.h"
#include "ResultUtils.h"
#include "memsafe.h"
#include <Unknwn.h>
#include <wil/result_macros.h>

MIDL_INTERFACE("68c6a1b9-de39-42c3-8d28-bf40a5126541")
ICallingProcessInfo : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE OpenCallerProcessHandle(DWORD desiredAccess,
        HANDLE* callerProcessHandle) = 0;
};

namespace CallerIdentity {

    static DWORD g_dwRuntimeBrokerProcessId = DWORD_MAX;
    static bool g_fRuntimeBrokerProcessIdInitialize;

    static void EnsureRuntimeBrokerPID() {
        if (g_fRuntimeBrokerProcessIdInitialize) {
            return;
        }
        HANDLE dwProcessId = GetCurrentProcess();
        WCHAR szImageName[260];
        DWORD dwSize = ARRAYSIZE(szImageName);
        BOOL queried = QueryFullProcessImageNameW(dwProcessId, 0, szImageName, &dwSize);
        if (SUCCEEDED(ResultFromWin32Bool(queried))) {
            WCHAR szExpandedPath[260];
            DWORD expanded = ExpandEnvironmentStringsW(L"%SystemRoot%\\System32\\RuntimeBroker.exe",
                szExpandedPath, ARRAYSIZE(szExpandedPath));
            if (expanded) {
                if (CompareStringOrdinal(szImageName, -1, szExpandedPath, -1, TRUE) == CSTR_EQUAL) {
                    g_dwRuntimeBrokerProcessId = GetProcessId(dwProcessId);
                }
            }
        }
        g_fRuntimeBrokerProcessIdInitialize = true;
    }

    HRESULT GetCallingProcessHandle(DWORD dwProcessAccessFlags,
            RUNTIMEBROKER_CALLERIDENTITY_CHECK runtimeBrokerCheck, HANDLE* phProcess) {
        *phProcess = nullptr;
        Microsoft::WRL::ComPtr<ICallingProcessInfo> spCallingProcessInfo;
        HRESULT hr = CoGetCallContext(IID_PPV_ARGS(&spCallingProcessInfo));
        if (FAILED(hr)) {
            RETURN_HR_IF(hr, hr != RPC_E_CALL_COMPLETE);
            *phProcess = GetCurrentProcess();
        } else {
            hr = spCallingProcessInfo->OpenCallerProcessHandle(dwProcessAccessFlags, phProcess);
            if (FAILED(hr)) {
                return hr;
            }
        }
        if (runtimeBrokerCheck == RCC_FAIL_IF_RUNTIMEBROKER) {
            EnsureRuntimeBrokerPID();
            if (GetProcessId(*phProcess) == g_dwRuntimeBrokerProcessId) {
                CloseHandle(*phProcess);
                *phProcess = nullptr;
                return E_FAIL;
            }
        }
        return S_OK;
    }

    HRESULT GetCallingProcessId(RUNTIMEBROKER_CALLERIDENTITY_CHECK runtimeBrokerCheck, DWORD* pdwProcess) {
        wil::unique_handle shProcess;
        HRESULT hr = GetCallingProcessHandle(PROCESS_QUERY_LIMITED_INFORMATION, runtimeBrokerCheck,
            shProcess.put());
        if (SUCCEEDED(hr)) {
            *pdwProcess = GetProcessId(shProcess.get());
        }
        return hr;
    }

    HRESULT GetCallingProcessType(PROCESS_UICONTEXT* pProcessUIContext) {
        HANDLE hProcess;
        HRESULT hr = GetCallingProcessHandle(PROCESS_QUERY_LIMITED_INFORMATION, RCC_ASSERT_IF_RUNTIMEBROKER,
            &hProcess);
        if (SUCCEEDED(hr)) {
            hr = S_OK;
        }
        if (hr == RPC_E_CALL_COMPLETE) {
            hProcess = GetCurrentProcess();
            hr = S_OK;
        }
        if (SUCCEEDED(hr)) {
            PROCESS_UICONTEXT_INFORMATION uicontextInfo;
            if (GetProcessUIContextInformation(hProcess, &uicontextInfo)) {
                hr = S_OK;
                *pProcessUIContext = uicontextInfo.processUIContext;
            } else {
                hr = HRESULT_FROM_WIN32(ERROR_INVALID_HANDLE);
            }
            CloseHandle(hProcess);
        }
        return hr;
    }

    HRESULT GetProcessAppId(HANDLE hProcess, WCHAR** ppszAppId) {
        *ppszAppId = nullptr;
        ARI::ProcessToken::AutoSysAppId appId;
        HRESULT hr = HRESULT_FROM_WIN32(appId.OpenProcess(hProcess));
        if (hr != E_NOT_SET && hr != E_ACCESSDENIED) {
            RETURN_IF_FAILED(hr);
            UINT cchAppId;
            LSTATUS status = appId.GetAppUserModelId(0, &cchAppId, nullptr);
            RETURN_HR_IF(E_UNEXPECTED, status != ERROR_INSUFFICIENT_BUFFER);
            wil::unique_cotaskmem_string spszAppId;
            RETURN_IF_FAILED(CoAllocStringLen(nullptr, cchAppId, &spszAppId));
            RETURN_IF_WIN32_ERROR(appId.GetAppUserModelId(cchAppId, &cchAppId, spszAppId.get()));
            hr = S_OK;
            *ppszAppId = spszAppId.release();
        }
        return hr;
    }

    HRESULT GetCallingProcessAppId(WCHAR** ppszAppId) {
        *ppszAppId = nullptr;
        wil::unique_handle shProcess;
        HRESULT hr = GetCallingProcessHandle(PROCESS_QUERY_LIMITED_INFORMATION, RCC_FAIL_IF_RUNTIMEBROKER,
            &shProcess);
        if (SUCCEEDED(hr)) {
            hr = GetProcessAppId(shProcess.get(), ppszAppId);
            if (hr != E_NOT_SET && hr != E_ACCESSDENIED) {
                RETURN_IF_FAILED(hr);
                hr = S_OK;
            }
        }
        return hr;
    }

    HRESULT GetStateHandle(const WCHAR* pszPackageFamilyName, HSTATE* phState) {
        *phState = OpenStateExplicit(GetCurrentThreadEffectiveToken(), pszPackageFamilyName);
        return ResultFromWin32Bool(*phState != nullptr);
    }

    HRESULT GetStateRegKey(HANDLE hState, const WCHAR* pszSubKey, REGSAM samDesired, HKEY* phKey) {
        *phKey = nullptr;
        HRESULT hr;
        UINT cch = 0;
        if (GetSystemAppDataKey(hState, nullptr, nullptr, &cch)) {
            hr = E_UNEXPECTED;
        } else {
            hr = ResultFromKnownLastError();
            if (hr == HRESULT_FROM_WIN32(ERROR_INSUFFICIENT_BUFFER) && cch) {
                wil::unique_cotaskmem_string spszAppKey;
                hr = CoAllocStringLen(nullptr, cch, &spszAppKey);
                if (SUCCEEDED(hr)) {
                    wil::unique_hkey shKeyRoot;
                    hr = ResultFromWin32Bool(GetSystemAppDataKey(hState, &shKeyRoot, spszAppKey.get(), &cch));
                    if (SUCCEEDED(hr)) {
                        if (pszSubKey) {
                            wil::unique_hkey shKeyBase;
                            hr = HRESULT_FROM_WIN32(RegOpenKeyExW(shKeyRoot.get(), spszAppKey.get(), 0,
                                KEY_READ | KEY_WRITE, &shKeyBase));
                            if (SUCCEEDED(hr)) {
                                hr = HRESULT_FROM_WIN32(RegCreateKeyExW(shKeyBase.get(), pszSubKey, 0,
                                    nullptr, 0, samDesired, nullptr, phKey, nullptr));
                            }
                        } else {
                            hr = HRESULT_FROM_WIN32(RegOpenKeyExW(shKeyRoot.get(), spszAppKey.get(), 0,
                                samDesired, phKey));
                        }
                    }
                }
            }
        }
        return hr;
    }

    HRESULT IsProcessAppContainer(HANDLE hProcess, bool* pfAppContainer) {
        *pfAppContainer = false;
        wil::unique_handle shToken;
        HRESULT hr = HRESULT_FROM_WIN32(ARI::ProcessToken::SysAppId::OpenTokenForProcess(hProcess, &shToken));
        if (SUCCEEDED(hr)) {
            BOOL IsAppContainer = FALSE;
            DWORD cbToken;
            hr = ResultFromWin32Bool(GetTokenInformation(shToken.get(), TokenIsAppContainer, &IsAppContainer,
                sizeof(IsAppContainer), &cbToken));
            if (SUCCEEDED(hr)) {
                *pfAppContainer = IsAppContainer != 0;
            }
        }
        return hr;
    }
}
