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

#include "TaskbarModel.h"
#include <windows.h>
#include <uxtheme.h>
#include <xamlom.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <memory>
#include <string>
#include <vector>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

/// Clock entry point used to sample taskbar button animations.
using TaskbarAnimationClock = ULONGLONG(WINAPI*)();

class TaskbarStyleChanges;

/// Stores native taskbar animation timings and opacity levels.
struct TaskbarAnimationSettings {
    bool enabled = true;
    int activeDuration = 100;
    int hoverInDuration = 5;
    int hoverOutDuration = 125;
    int barDuration = 100;
    int flashInDuration = 530;
    int flashPeriod = 1060;
    ULONGLONG flashDuration = 7950;
    int progressDuration = 1500;
    int progressFadeDelay = 100;
    BYTE flashLow = 38;
    BYTE flashHigh = 153;
    BYTE flashStopped = 128;
};

/// Samples the active, hover, progress and attention tracks of a taskbar button.
class TaskbarButtonAnimation {

public:
    void Configure(const TaskbarAnimationSettings& settings);
    TaskbarButtonAnimationFrame Sample(const TaskbarButtonState& state, ULONGLONG now);
    bool IsActive(ULONGLONG now) const;

private:
    TaskbarAnimationSettings settings;
    TaskbarAnimationTrack active;
    TaskbarAnimationTrack hover;
    TaskbarAnimationTrack bar;
    TaskbarAnimationTrack flash;
    ULONGLONG progressStarted = 0;
    bool initialized = false;
    bool attention = false;
    bool indeterminate = false;

    int SampleTrack(const TaskbarAnimationTrack& track, ULONGLONG now) const;
    int SampleFlashTrack(ULONGLONG now) const;
    void SetFlashTrack(bool target, ULONGLONG now);
    void SetTrack(TaskbarAnimationTrack& track, int target, int duration, ULONGLONG now, bool immediate);
};

/// Stores native icon, label and grouping measurements for a taskbar button.
struct TaskbarButtonMetrics {
    SIZE icon{};
    SIZE iconBox{};
    SIZE referenceIcon{};
    MARGINS windowMargins{};
    MARGINS labelMargins{};
    MARGINS iconMargins{};
    int minimumWindowWidth = 0;
    int groupOverhang = 0;
    int groupDivider = 0;
    int touchPadding = 0;
};

/// Distinguishes window, launcher, combined and placeholder button layouts.
enum class TaskbarButtonRole {
    Window,
    Launcher,
    Combined,
    Placeholder
};

/// Owns the native taskbar theme, caption fonts and measured button metrics.
class TaskbarButtonTheme {

public:
    TaskbarButtonTheme() = default;
    ~TaskbarButtonTheme();
    TaskbarButtonTheme(const TaskbarButtonTheme& other) = delete;
    TaskbarButtonTheme& operator=(const TaskbarButtonTheme& other) = delete;

    HRESULT Open(UINT dpi, bool smallIcons, bool light);
    void Close();
    HTHEME GetTheme() const;
    HFONT GetFont(bool bold) const;
    const TaskbarButtonMetrics& GetMetrics() const;

private:
    HTHEME theme = nullptr;
    HFONT regularFont = nullptr;
    HFONT boldFont = nullptr;
    TaskbarButtonMetrics metrics;
};

