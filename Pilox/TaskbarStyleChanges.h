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
 * Last modified for version 1.4.2.0
 */

#pragma once

#include <windows.h>
#undef GetCurrentTime
#include "TaskbarModel.h"
#include "TaskbarThumbnailStyling.h"
#include <string>
#include <vector>
#include <winrt/Windows.UI.Core.h>
#include <atomic>
#include <memory>
#include <map>

/// Owns the original XAML values and subscriptions needed to restore taskbar changes.
class TaskbarStyleChanges {

public:
    HRESULT Apply(InstanceHandle handle, const std::wstring& type, const std::wstring& name,
        const winrt::Windows::Foundation::IInspectable& value);
    bool OverrideProperty(InstanceHandle handle, const winrt::Windows::UI::Xaml::DependencyObject& object,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value, bool preserveTemplate = false);
    void RestoreProperty(InstanceHandle handle, const winrt::Windows::UI::Xaml::DependencyObject& object,
        const winrt::Windows::UI::Xaml::DependencyProperty& property);
    void RestoreObject(InstanceHandle handle, const winrt::Windows::UI::Xaml::DependencyObject& object);
    HRESULT Restore();
    HRESULT RefreshFonts();
    HRESULT CompleteLayout();
    HRESULT Remove(InstanceHandle handle);
    size_t Count() const;
    const wchar_t* Diagnostic() const;

private:
    std::vector<TaskbarPropertyChange> changes;
    std::vector<TaskbarTrayChange> trays;
    std::vector<TaskbarBaselineChange> baselines;
    std::vector<TaskbarSizingChange> sizes;
    std::vector<TaskbarButtonIconChange> icons;
    std::vector<TaskbarStartChange> startIcons;
    std::vector<TaskbarOverflowChange> overflows;
    std::vector<TaskbarButtonAppearanceChange> appearances;
    std::vector<std::pair<InstanceHandle, winrt::Windows::UI::Xaml::Controls::TextBlock>> clocks;
    std::vector<std::pair<InstanceHandle, winrt::Windows::UI::Xaml::FrameworkElement>> thumbnailFrames;
    std::vector<std::pair<InstanceHandle, std::shared_ptr<TaskbarThumbnailPlacement>>> thumbnailPlacements;

    std::wstring diagnostic;

    void RecordThumbnailFrame(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyThumbnailFrameChildren(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::DependencyObject& parent, int depth);
    void ApplyThumbnailAncestors(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyThumbnailPlacement(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    HRESULT DetachThumbnailPlacements(InstanceHandle handle, bool all);
    void ApplyStart(InstanceHandle handle, const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyButtonAppearance(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    HRESULT DetachButtonAppearances(InstanceHandle handle, bool all);
    void ApplyButtonIcon(InstanceHandle handle, const winrt::Windows::UI::Xaml::Controls::Image& image);
    HRESULT DetachButtonIcons(InstanceHandle handle, bool all);
    void ApplyButton(InstanceHandle handle, const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyContent(InstanceHandle handle, const std::wstring& name,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyFrameGeometry(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyTray(InstanceHandle handle, const winrt::Windows::UI::Xaml::FrameworkElement& element);
    HRESULT DetachTrays(InstanceHandle handle, bool all);
    void ApplyBaseline(InstanceHandle handle, const winrt::Windows::UI::Xaml::Controls::TextBlock& label);
    void RecordClock(InstanceHandle handle, const winrt::Windows::UI::Xaml::Controls::TextBlock& clock);
    HRESULT DetachBaselines(InstanceHandle handle, bool all);
    void ApplyButtonWidth(InstanceHandle handle, const winrt::Windows::UI::Xaml::Controls::Grid& panel);
    HRESULT DetachButtonWidths(InstanceHandle handle, bool all);
    void AlignStartIcon(InstanceHandle handle, const winrt::Windows::UI::Xaml::FrameworkElement& icon);
    HRESULT DetachStartIcons(InstanceHandle handle, bool all);
    void ApplyOverflow(InstanceHandle handle, const std::wstring& type, const std::wstring& name,
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyOverflowGrid(InstanceHandle handle, const winrt::Windows::UI::Xaml::Controls::WrapGrid& grid);
    HRESULT DetachOverflows(InstanceHandle handle, bool all);
    static void RestoreChange(const TaskbarPropertyChange& change);
};

/// Records the removable observation of one native XAML element.
struct TaskbarNativeElement {
    winrt::weak_ref<winrt::Windows::UI::Xaml::FrameworkElement> element;
    winrt::event_token unloaded{};
};

/// Maintains the taskbar visual-tree session and dispatches UI-thread changes.
class TaskbarUiSession : public std::enable_shared_from_this<TaskbarUiSession> {

public:
    explicit TaskbarUiSession(const winrt::Windows::UI::Core::CoreDispatcher& dispatcher);
    ~TaskbarUiSession();
    TaskbarUiSession(const TaskbarUiSession& other) = delete;
    TaskbarUiSession& operator=(const TaskbarUiSession& other) = delete;

    HRESULT Apply(InstanceHandle handle, const std::wstring& type, const std::wstring& name,
        const winrt::Windows::Foundation::IInspectable& value);
    HRESULT Remove(InstanceHandle handle);
    HRESULT ObserveNative(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    HRESULT QueueRestore();
    HRESULT QueueFontRefresh();
    HRESULT QueueTrayInitialization();
    HRESULT WaitForRestore();
    HRESULT WaitForApply();
    HRESULT FlushPending(const winrt::Windows::UI::Xaml::FrameworkElement& frame);
    size_t Count() const;
    const wchar_t* Diagnostic() const;

private:
    HANDLE restored = nullptr;
    HANDLE applied = nullptr;
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{ nullptr };
    TaskbarStyleChanges changes;
    std::map<InstanceHandle, TaskbarNativeElement> nativeElements;
    std::atomic<HRESULT> restoreResult{ E_PENDING };
    std::vector<TaskbarPendingElement> pending;
    HRESULT pendingResult = S_OK;
    std::wstring pendingDiagnostic;
    bool applyQueued = false;

    bool active = true;

    void RestoreOnThread();
    void NativeElementUnloaded(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments);
    void ApplyPendingOnThread();
    void CompleteApplyOnThread();
    void RefreshFontsOnThread();
    void PrepareTrayOnThread() const;
};
