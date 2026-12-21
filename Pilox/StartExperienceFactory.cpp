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

#include "StartExperienceFactory.h"

/// Retains the original Start-experience factory and rejects a null interface.
HRESULT StartExperienceFactory::RuntimeClassInitialize(IStartExperienceStatics* supplied) {
    inner = supplied;
    if (supplied) {
        return S_OK;
    }
    return E_POINTER;
}

/// Wraps the original current-view Start experience in the compatibility adapter.
HRESULT StartExperienceFactory::GetForCurrentView(IStartExperience** result) {
    Microsoft::WRL::ComPtr<IStartExperience> original;
    HRESULT status = inner->GetForCurrentView(&original);
    if (FAILED(status) || !original) {
        *result = nullptr;
        return status;
    }
    return Microsoft::WRL::MakeAndInitialize<StartExperienceCompatibility>(result, original.Get());
}

/// Wraps the original Start experience returned when no current view exists.
HRESULT StartExperienceFactory::GetIfNoCurrentView(IStartExperience** result) {
    Microsoft::WRL::ComPtr<IStartExperience> original;
    HRESULT status = inner->GetIfNoCurrentView(&original);
    if (FAILED(status) || !original) {
        *result = nullptr;
        return status;
    }
    return Microsoft::WRL::MakeAndInitialize<StartExperienceCompatibility>(result, original.Get());
}

/// Retains the original Start-experience interface and rejects a null interface.
HRESULT StartExperienceCompatibility::RuntimeClassInitialize(IStartExperience* supplied) {
    inner = supplied;
    if (supplied) {
        return S_OK;
    }
    return E_POINTER;
}

/// Forwards background-image processing to the original Start experience.
HRESULT StartExperienceCompatibility::ProcessBackgroundImage(IInspectable* image, int mode, INT64* result) {
    return inner->ProcessBackgroundImage(image, mode, result);
}

/// Returns the Explorer process handle supplied by the original Start experience.
HRESULT StartExperienceCompatibility::get_WaitableExplorerProcessHandle(UINT64* result) {
    return inner->get_WaitableExplorerProcessHandle(result);
}

/// Forwards frequent-application promotion to the original Start experience.
HRESULT StartExperienceCompatibility::PromoteAppsToTopOfFrequentList(IInspectable* apps) {
    return inner->PromoteAppsToTopOfFrequentList(apps);
}

/// Registers an animation handler with the original Start experience.
HRESULT StartExperienceCompatibility::add_GlobalAnimationRequested(IUnknown* handler, INT64* token) {
    return inner->add_GlobalAnimationRequested(handler, token);
}

/// Removes an animation handler from the original Start experience.
HRESULT StartExperienceCompatibility::remove_GlobalAnimationRequested(INT64 token) {
    return inner->remove_GlobalAnimationRequested(token);
}

/// Accepts the compatibility subscription and returns an inert zero event token.
HRESULT StartExperienceCompatibility::add_ShellModeChanged(IUnknown* handler, INT64* token) {
    UNREFERENCED_PARAMETER(handler);
    if (!token) {
        return E_POINTER;
    }
    *token = 0;
    return S_OK;
}

/// Accepts removal of the inert compatibility event subscription.
HRESULT StartExperienceCompatibility::remove_ShellModeChanged(INT64 token) {
    UNREFERENCED_PARAMETER(token);
    return S_OK;
}
