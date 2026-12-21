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

#include "TaskbarModel.h"
#include "TaskbarButton.h"
#include <algorithm>
#include <cmath>
#include <shlwapi.h>
#include "TaskbarStyleChanges.h"
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <shobjidl.h>
#include <shellapi.h>
#include <propkey.h>
#include <wrl/client.h>
#include <string>
#include <winrt/Windows.UI.Text.h>
#include <limits>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <vssym32.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <robuffer.h>
#include <cstring>
#include <string_view>
#include <cstdio>
#include <winrt/Windows.UI.Xaml.Hosting.h>

/// WinRT controls, events, media and automation used by taskbar buttons.
using winrt::Windows::Foundation::EventHandler;
using winrt::Windows::Foundation::TypedEventHandler;
using winrt::Windows::UI::Xaml::Automation::Peers::AutomationPeer;
using winrt::Windows::UI::Xaml::Automation::Peers::FrameworkElementAutomationPeer;
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Canvas;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::Image;
using winrt::Windows::UI::Xaml::Controls::Primitives::LayoutInformation;
using winrt::Windows::UI::Xaml::Controls::Primitives::RangeBase;
using winrt::Windows::UI::Xaml::Controls::TextBlock;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::DependencyProperty;
using winrt::Windows::UI::Xaml::DependencyPropertyChangedCallback;
using winrt::Windows::UI::Xaml::ElementTheme;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview;
using winrt::Windows::UI::Xaml::Media::ImageSource;
using winrt::Windows::UI::Xaml::Media::Imaging::BitmapImage;
using winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap;
using winrt::Windows::UI::Xaml::Media::RectangleGeometry;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::Transform;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::RoutedEventHandler;
using winrt::Windows::UI::Xaml::UIElement;
using winrt::Windows::UI::Xaml::Visibility;
using winrt::Windows::UI::Xaml::VisualState;
using winrt::Windows::UI::Xaml::VisualStateChangedEventHandler;
using winrt::Windows::UI::Xaml::VisualStateGroup;
using winrt::Windows::UI::Xaml::VisualStateManager;
using winrt::Windows::UI::Xaml::XamlRoot;

/// Inspectable, rectangle and DPI-aware native function types.
using InspectableValue = winrt::Windows::Foundation::IInspectable;
using ThemeForDpi = HTHEME(WINAPI*)(HWND window, LPCWSTR classList, UINT dpi);
using MetricForDpi = int(WINAPI*)(int index, UINT dpi);
using ParametersForDpi = BOOL(WINAPI*)(UINT action, UINT parameter, PVOID data, UINT flags, UINT dpi);
using XamlRectangle = winrt::Windows::UI::Xaml::Shapes::Rectangle;

/// Explorer taskbar preferences and theme settings.
constexpr wchar_t AdvancedSettings[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced";
constexpr wchar_t Personalize[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";

/// Button-sizing subscriptions owned by the current UI thread.
static thread_local std::vector<std::weak_ptr<TaskbarButtonSizing>> attachedSizers;

/// Stores the animation settings used by subsequent button-state samples.
void TaskbarButtonAnimation::Configure(const TaskbarAnimationSettings& value) {
    settings = value;
}

/// Samples one button transition using its timing and easing curve.
int TaskbarButtonAnimation::SampleTrack(const TaskbarAnimationTrack& track, ULONGLONG now) const {
    if (!settings.enabled || track.duration <= 0 || now - track.started >= track.duration) {
        return track.end;
    }
    double position = static_cast<double>(now - track.started) / track.duration;
    return TaskbarPlateCurve(track.begin, track.end, position);
}

/// Starts or immediately settles one transition at its requested target.
void TaskbarButtonAnimation::SetTrack(TaskbarAnimationTrack& track, int target, int duration, ULONGLONG now,
        bool immediate) {
    if (immediate || !initialized || !settings.enabled) {
        track.begin = target;
        track.end = target;
        track.duration = 0;
        track.referenceDuration = duration;
        track.started = now;
    } else if (track.end != target) {
        int actualDuration = duration;
        ULONGLONG elapsed = now - track.started;
        if (elapsed < static_cast<ULONGLONG>(track.duration) && elapsed < static_cast<ULONGLONG>(duration)) {
            actualDuration = MulDiv(duration, static_cast<int>(elapsed), track.referenceDuration);
        }
        track.begin = SampleTrack(track, now);
        track.end = target;
        track.duration = actualDuration;
        track.referenceDuration = duration;
        track.started = now;
    }
}

/// Samples the current attention-flash transition.
int TaskbarButtonAnimation::SampleFlashTrack(ULONGLONG now) const {
    if (!settings.enabled || flash.duration <= 0 || now - flash.started >= flash.duration) {
        return flash.end;
    }
    double fraction = static_cast<double>(now - flash.started) / flash.duration;
    return static_cast<int>(std::lround(flash.begin + (flash.end - flash.begin) * fraction));
}

/// Starts an attention transition while preserving its current sampled intensity.
void TaskbarButtonAnimation::SetFlashTrack(bool target, ULONGLONG now) {
    if (target == attention) {
        return;
    }
    ULONGLONG elapsed = now - flash.started;
    bool running = flash.duration > 0 && elapsed < static_cast<ULONGLONG>(flash.duration);
    int fullDuration;
    if (target) {
        fullDuration = static_cast<int>(std::min<ULONGLONG>(settings.flashDuration, INT_MAX));
    } else {
        fullDuration = settings.flashInDuration;
    }
    int duration = fullDuration;
    if (running && elapsed < static_cast<ULONGLONG>(duration)) {
        duration = MulDiv(duration, static_cast<int>(elapsed), flash.referenceDuration);
    }
    if (running) {
        flash.begin = SampleFlashTrack(now);
    } else {
        flash.begin = target ? 0 : 1000;
    }
    flash.end = target ? static_cast<int>(std::min<ULONGLONG>(settings.flashDuration, INT_MAX)) : 0;
    flash.duration = settings.enabled ? duration : 0;
    flash.referenceDuration = fullDuration;
    flash.started = now;
}

/// Updates animation targets and returns the button frame for the supplied time.
TaskbarButtonAnimationFrame TaskbarButtonAnimation::Sample(const TaskbarButtonState& state, ULONGLONG now) {
    int activeTarget = state.active ? 1000 : 0;
    int hoverTarget = state.hovered || state.pressed ? 1000 : 0;
    int barTarget = state.active || state.hovered || state.pressed ? 1000 : 0;
    SetTrack(active, activeTarget, settings.activeDuration, now, false);
    int hoverDuration = hoverTarget ? settings.hoverInDuration : settings.hoverOutDuration;
    SetTrack(hover, hoverTarget, hoverDuration, now, state.pressed);
    SetTrack(bar, barTarget, settings.barDuration, now, false);
    SetFlashTrack(state.attention, now);
    bool currentProgress = state.progressValue == 0xFFFF;
    if (currentProgress && !indeterminate) {
        progressStarted = now;
    }
    attention = state.attention;
    indeterminate = currentProgress;
    initialized = true;
    TaskbarButtonAnimationFrame frame;
    frame.active = SampleTrack(active, now);
    frame.hover = SampleTrack(hover, now);
    frame.bar = SampleTrack(bar, now);
    bool flashRunning = settings.enabled
        && flash.duration > 0
        && now - flash.started < static_cast<ULONGLONG>(flash.duration);
    frame.flashing = attention || flashRunning;
    if (attention) {
        SampleTaskbarFlash(settings, SampleFlashTrack(now), frame);
    } else if (flashRunning) {
        float position = static_cast<float>(SampleFlashTrack(now)) / 1000.0F;
        int curve = static_cast<int>(TaskbarFlashCurve(position) * 1000.0F);
        frame.flashOpacity = static_cast<BYTE>(settings.flashLow + MulDiv(curve,
            settings.flashHigh - settings.flashLow, 1000));
    }
    if (frame.flashing) {
        frame.active = 1000;
        frame.bar = 1000;
    }
    if (indeterminate) {
        SampleTaskbarIndeterminate(settings, now - progressStarted, frame);
    }
    return frame;
}

/// Checks whether a transition or indeterminate-progress animation still needs frames.
bool TaskbarButtonAnimation::IsActive(ULONGLONG now) const {
    if (!settings.enabled) {
        return false;
    }
    return active.duration > 0 && now - active.started < active.duration
        || hover.duration > 0 && now - hover.started < hover.duration
        || bar.duration > 0 && now - bar.started < bar.duration
        || flash.duration > 0 && now - flash.started < flash.duration
        || indeterminate;
}

/// Samples the easing curve used by attention and progress effects.
float TaskbarFlashCurve(float position) {
    if (position <= 0.0F) {
        return 0.0F;
    }
    if (position >= 1.0F) {
        return 1.0F;
    }
    double target = position;
    double parameter = target;
    double lower = 0;
    double upper = 1;
    constexpr double tolerance = 0.000001;
    for (int iteration = 0; iteration < 100; ++iteration) {
        double square = parameter * parameter;
        double error = square * -0.75 + square * parameter + 0.75 * parameter - target;
        if (std::abs(error) < tolerance) {
            break;
        }
        double slope = -1.5 * parameter + square * 3.0 + 0.75;
        if (error <= 0) {
            lower = parameter;
        } else {
            upper = parameter;
        }
        double next = parameter - error / slope;
        if (std::abs(slope) <= std::abs(error) * tolerance || next < lower || next > upper) {
            next = (lower + upper) * 0.5;
        }
        parameter = next;
    }
    double square = parameter * parameter;
    constexpr double first = 0.1;
    constexpr double second = 1.0;
    constexpr double a = (first - second) * 3.0 + 1.0;
    constexpr double b = (second - (first + first)) * 3.0;
    constexpr double c = first * 3.0;
    return static_cast<float>(parameter * a * square + square * b + parameter * c);
}

/// Interpolates a button plate transition with its configured easing profile.
int TaskbarPlateCurve(int begin, int end, double position) {
    position = std::clamp(position, 0.0, 1.0);
    double amount;
    if (position < 0.5) {
        amount = 2.0 * position * position;
    } else {
        amount = 1.0 - 2.0 * (1.0 - position) * (1.0 - position);
    }
    return static_cast<int>(std::lround(begin + (end - begin) * amount));
}

/// Updates flash opacity from the current attention phase and animation settings.
void SampleTaskbarFlash(const TaskbarAnimationSettings& settings, ULONGLONG elapsed,
        TaskbarButtonAnimationFrame& frame) {
    if (!settings.enabled || elapsed >= settings.flashDuration) {
        frame.flashOpacity = settings.flashStopped;
        return;
    }
    float fraction = 0;
    bool stopped = false;
    if (elapsed <= static_cast<ULONGLONG>(settings.flashInDuration)) {
        fraction = static_cast<float>(elapsed) / settings.flashInDuration;
    } else {
        ULONGLONG position = elapsed - settings.flashInDuration;
        int within = static_cast<int>(position % settings.flashPeriod);
        if ((position / settings.flashPeriod & 1) == 0) {
            within = settings.flashPeriod - within;
        }
        fraction = static_cast<float>(within) / settings.flashPeriod;
        stopped = elapsed > settings.flashDuration - settings.flashPeriod;
    }
    int curve = static_cast<int>(static_cast<double>(TaskbarFlashCurve(fraction)) * 1000.0);
    int low = stopped ? settings.flashStopped : settings.flashLow;
    int value = low + MulDiv(curve, settings.flashHigh - low, 1000);
    frame.flashOpacity = static_cast<BYTE>(std::clamp(value, 0, 255));
}

/// Updates the animated progress position and opacity for an indeterminate task.
void SampleTaskbarIndeterminate(const TaskbarAnimationSettings& settings, ULONGLONG elapsed,
        TaskbarButtonAnimationFrame& frame) {
    int phase = settings.enabled ? static_cast<int>(elapsed % settings.progressDuration) : 0;
    float position = static_cast<float>(phase) / settings.progressDuration;
    frame.progressExtent = static_cast<int>(TaskbarFlashCurve(position) * 1000.0F);
    frame.progressOpacity = 0;
    if (phase >= settings.progressFadeDelay) {
        float fade = static_cast<float>(phase - settings.progressFadeDelay)
            / (settings.progressDuration - settings.progressFadeDelay);
        frame.progressOpacity = static_cast<BYTE>(255 - static_cast<int>(TaskbarFlashCurve(fade) * 255.0F));
    }
}

/// Reads a native animation DWORD using the supplied default when the value is unavailable.
static DWORD ReadAnimationSetting(const wchar_t* name, DWORD fallback) {
    DWORD value = fallback;
    DWORD bytes = sizeof(value);
    DWORD type = 0;
    LSTATUS status = SHRegGetUSValueW(L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        name, &type, &value, &bytes, FALSE, &fallback, sizeof(fallback));
    if (status == ERROR_SUCCESS && type == REG_DWORD && bytes == sizeof(value)) {
        return value;
    }
    return fallback;
}

/// Loads taskbar animation settings and respects the native animation preference.
TaskbarAnimationSettings LoadTaskbarAnimationSettings() {
    TaskbarAnimationSettings settings;
    BOOL allowed = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &allowed, 0);
    settings.enabled = allowed != FALSE;
    DWORD period = ReadAnimationSetting(L"TaskbarFlashOverrideBreathTimeMS", GetCaretBlinkTime() * 2);
    settings.flashPeriod = static_cast<int>(std::clamp(period, 2UL, static_cast<DWORD>(INT_MAX)));
    settings.flashInDuration = settings.flashPeriod / 2;
    DWORD count = ReadAnimationSetting(L"TaskbarFlashOverrideBreatheCount", 3);
    settings.flashDuration = settings.flashInDuration
        + (static_cast<ULONGLONG>(count) * 2 + 1) * settings.flashPeriod;
    settings.flashLow = static_cast<BYTE>(std::min(255UL,
        ReadAnimationSetting(L"TaskbarFlashOverrideIndicatorAlphaLow", 38)));
    settings.flashHigh = static_cast<BYTE>(std::min(255UL,
        ReadAnimationSetting(L"TaskbarFlashOverrideIndicatorAlphaHigh", 153)));
    settings.flashStopped = static_cast<BYTE>(std::min(255UL,
        ReadAnimationSetting(L"TaskbarFlashOverrideIndicatorAlphaHigh", 128)));
    return settings;
}

/// Returns an application grouping identity for a native taskbar window.
static std::wstring ReadWindowApplication(HWND window) {
    Microsoft::WRL::ComPtr<IPropertyStore> store;
    HRESULT result = SHGetPropertyStoreForWindow(window, IID_PPV_ARGS(&store));
    if (SUCCEEDED(result)) {
        PROPVARIANT value{};
        result = store->GetValue(PKEY_AppUserModel_ID, &value);
        std::wstring identifier;
        try {
            if (SUCCEEDED(result) && value.vt == VT_LPWSTR && value.pwszVal && *value.pwszVal) {
                identifier = L"app:" + std::wstring(value.pwszVal);
            }
        } catch (...) {
            PropVariantClear(&value);
            throw;
        }
        PropVariantClear(&value);
        if (!identifier.empty()) {
            return identifier;
        }
    }
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);
    std::wstring path(32768, L'\0');
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
    if (process) {
        DWORD length = static_cast<DWORD>(path.size());
        BOOL read = QueryFullProcessImageNameW(process, 0, path.data(), &length);
        CloseHandle(process);
        if (read) {
            path.resize(length);
            return L"exe:" + path;
        }
    }
    return L"process:" + std::to_wstring(processId);
}

