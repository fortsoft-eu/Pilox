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

#include <windows.h>
#undef GetCurrentTime
#include <winrt/Windows.UI.Xaml.h>
#include <string>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <xamlom.h>
#include <winrt/Windows.UI.Composition.h>
#include <memory>
#include <uxtheme.h>

class TaskbarStyleChanges;

/// Tracks and restores the thumbnail panel sizing and placement.
class TaskbarThumbnailPlacement : public std::enable_shared_from_this<TaskbarThumbnailPlacement> {

public:
    TaskbarThumbnailPlacement(const winrt::Windows::UI::Xaml::FrameworkElement& frame,
        const winrt::Windows::UI::Xaml::FrameworkElement& background);
    void Attach();
    HRESULT Detach();
    bool Matches(const winrt::Windows::UI::Xaml::FrameworkElement& frame,
        const winrt::Windows::UI::Xaml::FrameworkElement& background) const;

private:
    winrt::Windows::UI::Xaml::FrameworkElement frame{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement background{ nullptr };
    winrt::Windows::UI::Composition::ImplicitAnimationCollection transitions{ nullptr };
    winrt::event_token sizeToken{};
    int64_t positionToken = 0;
    double anchor = 0;
    HRESULT error = S_OK;
    bool attached = false;
    bool updating = false;
    bool anchored = false;

    void ReadAnchor();
    void Update();
    void ClearTransitions();
    void PositionChanged(const winrt::Windows::UI::Xaml::DependencyObject& sender,
        const winrt::Windows::UI::Xaml::DependencyProperty& property);
    void SizeChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::SizeChangedEventArgs& arguments);
};

/// Stores native thumbnail dimensions, insets and caption fonts.
struct TaskbarThumbnailMetrics {
    LOGFONTW font{};
    MARGINS margins{};
    SIZE close{};
    COLORREF border = 0;
    int borderAlpha = 0;
};

/// Native thumbnail detection, appearance and metric functions.
bool IsTaskbarThumbnailType(const winrt::hstring& type);
bool IsTaskbarThumbnailBackground(const std::wstring& name);
bool IsTaskbarThumbnailElement(const winrt::Windows::UI::Xaml::FrameworkElement& element);

void ApplyTaskbarThumbnailElement(TaskbarStyleChanges& changes, InstanceHandle handle,
    const std::wstring& type, const std::wstring& name,
    const winrt::Windows::UI::Xaml::FrameworkElement& element);

void RefreshTaskbarThumbnailFont(const winrt::Windows::UI::Xaml::Controls::TextBlock& label,
    const winrt::Windows::UI::Xaml::DependencyProperty& property);

winrt::Windows::Foundation::IInspectable TaskbarThumbnailFrameValue(
    const winrt::Windows::UI::Xaml::FrameworkElement& element,
    const winrt::Windows::UI::Xaml::DependencyProperty& property);

HRESULT ReadTaskbarThumbnailMetrics(UINT dpi, bool light, TaskbarThumbnailMetrics& metrics);
