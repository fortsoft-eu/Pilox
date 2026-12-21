/**
 * This is open-source software licensed under the terms of the MIT License.
 *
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
 * Last modified for version 1.4.3.0
 */

#pragma once

#include <windows.h>
#include <inspectable.h>
#include <windows.foundation.h>
#include <unknwn.h>
#include "TaskbarConnection.h"

/// Native tray-popup presenter and click-handler entry points.
using TrayPopupPresenter = HRESULT(*)(HWND owner, const RECT& anchor);
using TrayClickFunction = HRESULT(STDMETHODCALLTYPE*)(void* instance, IInspectable* arguments);

/// Native clock, input-switcher and tray-click argument interfaces.
MIDL_INTERFACE("7A5FCA8A-76B1-44C8-A97C-E7173CCA5F4F")
ILegacyWin32Clock : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Show(HWND owner, RECT * anchor) = 0;
};

MIDL_INTERFACE("B9BC2A50-43C3-41AA-A082-5DB14E184BAE")
ILegacyInputSwitchControl : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Init(int client) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetCallback(IUnknown* callback) = 0;
    virtual HRESULT STDMETHODCALLTYPE ShowInputSwitch(const RECT* anchor) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProfileCount(UINT* count, BOOL* imePresent) = 0;
};

MIDL_INTERFACE("AB1F0C61-8B8C-55C9-BE13-14BDD174BF25")
ITrayIconClickArguments : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_IconId(GUID * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IconId(GUID value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ClickLocation(ABI::Windows::Foundation::Point* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_ClickLocation(ABI::Windows::Foundation::Point value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IconRectLocation(ABI::Windows::Foundation::Rect* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IconRectLocation(ABI::Windows::Foundation::Rect value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsSecondaryAction(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IsSecondaryAction(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsSecondClickOfDoubleClick(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IsSecondClickOfDoubleClick(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Handled(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Handled(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_InputDeviceKind(INT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_InputDeviceKind(INT32 value) = 0;
};

/// Retains a native tray-popup hook, original callback and last invocation status.
struct TrayPopupHookState {
    TrayPopupStatus status{};
    TrayClickFunction original = nullptr;
    TrayClickFunction entry = nullptr;
};

/// Installs and restores the volume-policy registry import used by the native tray popup.
class LegacyTrayVolumePolicy {

public:
    LegacyTrayVolumePolicy() = default;
    ~LegacyTrayVolumePolicy();
    LegacyTrayVolumePolicy(const LegacyTrayVolumePolicy& other) = delete;
    LegacyTrayVolumePolicy& operator=(const LegacyTrayVolumePolicy& other) = delete;
    HRESULT Start(bool classic);
    HRESULT Stop();

private:
    HMODULE module = nullptr;
    void** slot = nullptr;
    void* original = nullptr;
};

/// Native tray popup presentation, anchoring and pointer routing.
HRESULT ShowLegacyTrayClock(HWND owner, const RECT& anchor);
void RegisterLegacyClockPointer(bool enabled);
HRESULT ConsumeLegacyClockPointer(IInspectable* arguments);
HRESULT ShowLegacyTrayBattery(HWND owner, const RECT& anchor);
HRESULT ShowLegacyNetworkConnections(HWND owner, const RECT& anchor);

RECT CalculateLegacyInputAnchor(const RECT& icon, const RECT& taskbar, const RECT& monitor, UINT dpi,
    UINT profiles);

HRESULT CalculateTrayPopupAnchor(const ABI::Windows::Foundation::Rect& rectangle, const POINT& origin,
    UINT dpi, RECT& anchor);

HRESULT RouteTrayPopupClick(HWND owner, IInspectable* arguments, TrayPopupPresenter presenter);
HRESULT PrepareLegacyInputSwitcher();
HRESULT ShowLegacyInputSwitcher(HWND owner, const RECT& anchor);
void CloseLegacyInputSwitcher();
void ResetLegacyClockPointerOwners();
HRESULT ShowLegacyTrayVolume(HWND owner, const RECT& anchor);
bool HandleLegacyTrayVolumeQuery(HWND owner, const COPYDATASTRUCT* packet, LRESULT& result);