/// Obtains the taskbar button's automation identity or its element identity.
static std::wstring ReadButtonIdentifier(const FrameworkElement& button) {
    AutomationPeer peer = FrameworkElementAutomationPeer::FromElement(button);
    if (!peer) {
        peer = FrameworkElementAutomationPeer::CreatePeerForElement(button);
    }
    if (peer) {
        winrt::hstring identifier = peer.GetAutomationId();
        if (!identifier.empty()) {
            return std::wstring(identifier);
        }
    }
    return L"element:" + std::to_wstring(reinterpret_cast<uintptr_t>(winrt::get_abi(button)));
}

/// Derives an application group from the native button identifier.
static std::wstring ReadButtonGroup(const std::wstring& value) {
    if (value.starts_with(L"Window: ")) {
        wchar_t* end = nullptr;
        unsigned long long address = wcstoull(value.c_str() + 8, &end, 16);
        if (address && end && !*end) {
            HWND window = reinterpret_cast<HWND>(static_cast<uintptr_t>(address));
            return ReadWindowApplication(window);
        }
    }
    return L"native:" + value;
}

/// Measures the width available to the taskbar button row.
static double RowAvailableWidth(const FrameworkElement& panel) {
    FrameworkElement ancestor = panel;
    while (ancestor && winrt::get_class_name(ancestor) != L"Taskbar.TaskbarFrame") {
        ancestor = VisualTreeHelper::GetParent(ancestor).try_as<FrameworkElement>();
    }
    if (ancestor) {
        winrt::Windows::Foundation::Point start{ 36, 0 };
        start = ancestor.TransformToVisual(panel).TransformPoint(start);
        FrameworkElement container = VisualTreeHelper::GetParent(ancestor).try_as<FrameworkElement>();
        if (container) {
            int children = VisualTreeHelper::GetChildrenCount(container);
            for (int index = 0; index < children; ++index) {
                FrameworkElement child = VisualTreeHelper::GetChild(container, index).as<FrameworkElement>();
                if (winrt::get_class_name(child) == L"SystemTray.SystemTrayFrame"
                        && child.Visibility() == Visibility::Visible
                        && child.ActualWidth() > 0) {
                    winrt::Windows::Foundation::Point origin{};
                    origin = child.TransformToVisual(panel).TransformPoint(origin);
                    return origin.X - start.X;
                }
            }
        }
    }
    return panel.ActualWidth();
}

/// Compares two taskbar elements by their native horizontal layout positions.
static bool ButtonBefore(const FrameworkElement& first, const FrameworkElement& second) {
    return LayoutInformation::GetLayoutSlot(first).X < LayoutInformation::GetLayoutSlot(second).X;
}

/// Initializes the transform used to adjust one taskbar button's placement.
TaskbarButtonSizing::TaskbarButtonSizing(TaskbarStyleChanges& suppliedChanges, InstanceHandle suppliedHandle,
        const FrameworkElement& suppliedButton, const Grid& suppliedPanel)
        : changes(suppliedChanges),
        handle(suppliedHandle),
        button(suppliedButton),
        panel(suppliedPanel),
        adjustment(),
        transform() {
    transform.Children().Append(adjustment);
}

/// Returns the native taskbar button associated with this sizing state.
FrameworkElement TaskbarButtonSizing::Button() const {
    return button;
}

/// Applies a dependency-property value after recording the original value for restoration.
void TaskbarButtonSizing::Set(const winrt::Windows::UI::Xaml::FrameworkElement& element,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value) {
    bool nativeWidth = element == panel && property == FrameworkElement::WidthProperty();
    bool applied = changes.OverrideProperty(handle, element, property, value, nativeWidth);
    if (applied && !nativeWidth) {
        element.SetValue(property, value);
    }
}

/// Finds the native text label inside the button content.
void TaskbarButtonSizing::FindLabel() {
    TextBlock found{ nullptr };
    for (const winrt::Windows::UI::Xaml::UIElement& child : panel.Children()) {
        TextBlock candidate = child.try_as<TextBlock>();
        if (candidate && candidate.Name() == L"LabelControl") {
            found = candidate;
            break;
        }
    }
    if (label && label != found) {
        changes.RestoreObject(handle, label);
    }
    label = found;
}

/// Returns the transform group used by this button's sizing adjustment.
Transform TaskbarButtonSizing::GetTransform() const {
    return transform;
}

/// Registers the button sizer and subscribes to native layout updates.
void TaskbarButtonSizing::Attach() {
    if (attached) {
        return;
    }
    std::weak_ptr<TaskbarButtonSizing> weak = weak_from_this();
    EventHandler<InspectableValue> callback(std::move(weak), &TaskbarButtonSizing::OnLayoutUpdated);
    layoutToken = button.LayoutUpdated(callback);
    attached = true;
    attachedSizers.push_back(weak_from_this());
    Update();
}

