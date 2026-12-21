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

#include "TaskbarModel.h"
#include "TaskbarThumbnailStyling.h"
#include "TaskbarStyleChanges.h"
#include "TaskbarButton.h"
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Text.h>
#include <cmath>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <vssym32.h>

/// WinRT controls, layout events and media used by taskbar thumbnails.
using winrt::Windows::Foundation::Point;
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Canvas;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::FontIcon;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::TextBlock;
using winrt::Windows::UI::Xaml::CornerRadius;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::DependencyProperty;
using winrt::Windows::UI::Xaml::DependencyPropertyChangedCallback;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Media::FontFamily;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::SizeChangedEventArgs;
using winrt::Windows::UI::Xaml::SizeChangedEventHandler;
using winrt::Windows::UI::Xaml::Thickness;
using winrt::Windows::UI::Xaml::UIElement;

/// Inspectable alias for thumbnail property values.
/// Placement: ep_taskbar.ge.dll, CTaskListThumbnailWnd::_CalcBestSizeFromLayout, 0x180076B38.
using InspectableValue = winrt::Windows::Foundation::IInspectable;

/// Returns the XAML root's rasterization scale for a taskbar thumbnail.
static double ThumbnailScale(const FrameworkElement& element) {
    if (element.XamlRoot()) {
        return element.XamlRoot().RasterizationScale();
    }
    return 1.0;
}

/// Loads native thumbnail metrics for the element's scale and current appearance.
static TaskbarThumbnailMetrics ThumbnailMetrics(const FrameworkElement& element) {
    double scale = ThumbnailScale(element);
    TaskbarThumbnailMetrics metrics;
    bool light = element.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    winrt::check_hresult(ReadTaskbarThumbnailMetrics(static_cast<UINT>(std::lround(scale * 96)),
        light, metrics));
    return metrics;
}

/// Creates the thumbnail background brush from the native contrast and appearance preferences.
static SolidColorBrush ThumbnailBackground(const FrameworkElement& element) {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    winrt::check_bool(SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0));
    COLORREF value = 0;
    if (contrast.dwFlags & HCF_HIGHCONTRASTON) {
        value = GetSysColor(COLOR_WINDOW);
    } else if (element.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light) {
        value = RGB(0xE4, 0xE4, 0xE4);
    } else {
        TaskbarButtonPalette palette;
        winrt::check_hresult(palette.Load());
        DWORD accent = 0;
        DWORD bytes = sizeof(accent);
        RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &accent, &bytes);
        if (accent) {
            value = palette.Color(0x138);
        } else {
            value = RGB(0x28, 0x28, 0x28);
        }
    }
    winrt::Windows::UI::Color color{ 255, GetRValue(value), GetGValue(value), GetBValue(value) };
    return SolidColorBrush(color);
}

/// Creates the thumbnail outline brush from the measured native border color and opacity.
static SolidColorBrush ThumbnailOutline(const TaskbarThumbnailMetrics& metrics) {
    winrt::Windows::UI::Color color{ static_cast<BYTE>(metrics.borderAlpha), GetRValue(metrics.border),
        GetGValue(metrics.border), GetBValue(metrics.border) };
    return SolidColorBrush(color);
}

/// Calculates the thumbnail border thickness for its current rasterization scale.
static Thickness ThumbnailBorderThickness(const FrameworkElement& element) {
    double scale = ThumbnailScale(element);
    UINT dpi = static_cast<UINT>(std::lround(scale * 96));
    double width = dpi / 96.0 / scale;
    return Thickness{ width, width, width, 0 };
}

/// Applies the requested native thumbnail-font property to a text label.
void RefreshTaskbarThumbnailFont(const TextBlock& label,
        const winrt::Windows::UI::Xaml::DependencyProperty& property) {
    TaskbarThumbnailMetrics metrics = ThumbnailMetrics(label);
    if (property == TextBlock::FontFamilyProperty()) {
        FontFamily family(metrics.font.lfFaceName);
        label.FontFamily(family);
    } else if (property == TextBlock::FontSizeProperty()) {
        label.FontSize(std::abs(metrics.font.lfHeight) / ThumbnailScale(label));
    } else if (property == TextBlock::FontWeightProperty()) {
        winrt::Windows::UI::Text::FontWeight weight{ static_cast<uint16_t>(metrics.font.lfWeight) };
        label.FontWeight(weight);
    }
}

