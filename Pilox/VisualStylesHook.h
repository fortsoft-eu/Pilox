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
 * Last modified for version 1.2.0.0
 */

#pragma once

#include <windows.h>
#include <atomic>

/// Defines stable message and window-property names shared by visual-style integrations.
constexpr wchar_t WindowHeaderStyleProperty[] = L"Pilox.WindowHeader.Style";
constexpr wchar_t WindowHeaderAppliedProperty[] = L"Pilox.WindowHeader.Applied";
constexpr wchar_t WindowHeaderErrorProperty[] = L"Pilox.WindowHeader.Error";
constexpr wchar_t VisualStylesEnabledProperty[] = L"Pilox.VisualStyles.Enabled";
constexpr wchar_t VisualStylesHostProperty[] = L"Pilox.VisualStyles.Host";
constexpr wchar_t VisualStylesAppliedProperty[] = L"Pilox.VisualStyles.Applied";
constexpr wchar_t VisualStylesErrorProperty[] = L"Pilox.VisualStyles.Error";
constexpr wchar_t VisualStylesErrorStageProperty[] = L"Pilox.VisualStyles.ErrorStage";
constexpr wchar_t VisualStylesRefreshMessage[] = L"Pilox.VisualStyles.Refresh";
constexpr wchar_t VisualStylesHostProcessFormat[] = L"Pilox.VisualStyles.Host.%u";
constexpr wchar_t VisualStylesWindowOverrideProperty[] = L"Pilox.VisualStyles.WindowOverride";
constexpr wchar_t VisualStylesRefreshPendingProperty[] = L"Pilox.VisualStyles.RefreshPending";
constexpr wchar_t VisualStylesFrameOverrideProperty[] = L"Pilox.VisualStyles.FrameOverride";
constexpr wchar_t VisualStylesControlColorsProperty[] = L"Pilox.VisualStyles.ControlColors";
constexpr wchar_t ControlColorsAttachedProperty[] = L"Pilox.ControlColors.Attached";
constexpr wchar_t DotFilesEnabledProperty[] = L"Pilox.DotFiles.Enabled";
constexpr wchar_t DotFilesErrorProperty[] = L"Pilox.DotFiles.Error";

/// Dot-file hook refresh and window lifetime notification.
HRESULT UpdateDotFilesHooks(HWND owner);
void DotFilesWindowDestroyed(HWND window);

/// Counts live window states while a process holds its releasable hook-module reference.
extern std::atomic<LONG> VisualStylesWindowStates;

/// Keeps shutdown from releasing the hook module while a native callback is executing.
class VisualStylesCallback {

public:
    VisualStylesCallback();
    ~VisualStylesCallback();
    VisualStylesCallback(const VisualStylesCallback& other) = delete;
    VisualStylesCallback& operator=(const VisualStylesCallback& other) = delete;
};

/// Retains the hook module until its host exits and all local hooks and window states are removed.
HRESULT RetainVisualStylesHook(HWND owner);

/// Returns the process-local message used to remove window subclasses on their owning threads.
UINT VisualStylesDetachMessage();