/// Unregisters the sizer, removes layout subscriptions and restores owned properties.
HRESULT TaskbarButtonSizing::Detach() {
    size_t index = attachedSizers.size();
    while (index > 0) {
        --index;
        std::shared_ptr<TaskbarButtonSizing> existing = attachedSizers[index].lock();
        if (!existing || existing.get() == this) {
            attachedSizers.erase(attachedSizers.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    if (attached) {
        try {
            button.LayoutUpdated(layoutToken);
            attached = false;
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    return error;
}

/// Finds the active sizer associated with the supplied native button.
std::shared_ptr<TaskbarButtonSizing> TaskbarButtonSizing::Find(const FrameworkElement& element) {
    for (const std::weak_ptr<TaskbarButtonSizing>& reference : attachedSizers) {
        std::shared_ptr<TaskbarButtonSizing> style = reference.lock();
        if (style && style->button == element) {
            return style;
        }
    }
    return nullptr;
}

/// Calculates this button's width within the current grouped taskbar row.
int TaskbarButtonSizing::RowWidth(int desired, int minimum, double& left) {
    FrameworkElement parent = VisualTreeHelper::GetParent(button).try_as<FrameworkElement>();
    if (!parent || winrt::get_class_name(parent) != L"Microsoft.UI.Xaml.Controls.ItemsRepeater") {
        return desired;
    }
    std::vector<FrameworkElement> elements;
    std::vector<TaskbarButtonWidthRange> ranges;
    std::vector<std::wstring> groups;
    int count = VisualTreeHelper::GetChildrenCount(parent);
    double scale = dpi / 96.0;
    const TaskbarButtonMetrics& metrics = nativeTheme.GetMetrics();
    for (int index = 0; index < count; ++index) {
        FrameworkElement element = VisualTreeHelper::GetChild(parent, index).try_as<FrameworkElement>();
        if (!element || element.Visibility() != Visibility::Visible) {
            continue;
        }
        winrt::Windows::Foundation::Rect slot = LayoutInformation::GetLayoutSlot(element);
        if (slot.Y + slot.Height < 0) {
            continue;
        }
        elements.push_back(element);
    }
    std::stable_sort(elements.begin(), elements.end(), ButtonBefore);
    for (const FrameworkElement& element : elements) {
        std::shared_ptr<TaskbarButtonSizing> style = Find(element);
        TaskbarButtonWidthRange range;
        std::wstring identity;
        if (style) {
            bool labelled = style->label && style->label.Visibility() == Visibility::Visible;
            if (labelled) {
                range.minimum = minimum;
                range.maximum = MeasureTaskbarButtonWidth(metrics, TaskbarButtonRole::Window, true);
            } else {
                range.minimum = MeasureTaskbarButtonWidth(metrics, TaskbarButtonRole::Launcher, false);
                range.maximum = range.minimum;
            }
            identity = style->group;
        } else {
            range.minimum = static_cast<int>(std::lround(element.ActualWidth() * scale));
            range.maximum = range.minimum;
        }
        ranges.push_back(range);
        groups.push_back(identity);
    }
    unsigned groupIndex = 0;
    for (size_t index = 0; index < ranges.size(); ++index) {
        bool same = index
            && !groups[index].empty()
            && !groups[index - 1].empty()
            && CompareStringOrdinal(groups[index].c_str(), -1, groups[index - 1].c_str(), -1, TRUE)
                == CSTR_EQUAL;
        if (!same) {
            ++groupIndex;
            if (index && !groups[index].empty() && !groups[index - 1].empty()) {
                ranges[index - 1].gap = MulDiv(1, dpi, 96);
            }
        }
        ranges[index].group = groupIndex;
    }
    double availableWidth = RowAvailableWidth(parent);
    int available = static_cast<int>(std::lround(availableWidth * scale))
        - metrics.windowMargins.cxLeftWidth
        - metrics.windowMargins.cxRightWidth;
    if (available <= 0) {
        return desired;
    }
    std::vector<int> widths = LayoutTaskbarButtonWidths(ranges, available);
    int position = metrics.windowMargins.cxLeftWidth;
    for (size_t index = 0; index < elements.size(); ++index) {
        if (elements[index] == button) {
            left = position / scale;
            return widths[index];
        }
        position += widths[index] + ranges[index].gap;
    }
    return desired;
}

/// Applies native theme content insets to the button's current content elements.
void TaskbarButtonSizing::UpdateContentInsets(bool labels, int pixels) {
    Grid root = panel;
    const TaskbarButtonMetrics& metrics = nativeTheme.GetMetrics();
    int maximum = MeasureTaskbarButtonWidth(metrics, TaskbarButtonRole::Window, true);
    int stretch = maximum - MeasureTaskbarButtonIconWidth(metrics);
    int fixed = metrics.icon.cx + metrics.iconMargins.cxLeftWidth + metrics.iconMargins.cxRightWidth;
    int left = metrics.labelMargins.cxLeftWidth;
    int right = metrics.labelMargins.cxRightWidth;
    if (!labels) {
        left = (pixels - metrics.icon.cx) / 2;
    } else if (pixels < fixed + stretch && stretch > 0) {
        int extra = pixels - fixed;
        left = metrics.iconMargins.cxLeftWidth
            + MulDiv(left - metrics.iconMargins.cxLeftWidth, extra, stretch);
        right = metrics.iconMargins.cxRightWidth
            + MulDiv(right - metrics.iconMargins.cxRightWidth, extra, stretch);
    }
    double scale = dpi / 96.0;
    winrt::Windows::UI::Xaml::Thickness padding = root.Padding();
    if (labels) {
        if (Grid::GetColumn(label) != 0) {
            Set(label, Grid::ColumnProperty(), winrt::box_value(0));
        }
        int columns = std::max(1, static_cast<int>(root.ColumnDefinitions().Size()));
        if (Grid::GetColumnSpan(label) != columns) {
            Set(label, Grid::ColumnSpanProperty(), winrt::box_value(columns));
        }
        winrt::Windows::UI::Xaml::Thickness text = label.Margin();
        text.Left = (left + metrics.icon.cx + MulDiv(4, dpi, 96)) / scale - padding.Left;
        text.Right = right / scale - padding.Right;
        if (label.Margin() != text) {
            Set(label, FrameworkElement::MarginProperty(), winrt::box_value(text));
        }
        LONG remaining = pixels - left - metrics.icon.cx - MulDiv(4, dpi, 96) - right;
        double textWidth = std::max<LONG>(0, remaining) / scale;
        if (label.MinWidth() > textWidth) {
            Set(label, FrameworkElement::MinWidthProperty(), winrt::box_value(textWidth));
        }
        if (label.MaxWidth() != textWidth) {
            Set(label, FrameworkElement::MaxWidthProperty(), winrt::box_value(textWidth));
        }
        if (label.Width() != textWidth) {
            Set(label, FrameworkElement::WidthProperty(), winrt::box_value(textWidth));
        }
        if (label.HorizontalAlignment() != winrt::Windows::UI::Xaml::HorizontalAlignment::Left) {
            Set(label, FrameworkElement::HorizontalAlignmentProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::HorizontalAlignment::Left));
        }
        if (label.TextTrimming() != winrt::Windows::UI::Xaml::TextTrimming::CharacterEllipsis) {
            Set(label, TextBlock::TextTrimmingProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::TextTrimming::CharacterEllipsis));
        }
        if (label.TextWrapping() != winrt::Windows::UI::Xaml::TextWrapping::NoWrap) {
            Set(label, TextBlock::TextWrappingProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::TextWrapping::NoWrap));
        }
    }
    for (const winrt::Windows::UI::Xaml::UIElement& child : root.Children()) {
        FrameworkElement icon = child.try_as<FrameworkElement>();
        if (icon && (icon.Name() == L"Icon" || icon.Name() == L"DefaultIcon")) {
            if (icon.HorizontalAlignment() != winrt::Windows::UI::Xaml::HorizontalAlignment::Left) {
                Set(icon, FrameworkElement::HorizontalAlignmentProperty(),
                    winrt::box_value(winrt::Windows::UI::Xaml::HorizontalAlignment::Left));
            }
            winrt::Windows::UI::Xaml::Thickness margin = icon.Margin();
            margin.Left = left / scale - padding.Left;
            if (icon.Margin() != margin) {
                Set(icon, FrameworkElement::MarginProperty(), winrt::box_value(margin));
            }
        }
    }
}

/// Invalidates cached DPI measurements and refreshes button sizing.
void TaskbarButtonSizing::Refresh() {
    dpi = 0;
    Update();
}

/// Reconciles the button's width, content insets and placement transform.
void TaskbarButtonSizing::Update() {
    if (button.RenderTransform() != transform) {
        Set(button, winrt::Windows::UI::Xaml::UIElement::RenderTransformProperty(), transform);
    }
    XamlRoot root = button.XamlRoot();
    UINT currentDpi = root ? static_cast<UINT>(std::lround(root.RasterizationScale() * 96.0)) : 96;
    ElementTheme currentTheme = button.ActualTheme();
    if (currentDpi != dpi || currentTheme != theme) {
        HRESULT result = nativeTheme.Open(currentDpi, true, currentTheme == ElementTheme::Light);
        winrt::check_hresult(result);
        winrt::check_hresult(ReadTaskbarButtonFont(currentDpi, currentTheme == ElementTheme::Light, font));
        dpi = currentDpi;
        theme = currentTheme;
    }
    FindLabel();
    winrt::Windows::UI::Xaml::Media::FontFamily family(font.lfFaceName);
    double fontSize = std::abs(font.lfHeight) * 96.0 / dpi;
    winrt::Windows::UI::Text::FontWeight weight{ static_cast<uint16_t>(font.lfWeight) };
    if (label) {
        if (label.FontFamily().Source() != family.Source()) {
            Set(label, TextBlock::FontFamilyProperty(), family);
        }
        if (label.FontSize() != fontSize) {
            Set(label, TextBlock::FontSizeProperty(), winrt::box_value(fontSize));
        }
        if (label.FontWeight() != weight) {
            Set(label, TextBlock::FontWeightProperty(), winrt::box_value(weight));
        }
    }
    std::wstring currentIdentifier = ReadButtonIdentifier(button);
    if (identifier != currentIdentifier) {
        identifier = currentIdentifier;
        group = ReadButtonGroup(identifier);
    }
    bool labels = label && label.Visibility() == Visibility::Visible;
    TaskbarButtonRole role = labels ? TaskbarButtonRole::Window : TaskbarButtonRole::Launcher;
    int pixels = MeasureTaskbarButtonWidth(nativeTheme.GetMetrics(), role, labels);
    double left = std::numeric_limits<double>::quiet_NaN();
    pixels = RowWidth(pixels, MeasureTaskbarButtonIconWidth(nativeTheme.GetMetrics()), left);
    double width = pixels * 96.0 / dpi;
    if (panel != button && panel.Width() != width) {
        Set(panel, FrameworkElement::WidthProperty(), winrt::box_value(width));
    }
    winrt::Windows::UI::Xaml::Thickness margin = button.Margin();
    margin.Right = 0;
    if (button.Margin() != margin) {
        Set(button, FrameworkElement::MarginProperty(), winrt::box_value(margin));
    }
    UpdateContentInsets(labels, pixels);
    if (std::isfinite(left)) {
        double position = button.ActualOffset().x;
        double offset = left - position;
        if (std::abs(adjustment.X() - offset) > 0.001) {
            adjustment.X(offset);
        }
    }
    if (button.MinWidth() != width) {
        Set(button, FrameworkElement::MinWidthProperty(), winrt::box_value(width));
    }
    if (button.MaxWidth() != width) {
        Set(button, FrameworkElement::MaxWidthProperty(), winrt::box_value(width));
    }
    if (button.Width() != width) {
        Set(button, FrameworkElement::WidthProperty(), winrt::box_value(width));
    }
}

/// Refreshes button sizing after layout and records callback failures.
void TaskbarButtonSizing::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        error = winrt::to_hresult();
        OutputDebugStringW(L"Pilox taskbar button width update failed with an unexpected exception.\n");
    }
}

/// Fits the requested button-width ranges into the available row width.
static std::vector<int> FitTaskbarWidths(const std::vector<TaskbarButtonWidthRange>& buttons, int available) {
    std::vector<int> widths;
    widths.reserve(buttons.size());
    int fixed = 0;
    int stretch = 0;
    for (const TaskbarButtonWidthRange& button : buttons) {
        fixed += button.minimum + button.gap;
        stretch += button.maximum - button.minimum;
    }
    float fraction = 1.0F;
    if (stretch > 0) {
        fraction = std::clamp(static_cast<float>(available - fixed) / stretch, 0.0F, 1.0F);
    }
    int used = fixed;
    for (const TaskbarButtonWidthRange& button : buttons) {
        int extra = static_cast<int>((button.maximum - button.minimum) * fraction);
        widths.push_back(button.minimum + extra);
        used += extra;
    }
    int remainder = available - used;
    if (fraction < 1.0F) {
        for (size_t index = 0; index < buttons.size() && remainder > 0; ++index) {
            if (buttons[index].maximum > buttons[index].minimum) {
                ++widths[index];
                --remainder;
            }
        }
    }
    return widths;
}

/// Groups button width ranges and distributes the available taskbar width.
std::vector<int> LayoutTaskbarButtonWidths(const std::vector<TaskbarButtonWidthRange>& buttons,
        int available) {
    std::vector<TaskbarButtonWidthRange> groups;
    std::vector<size_t> starts;
    for (size_t index = 0; index < buttons.size(); ++index) {
        const TaskbarButtonWidthRange& button = buttons[index];
        if (index && button.group && button.group == buttons[index - 1].group) {
            groups.back().minimum += button.minimum;
            groups.back().maximum += button.maximum;
            groups.back().gap += button.gap;
        } else {
            groups.push_back(button);
            starts.push_back(index);
        }
    }
    starts.push_back(buttons.size());
    std::vector<int> groupWidths = FitTaskbarWidths(groups, available);
    std::vector<int> widths;
    widths.reserve(buttons.size());
    for (size_t index = 0; index < groups.size(); ++index) {
        int count = static_cast<int>(starts[index + 1] - starts[index]);
        int previous = 0;
        for (int button = 0; button < count; ++button) {
            int edge = MulDiv(groupWidths[index], button + 1, count);
            widths.push_back(edge - previous);
            previous = edge;
        }
    }
    return widths;
}

/// Calculates icon-only width from native icon dimensions and theme margins.
int MeasureTaskbarButtonIconWidth(const TaskbarButtonMetrics& metrics) {
    return metrics.icon.cx + metrics.iconMargins.cxLeftWidth + metrics.iconMargins.cxRightWidth
        + metrics.groupOverhang + metrics.groupDivider;
}

/// Calculates the requested width for a labeled or icon-only taskbar button.
int MeasureTaskbarButtonWidth(const TaskbarButtonMetrics& metrics, TaskbarButtonRole role, bool labels) {
    if (!labels || role == TaskbarButtonRole::Launcher) {
        return metrics.icon.cx + metrics.labelMargins.cxLeftWidth + metrics.labelMargins.cxRightWidth
            + metrics.groupOverhang + metrics.groupDivider + metrics.touchPadding;
    }
    if (role == TaskbarButtonRole::Window || role == TaskbarButtonRole::Combined) {
        int referenceWidth = metrics.referenceIcon.cx * 5;
        return std::max(referenceWidth, metrics.minimumWindowWidth);
    }
    return MeasureTaskbarButtonIconWidth(metrics);
}