/// Returns the native brush or frame value required by the selected thumbnail property.
winrt::Windows::Foundation::IInspectable TaskbarThumbnailFrameValue(const FrameworkElement& element,
        const winrt::Windows::UI::Xaml::DependencyProperty& property) {
    if (property == Control::BorderBrushProperty() || property == Border::BorderBrushProperty()) {
        TaskbarThumbnailMetrics metrics = ThumbnailMetrics(element);
        return ThumbnailOutline(metrics);
    }
    if (property == Control::BorderThicknessProperty() || property == Border::BorderThicknessProperty()) {
        Thickness thickness;
        if (element.Name() == L"BackgroundBorder") {
            thickness = Thickness{};
        } else {
            thickness = ThumbnailBorderThickness(element);
        }
        return winrt::box_value(thickness);
    }
    return ThumbnailBackground(element);
}

/// Applies square thumbnail-frame properties to the supported element hierarchy.
void ApplyTaskbarThumbnailElement(TaskbarStyleChanges& changes, InstanceHandle handle,
        const std::wstring& type, const std::wstring& name, const FrameworkElement& element) {
    CornerRadius square{};
    Thickness zero{};
    Border border = element.try_as<Border>();
    Control control = element.try_as<Control>();
    if (border && (name == L"HoverFlyoutBackground" || name == L"BackgroundBorder")) {
        changes.OverrideProperty(handle, border, Border::BackgroundProperty(),
            ThumbnailBackground(element), true);
        changes.OverrideProperty(handle, border, Border::CornerRadiusProperty(),
            winrt::box_value(square), true);
        Thickness outline;
        if (name == L"HoverFlyoutBackground") {
            outline = ThumbnailBorderThickness(element);
        } else {
            outline = zero;
        }
        changes.OverrideProperty(handle, border, Border::BorderThicknessProperty(),
            winrt::box_value(outline), true);
    } else if (name == L"HoverFlyoutBackgroundControl") {
        changes.OverrideProperty(handle, element, UIElement::VisibilityProperty(),
            winrt::box_value(winrt::Windows::UI::Xaml::Visibility::Collapsed), true);
        if (control) {
            changes.OverrideProperty(handle, control, Control::CornerRadiusProperty(),
                winrt::box_value(square), true);
        }
    }
    if (control
        && (IsTaskbarThumbnailType(winrt::hstring(type))
            || type == L"Taskbar.FlyoutFrame"
            || name == L"CloseButton")) {
        changes.OverrideProperty(handle, control, Control::CornerRadiusProperty(), winrt::box_value(square));
    }
    if (type == L"Taskbar.TaskItemThumbnailView" && control) {
        TaskbarThumbnailMetrics metrics = ThumbnailMetrics(element);
        double scale = ThumbnailScale(element);
        Thickness padding{
            metrics.margins.cxLeftWidth / scale,
            metrics.margins.cyTopHeight / scale,
            metrics.margins.cxRightWidth / scale,
            metrics.margins.cyBottomHeight / scale
        };
        changes.OverrideProperty(handle, control, Control::PaddingProperty(), winrt::box_value(padding));
        double horizontal = padding.Left + padding.Right;
        changes.OverrideProperty(handle, element, FrameworkElement::MinWidthProperty(),
            winrt::box_value(100.0 + horizontal));
        changes.OverrideProperty(handle, element, FrameworkElement::MaxWidthProperty(),
            winrt::box_value(200.0 + horizontal));
    } else if (type == L"Taskbar.FlyoutFrame" && control) {
        TaskbarThumbnailMetrics metrics = ThumbnailMetrics(element);
        Thickness outline = ThumbnailBorderThickness(element);
        SolidColorBrush brush = ThumbnailOutline(metrics);
        changes.OverrideProperty(handle, control, Control::BorderThicknessProperty(),
            winrt::box_value(outline));
        changes.OverrideProperty(handle, control, Control::BorderBrushProperty(), brush);
        changes.OverrideProperty(handle, control, Control::PaddingProperty(), winrt::box_value(zero));
        changes.OverrideProperty(handle, control, Control::BackgroundProperty(),
            ThumbnailBackground(element));
    } else if (name == L"DetailedViewGrid") {
        changes.OverrideProperty(handle, element, FrameworkElement::MarginProperty(), winrt::box_value(zero));
    } else if (name == L"DisplayNameTextBlock") {
        TextBlock label = element.try_as<TextBlock>();
        if (label) {
            TaskbarThumbnailMetrics metrics = ThumbnailMetrics(element);
            double scale = ThumbnailScale(element);
            FontFamily family(metrics.font.lfFaceName);
            winrt::Windows::UI::Text::FontWeight weight{ static_cast<uint16_t>(metrics.font.lfWeight) };
            changes.OverrideProperty(handle, label, TextBlock::FontFamilyProperty(), family);
            changes.OverrideProperty(handle, label, TextBlock::FontSizeProperty(),
                winrt::box_value(std::abs(metrics.font.lfHeight) / scale));
            changes.OverrideProperty(handle, label, TextBlock::FontWeightProperty(),
                winrt::box_value(weight));
        }
    } else if (name == L"CloseButton" && control) {
        TaskbarThumbnailMetrics metrics = ThumbnailMetrics(element);
        double scale = ThumbnailScale(element);
        changes.OverrideProperty(handle, control, Control::PaddingProperty(), winrt::box_value(zero));
        changes.OverrideProperty(handle, element, FrameworkElement::MinWidthProperty(),
            winrt::box_value(0.0));
        changes.OverrideProperty(handle, element, FrameworkElement::MinHeightProperty(),
            winrt::box_value(0.0));
        changes.OverrideProperty(handle, element, FrameworkElement::WidthProperty(),
            winrt::box_value(metrics.close.cx / scale));
        changes.OverrideProperty(handle, element, FrameworkElement::HeightProperty(),
            winrt::box_value(metrics.close.cy / scale));
    } else if (name == L"ShareWindowPanel") {
        changes.OverrideProperty(handle, element, UIElement::VisibilityProperty(),
            winrt::box_value(winrt::Windows::UI::Xaml::Visibility::Collapsed));
    }
    FontIcon icon = element.try_as<FontIcon>();
    FrameworkElement parent = VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    for (int depth = 0; icon && parent && depth < 8; ++depth) {
        if (parent.Name() == L"CloseButton") {
            FontFamily family(L"Segoe MDL2 Assets");
            changes.OverrideProperty(handle, icon, FontIcon::FontFamilyProperty(), family);
            changes.OverrideProperty(handle, icon, FontIcon::FontSizeProperty(), winrt::box_value(12.0));
            changes.OverrideProperty(handle, icon, FontIcon::GlyphProperty(), winrt::box_value(L"\xE711"));
            break;
        }
        parent = VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>();
    }
}

