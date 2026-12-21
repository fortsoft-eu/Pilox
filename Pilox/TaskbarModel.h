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
#undef GetCurrentTime
#include <inspectable.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <xamlom.h>
#include <winrt/Windows.Foundation.h>
#include <string>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <memory>
#include <vector>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

/// Forward declarations of taskbar visual-state owners.
class TaskbarButtonAppearance;
class TaskbarButtonIcon;
class TaskbarButtonSizing;
class TaskbarOverflowLayout;
class TaskbarStartIconAlignment;
class TaskbarTemplateProperty;
class TaskbarTextBaseline;
class TaskbarTrayAlignment;
class TaskbarTrayLayout;

/// Native tray icon data-model interfaces.
MIDL_INTERFACE("87E53D34-BC57-586D-B433-C0FD65B66185")
INativeTrayIconViewModel : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Configuration(IInspectable * *value) = 0;
};

MIDL_INTERFACE("E1EBD49A-19BB-5174-AF4E-FF2662855FF3")
INativeTrayIconConfiguration : public IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_DataModel(IInspectable * *value) = 0;
};

MIDL_INTERFACE("674E739C-2B45-5B69-8666-D799947F767F")
INativeTrayPowerDataModel : public IInspectable {};

MIDL_INTERFACE("BD97CEA0-77E4-596B-A51A-FCE3B1869B92")
INativeTrayNetworkDataModel : public IInspectable {};

MIDL_INTERFACE("1390A751-349B-594D-8FDD-0FED2E8BC5F3")
INativeTrayVolumeDataModel : public IInspectable {};

/// Identifies the shell data model represented by a native tray control.
enum class NativeTrayIconRole {
    Other,
    Power,
    Network,
    Volume
};

/// Retains the start, target and timing of one taskbar animation track.
struct TaskbarAnimationTrack {
    int begin = 0;
    int end = 0;
    int duration = 0;
    int referenceDuration = 0;
    ULONGLONG started = 0;
};

/// Associates a text-baseline adjustment with its label and clock instance handles.
struct TaskbarBaselineChange {
    InstanceHandle handle = 0;
    InstanceHandle clock = 0;
    std::shared_ptr<TaskbarTextBaseline> style;
};

/// Stores the sampled visual values of a taskbar button animation.
struct TaskbarButtonAnimationFrame {
    int active = 0;
    int hover = 0;
    int bar = 0;
    BYTE flashOpacity = 128;
    bool flashing = false;
    int progressExtent = 0;
    BYTE progressOpacity = 0;
    bool operator==(const TaskbarButtonAnimationFrame& other) const = default;
};

/// Retains a taskbar button appearance subscription for restoration.
struct TaskbarButtonAppearanceChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarButtonAppearance> style;
};

/// Retains a taskbar button icon subscription for restoration.
struct TaskbarButtonIconChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarButtonIcon> style;
};

/// Selects the native color theme used to paint a taskbar button.
enum class TaskbarButtonColorTheme {
    Light = 1,
    Dark = 2,
    Accent = 3,
    HighContrastLight = 4,
    HighContrastDark = 5
};

/// Stores the native interaction, running and progress state of a taskbar button.
struct TaskbarButtonState {
    TaskbarButtonColorTheme theme = TaskbarButtonColorTheme::Dark;
    bool running = false;
    bool active = false;
    bool hovered = false;
    bool pressed = false;
    bool focused = false;
    bool attention = false;
    bool transparent = false;
    bool automaticColor = false;
    DWORD progress = 0;
    DWORD progressValue = 0;
    bool operator==(const TaskbarButtonState& other) const = default;
};

/// Describes the allowed width range of one button in a taskbar group.
struct TaskbarButtonWidthRange {
    int minimum = 0;
    int maximum = 0;
    int gap = 0;
    unsigned group = 0;
};

/// Carries the native immersive-color preference used by the button palette.
struct TaskbarColorPreference {
    DWORD start = 0;
    DWORD accent = 0;
};

/// Retains an overflow-layout subscription for restoration.
struct TaskbarOverflowChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarOverflowLayout> style;
};

/// Describes one colored rectangle in a rendered taskbar button frame.
struct TaskbarPaintRectangle {
    RECT bounds{};
    DWORD color = 0;
    BYTE opacity = 255;
};

/// Retains a visual-tree element awaiting taskbar processing.
struct TaskbarPendingElement {
    InstanceHandle handle = 0;
    std::wstring type;
    winrt::Windows::Foundation::IInspectable value{ nullptr };
};

/// Retains the original value of one modified XAML property.
struct TaskbarPropertyChange {
    InstanceHandle handle = 0;
    bool wasUnset = false;
    std::wstring name;
    std::wstring valueType;
    winrt::Windows::UI::Xaml::DependencyObject object{ nullptr };
    winrt::Windows::UI::Xaml::DependencyProperty property{ nullptr };
    winrt::Windows::Foundation::IInspectable previous{ nullptr };
    winrt::Windows::UI::Xaml::Data::Binding binding{ nullptr };
    std::shared_ptr<TaskbarTemplateProperty> templateOverride;
};

/// Retains a taskbar button-sizing subscription for restoration.
struct TaskbarSizingChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarButtonSizing> style;
};

/// Retains a Start-button visual subscription for restoration.
struct TaskbarStartChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarStartIconAlignment> style;
};

/// Retains a notification-area layout subscription for restoration.
struct TaskbarTrayChange {
    InstanceHandle handle = 0;
    std::shared_ptr<TaskbarTrayAlignment> style;
    std::shared_ptr<TaskbarTrayLayout> layout;
};

/// Retains the element and token needed to remove a XAML visibility callback.
struct TaskbarVisibilitySubscription {
    winrt::Windows::UI::Xaml::UIElement element{ nullptr };
    int64_t token = 0;
};

/// Retains a visual-state event registration for later removal.
struct TaskbarVisualStateSubscription {
    winrt::Windows::UI::Xaml::VisualStateGroup group{ nullptr };
    winrt::event_token token{};
    winrt::event_token changingToken{};
    winrt::Windows::UI::Xaml::VisualState pending{ nullptr };
};

/// Stores visual-tree handles, type, name and measured properties for a diagnostic snapshot.
struct TaskbarXamlNode {
    InstanceHandle parent = 0;
    InstanceHandle handle = 0;
    std::wstring type;
    std::wstring name;
    std::wstring metrics;
};

/// Native tray data lookup and shell icon loading.
NativeTrayIconRole ReadNativeTrayIconRole(const winrt::Windows::UI::Xaml::FrameworkElement& element);

winrt::Windows::Foundation::IInspectable ReadNativeTrayIconData(
    const winrt::Windows::UI::Xaml::FrameworkElement& element);

HRESULT LoadShellImage(UINT identifier, UINT pixels, HICON& icon);

HRESULT CreateTaskbarSmallIconBitmap(HWND window, UINT pixels,
    winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap& bitmap);

HRESULT ReadTaskbarSmallIconPixels(HWND window, UINT pixels, std::vector<BYTE>& data);

HRESULT CreateTaskbarSmallIconBitmap(UINT pixels, const std::vector<BYTE>& data,
    winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap& bitmap);

HRESULT ReadTaskbarSmallIconPixels(HICON icon, UINT pixels, std::vector<BYTE>& data);
UINT TaskbarNetworkResource(wchar_t base, wchar_t underlay, wchar_t overlay);
HRESULT ReadTaskbarNetworkIconPixels(UINT identifier, UINT pixels, bool light, std::vector<BYTE>& data);