/// Calculates button height from native icon-box dimensions and theme margins.
int MeasureTaskbarButtonHeight(const TaskbarButtonMetrics& metrics) {
    return metrics.iconBox.cy + metrics.labelMargins.cyTopHeight + metrics.labelMargins.cyBottomHeight;
}

/// Selects the native taskband theme class for the icon size and light or dark appearance.
static const wchar_t* ButtonThemeClass(bool smallIcons, bool light) {
    if (smallIcons) {
        if (light) {
            return L"TaskBand2CompositedSmallIconsLight::Taskband2";
        }
        return L"TaskBand2CompositedSmallIcons::Taskband2";
    }
    if (light) {
        return L"TaskBand2CompositedLight::Taskband2";
    }
    return L"TaskBand2Composited::Taskband2";
}

/// Reads the icon-background size used by the native taskband preference.
static int BackgroundIconSize(bool smallIcons) {
    const wchar_t* name = smallIcons ? L"ImmersiveIconBackgroundSizeSmall" : L"ImmersiveIconBackgroundSize";
    DWORD value = smallIcons ? 16 : 24;
    DWORD bytes = sizeof(value);
    LSTATUS result = RegGetValueW(HKEY_CURRENT_USER, AdvancedSettings, name, RRF_RT_REG_DWORD, nullptr,
        &value, &bytes);
    if (result != ERROR_SUCCESS) {
        RegGetValueW(HKEY_LOCAL_MACHINE, AdvancedSettings, name, RRF_RT_REG_DWORD, nullptr, &value, &bytes);
    }
    return static_cast<int>(value);
}

/// Scales each native content margin from 96 DPI to the requested DPI.
static void ScaleContentMargins(MARGINS& margins, UINT dpi) {
    margins.cxLeftWidth = MulDiv(margins.cxLeftWidth, dpi, 96);
    margins.cxRightWidth = MulDiv(margins.cxRightWidth, dpi, 96);
    margins.cyTopHeight = MulDiv(margins.cyTopHeight, dpi, 96);
    margins.cyBottomHeight = MulDiv(margins.cyBottomHeight, dpi, 96);
}

/// Loads native theme and system measurements used to size taskbar buttons.
static HRESULT LoadMetrics(HTHEME theme, UINT dpi, bool smallIcons, TaskbarButtonMetrics& metrics) {
    HMODULE user = GetModuleHandleW(L"user32.dll");
    if (!user) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    MetricForDpi metric = reinterpret_cast<MetricForDpi>(GetProcAddress(user, "GetSystemMetricsForDpi"));
    if (!metric) {
        return E_NOTIMPL;
    }
    HRESULT result = GetThemeMargins(theme, nullptr, 1, 0, TMT_CONTENTMARGINS, nullptr,
        &metrics.windowMargins);
    if (FAILED(result)) {
        return result;
    }
    ScaleContentMargins(metrics.windowMargins, dpi);
    result = GetThemeMargins(theme, nullptr, 5, 1, TMT_CONTENTMARGINS, nullptr,
        &metrics.labelMargins);
    if (FAILED(result)) {
        return result;
    }
    ScaleContentMargins(metrics.labelMargins, dpi);
    result = GetThemeMargins(theme, nullptr, 5, 1, TMT_SIZINGMARGINS, nullptr,
        &metrics.iconMargins);
    if (FAILED(result)) {
        return result;
    }
    int edge = MulDiv(4, dpi, 96);
    metrics.iconMargins.cxLeftWidth += edge;
    metrics.iconMargins.cxRightWidth += edge;
    metrics.iconMargins.cyTopHeight += edge;
    metrics.iconMargins.cyBottomHeight += edge;
    GetThemeMetric(theme, nullptr, 6, 0, TMT_WIDTH, &metrics.groupOverhang);
    GetThemeMetric(theme, nullptr, 10, 0, TMT_WIDTH, &metrics.groupDivider);
    if (smallIcons) {
        metrics.icon = SIZE{ metric(SM_CXSMICON, dpi), metric(SM_CYSMICON, dpi) };
    } else {
        int image = MulDiv(24, dpi, 96);
        metrics.icon = SIZE{ image, image };
    }
    int width = metric(smallIcons ? SM_CXSMICON : SM_CXICON, dpi);
    int height = metric(smallIcons ? SM_CYSMICON : SM_CYICON, dpi);
    int background = MulDiv(BackgroundIconSize(smallIcons), dpi, 96);
    metrics.iconBox = SIZE{ std::max(width, background), std::max(height, background) };
    background = MulDiv(BackgroundIconSize(false), dpi, 96);
    metrics.referenceIcon = SIZE{
        std::max(metric(SM_CXICON, dpi), background),
        std::max(metric(SM_CYICON, dpi), background)
    };
    metrics.minimumWindowWidth = metric(SM_CXMINIMIZED, dpi);
    return S_OK;
}

/// Creates regular and bold taskbar fonts from the current native nonclient metrics.
static HRESULT LoadFonts(UINT dpi, HFONT& regular, HFONT& bold) {
    HMODULE user = GetModuleHandleW(L"user32.dll");
    if (!user) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    ParametersForDpi parameters =
        reinterpret_cast<ParametersForDpi>(GetProcAddress(user, "SystemParametersInfoForDpi"));
    if (!parameters) {
        return E_NOTIMPL;
    }
    NONCLIENTMETRICSW values{};
    values.cbSize = sizeof(values);
    if (!parameters(SPI_GETNONCLIENTMETRICS, sizeof(values), &values, 0, dpi)) {
        return E_FAIL;
    }
    values.lfCaptionFont.lfWeight = FW_NORMAL;
    regular = CreateFontIndirectW(&values.lfCaptionFont);
    if (!regular) {
        return E_OUTOFMEMORY;
    }
    values.lfCaptionFont.lfWeight = FW_BOLD;
    bold = CreateFontIndirectW(&values.lfCaptionFont);
    if (!bold) {
        DeleteObject(regular);
        regular = nullptr;
        return E_OUTOFMEMORY;
    }
    return S_OK;
}

/// Closes the theme and deletes the fonts owned by this measurement state.
TaskbarButtonTheme::~TaskbarButtonTheme() {
    Close();
}

/// Loads the native taskband theme, fonts and measurements for the selected DPI.
HRESULT TaskbarButtonTheme::Open(UINT dpi, bool smallIcons, bool light) {
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    ThemeForDpi open = reinterpret_cast<ThemeForDpi>(GetProcAddress(module, "OpenThemeDataForDpi"));
    if (!open) {
        return E_NOTIMPL;
    }
    HTHEME candidate = open(nullptr, ButtonThemeClass(smallIcons, light), dpi);
    if (!candidate) {
        return E_FAIL;
    }
    TaskbarButtonMetrics candidateMetrics;
    HRESULT result = LoadMetrics(candidate, dpi, smallIcons, candidateMetrics);
    HFONT regular = nullptr;
    HFONT bold = nullptr;
    if (SUCCEEDED(result)) {
        result = LoadFonts(dpi, regular, bold);
    }
    if (FAILED(result)) {
        CloseThemeData(candidate);
        return result;
    }
    Close();
    theme = candidate;
    regularFont = regular;
    boldFont = bold;
    metrics = candidateMetrics;
    return S_OK;
}

/// Closes the theme, releases owned fonts and clears cached button metrics.
void TaskbarButtonTheme::Close() {
    if (theme) {
        CloseThemeData(theme);
        theme = nullptr;
    }
    if (regularFont) {
        DeleteObject(regularFont);
        regularFont = nullptr;
    }
    if (boldFont) {
        DeleteObject(boldFont);
        boldFont = nullptr;
    }
    metrics = TaskbarButtonMetrics{};
}

/// Returns the currently opened native taskband theme handle.
HTHEME TaskbarButtonTheme::GetTheme() const {
    return theme;
}

/// Returns the requested regular or bold taskbar font owned by this theme state.
HFONT TaskbarButtonTheme::GetFont(bool bold) const {
    if (bold) {
        return boldFont;
    }
    return regularFont;
}

/// Returns the cached native button metrics.
const TaskbarButtonMetrics& TaskbarButtonTheme::GetMetrics() const {
    return metrics;
}

/// Reads the requested native taskbar button font for the selected DPI and appearance.
HRESULT ReadTaskbarButtonFont(UINT dpi, bool light, LOGFONTW& font) {
    HTHEME theme = OpenThemeDataForDpi(nullptr, ButtonThemeClass(true, light), dpi);
    if (!theme) {
        return E_FAIL;
    }
    HRESULT result = GetThemeFont(theme, nullptr, 5, 1, TMT_FONT, &font);
    CloseThemeData(theme);
    return result;
}

/// Reads an appearance DWORD while retaining the supplied default when no value is available.
static DWORD ReadAppearanceSetting(const wchar_t* path, const wchar_t* name, DWORD fallback) {
    DWORD value = fallback;
    DWORD bytes = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, path, name, RRF_RT_REG_DWORD, nullptr, &value, &bytes);
    return value;
}

/// Creates the noninteractive painting surface owned by a styled taskbar button.
TaskbarButtonAppearance::TaskbarButtonAppearance(TaskbarStyleChanges& suppliedChanges,
        InstanceHandle suppliedHandle, const Control& suppliedButton, const Grid& suppliedRoot,
        TaskbarAnimationClock suppliedClock)
        : changes(suppliedChanges),
        handle(suppliedHandle),
        button(suppliedButton),
        root(suppliedRoot),
        surface(),
        clock(suppliedClock) {
    surface.Name(L"PiloxTaskbarButtonPainting");
    surface.IsHitTestVisible(false);
}

/// Subscribes to layout, theme and visual-state changes and initializes button painting.
void TaskbarButtonAppearance::Attach() {
    if (layoutAttached) {
        return;
    }
    root.Children().InsertAt(0, surface);
    std::weak_ptr<TaskbarButtonAppearance> weak = weak_from_this();
    EventHandler<InspectableValue> layout(std::move(weak), &TaskbarButtonAppearance::OnLayoutUpdated);
    layoutToken = root.LayoutUpdated(layout);
    layoutAttached = true;
    std::weak_ptr<TaskbarButtonAppearance> themeWeak = weak_from_this();
    TypedEventHandler<FrameworkElement, InspectableValue> theme(std::move(themeWeak),
        &TaskbarButtonAppearance::OnThemeChanged);
    themeToken = root.ActualThemeChanged(theme);
    themeAttached = true;
    Refresh();
}

/// Finds the button's visual-state groups and synchronizes their event subscriptions.
void TaskbarButtonAppearance::SubscribeVisualStates() {
    std::vector<VisualStateGroup> groups;
    for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(root)) {
        groups.push_back(group);
    }
    FrameworkElement progress = ProgressElement();
    if (progress && VisualTreeHelper::GetChildrenCount(progress)) {
        FrameworkElement content = VisualTreeHelper::GetChild(progress, 0).try_as<FrameworkElement>();
        if (content) {
            for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(content)) {
                groups.push_back(group);
            }
        }
    }
    SynchronizeGroupStates(groups);
}

