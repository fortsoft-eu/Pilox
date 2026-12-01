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

#include "TaskbarConnection.h"
#include "LegacyTray.h"
#include <winrt/Windows.UI.Xaml.h>
#include <vector>

/// Callback that prepares the native thumbnail frame before animation.
using TaskbarPreviewPreparation = HRESULT(*)(void* context,
    const winrt::Windows::UI::Xaml::FrameworkElement& frame);

/// Inspects a native XAML element on its owning taskbar UI thread.
using TaskbarElementInspection = HRESULT(*)(void* context, IUnknown* element, bool prepareOverflow);

/// Installs native taskbar metric and popup hooks and restores them on shutdown.
class TaskbarNativeMetrics {

public:
    TaskbarNativeMetrics() = default;
    ~TaskbarNativeMetrics();
    TaskbarNativeMetrics(const TaskbarNativeMetrics& other) = delete;
    TaskbarNativeMetrics& operator=(const TaskbarNativeMetrics& other) = delete;

    HRESULT Start(HMODULE loadedModule, const TaskbarHookTargets& targets, HMODULE trayModule = nullptr,
        TaskbarPreviewPreparation preparation = nullptr, void* context = nullptr, bool classicVolume = true);
    HRESULT Stop();
    HRESULT WatchElements(TaskbarElementInspection inspection, void* context);
    HRESULT AddElementThread(DWORD threadId);
    void SuspendElements();
    double FrameSize(int size) const;
    double FrameBefore() const;
    double FrameRestored() const;
    TrayPopupStatus PopupStatus(size_t index) const;

private:
    HMODULE module = nullptr;
    HMODULE trayModule = nullptr;
    HMODULE xamlModule = nullptr;
    bool initialized = false;
    bool frameCaptured = false;
    DWORD frameOffset = 0;
    double frameBefore = 0;
    double frameRestored = 0;
    std::vector<void*> hooks;
    LegacyTrayVolumePolicy volumePolicy;

    HRESULT Add(DWORD offset, void* replacement, HMODULE suppliedModule = nullptr, void** original = nullptr);
    HRESULT PrepareTrayPopups(const TaskbarHookTargets& targets);
    HRESULT PrepareThumbnailAnimation(const TaskbarHookTargets& targets,
        TaskbarPreviewPreparation preparation, void* context);
    HRESULT RemoveHooks();
    bool Matches(const TaskbarHookTargets& targets) const;
};