/// Tracks a XAML taskbar button and restores its original sizing properties on detach.
class TaskbarButtonSizing : public std::enable_shared_from_this<TaskbarButtonSizing> {

public:
    TaskbarButtonSizing(TaskbarStyleChanges& changes, InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& button,
        const winrt::Windows::UI::Xaml::Controls::Grid& panel);
    winrt::Windows::UI::Xaml::FrameworkElement Button() const;
    winrt::Windows::UI::Xaml::Media::Transform GetTransform() const;
    void Attach();
    HRESULT Detach();
    void Update();
    void Refresh();

private:
    TaskbarStyleChanges& changes;
    InstanceHandle handle = 0;
    winrt::Windows::UI::Xaml::FrameworkElement button{ nullptr };
    winrt::Windows::UI::Xaml::Controls::TextBlock label{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid panel{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform adjustment{ nullptr };
    winrt::Windows::UI::Xaml::Media::TransformGroup transform{ nullptr };
    winrt::event_token layoutToken{};
    LOGFONTW font{};
    UINT dpi = 0;
    winrt::Windows::UI::Xaml::ElementTheme theme = winrt::Windows::UI::Xaml::ElementTheme::Default;
    bool attached = false;
    HRESULT error = S_OK;
    TaskbarButtonTheme nativeTheme;
    std::wstring group;
    std::wstring identifier;

    void Set(const winrt::Windows::UI::Xaml::FrameworkElement& element,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value);
    void FindLabel();
    int RowWidth(int desired, int minimum, double& left);
    void UpdateContentInsets(bool labels, int pixels);
    static std::shared_ptr<TaskbarButtonSizing> Find(
        const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Reads native immersive colors used by the taskbar button renderer.
class TaskbarButtonPalette {

public:
    HRESULT Load();
    DWORD Color(DWORD type) const;
    DWORD Background(bool light) const;

private:
    using ReadPreference = HRESULT(WINAPI*)(TaskbarColorPreference* preference, bool refresh);
    using ReadColor = DWORD(WINAPI*)(const TaskbarColorPreference* preference, DWORD type,
        bool ignoreHighContrast, int cacheMode);

    ReadColor readColor = nullptr;
    TaskbarColorPreference preference{};
};

/// Tracks button state and animation while preserving the native XAML properties.
class TaskbarButtonAppearance : public std::enable_shared_from_this<TaskbarButtonAppearance> {

public:
    TaskbarButtonAppearance(TaskbarStyleChanges& changes, InstanceHandle handle,
        const winrt::Windows::UI::Xaml::Controls::Control& button,
        const winrt::Windows::UI::Xaml::Controls::Grid& root, TaskbarAnimationClock clock = GetTickCount64);
    void Attach();
    HRESULT Detach();
    void Refresh();
    void Update();
    void ConfigureAnimations(const TaskbarAnimationSettings& settings);
    bool IsAnimating() const;

private:
    TaskbarStyleChanges& changes;
    InstanceHandle handle = 0;
    winrt::Windows::UI::Xaml::Controls::Control button{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid root{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Canvas surface{ nullptr };
    winrt::Windows::UI::Xaml::Controls::TextBlock caption{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image captionImage{ nullptr };
    winrt::Windows::UI::Composition::Visual nativeCaption{ nullptr };
    TaskbarButtonTheme captionTheme;
    std::wstring captionText;
    SIZE captionSize{};
    UINT captionDpi = 0;
    int captionState = 0;
    bool captionLight = false;
    bool captionVisible = true;
    std::vector<winrt::Windows::UI::Xaml::Shapes::Rectangle> rectangles;
    std::vector<winrt::Windows::UI::Xaml::UIElement> clippedChildren;
    std::vector<TaskbarVisualStateSubscription> stateEvents;
    std::vector<TaskbarVisibilitySubscription> hiddenIndicators;
    winrt::event_token layoutToken{};
    winrt::event_token themeToken{};
    winrt::event_token renderingToken{};
    TaskbarAnimationClock clock = GetTickCount64;
    TaskbarButtonAnimation animation;
    TaskbarButtonAnimationFrame previousAnimation;
    TaskbarButtonPalette palette;
    TaskbarButtonState previous;
    SIZE previousSize{};
    UINT previousDpi = 0;
    bool layoutAttached = false;
    bool themeAttached = false;
    bool renderingAttached = false;
    bool dirty = true;
    bool transparent = false;
    bool automaticColor = false;
    bool accent = false;
    bool highContrast = false;
    HRESULT error = S_OK;

    void UpdateCaption(const TaskbarButtonState& state, UINT dpi, const SIZE& size);
    void DetachCaption();
    void HideNativePainting();
    void HideIndicator(const winrt::Windows::UI::Xaml::UIElement& element);
    void ReleaseIndicator(const winrt::Windows::UI::Xaml::UIElement& element);
    void OnIndicatorVisibilityChanged(const winrt::Windows::UI::Xaml::DependencyObject& sender,
        const winrt::Windows::UI::Xaml::DependencyProperty& property);
    void SetRendering(bool enabled);
    void OnRendering(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
    void SubscribeVisualStates();
    void SynchronizeGroupStates(const std::vector<winrt::Windows::UI::Xaml::VisualStateGroup>& groups);
    winrt::Windows::UI::Xaml::VisualState DesiredState(
        const winrt::Windows::UI::Xaml::VisualStateGroup& group) const;
    void OnStateChanging(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments);
    void ReadProgress(TaskbarButtonState& state) const;
    winrt::Windows::UI::Xaml::FrameworkElement ProgressElement() const;
    TaskbarButtonState CurrentState() const;
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
    void OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments);
    void OnThemeChanged(const winrt::Windows::UI::Xaml::FrameworkElement& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Loads and aligns native small-icon pixels for a XAML taskbar button.
class TaskbarButtonIcon : public std::enable_shared_from_this<TaskbarButtonIcon> {

public:
    TaskbarButtonIcon(const winrt::Windows::UI::Xaml::FrameworkElement& button,
        const winrt::Windows::UI::Xaml::Controls::Image& image,
        const winrt::Windows::UI::Xaml::Controls::Grid& panel);
    void Attach();
    HRESULT Detach();
    void Update();

private:
    HWND window = nullptr;
    winrt::Windows::UI::Xaml::FrameworkElement button{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image replacement{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid panel{ nullptr };
    winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage sourceBitmap{ nullptr };
    winrt::Windows::UI::Composition::Visual nativeVisual{ nullptr };
    winrt::event_token layoutToken{};
    winrt::event_token openedToken{};
    winrt::event_token sourceOpenedToken{};
    int64_t sourceToken = 0;
    int64_t opacityToken = 0;
    UINT pixels = 0;
    uint64_t generation = 0;
    bool attached = false;
    bool originalVisible = true;
    bool dirty = true;
    bool replacing = false;
    HRESULT error = S_OK;

    HWND ReadWindow() const;
    void CopyPlacement();
    void RefreshBitmap();
    void ObserveSource();
    void ApplyBitmap(uint64_t request, HRESULT result, const std::vector<BYTE>& data);
    static winrt::fire_and_forget LoadAsync(std::weak_ptr<TaskbarButtonIcon> owner,
        winrt::Windows::UI::Core::CoreDispatcher dispatcher, HWND window, UINT pixels, uint64_t request);
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
    void OnImageOpened(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments);
    void OnSourceChanged(const winrt::Windows::UI::Xaml::DependencyObject& sender,
        const winrt::Windows::UI::Xaml::DependencyProperty& property);
    void OnOpacityChanged(const winrt::Windows::UI::Xaml::DependencyObject& sender,
        const winrt::Windows::UI::Xaml::DependencyProperty& property);
};

/// Native taskbar animation sampling, layout measurements and button painting.
TaskbarAnimationSettings LoadTaskbarAnimationSettings();
float TaskbarFlashCurve(float position);
int TaskbarPlateCurve(int begin, int end, double position);

void SampleTaskbarFlash(const TaskbarAnimationSettings& settings, ULONGLONG elapsed,
    TaskbarButtonAnimationFrame& frame);

void SampleTaskbarIndeterminate(const TaskbarAnimationSettings& settings, ULONGLONG elapsed,
    TaskbarButtonAnimationFrame& frame);

int MeasureTaskbarButtonWidth(const TaskbarButtonMetrics& metrics, TaskbarButtonRole role, bool labels);
int MeasureTaskbarButtonHeight(const TaskbarButtonMetrics& metrics);
int MeasureTaskbarButtonIconWidth(const TaskbarButtonMetrics& metrics);
HRESULT ReadTaskbarButtonFont(UINT dpi, bool light, LOGFONTW& font);

std::vector<int> LayoutTaskbarButtonWidths(const std::vector<TaskbarButtonWidthRange>& buttons,
    int available);

DWORD AdjustTaskbarAccent(DWORD color, int brightness, int saturation);

std::vector<TaskbarPaintRectangle> PaintTaskbarButton(const SIZE& pixels, UINT dpi,
    const TaskbarButtonState& state, const TaskbarButtonPalette& palette);

TaskbarButtonAnimationFrame SettledTaskbarButtonFrame(const TaskbarButtonState& state);

std::vector<TaskbarPaintRectangle> PaintTaskbarButton(const SIZE& pixels, UINT dpi,
    const TaskbarButtonState& state, const TaskbarButtonPalette& palette,
    const TaskbarButtonAnimationFrame& animation);

HRESULT ReadTaskbarButtonTextPixels(HTHEME theme, int state, const std::wstring& text, const SIZE& size,
    std::vector<BYTE>& pixels, DWORD flags = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);