/// Removes stale visual-state subscriptions and records the current groups.
void TaskbarButtonAppearance::SynchronizeGroupStates(const std::vector<VisualStateGroup>& groups) {
    size_t index = stateEvents.size();
    while (index > 0) {
        --index;
        TaskbarVisualStateSubscription& subscription = stateEvents[index];
        if (std::find(groups.begin(), groups.end(), subscription.group) == groups.end()) {
            subscription.group.CurrentStateChanging(subscription.changingToken);
            subscription.group.CurrentStateChanged(subscription.token);
            stateEvents.erase(stateEvents.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    for (const VisualStateGroup& group : groups) {
        bool subscribed = false;
        for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
            if (subscription.group == group) {
                subscribed = true;
                break;
            }
        }
        if (subscribed) {
            continue;
        }
        std::weak_ptr<TaskbarButtonAppearance> stateWeak = weak_from_this();
        VisualStateChangedEventHandler callback(std::move(stateWeak),
            &TaskbarButtonAppearance::OnStateChanged);
        std::weak_ptr<TaskbarButtonAppearance> changingWeak = weak_from_this();
        VisualStateChangedEventHandler changing(std::move(changingWeak),
            &TaskbarButtonAppearance::OnStateChanging);
        TaskbarVisualStateSubscription subscription;
        subscription.group = group;
        subscription.token = group.CurrentStateChanged(callback);
        subscription.changingToken = group.CurrentStateChanging(changing);
        stateEvents.push_back(subscription);
        dirty = true;
    }
}

/// Returns a group's pending transition state or its current settled state.
VisualState TaskbarButtonAppearance::DesiredState(const VisualStateGroup& group) const {
    for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
        if (subscription.group == group && subscription.pending) {
            return subscription.pending;
        }
    }
    return group.CurrentState();
}

/// Updates animation settings and requests a button repaint.
void TaskbarButtonAppearance::ConfigureAnimations(const TaskbarAnimationSettings& settings) {
    animation.Configure(settings);
    dirty = true;
    Update();
}

/// Returns whether this button is subscribed to rendering frames.
bool TaskbarButtonAppearance::IsAnimating() const {
    return renderingAttached;
}

/// Adds or removes the rendering callback used while button animations are active.
void TaskbarButtonAppearance::SetRendering(bool enabled) {
    if (enabled == renderingAttached) {
        return;
    }
    if (enabled) {
        std::weak_ptr<TaskbarButtonAppearance> weak = weak_from_this();
        EventHandler<InspectableValue> callback(std::move(weak), &TaskbarButtonAppearance::OnRendering);
        renderingToken = winrt::Windows::UI::Xaml::Media::CompositionTarget::Rendering(callback);
    } else {
        winrt::Windows::UI::Xaml::Media::CompositionTarget::Rendering(renderingToken);
    }
    renderingAttached = enabled;
}

/// Updates button painting for a rendering frame.
void TaskbarButtonAppearance::OnRendering(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    OnLayoutUpdated(nullptr, nullptr);
}

/// Reloads palette and font-dependent state and refreshes button painting.
void TaskbarButtonAppearance::Refresh() {
    captionDpi = 0;
    winrt::check_hresult(palette.Load());
    animation.Configure(LoadTaskbarAnimationSettings());
    transparent = ReadAppearanceSetting(Personalize, L"EnableTransparency", 1) != 0;
    accent = ReadAppearanceSetting(Personalize, L"ColorPrevalence", 0) != 0;
    automaticColor = ReadAppearanceSetting(L"Control Panel\\Desktop", L"AutoColorization", 0) != 0;
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    highContrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0)
        && (contrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
    dirty = true;
    Update();
}

/// Collects the current interaction, running, attention and progress state of the button.
TaskbarButtonState TaskbarButtonAppearance::CurrentState() const {
    TaskbarButtonState state;
    bool light = root.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    if (light) {
        state.theme = TaskbarButtonColorTheme::Light;
    } else {
        state.theme = TaskbarButtonColorTheme::Dark;
    }
    if (highContrast) {
        COLORREF window = GetSysColor(COLOR_WINDOW);
        int brightness = GetRValue(window) + GetGValue(window) + GetBValue(window);
        if (brightness >= 384) {
            state.theme = TaskbarButtonColorTheme::HighContrastLight;
        } else {
            state.theme = TaskbarButtonColorTheme::HighContrastDark;
        }
    } else if (!light && accent) {
        state.theme = TaskbarButtonColorTheme::Accent;
    }
    state.transparent = transparent;
    state.automaticColor = automaticColor;
    state.focused = button.FocusState() == winrt::Windows::UI::Xaml::FocusState::Keyboard;
    for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(root)) {
        VisualState current = DesiredState(group);
        if (!current) {
            continue;
        }
        winrt::hstring name = current.Name();
        std::wstring_view value(name);
        if (group.Name() == L"CommonStates") {
            state.active = value.find(L"Active") != std::wstring_view::npos;
            state.hovered = value.find(L"PointerOver") != std::wstring_view::npos;
            state.pressed = value.find(L"Pressed") != std::wstring_view::npos;
            state.attention = value.find(L"RequestingAttention") != std::wstring_view::npos;
        } else if (group.Name() == L"RunningIndicatorStates") {
            state.running = value != L"NoRunningIndicator";
        }
    }
    ReadProgress(state);
    return state;
}

/// Finds the native progress element within the taskbar button.
FrameworkElement TaskbarButtonAppearance::ProgressElement() const {
    for (const UIElement& child : root.Children()) {
        FrameworkElement element = child.try_as<FrameworkElement>();
        if (element && element.Name() == L"ProgressIndicator" && element.try_as<RangeBase>()) {
            return element;
        }
    }
    return nullptr;
}

/// Copies the native progress state into the button-painting state.
void TaskbarButtonAppearance::ReadProgress(TaskbarButtonState& state) const {
    if (state.running) {
        return;
    }
    RangeBase progress = ProgressElement().try_as<RangeBase>();
    if (!progress
            || progress.Visibility() != Visibility::Visible
            || progress.Maximum() <= progress.Minimum()) {
        return;
    }
    if (progress.Value() == progress.Minimum()) {
        bool windowLabel = false;
        for (const UIElement& child : root.Children()) {
            FrameworkElement element = child.try_as<FrameworkElement>();
            if (element
                    && element.Name() == L"LabelControl"
                    && element.Visibility() == Visibility::Visible) {
                windowLabel = true;
                break;
            }
        }
        if (!windowLabel) {
            return;
        }
    }
    state.running = true;
    state.progress = 1;
    double fraction = (progress.Value() - progress.Minimum()) / (progress.Maximum() - progress.Minimum());
    fraction = std::clamp(fraction, 0.0, 1.0);
    state.progressValue = 1 + static_cast<DWORD>(std::lround(fraction * 65533.0));
    if (!VisualTreeHelper::GetChildrenCount(progress)) {
        return;
    }
    FrameworkElement content = VisualTreeHelper::GetChild(progress, 0).as<FrameworkElement>();
    for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(content)) {
        VisualState current = DesiredState(group);
        if (!current || group.Name() != L"CommonStates") {
            continue;
        }
        winrt::hstring name = current.Name();
        if (name == L"Paused") {
            state.progress = 3;
        } else if (name == L"Error") {
            state.progress = 2;
        } else if (std::wstring_view(name).find(L"Indeterminate") != std::wstring_view::npos) {
            state.progressValue = 0xFFFF;
        }
    }
}

/// Tracks a native indicator's visibility before hiding its painting.
void TaskbarButtonAppearance::HideIndicator(const UIElement& element) {
    bool watched = false;
    for (const TaskbarVisibilitySubscription& subscription : hiddenIndicators) {
        if (subscription.element == element) {
            watched = true;
            break;
        }
    }
    if (!watched) {
        std::weak_ptr<TaskbarButtonAppearance> weak = weak_from_this();
        winrt::Windows::UI::Xaml::DependencyPropertyChangedCallback callback(std::move(weak),
            &TaskbarButtonAppearance::OnIndicatorVisibilityChanged);
        int64_t token = element.RegisterPropertyChangedCallback(UIElement::VisibilityProperty(), callback);
        TaskbarVisibilitySubscription subscription{ element, token };
        hiddenIndicators.push_back(subscription);
        changes.OverrideProperty(handle, element, UIElement::VisibilityProperty(),
            winrt::box_value(Visibility::Collapsed));
    }
    if (element.Visibility() != Visibility::Collapsed) {
        element.Visibility(Visibility::Collapsed);
    }
}

/// Removes a tracked indicator and restores the visibility owned by this painter.
void TaskbarButtonAppearance::ReleaseIndicator(const UIElement& element) {
    size_t index = hiddenIndicators.size();
    while (index > 0) {
        --index;
        const TaskbarVisibilitySubscription& subscription = hiddenIndicators[index];
        if (subscription.element == element) {
            element.UnregisterPropertyChangedCallback(UIElement::VisibilityProperty(), subscription.token);
            hiddenIndicators.erase(hiddenIndicators.begin() + static_cast<ptrdiff_t>(index));
            changes.RestoreProperty(handle, element, UIElement::VisibilityProperty());
        }
    }
}

/// Reapplies the indicator visibility override and reports event-handler failures.
void TaskbarButtonAppearance::OnIndicatorVisibilityChanged(
        const winrt::Windows::UI::Xaml::DependencyObject& sender,
        const winrt::Windows::UI::Xaml::DependencyProperty& property) {
    UNREFERENCED_PARAMETER(property);
    try {
        UIElement element = sender.as<UIElement>();
        if (layoutAttached && element.Visibility() != Visibility::Collapsed) {
            element.Visibility(Visibility::Collapsed);
        }
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    }
}