/// Records a failed thumbnail-placement operation and returns its HRESULT.
static HRESULT PlacementFailure(const wchar_t* operation, const winrt::hresult_error& failure) {
    wchar_t message[192]{};
    swprintf_s(message, L"Pilox thumbnail %s failed: 0x%08X\n", operation,
        static_cast<unsigned>(failure.code().value));
    OutputDebugStringW(message);
    OutputDebugStringW(failure.message().c_str());
    return failure.code();
}

/// Records the thumbnail frame and background used by placement tracking.
TaskbarThumbnailPlacement::TaskbarThumbnailPlacement(const FrameworkElement& suppliedFrame,
    const FrameworkElement& suppliedBackground)
        : frame(suppliedFrame),
        background(suppliedBackground) {}

/// Checks whether this placement state belongs to the supplied frame and background.
bool TaskbarThumbnailPlacement::Matches(const FrameworkElement& candidate,
        const FrameworkElement& candidateBackground) const {
    return frame == candidate && background == candidateBackground;
}

/// Subscribes to thumbnail position and size changes and captures its initial anchor.
void TaskbarThumbnailPlacement::Attach() {
    if (attached) {
        return;
    }
    DependencyPropertyChangedCallback position(weak_from_this(), &TaskbarThumbnailPlacement::PositionChanged);
    positionToken = frame.RegisterPropertyChangedCallback(Canvas::TopProperty(), position);
    SizeChangedEventHandler size(weak_from_this(), &TaskbarThumbnailPlacement::SizeChanged);
    try {
        sizeToken = background.SizeChanged(size);
    } catch (...) {
        frame.UnregisterPropertyChangedCallback(Canvas::TopProperty(), positionToken);
        throw;
    }
    attached = true;
    ReadAnchor();
}

