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
 * Last modified for version 1.0.0.0
 */

#pragma once

#include "StartMenuHook.h"
#include <wrl.h>

/// Provides the native Start experience activation factory.
class StartExperienceFactory final
        : public Microsoft::WRL::RuntimeClass<
        Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRtClassicComMix>, IStartExperienceStatics> {
    InspectableClass(L"Windows.Internal.Shell.StartUI.StartExperience", BaseTrust);

public:
    HRESULT RuntimeClassInitialize(IStartExperienceStatics* supplied);
    HRESULT STDMETHODCALLTYPE GetForCurrentView(IStartExperience** result) override;
    HRESULT STDMETHODCALLTYPE GetIfNoCurrentView(IStartExperience** result) override;

private:
    Microsoft::WRL::ComPtr<IStartExperienceStatics> inner;
};

/// Adapts Start experience activation to the replacement implementation.
class StartExperienceCompatibility final
        : public Microsoft::WRL::RuntimeClass<
        Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRtClassicComMix>, IStartExperience> {
    InspectableClass(L"Windows.Internal.Shell.StartUI.StartExperience", BaseTrust);

public:
    HRESULT RuntimeClassInitialize(IStartExperience* supplied);
    HRESULT STDMETHODCALLTYPE ProcessBackgroundImage(IInspectable* image, int mode, INT64* result) override;
    HRESULT STDMETHODCALLTYPE get_WaitableExplorerProcessHandle(UINT64* result) override;
    HRESULT STDMETHODCALLTYPE PromoteAppsToTopOfFrequentList(IInspectable* apps) override;
    HRESULT STDMETHODCALLTYPE add_GlobalAnimationRequested(IUnknown* handler, INT64* token) override;
    HRESULT STDMETHODCALLTYPE remove_GlobalAnimationRequested(INT64 token) override;
    HRESULT STDMETHODCALLTYPE add_ShellModeChanged(IUnknown* handler, INT64* token) override;
    HRESULT STDMETHODCALLTYPE remove_ShellModeChanged(INT64 token) override;

private:
    Microsoft::WRL::ComPtr<IStartExperience> inner;
};