/// Tracks and clips native children replaced by the custom button-painting surface.
void TaskbarButtonAppearance::HideNativePainting() {
    size_t index = clippedChildren.size();
    while (index > 0) {
        --index;
        uint32_t position = 0;
        if (!root.Children().IndexOf(clippedChildren[index], position)) {
            ReleaseIndicator(clippedChildren[index]);
            changes.RestoreProperty(handle, clippedChildren[index], UIElement::ClipProperty());
            clippedChildren.erase(clippedChildren.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    for (const UIElement& child : root.Children()) {
        FrameworkElement element = child.try_as<FrameworkElement>();
        if (!element || child == surface) {
            continue;
        }
        winrt::hstring name = element.Name();
        bool background = name == L"BackgroundElement" || name.empty() && element.try_as<Border>();
        if (background
                || name == L"MostRecentlyUsedDivider"
                || name == L"RunningIndicator"
                || name == L"BeaconControl"
                || winrt::get_class_name(element) == L"Taskbar.Beacon") {
            HideIndicator(child);
        }
        if (background
                || name == L"RunningIndicator"
                || name == L"MostRecentlyUsedDivider"
                || name == L"BeaconControl"
                || winrt::get_class_name(element) == L"Taskbar.Beacon"
                || name == L"ProgressIndicator" && element.try_as<RangeBase>()) {
            RectangleGeometry existing = child.Clip().try_as<RectangleGeometry>();
            winrt::Windows::Foundation::Rect excluded{ -2, -2, 1, 1 };
            if (existing && existing.Rect() == excluded) {
                continue;
            }
            RectangleGeometry hidden;
            hidden.Rect(excluded);
            changes.OverrideProperty(handle, child, UIElement::ClipProperty(), hidden);
            if (std::find(clippedChildren.begin(), clippedChildren.end(), child) == clippedChildren.end()) {
                clippedChildren.push_back(child);
            }
            child.Clip(hidden);
        }
    }
}

/// Removes the replacement caption image and releases its cached text-rendering state.
void TaskbarButtonAppearance::DetachCaption() {
    if (!captionImage) {
        return;
    }
    uint32_t index = 0;
    if (surface.Children().IndexOf(captionImage, index)) {
        surface.Children().RemoveAt(index);
    }
    nativeCaption.IsVisible(captionVisible);
    captionImage = nullptr;
    nativeCaption = nullptr;
    caption = nullptr;
    captionDpi = 0;
    captionState = 0;
    captionText.clear();
}

/// Renders the native caption into the replacement image using the current font and DPI.
void TaskbarButtonAppearance::UpdateCaption(const TaskbarButtonState& state, UINT dpi, const SIZE& size) {
    winrt::Windows::UI::Xaml::Controls::TextBlock label{ nullptr };
    for (const UIElement& child : root.Children()) {
        winrt::Windows::UI::Xaml::Controls::TextBlock candidate =
            child.try_as<winrt::Windows::UI::Xaml::Controls::TextBlock>();
        if (candidate
                && candidate.Name() == L"LabelControl"
                && candidate.Visibility() == Visibility::Visible) {
            label = candidate;
            break;
        }
    }
    if (captionImage && caption != label) {
        DetachCaption();
    }
    if (!label || label.Text().empty() || label.ActualWidth() <= 0) {
        DetachCaption();
        return;
    }
    double scale = dpi / 96.0;
    SIZE pixels{ static_cast<LONG>(std::lround(label.ActualWidth() * scale)), size.cy };
    if (pixels.cx <= 0) {
        return;
    }
    bool light = state.theme == TaskbarButtonColorTheme::Light;
    int renderingState = state.active ? 5 : 1;
    if (state.attention) {
        renderingState = 4;
    } else if (state.pressed) {
        renderingState = 3;
    } else if (state.hovered) {
        renderingState = 2;
    }
    winrt::hstring value = label.Text();
    std::wstring text(value);
    if (!captionImage
            || captionDpi != dpi
            || captionLight != light
            || captionState != renderingState
            || captionSize.cx != pixels.cx
            || captionSize.cy != pixels.cy
            || captionText != text) {
        if (captionDpi != dpi || captionLight != light) {
            winrt::check_hresult(captionTheme.Open(dpi, true, light));
        }
        std::vector<BYTE> data;
        winrt::check_hresult(ReadTaskbarButtonTextPixels(captionTheme.GetTheme(),
            renderingState, text, pixels, data));
        winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap bitmap(pixels.cx, pixels.cy);
        winrt::com_ptr<Windows::Storage::Streams::IBufferByteAccess> buffer =
            bitmap.PixelBuffer().as<Windows::Storage::Streams::IBufferByteAccess>();
        BYTE* target = nullptr;
        winrt::check_hresult(buffer->Buffer(&target));
        std::memcpy(target, data.data(), data.size());
        bitmap.Invalidate();
        if (!captionImage) {
            winrt::Windows::UI::Xaml::Controls::Image image;
            image.Name(L"PiloxTaskbarCaption");
            image.IsHitTestVisible(false);
            Canvas::SetZIndex(image, 1);
            nativeCaption = ElementCompositionPreview::GetElementVisual(label);
            captionVisible = nativeCaption.IsVisible();
            surface.Children().Append(image);
            captionImage = image;
            caption = label;
        }
        captionImage.Source(bitmap);
        captionImage.Width(pixels.cx / scale);
        captionImage.Height(pixels.cy / scale);
        captionDpi = dpi;
        captionLight = light;
        captionState = renderingState;
        captionSize = pixels;
        captionText = std::move(text);
    }
    Canvas::SetLeft(captionImage, root.Padding().Left + label.Margin().Left);
    Canvas::SetTop(captionImage, 0);
    nativeCaption.IsVisible(false);
}

/// Reconciles button state, animation and layout and updates the painting surface.
void TaskbarButtonAppearance::Update() {
    if (!layoutAttached) {
        return;
    }
    SubscribeVisualStates();
    HideNativePainting();
    int columns = std::max(1, static_cast<int>(root.ColumnDefinitions().Size()));
    if (Grid::GetColumnSpan(surface) != columns) {
        Grid::SetColumnSpan(surface, columns);
    }
    winrt::Windows::UI::Xaml::Thickness padding = root.Padding();
    winrt::Windows::UI::Xaml::Thickness compensation{
        -padding.Left,
        -padding.Top,
        -padding.Right,
        -padding.Bottom
    };
    if (surface.Margin() != compensation) {
        surface.Margin(compensation);
    }
    double scale = root.XamlRoot() ? root.XamlRoot().RasterizationScale() : 1.0;
    UINT dpi = static_cast<UINT>(std::lround(scale * 96.0));
    SIZE size{ static_cast<LONG>(std::lround(root.ActualWidth() * scale)),
        static_cast<LONG>(std::lround(root.ActualHeight() * scale)) };
    if (size.cx <= 0 || size.cy <= 0) {
        return;
    }
    TaskbarButtonState state = CurrentState();
    UpdateCaption(state, dpi, size);
    ULONGLONG now = clock();
    TaskbarButtonAnimationFrame frame = animation.Sample(state, now);
    SetRendering(animation.IsActive(now));
    if (!dirty
            && state == previous
            && frame == previousAnimation
            && previousDpi == dpi
            && size.cx == previousSize.cx
            && size.cy == previousSize.cy) {
        return;
    }
    std::vector<TaskbarPaintRectangle> commands = PaintTaskbarButton(size, dpi, state, palette, frame);
    while (rectangles.size() < commands.size()) {
        XamlRectangle rectangle;
        rectangle.IsHitTestVisible(false);
        rectangles.push_back(rectangle);
        surface.Children().Append(rectangle);
    }
    surface.Width(root.ActualWidth());
    surface.Height(root.ActualHeight());
    for (size_t index = 0; index < rectangles.size(); ++index) {
        XamlRectangle rectangle = rectangles[index];
        if (index >= commands.size()) {
            rectangle.Visibility(Visibility::Collapsed);
            continue;
        }
        const TaskbarPaintRectangle& command = commands[index];
        const RECT& bounds = command.bounds;
        BYTE alpha = static_cast<BYTE>((command.color >> 24) * command.opacity / 255);
        winrt::Windows::UI::Color color{
            alpha,
            GetRValue(command.color),
            GetGValue(command.color),
            GetBValue(command.color)
        };
        rectangle.Fill(SolidColorBrush(color));
        rectangle.Width((bounds.right - bounds.left) / scale);
        rectangle.Height((bounds.bottom - bounds.top) / scale);
        Canvas::SetLeft(rectangle, bounds.left / scale);
        Canvas::SetTop(rectangle, bounds.top / scale);
        rectangle.Visibility(Visibility::Visible);
    }
    previous = state;
    previousAnimation = frame;
    previousSize = size;
    previousDpi = dpi;
    dirty = false;
}

/// Removes event subscriptions and restores the native painting state owned by this object.
HRESULT TaskbarButtonAppearance::Detach() {
    try {
        SetRendering(false);
        DetachCaption();
        if (layoutAttached) {
            root.LayoutUpdated(layoutToken);
            layoutAttached = false;
        }
        if (themeAttached) {
            root.ActualThemeChanged(themeToken);
            themeAttached = false;
        }
        for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
            subscription.group.CurrentStateChanging(subscription.changingToken);
            subscription.group.CurrentStateChanged(subscription.token);
        }
        stateEvents.clear();
        for (const TaskbarVisibilitySubscription& subscription : hiddenIndicators) {
            subscription.element.UnregisterPropertyChangedCallback(UIElement::VisibilityProperty(),
                subscription.token);
        }
        hiddenIndicators.clear();
        uint32_t index = 0;
        if (root.Children().IndexOf(surface, index)) {
            root.Children().RemoveAt(index);
        }
        surface.Children().Clear();
        rectangles.clear();
        clippedChildren.clear();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    }
    return error;
}

/// Refreshes button painting after layout and records callback failures.
void TaskbarButtonAppearance::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        error = winrt::to_hresult();
        OutputDebugStringW(L"Pilox taskbar painting failed with an unexpected exception.\n");
    }
}

/// Records an incoming visual state and refreshes the button transition.
void TaskbarButtonAppearance::OnStateChanging(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments) {
    for (TaskbarVisualStateSubscription& subscription : stateEvents) {
        if (subscription.group == sender) {
            subscription.pending = arguments.NewState();
            break;
        }
    }
    OnLayoutUpdated(nullptr, nullptr);
}

/// Commits the visual-state change and refreshes button painting.
void TaskbarButtonAppearance::OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(arguments);
    for (TaskbarVisualStateSubscription& subscription : stateEvents) {
        if (subscription.group == sender) {
            subscription.pending = nullptr;
            break;
        }
    }
    OnLayoutUpdated(nullptr, nullptr);
}

/// Reloads theme-dependent button painting and records callback failures.
void TaskbarButtonAppearance::OnThemeChanged(const winrt::Windows::UI::Xaml::FrameworkElement& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        Refresh();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        error = winrt::to_hresult();
        OutputDebugStringW(L"Pilox taskbar palette refresh failed with an unexpected exception.\n");
    }
}

/// Appends a visible, nonempty colored rectangle to the button paint list.
static void AddRectangle(std::vector<TaskbarPaintRectangle>& paint, const RECT& bounds, DWORD color,
        BYTE opacity = 255) {
    if (bounds.right <= bounds.left || bounds.bottom <= bounds.top || !opacity || !(color >> 24)) {
        return;
    }
    TaskbarPaintRectangle rectangle{ bounds, color, opacity };
    paint.push_back(rectangle);
}

/// Adds the four edge rectangles that form a button outline.
static void AddOutline(std::vector<TaskbarPaintRectangle>& paint, const RECT& bounds, DWORD color,
        int thickness, bool skipBottom = false) {
    RECT top{ bounds.left, bounds.top, bounds.right, bounds.top + thickness };
    RECT bottom{ bounds.left, bounds.bottom - thickness, bounds.right, bounds.bottom };
    LONG sideBottom = skipBottom ? bounds.bottom : bottom.top;
    RECT left{ bounds.left, top.bottom, bounds.left + thickness, sideBottom };
    RECT right{ bounds.right - thickness, top.bottom, bounds.right, sideBottom };
    AddRectangle(paint, top, color);
    if (!skipBottom) {
        AddRectangle(paint, bottom, color);
    }
    AddRectangle(paint, left, color);
    AddRectangle(paint, right, color);
}

/// Adjusts the accent color's brightness and saturation for taskbar painting.
DWORD AdjustTaskbarAccent(DWORD color, int brightness, int saturation) {
    double red = GetRValue(color) / 255.0;
    double green = GetGValue(color) / 255.0;
    double blue = GetBValue(color) / 255.0;
    double high = std::max(red, std::max(green, blue));
    double low = std::min(red, std::min(green, blue));
    double span = high - low;
    double hue = 0;
    if (span > 0) {
        if (high == red) {
            hue = (green - blue) / span;
        } else if (high == green) {
            hue = (blue - red) / span + 2.0;
        } else {
            hue = (red - green) / span + 4.0;
        }
        hue *= 60.0;
        if (hue < 0) {
            hue += 360.0;
        }
    }
    double strength = high > 0 ? span / high : 0;
    strength = std::min(strength, saturation / 255.0);
    high = std::max(high, brightness / 255.0);
    double chroma = high * strength;
    double secondary = chroma * (1.0 - std::abs(std::fmod(hue / 60.0, 2.0) - 1.0));
    double offset = high - chroma;
    red = 0;
    green = 0;
    blue = 0;
    if (hue < 60) {
        red = chroma;
        green = secondary;
    } else if (hue < 120) {
        red = secondary;
        green = chroma;
    } else if (hue < 180) {
        green = chroma;
        blue = secondary;
    } else if (hue < 240) {
        green = secondary;
        blue = chroma;
    } else if (hue < 300) {
        red = secondary;
        blue = chroma;
    } else {
        red = chroma;
        blue = secondary;
    }
    BYTE r = static_cast<BYTE>(std::lround((red + offset) * 255.0));
    BYTE g = static_cast<BYTE>(std::lround((green + offset) * 255.0));
    BYTE b = static_cast<BYTE>(std::lround((blue + offset) * 255.0));
    return RGB(r, g, b) | 0xFF000000;
}

/// Selects the progress-bar color from the button state and accent palette.
static DWORD BarColor(const TaskbarButtonState& state, const TaskbarButtonPalette& palette) {
    if (state.progress == 1 || state.progressValue == 0xFFFF) {
        return 0xFF39E64D;
    }
    if (state.progress == 2) {
        return 0xFF0000FF;
    }
    if (state.progress == 3) {
        return 0xFF00F0FF;
    }
    if (state.theme == TaskbarButtonColorTheme::Light) {
        return palette.Color(4);
    }
    DWORD accent = palette.Color(state.automaticColor ? 1 : 2);
    int brightness = state.automaticColor ? 255 : 179;
    int saturation = state.theme == TaskbarButtonColorTheme::Accent ? 89 : 140;
    return AdjustTaskbarAccent(accent, brightness, saturation);
}