/// Removes placement subscriptions and restores the state owned by this object.
HRESULT TaskbarThumbnailPlacement::Detach() {
    if (attached) {
        try {
            frame.UnregisterPropertyChangedCallback(Canvas::TopProperty(), positionToken);
            background.SizeChanged(sizeToken);
            attached = false;
            winrt::Windows::UI::Composition::Visual visual =
                winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(frame);
            if (transitions && !visual.ImplicitAnimations()) {
                visual.ImplicitAnimations(transitions);
            }
            if (anchored) {
                Canvas::SetTop(frame, anchor - frame.DesiredSize().Height);
            }
        } catch (const winrt::hresult_error& failure) {
            error = PlacementFailure(L"placement restore", failure);
        }
    }
    return error;
}

/// Captures the native thumbnail anchor without recursively updating placement.
void TaskbarThumbnailPlacement::ReadAnchor() {
    if (updating) {
        return;
    }
    double top = Canvas::GetTop(frame);
    double height = frame.DesiredSize().Height;
    if (std::isfinite(top) && height > 0) {
        anchor = top + height;
        anchored = true;
        Update();
    }
}

/// Repositions the thumbnail from its recorded anchor and current background dimensions.
void TaskbarThumbnailPlacement::Update() {
    if (!anchored || updating || background.ActualHeight() <= 0) {
        return;
    }
    Point bottom{ 0, static_cast<float>(background.ActualHeight()) };
    bottom = background.TransformToVisual(frame).TransformPoint(bottom);
    double top = Canvas::GetTop(frame);
    double desired = anchor - bottom.Y;
    double scale = frame.XamlRoot() ? frame.XamlRoot().RasterizationScale() : 1.0;
    desired = std::round(desired * scale) / scale;
    if (top != desired) {
        ClearTransitions();
        updating = true;
        try {
            Canvas::SetTop(frame, desired);
            updating = false;
        } catch (...) {
            updating = false;
            throw;
        }
    }
}

/// Stops implicit composition transitions that would animate the placement correction.
void TaskbarThumbnailPlacement::ClearTransitions() {
    winrt::Windows::UI::Composition::Visual visual =
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(frame);
    winrt::Windows::UI::Composition::ImplicitAnimationCollection current = visual.ImplicitAnimations();
    if (current) {
        transitions = current;
        visual.ImplicitAnimations(nullptr);
    }
}

/// Updates thumbnail placement after a native position change and records failures.
void TaskbarThumbnailPlacement::PositionChanged(const DependencyObject& sender,
        const DependencyProperty& property) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(property);
    try {
        ClearTransitions();
        ReadAnchor();
    } catch (const winrt::hresult_error& failure) {
        error = PlacementFailure(L"position update", failure);
    }
}

/// Updates thumbnail placement after a native size change and records failures.
void TaskbarThumbnailPlacement::SizeChanged(const InspectableValue& sender,
        const SizeChangedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        ClearTransitions();
        if (anchored) {
            Update();
        } else {
            ReadAnchor();
        }
    } catch (const winrt::hresult_error& failure) {
        error = PlacementFailure(L"size update", failure);
    }
}