/// Interpolates each color channel between two taskbar paint colors.
static DWORD BlendTaskbarColors(DWORD first, DWORD second, int amount) {
    DWORD color = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        DWORD value = ((first >> shift & 255) * amount + (second >> shift & 255) * (1000 - amount)) / 1000;
        color |= value << shift;
    }
    return color;
}

/// Adds the portions of a rectangle outside the omitted region.
static void AddRectangleExcept(std::vector<TaskbarPaintRectangle>& paint, const RECT& bounds,
        const RECT& omitted, DWORD color, BYTE opacity) {
    RECT intersection{};
    if (!IntersectRect(&intersection, &bounds, &omitted)) {
        AddRectangle(paint, bounds, color, opacity);
        return;
    }
    RECT top{ bounds.left, bounds.top, bounds.right, intersection.top };
    RECT bottom{ bounds.left, intersection.bottom, bounds.right, bounds.bottom };
    RECT left{ bounds.left, intersection.top, intersection.left, intersection.bottom };
    RECT right{ intersection.right, intersection.top, bounds.right, intersection.bottom };
    AddRectangle(paint, top, color, opacity);
    AddRectangle(paint, bottom, color, opacity);
    AddRectangle(paint, left, color, opacity);
    AddRectangle(paint, right, color, opacity);
}

/// Builds a fully settled animation frame from the current button state.
TaskbarButtonAnimationFrame SettledTaskbarButtonFrame(const TaskbarButtonState& state) {
    TaskbarButtonAnimationFrame frame;
    frame.active = state.active || state.attention ? 1000 : 0;
    frame.flashing = state.attention;
    frame.hover = state.hovered || state.pressed ? 1000 : 0;
    frame.bar = state.active || state.attention || state.hovered || state.pressed ? 1000 : 0;
    return frame;
}

/// Builds the taskbar button paint rectangles for the supplied state and animation frame.
std::vector<TaskbarPaintRectangle> PaintTaskbarButton(const SIZE& pixels, UINT dpi,
        const TaskbarButtonState& state, const TaskbarButtonPalette& palette) {
    TaskbarButtonAnimationFrame animation = SettledTaskbarButtonFrame(state);
    return PaintTaskbarButton(pixels, dpi, state, palette, animation);
}

/// Builds the taskbar button paint rectangles for the supplied state and animation frame.
std::vector<TaskbarPaintRectangle> PaintTaskbarButton(const SIZE& pixels, UINT dpi,
        const TaskbarButtonState& state, const TaskbarButtonPalette& palette,
        const TaskbarButtonAnimationFrame& animation) {
    std::vector<TaskbarPaintRectangle> paint;
    paint.reserve(16);
    RECT frame{ 0, 0, pixels.cx, pixels.cy };
    bool highContrast = state.theme == TaskbarButtonColorTheme::HighContrastLight
        || state.theme == TaskbarButtonColorTheme::HighContrastDark;
    bool hovered = state.hovered || state.pressed;
    bool light = state.theme == TaskbarButtonColorTheme::Light;
    bool darkContrast = state.theme == TaskbarButtonColorTheme::HighContrastDark;
    int focus = state.focused ? MulDiv(2, dpi, 96) : 0;
    RECT bar = frame;
    InflateRect(&bar, -focus, -focus);
    int height = 0;
    if (state.running) {
        height = MulDiv(highContrast ? 4 : 2, dpi, 96);
    }
    bar.top = bar.bottom - height;
    if (state.attention || animation.flashing) {
        bar.left = frame.left;
        bar.right = frame.right;
    } else {
        int edge = MulDiv(4, dpi, 96);
        int inset = edge - animation.bar * edge / 1000;
        bar.left += inset;
        bar.right -= inset;
    }
    RECT body = frame;
    body.bottom -= height;
    RECT indicator{ bar.left, frame.top, bar.right, bar.top };
    indicator.top = indicator.bottom - animation.active * (indicator.bottom - indicator.top) / 1000;
    if (!state.running) {
        SetRectEmpty(&indicator);
    }
    BYTE opacity = state.pressed ? 127 : static_cast<BYTE>(MulDiv(255, animation.hover, 1000));
    if (highContrast) {
        if (hovered && (state.pressed || animation.hover > 0)) {
            RECT base = body;
            if (state.pressed) {
                ++base.top;
            }
            DWORD fill = palette.Color(darkContrast ? 0x12A : 0x147);
            DWORD outline = palette.Color(darkContrast ? 0x131 : 0x14F);
            if (state.pressed) {
                fill = palette.Color(darkContrast ? 0x12F : 0x14D);
                outline = palette.Color(darkContrast ? 0x12E : 0x14C);
            }
            AddRectangle(paint, base, fill | 0xFF000000);
            AddOutline(paint, base, outline | 0xFF000000, 1, true);
        }
        if (!IsRectEmpty(&indicator)) {
            if (state.pressed || !hovered) {
                ++indicator.top;
            }
            DWORD fill = palette.Color(darkContrast ? 0x12F : 0x14D);
            DWORD outline = palette.Color(darkContrast ? 0x12E : 0x14C);
            if (hovered && !state.pressed) {
                fill = palette.Color(darkContrast ? 0x12A : 0x147);
                outline = palette.Color(darkContrast ? 0x131 : 0x14F);
            }
            AddRectangle(paint, indicator, fill | 0xFF000000);
            AddOutline(paint, indicator, outline | 0xFF000000, 1, true);
        }
    } else {
        bool baseVisible = state.pressed || animation.hover > 0;
        bool baseCovered = state.running && animation.active >= 1000 && animation.bar >= 1000;
        if (baseVisible && !baseCovered) {
            AddRectangleExcept(paint, body, indicator, palette.Color(light ? 0x143 : 0x12A), opacity);
        }
        if (!IsRectEmpty(&indicator)) {
            if (light) {
                DWORD color = BlendTaskbarColors(palette.Color(0x145), palette.Color(0x144), animation.hover);
                AddRectangle(paint, indicator, color, state.pressed ? 127 : 255);
            } else {
                DWORD color = palette.Color(state.transparent ? 0x12B : 0x134);
                BYTE alpha = 255;
                if (state.theme == TaskbarButtonColorTheme::Accent) {
                    color = palette.Color(state.transparent ? 4 : 5);
                    alpha = state.transparent ? 128 : 255;
                }
                AddRectangle(paint, indicator, color, alpha);
                if (baseVisible) {
                    AddRectangle(paint, body, palette.Color(0x12A), opacity);
                }
            }
        }
    }
    if (state.progressValue) {
        RECT area{ bar.left, frame.top, bar.right, bar.top };
        RECT fill = area;
        DWORD color = 0xFF39E64D;
        BYTE alpha = 77;
        if (state.progressValue == 0xFFFF) {
            fill.right = fill.left + MulDiv(area.right - area.left, animation.progressExtent, 1000);
            alpha = animation.progressOpacity;
        } else {
            int completed = MulDiv(area.right - area.left, state.progressValue - 1, 0xFFFE);
            fill.right = fill.left + std::max(MulDiv(4, dpi, 96), completed);
            if (state.progress == 2) {
                color = 0xFF0000FF;
                alpha = 128;
            } else if (state.progress == 3) {
                color = 0xFF00F0FF;
            }
        }
        AddRectangle(paint, area, palette.Color(light ? 0x147 : 0x12A));
        AddRectangle(paint, fill, color & 0xFFFFFF | static_cast<DWORD>(alpha) << 24);
    }
    if (state.focused) {
        DWORD color = light ? 0xFF000000 : 0xFFFFFFFF;
        if (highContrast) {
            color = GetSysColor(COLOR_WINDOWTEXT) | 0xFF000000;
        }
        AddOutline(paint, frame, color, focus);
    }
    if (state.running) {
        if (highContrast) {
            AddRectangle(paint, bar, palette.Color(darkContrast ? 0x130 : 0x14E));
            AddOutline(paint, bar, palette.Color(darkContrast ? 0x12E : 0x14C), 1);
        } else {
            AddRectangle(paint, bar, BarColor(state, palette));
            if (!light && (state.pressed || animation.hover > 0)) {
                AddRectangle(paint, bar, palette.Color(0x12A), opacity);
            }
        }
    }
    if (state.attention || animation.flashing) {
        RECT flashBar{ frame.left, bar.top, frame.right, bar.bottom };
        RECT flashBody{ frame.left, frame.top, frame.right, bar.top };
        AddRectangle(paint, flashBar, 0xFF0072FF);
        DWORD color = 0x0072FF | static_cast<DWORD>(animation.flashOpacity) << 24;
        AddRectangle(paint, flashBody, color);
    }
    return paint;
}

/// Loads the native preference and color functions used by button painting.
HRESULT TaskbarButtonPalette::Load() {
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    ReadPreference read = reinterpret_cast<ReadPreference>(GetProcAddress(module, MAKEINTRESOURCEA(120)));
    ReadColor color = reinterpret_cast<ReadColor>(GetProcAddress(module, MAKEINTRESOURCEA(121)));
    if (!read || !color) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    TaskbarColorPreference current{};
    HRESULT result = read(&current, false);
    if (SUCCEEDED(result)) {
        preference = current;
        readColor = color;
    }
    return result;
}

/// Reads one native preference color from the loaded palette.
DWORD TaskbarButtonPalette::Color(DWORD type) const {
    return readColor(&preference, type, false, 1);
}

/// Selects the taskbar background using native contrast and transparency preferences.
DWORD TaskbarButtonPalette::Background(bool light) const {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    winrt::check_bool(SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0));
    if (contrast.dwFlags & HCF_HIGHCONTRASTON) {
        COLORREF value = GetSysColor(COLOR_WINDOW);
        return 0xFF000000 | value;
    }
    constexpr wchar_t key[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    DWORD transparent = 1;
    DWORD accent = 0;
    DWORD bytes = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER, key, L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &transparent,
        &bytes);
    bytes = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER, key, L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &accent, &bytes);
    if (accent) {
        DWORD value = Color(light ? 2 : 6);
        if (transparent) {
            return value & 0xFFFFFF | 0xCC000000;
        }
        return value;
    }
    if (light) {
        if (transparent) {
            return 0xFEF3F3F3;
        }
        return 0xFFF3F3F3;
    }
    if (transparent) {
        return 0x80202020;
    }
    return 0xFF202020;
}

/// Renders themed button text into an owned pixel buffer at the requested size.
HRESULT ReadTaskbarButtonTextPixels(HTHEME theme, int state, const std::wstring& text, const SIZE& size,
        std::vector<BYTE>& pixels, DWORD flags) {
    if (!theme || size.cx <= 0 || size.cy <= 0) {
        return E_INVALIDARG;
    }
    pixels.resize(static_cast<size_t>(size.cx) * size.cy * 4);
    LOGFONTW metrics{};
    HRESULT result = GetThemeFont(theme, nullptr, 5, state, TMT_FONT, &metrics);
    if (FAILED(result)) {
        return result;
    }
    HDC context = CreateCompatibleDC(nullptr);
    HFONT font = CreateFontIndirectW(&metrics);
    BITMAPINFO information{};
    information.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    information.bmiHeader.biWidth = size.cx;
    information.bmiHeader.biHeight = -size.cy;
    information.bmiHeader.biPlanes = 1;
    information.bmiHeader.biBitCount = 32;
    void* data = nullptr;
    HBITMAP bitmap =
        context ? CreateDIBSection(context, &information, DIB_RGB_COLORS, &data, nullptr, 0) : nullptr;
    if (!context || !font || !bitmap) {
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (font) {
            DeleteObject(font);
        }
        if (context) {
            DeleteDC(context);
        }
        return E_OUTOFMEMORY;
    }
    HGDIOBJ originalBitmap = SelectObject(context, bitmap);
    HGDIOBJ originalFont = SelectObject(context, font);
    std::memset(data, 0, pixels.size());
    RECT bounds{ 0, 0, size.cx, size.cy };
    DTTOPTS options{};
    options.dwSize = sizeof(options);
    options.dwFlags = DTT_COMPOSITED;
    result = DrawThemeTextEx(theme, context, 5, state, text.c_str(), static_cast<int>(text.size()), flags,
        &bounds, &options);
    if (SUCCEEDED(result)) {
        GdiFlush();
        std::memcpy(pixels.data(), data, pixels.size());
    }
    SelectObject(context, originalFont);
    SelectObject(context, originalBitmap);
    DeleteObject(bitmap);
    DeleteObject(font);
    DeleteDC(context);
    return result;
}