/// Recognizes the supported native taskbar thumbnail view and list classes.
bool IsTaskbarThumbnailType(const winrt::hstring& type) {
    return type == L"Taskbar.TaskItemThumbnailView"
        || type == L"Taskbar.TaskItemThumbnailList"
        || type == L"Taskbar.TaskItemThumbnailScrollableList";
}

/// Recognizes the supported native thumbnail flyout-background element names.
bool IsTaskbarThumbnailBackground(const std::wstring& name) {
    return name == L"HoverFlyoutBackground" || name == L"HoverFlyoutBackgroundControl";
}

/// Searches the bounded child hierarchy for a native thumbnail element.
static bool ContainsThumbnail(const DependencyObject& parent, int depth) {
    if (depth > 12) {
        return false;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int index = 0; index < count; ++index) {
        DependencyObject child = VisualTreeHelper::GetChild(parent, index);
        if (IsTaskbarThumbnailType(winrt::get_class_name(child)) || ContainsThumbnail(child, depth + 1)) {
            return true;
        }
    }
    return false;
}

/// Checks the element and its bounded ancestor chain for native thumbnail content.
bool IsTaskbarThumbnailElement(const FrameworkElement& element) {
    DependencyObject current = element;
    for (int depth = 0; current && depth < 24; ++depth) {
        winrt::hstring type = winrt::get_class_name(current);
        if (IsTaskbarThumbnailType(type)) {
            return true;
        }
        if (type == L"Taskbar.FlyoutFrame") {
            return ContainsThumbnail(current, 0);
        }
        if (type == L"Taskbar.TaskbarFrame" || type == L"SystemTray.SystemTrayFrame") {
            return false;
        }
        current = VisualTreeHelper::GetParent(current);
    }
    return false;
}

/// Reads native thumbnail colors, borders and font measurements for the selected DPI.
HRESULT ReadTaskbarThumbnailMetrics(UINT dpi, bool light, TaskbarThumbnailMetrics& metrics) {
    const wchar_t* name = light ? L"TaskbandExtendedUILight::TaskbandExtendedUI" : L"TaskbandExtendedUI";
    HTHEME theme = OpenThemeDataForDpi(nullptr, name, dpi);
    if (!theme) {
        return HRESULT_FROM_WIN32(ERROR_NOT_FOUND);
    }
    int closeWidth = 0;
    int closeHeight = 0;
    HRESULT result = GetThemeFont(theme, nullptr, 3, 0, TMT_FONT, &metrics.font);
    if (SUCCEEDED(result)) {
        result = GetThemeMargins(theme, nullptr, 1, 0, TMT_CONTENTMARGINS, nullptr, &metrics.margins);
    }
    if (SUCCEEDED(result)) {
        result = GetThemeMetric(theme, nullptr, 10, 0, TMT_WIDTH, &closeWidth);
    }
    if (SUCCEEDED(result)) {
        result = GetThemeMetric(theme, nullptr, 10, 0, TMT_HEIGHT, &closeHeight);
    }
    if (SUCCEEDED(result)) {
        result = GetThemeColor(theme, 16, 0, TMT_FILLCOLOR, &metrics.border);
    }
    if (SUCCEEDED(result)) {
        result = GetThemeInt(theme, 16, 0, TMT_ALPHALEVEL, &metrics.borderAlpha);
    }
    metrics.margins.cxLeftWidth = MulDiv(metrics.margins.cxLeftWidth, dpi, 96);
    metrics.margins.cxRightWidth = MulDiv(metrics.margins.cxRightWidth, dpi, 96);
    metrics.margins.cyTopHeight = MulDiv(metrics.margins.cyTopHeight, dpi, 96);
    metrics.margins.cyBottomHeight = MulDiv(metrics.margins.cyBottomHeight, dpi, 96);
    metrics.close.cx = closeWidth;
    metrics.close.cy = closeHeight;
    CloseThemeData(theme);
    return result;
}