/// Records a failed taskbar-icon operation and its HRESULT.
static void ReportIconError(HRESULT result, const wchar_t* detail) {
    wchar_t text[256]{};
    swprintf_s(text, L"Pilox small taskbar icon update: 0x%08lX %.160s\n", result, detail);
    OutputDebugStringW(text);
}

/// Records the native icon element and the property changes owned by its replacement.
TaskbarButtonIcon::TaskbarButtonIcon(const FrameworkElement& suppliedButton, const Image& suppliedImage,
        const Grid& suppliedPanel)
        : button(suppliedButton),
        image(suppliedImage),
        replacement(),
        panel(suppliedPanel) {
    replacement.Name(L"PiloxTaskbarSmallIcon");
    replacement.IsHitTestVisible(false);
    replacement.Width(16);
    replacement.Height(16);
    replacement.Visibility(Visibility::Collapsed);
}

/// Finds the native window associated with this taskbar button's icon.
HWND TaskbarButtonIcon::ReadWindow() const {
    AutomationPeer peer = FrameworkElementAutomationPeer::FromElement(button);
    if (!peer) {
        peer = FrameworkElementAutomationPeer::CreatePeerForElement(button);
    }
    winrt::hstring identity = peer ? peer.GetAutomationId() : L"";
    if (!std::wstring_view(identity).starts_with(L"Window: ")) {
        return nullptr;
    }
    wchar_t* end = nullptr;
    unsigned long long address = wcstoull(identity.c_str() + 8, &end, 16);
    if (address && end && !*end) {
        return reinterpret_cast<HWND>(static_cast<uintptr_t>(address));
    }
    return nullptr;
}

/// Subscribes to icon source and layout changes and prepares the replacement bitmap.
void TaskbarButtonIcon::Attach() {
    if (attached) {
        return;
    }
    nativeVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(image);
    originalVisible = nativeVisual.IsVisible();
    uint32_t index = 0;
    if (!panel.Children().IndexOf(image, index)) {
        winrt::throw_hresult(E_UNEXPECTED);
    }
    panel.Children().InsertAt(index + 1, replacement);
    std::weak_ptr<TaskbarButtonIcon> layoutWeak = weak_from_this();
    EventHandler<InspectableValue> layout(std::move(layoutWeak), &TaskbarButtonIcon::OnLayoutUpdated);
    layoutToken = image.LayoutUpdated(layout);
    std::weak_ptr<TaskbarButtonIcon> openedWeak = weak_from_this();
    RoutedEventHandler opened(std::move(openedWeak), &TaskbarButtonIcon::OnImageOpened);
    openedToken = image.ImageOpened(opened);
    std::weak_ptr<TaskbarButtonIcon> sourceWeak = weak_from_this();
    DependencyPropertyChangedCallback source(std::move(sourceWeak), &TaskbarButtonIcon::OnSourceChanged);
    sourceToken = image.RegisterPropertyChangedCallback(Image::SourceProperty(), source);
    std::weak_ptr<TaskbarButtonIcon> opacityWeak = weak_from_this();
    DependencyPropertyChangedCallback opacity(std::move(opacityWeak), &TaskbarButtonIcon::OnOpacityChanged);
    opacityToken = image.RegisterPropertyChangedCallback(UIElement::OpacityProperty(), opacity);
    attached = true;
    ObserveSource();
    Update();
}

/// Removes subscriptions and restores icon properties owned by this replacement.
HRESULT TaskbarButtonIcon::Detach() {
    if (!attached) {
        return error;
    }
    ++generation;
    try {
        image.LayoutUpdated(layoutToken);
        image.ImageOpened(openedToken);
        if (sourceBitmap) {
            sourceBitmap.ImageOpened(sourceOpenedToken);
            sourceBitmap = nullptr;
        }
        image.UnregisterPropertyChangedCallback(Image::SourceProperty(), sourceToken);
        image.UnregisterPropertyChangedCallback(UIElement::OpacityProperty(), opacityToken);
        attached = false;
        uint32_t index = 0;
        if (panel.Children().IndexOf(replacement, index)) {
            panel.Children().RemoveAt(index);
        }
        nativeVisual.IsVisible(originalVisible);
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        ReportIconError(failure.code(), failure.message().c_str());
    }
    return error;
}

/// Copies the native icon's placement to the replacement image.
void TaskbarButtonIcon::CopyPlacement() {
    if (Grid::GetColumn(replacement) != Grid::GetColumn(image)) {
        Grid::SetColumn(replacement, Grid::GetColumn(image));
    }
    if (Grid::GetColumnSpan(replacement) != Grid::GetColumnSpan(image)) {
        Grid::SetColumnSpan(replacement, Grid::GetColumnSpan(image));
    }
    if (Grid::GetRow(replacement) != Grid::GetRow(image)) {
        Grid::SetRow(replacement, Grid::GetRow(image));
    }
    if (Grid::GetRowSpan(replacement) != Grid::GetRowSpan(image)) {
        Grid::SetRowSpan(replacement, Grid::GetRowSpan(image));
    }
    if (replacement.HorizontalAlignment() != image.HorizontalAlignment()) {
        replacement.HorizontalAlignment(image.HorizontalAlignment());
    }
    if (replacement.VerticalAlignment() != image.VerticalAlignment()) {
        replacement.VerticalAlignment(image.VerticalAlignment());
    }
    if (replacement.Margin() != image.Margin()) {
        replacement.Margin(image.Margin());
    }
    if (replacement.RenderTransform() != image.RenderTransform()) {
        replacement.RenderTransform(image.RenderTransform());
    }
    if (replacement.RenderTransformOrigin() != image.RenderTransformOrigin()) {
        replacement.RenderTransformOrigin(image.RenderTransformOrigin());
    }
    if (replacement.Stretch() != image.Stretch()) {
        replacement.Stretch(image.Stretch());
    }
    if (replacing && nativeVisual.IsVisible()) {
        nativeVisual.IsVisible(false);
    }
    Visibility visibility = replacing ? image.Visibility() : Visibility::Collapsed;
    if (replacement.Visibility() != visibility) {
        replacement.Visibility(visibility);
    }
    if (replacement.Opacity() != image.Opacity()) {
        replacement.Opacity(image.Opacity());
    }
}

/// Loads the requested icon image through its asynchronous source.
winrt::fire_and_forget TaskbarButtonIcon::LoadAsync(std::weak_ptr<TaskbarButtonIcon> owner,
        winrt::Windows::UI::Core::CoreDispatcher dispatcher, HWND window, UINT pixels, uint64_t request) {
    try {
        co_await winrt::resume_background();
        std::vector<BYTE> data;
        HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        HRESULT result = initialized;
        if (SUCCEEDED(initialized)) {
            result = ReadTaskbarSmallIconPixels(window, pixels, data);
            CoUninitialize();
        }
        co_await winrt::resume_foreground(dispatcher);
        std::shared_ptr<TaskbarButtonIcon> target = owner.lock();
        if (target) {
            target->ApplyBitmap(request, result, data);
        }
    } catch (const winrt::hresult_error& failure) {
        ReportIconError(failure.code(), failure.message().c_str());
    } catch (...) {
        ReportIconError(winrt::to_hresult(), L"Unexpected asynchronous exception.");
    }
}

/// Updates the property subscription used to observe the icon source.
void TaskbarButtonIcon::ObserveSource() {
    BitmapImage current = image.Source().try_as<BitmapImage>();
    if (current == sourceBitmap) {
        return;
    }
    if (sourceBitmap) {
        sourceBitmap.ImageOpened(sourceOpenedToken);
    }
    sourceBitmap = current;
    if (sourceBitmap) {
        std::weak_ptr<TaskbarButtonIcon> reference = weak_from_this();
        RoutedEventHandler callback(std::move(reference), &TaskbarButtonIcon::OnImageOpened);
        sourceOpenedToken = sourceBitmap.ImageOpened(callback);
    }
}

/// Reloads replacement pixels when the native icon or its source changes.
void TaskbarButtonIcon::RefreshBitmap() {
    dirty = false;
    ++generation;
    if (!window) {
        std::vector<BYTE> empty;
        ApplyBitmap(generation, S_FALSE, empty);
        return;
    }
    LoadAsync(weak_from_this(), image.Dispatcher(), window, pixels, generation);
}

/// Applies the prepared bitmap to the replacement icon image.
void TaskbarButtonIcon::ApplyBitmap(uint64_t request, HRESULT result, const std::vector<BYTE>& data) {
    if (!attached || request != generation) {
        return;
    }
    winrt::check_hresult(result);
    WriteableBitmap bitmap{ nullptr };
    if (result == S_OK) {
        winrt::check_hresult(CreateTaskbarSmallIconBitmap(pixels, data, bitmap));
    }
    ImageSource source = image.Source();
    if (bitmap) {
        source = bitmap;
    }
    replacing = source != nullptr;
    if (replacing) {
        replacement.Source(source);
        RectangleGeometry original = image.Clip();
        if (original) {
            RectangleGeometry copy;
            copy.Rect(original.Rect());
            copy.Transform(original.Transform());
            replacement.Clip(copy);
        } else {
            replacement.Clip(nullptr);
        }
    } else {
        nativeVisual.IsVisible(originalVisible);
        replacement.Source(nullptr);
    }
    CopyPlacement();
}

/// Synchronizes replacement icon content, visibility and placement.
void TaskbarButtonIcon::Update() {
    HWND currentWindow = ReadWindow();
    winrt::Windows::UI::Xaml::XamlRoot root = image.XamlRoot();
    UINT currentPixels;
    if (root) {
        currentPixels = static_cast<UINT>(std::lround(16 * root.RasterizationScale()));
    } else {
        currentPixels = 16;
    }
    if (window != currentWindow || pixels != currentPixels) {
        window = currentWindow;
        pixels = currentPixels;
        dirty = true;
    }
    if (dirty) {
        RefreshBitmap();
    }
    CopyPlacement();
}

/// Updates the replacement icon after native layout changes.
void TaskbarButtonIcon::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        ReportIconError(failure.code(), failure.message().c_str());
    } catch (...) {
        error = winrt::to_hresult();
        ReportIconError(error, L"Unexpected layout exception.");
    }
}

/// Refreshes replacement pixels after the image source finishes loading.
void TaskbarButtonIcon::OnImageOpened(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    dirty = true;
    OnLayoutUpdated(nullptr, nullptr);
}

/// Tracks a changed native icon source and refreshes its replacement.
void TaskbarButtonIcon::OnSourceChanged(const DependencyObject& sender, const DependencyProperty& property) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(property);
    try {
        ObserveSource();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        ReportIconError(error, failure.message().c_str());
    }
    dirty = true;
    OnLayoutUpdated(nullptr, nullptr);
}

/// Synchronizes replacement visibility after native icon opacity changes.
void TaskbarButtonIcon::OnOpacityChanged(const DependencyObject& sender, const DependencyProperty& property) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(property);
    try {
        CopyPlacement();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        ReportIconError(failure.code(), failure.message().c_str());
    }
}
