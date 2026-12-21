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
#include "TaskbarStyleChanges.h"
#include "TaskbarTray.h"
#include "TaskbarButton.h"
#include "TaskbarStartVisual.h"
#include "TaskbarThumbnailStyling.h"
#include "TaskbarTemplateProperty.h"
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <algorithm>
#include <winrt/Windows.UI.Text.h>
#include <cmath>
#include <cstdio>
#include "LegacyTray.h"

/// WinRT controls, properties and media used to apply and restore taskbar changes.
using winrt::Windows::UI::ViewManagement::UISettings;
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::Image;
using winrt::Windows::UI::Xaml::Controls::ItemsControl;
using winrt::Windows::UI::Xaml::Controls::Panel;
using winrt::Windows::UI::Xaml::Controls::TextBlock;
using winrt::Windows::UI::Xaml::Controls::WrapGrid;
using winrt::Windows::UI::Xaml::CornerRadius;
using winrt::Windows::UI::Xaml::Data::BindingExpression;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::DependencyProperty;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Media::AcrylicBrush;
using winrt::Windows::UI::Xaml::Media::Brush;
using winrt::Windows::UI::Xaml::Media::FontFamily;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::Thickness;
using winrt::Windows::UI::Xaml::UIElement;

/// Inspectable and rectangle aliases for taskbar property changes.
using InspectableValue = winrt::Windows::Foundation::IInspectable;
using XamlRectangle = winrt::Windows::UI::Xaml::Shapes::Rectangle;

/// Reads the native high-contrast preference used by the tray overflow styling.
static bool OverflowHighContrast() {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    return SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0)
        && (contrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
}

/// Converts a native system color to a WinRT color value.
static winrt::Windows::UI::Color NativeColor(COLORREF value) {
    return winrt::Windows::UI::Color{ 255, GetRValue(value), GetGValue(value), GetBValue(value) };
}

/// Builds the taskbar background brush for the current native appearance preferences.
static Brush TaskbarBackground(const FrameworkElement& element) {
    TaskbarButtonPalette palette;
    winrt::check_hresult(palette.Load());
    bool light = element.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    DWORD value = palette.Background(light);
    winrt::Windows::UI::Color color{
        static_cast<BYTE>(value >> 24),
        GetRValue(value),
        GetGValue(value),
        GetBValue(value)
    };
    return SolidColorBrush(color);
}

/// Builds the tray overflow background brush for the current appearance.
static Brush OverflowBackground(const Border& border) {
    if (OverflowHighContrast()) {
        return SolidColorBrush(NativeColor(GetSysColor(COLOR_WINDOW)));
    }
    bool light = border.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    BYTE channel = light ? 0xE4 : 0x28;
    winrt::Windows::UI::Color color{ 255, channel, channel, channel };
    DWORD transparent = 1;
    DWORD bytes = sizeof(transparent);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &transparent, &bytes);
    UISettings settings;
    if (!transparent || !settings.AdvancedEffectsEnabled()) {
        return SolidColorBrush(color);
    }
    AcrylicBrush brush;
    brush.BackgroundSource(winrt::Windows::UI::Xaml::Media::AcrylicBackgroundSource::HostBackdrop);
    brush.TintColor(color);
    brush.TintOpacity((light ? 0xDA : 0xCC) / 255.0);
    brush.FallbackColor(color);
    return brush;
}

/// Builds the tray overflow border brush for the current appearance.
static Brush OverflowBorder() {
    COLORREF color = GetSysColor(OverflowHighContrast() ? COLOR_WINDOWTEXT : COLOR_WINDOWFRAME);
    return SolidColorBrush(NativeColor(color));
}

/// Records the failed taskbar-style operation and its HRESULT.
static HRESULT StyleError(const wchar_t* operation, const winrt::hresult_error& error) {
    wchar_t message[512]{};
    swprintf_s(message, L"Pilox taskbar %s: 0x%08X %.360s\n", operation,
        static_cast<unsigned>(error.code().value), error.message().c_str());
    OutputDebugStringW(message);
    return error.code();
}

/// Recognizes a native taskbar application-button element.
static FrameworkElement TaskButton(const DependencyObject& value) {
    DependencyObject parent = VisualTreeHelper::GetParent(value);
    for (int depth = 0; parent && depth < 12; ++depth) {
        winrt::hstring type = winrt::get_class_name(parent);
        if (type == L"Taskbar.TaskListButton") {
            return parent.as<FrameworkElement>();
        }
        if (type == L"Taskbar.TaskbarFrame" || type == L"SystemTray.SystemTrayFrame") {
            break;
        }
        parent = VisualTreeHelper::GetParent(parent);
    }
    return nullptr;
}

/// Recognizes the native taskbar Start-button element.
static FrameworkElement StartButton(const FrameworkElement& value) {
    DependencyObject parent = VisualTreeHelper::GetParent(value);
    for (int depth = 0; parent && depth < 12; ++depth) {
        winrt::hstring type = winrt::get_class_name(parent);
        if (type == L"Taskbar.ExperienceToggleButton") {
            FrameworkElement button = parent.as<FrameworkElement>();
            if (button.Name() == L"LaunchListButton") {
                return button;
            }
            return nullptr;
        }
        if (type == L"Taskbar.TaskbarFrame") {
            break;
        }
        parent = VisualTreeHelper::GetParent(parent);
    }
    return nullptr;
}

/// Recognizes the native tray input-language element.
static bool IsTrayLanguage(const FrameworkElement& value) {
    DependencyObject parent = VisualTreeHelper::GetParent(value);
    for (int depth = 0; parent && depth < 12; ++depth) {
        winrt::hstring type = winrt::get_class_name(parent);
        if (type == L"SystemTray.LanguageTextIconContent") {
            return true;
        }
        if (type == L"SystemTray.SystemTrayFrame") {
            break;
        }
        parent = VisualTreeHelper::GetParent(parent);
    }
    return false;
}

/// Checks whether an element belongs to the native tray overflow hierarchy.
static bool IsOverflowElement(const DependencyObject& value) {
    DependencyObject element = value;
    for (int depth = 0; element && depth < 20; ++depth) {
        if (winrt::get_class_name(element) == L"SystemTray.NotificationAreaOverflow") {
            return true;
        }
        element = VisualTreeHelper::GetParent(element);
    }
    return false;
}

/// Extracts the dependency-property name used by a recorded native property change.
static const wchar_t* PropertyName(const DependencyProperty& property) {
    if (property == UIElement::ClipProperty()) {
        return L"Clip";
    }
    if (property == FrameworkElement::HeightProperty()) {
        return L"Height";
    }
    if (property == FrameworkElement::MinHeightProperty()) {
        return L"MinHeight";
    }
    if (property == FrameworkElement::MinWidthProperty()) {
        return L"MinWidth";
    }
    if (property == FrameworkElement::MaxWidthProperty()) {
        return L"MaxWidth";
    }
    if (property == UIElement::VisibilityProperty()) {
        return L"Visibility";
    }
    if (property == FrameworkElement::WidthProperty()) {
        return L"Width";
    }
    if (property == FrameworkElement::MarginProperty()) {
        return L"Margin";
    }
    if (property == Panel::BackgroundProperty()
            || property == Border::BackgroundProperty()
            || property == Control::BackgroundProperty()) {
        return L"Background";
    }
    if (property == winrt::Windows::UI::Xaml::Shapes::Shape::FillProperty()) {
        return L"Fill";
    }
    if (property == Border::BorderThicknessProperty()
            || property == Control::BorderThicknessProperty()) {
        return L"BorderThickness";
    }
    if (property == Border::CornerRadiusProperty()
            || property == Control::CornerRadiusProperty()
            || property == Grid::CornerRadiusProperty()) {
        return L"CornerRadius";
    }
    if (property == Control::PaddingProperty()) {
        return L"Padding";
    }
    if (property == TextBlock::FontFamilyProperty()) {
        return L"FontFamily";
    }
    if (property == TextBlock::FontSizeProperty()) {
        return L"FontSize";
    }
    if (property == UIElement::RenderTransformProperty()) {
        return L"RenderTransform";
    }
    if (property == UIElement::RenderTransformOriginProperty()) {
        return L"RenderTransformOrigin";
    }
    return L"Property";
}

/// Copies a supported locally assigned WinRT structure while preserving its boxed value type.
static InspectableValue CopyLocalStruct(const DependencyObject& object, const DependencyProperty& property,
        const InspectableValue& original) {
    if (property == FrameworkElement::MarginProperty()) {
        FrameworkElement element = object.as<FrameworkElement>();
        Thickness value = element.Margin();
        return winrt::box_value(value);
    }
    if (property == Border::CornerRadiusProperty()) {
        Border border = object.as<Border>();
        CornerRadius value = border.CornerRadius();
        return winrt::box_value(value);
    }
    if (property == Control::CornerRadiusProperty()) {
        Control control = object.as<Control>();
        return winrt::box_value(control.CornerRadius());
    }
    if (property == Grid::CornerRadiusProperty()) {
        Grid grid = object.as<Grid>();
        return winrt::box_value(grid.CornerRadius());
    }
    if (property == Border::PaddingProperty()) {
        Border border = object.as<Border>();
        Thickness value = border.Padding();
        return winrt::box_value(value);
    }
    if (property == Border::BorderThicknessProperty()) {
        Border border = object.as<Border>();
        Thickness value = border.BorderThickness();
        return winrt::box_value(value);
    }
    if (property == winrt::Windows::UI::Xaml::Controls::ItemsPresenter::PaddingProperty()) {
        winrt::Windows::UI::Xaml::Controls::ItemsPresenter presenter =
            object.as<winrt::Windows::UI::Xaml::Controls::ItemsPresenter>();
        return winrt::box_value(presenter.Padding());
    }
    if (property == winrt::Windows::UI::Xaml::Controls::ContentPresenter::PaddingProperty()) {
        winrt::Windows::UI::Xaml::Controls::ContentPresenter presenter =
            object.as<winrt::Windows::UI::Xaml::Controls::ContentPresenter>();
        return winrt::box_value(presenter.Padding());
    }
    if (property == winrt::Windows::UI::Xaml::Controls::StackPanel::PaddingProperty()) {
        winrt::Windows::UI::Xaml::Controls::StackPanel panel =
            object.as<winrt::Windows::UI::Xaml::Controls::StackPanel>();
        return winrt::box_value(panel.Padding());
    }
    if (property == Grid::PaddingProperty()) {
        Grid grid = object.as<Grid>();
        Thickness value = grid.Padding();
        return winrt::box_value(value);
    }
    if (property == WrapGrid::OrientationProperty()) {
        WrapGrid grid = object.as<WrapGrid>();
        return winrt::box_value(grid.Orientation());
    }
    if (property == Control::BorderThicknessProperty()) {
        Control control = object.as<Control>();
        return winrt::box_value(control.BorderThickness());
    }
    if (property == Control::PaddingProperty()) {
        Control control = object.as<Control>();
        Thickness value = control.Padding();
        return winrt::box_value(value);
    }
    if (property == UIElement::VisibilityProperty()) {
        UIElement element = object.as<UIElement>();
        return winrt::box_value(element.Visibility());
    }
    if (property == UIElement::RenderTransformOriginProperty()) {
        UIElement element = object.as<UIElement>();
        winrt::Windows::Foundation::Point value = element.RenderTransformOrigin();
        return winrt::box_value(value);
    }
    if (property == TextBlock::FontWeightProperty()) {
        TextBlock label = object.try_as<TextBlock>();
        if (label) {
            return winrt::box_value(label.FontWeight());
        }
    }
    if (property == Control::FontWeightProperty()) {
        Control control = object.as<Control>();
        return winrt::box_value(control.FontWeight());
    }
    return original;
}

/// Records a dependency property's original value and prepares its owned override.
bool TaskbarStyleChanges::OverrideProperty(InstanceHandle handle,
        const winrt::Windows::UI::Xaml::DependencyObject& object,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value, bool preserveTemplate) {
    for (const TaskbarPropertyChange& change : changes) {
        if (change.handle == handle && change.object == object && change.property == property) {
            if (preserveTemplate && change.templateOverride) {
                change.templateOverride->SetValue(value);
            }
            return true;
        }
    }
    TaskbarPropertyChange change;
    change.handle = handle;
    change.object = object;
    change.property = property;
    change.previous = object.ReadLocalValue(property);
    change.name = PropertyName(property);
    if (change.previous) {
        change.valueType = winrt::get_class_name(change.previous);
    }
    change.wasUnset = change.previous == DependencyProperty::UnsetValue();
    FrameworkElement framework = object.try_as<FrameworkElement>();
    BindingExpression expression = framework ? framework.GetBindingExpression(property) : nullptr;
    if (preserveTemplate) {
        change.templateOverride = std::make_shared<TaskbarTemplateProperty>(object, property,
            change.name, value);
    } else if (change.previous.try_as<winrt::Windows::UI::Xaml::Data::BindingExpressionBase>()) {
        wchar_t message[256]{};
        swprintf_s(message, L"Pilox retained the native template binding for %.120s.\n", change.name.c_str());
        bool cornerProperty = property == Border::CornerRadiusProperty()
            || property == Grid::CornerRadiusProperty()
            || property == Control::CornerRadiusProperty();
        bool backgroundProperty = property == Border::BackgroundProperty()
            || property == Control::BackgroundProperty();
        bool borderProperty = property == Border::BorderThicknessProperty()
            || property == Control::BorderThicknessProperty();
        if (cornerProperty
                || backgroundProperty
                || borderProperty
                || property == UIElement::VisibilityProperty()) {
            change.templateOverride =
                std::make_shared<TaskbarTemplateProperty>(object, property, change.name, value);
        } else if (expression) {
            change.binding = expression.ParentBinding();
        } else {
            OutputDebugStringW(message);
            return false;
        }
    } else if (expression) {
        change.binding = expression.ParentBinding();
    } else if (!change.wasUnset) {
        change.previous = CopyLocalStruct(object, property, change.previous);
    }
    changes.push_back(change);
    if (change.templateOverride) {
        change.templateOverride->Attach();
    } else {
        object.SetValue(property, value);
    }
    return true;
}

/// Applies the requested native-property overrides to a Start-button element.
void TaskbarStyleChanges::ApplyStart(InstanceHandle handle, const FrameworkElement& element) {
    InspectableValue width = winrt::box_value(36.0);
    OverrideProperty(handle, element, FrameworkElement::WidthProperty(), width);
    OverrideProperty(handle, element, FrameworkElement::MinWidthProperty(), width);
    OverrideProperty(handle, element, FrameworkElement::MaxWidthProperty(), width);
    Control control = element.try_as<Control>();
    if (control) {
        Thickness padding{};
        OverrideProperty(handle, control, Control::PaddingProperty(), winrt::box_value(padding));
    }
}

/// Applies the requested taskbar button content and layout changes.
void TaskbarStyleChanges::ApplyButton(InstanceHandle handle, const FrameworkElement& element) {
    OverrideProperty(handle, element, FrameworkElement::MinHeightProperty(), winrt::box_value(30.0));
    OverrideProperty(handle, element, FrameworkElement::HeightProperty(), winrt::box_value(30.0));
    OverrideProperty(handle, element, Control::PaddingProperty(), winrt::box_value(Thickness{ 0, 0, 0, 0 }));
}

/// Attaches or refreshes the painting state associated with a taskbar button.
void TaskbarStyleChanges::ApplyButtonAppearance(InstanceHandle handle, const FrameworkElement& element) {
    for (const TaskbarButtonAppearanceChange& existing : appearances) {
        if (existing.handle == handle) {
            return;
        }
    }
    FrameworkElement nativeButton = TaskButton(element);
    if (!nativeButton) {
        return;
    }
    Control control = nativeButton.as<Control>();
    Grid root = element.as<Grid>();
    std::shared_ptr<TaskbarButtonAppearance> style =
        std::make_shared<TaskbarButtonAppearance>(*this, handle, control, root);
    TaskbarButtonAppearanceChange change{ handle, style };
    appearances.push_back(change);
    style->Attach();
}

/// Detaches recorded taskbar button painters and restores their owned state.
HRESULT TaskbarStyleChanges::DetachButtonAppearances(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = appearances.size();
    while (index > 0) {
        --index;
        if (!all && appearances[index].handle != handle) {
            continue;
        }
        HRESULT detached = appearances[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        appearances.erase(appearances.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Attaches or refreshes the replacement icon associated with a taskbar button.
void TaskbarStyleChanges::ApplyButtonIcon(InstanceHandle handle, const Image& image) {
    for (const TaskbarButtonIconChange& existing : icons) {
        if (existing.handle == handle) {
            return;
        }
    }
    FrameworkElement button = TaskButton(image);
    Grid panel = VisualTreeHelper::GetParent(image).try_as<Grid>();
    if (!button || !panel) {
        return;
    }
    std::shared_ptr<TaskbarButtonIcon> style = std::make_shared<TaskbarButtonIcon>(button, image, panel);
    icons.push_back(TaskbarButtonIconChange{ handle, style });
    style->Attach();
}

/// Detaches recorded button icons and restores their owned state.
HRESULT TaskbarStyleChanges::DetachButtonIcons(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = icons.size();
    while (index > 0) {
        --index;
        if (!all && icons[index].handle != handle) {
            continue;
        }
        HRESULT detached = icons[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        icons.erase(icons.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Applies the requested native-property overrides to taskbar button content.
void TaskbarStyleChanges::ApplyContent(InstanceHandle handle, const std::wstring& name,
        const FrameworkElement& element) {
    if (name == L"BackgroundElement") {
        Border border = element.try_as<Border>();
        if (border) {
            winrt::Windows::UI::Xaml::CornerRadius radius{ 0, 0, 0, 0 };
            OverrideProperty(handle, border, Border::CornerRadiusProperty(), winrt::box_value(radius));
            Thickness margin{};
            OverrideProperty(handle, border, FrameworkElement::MarginProperty(), winrt::box_value(margin));
        }
    } else if (name == L"Icon" || name == L"DefaultIcon") {
        InspectableValue nativeMargin = winrt::box_value(element.Margin());
        OverrideProperty(handle, element, FrameworkElement::MarginProperty(), nativeMargin);
        InspectableValue alignment = element.GetValue(FrameworkElement::HorizontalAlignmentProperty());
        OverrideProperty(handle, element, FrameworkElement::HorizontalAlignmentProperty(), alignment);
        OverrideProperty(handle, element, FrameworkElement::WidthProperty(), winrt::box_value(16.0));
        OverrideProperty(handle, element, FrameworkElement::HeightProperty(), winrt::box_value(16.0));
        Image image = name == L"Icon" ? element.try_as<Image>() : nullptr;
        if (image) {
            ApplyButtonIcon(handle, image);
        }
    } else if (name == L"LabelControl") {
        TextBlock label = element.try_as<TextBlock>();
        if (label) {
            OverrideProperty(handle, label, TextBlock::FontFamilyProperty(), label.FontFamily());
            OverrideProperty(handle, label, TextBlock::FontSizeProperty(),
                winrt::box_value(label.FontSize()));
            OverrideProperty(handle, label, TextBlock::FontWeightProperty(),
                winrt::box_value(label.FontWeight()));
            ApplyBaseline(handle, label);
        }
    }
}

/// Fits the native frame and its container to the compact panel without a centered oversized layout slot.
void TaskbarStyleChanges::ApplyFrameGeometry(InstanceHandle handle, const FrameworkElement& element) {
    InspectableValue height = winrt::box_value(30.0);
    InspectableValue top = winrt::box_value(winrt::Windows::UI::Xaml::VerticalAlignment::Top);
    FrameworkElement parent = VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (parent) {
        OverrideProperty(handle, parent, FrameworkElement::VerticalAlignmentProperty(), top);
        OverrideProperty(handle, parent, FrameworkElement::MinHeightProperty(), height);
        OverrideProperty(handle, parent, FrameworkElement::HeightProperty(), height);
    }
    OverrideProperty(handle, element, FrameworkElement::VerticalAlignmentProperty(), top);
    OverrideProperty(handle, element, FrameworkElement::MinHeightProperty(), height);
    OverrideProperty(handle, element, FrameworkElement::HeightProperty(), height);
}

/// Attaches or refreshes the layout state associated with a native tray element.
void TaskbarStyleChanges::ApplyTray(InstanceHandle handle, const FrameworkElement& element) {
    for (const TaskbarTrayChange& existing : trays) {
        if (existing.handle == handle) {
            return;
        }
    }
    ApplyFrameGeometry(handle, element);
    FrameworkElement parent = VisualTreeHelper::GetParent(element).as<FrameworkElement>();
    std::shared_ptr<TaskbarTrayAlignment> style = std::make_shared<TaskbarTrayAlignment>(element, parent);
    std::shared_ptr<TaskbarTrayLayout> layout = std::make_shared<TaskbarTrayLayout>(*this, handle, element);
    TaskbarTrayChange change{ handle, style, layout };
    trays.push_back(change);
    layout->Attach();
    OverrideProperty(handle, element, UIElement::RenderTransformProperty(), style->GetTransform());
    style->Attach();
}

/// Detaches recorded tray layouts and restores their owned state.
HRESULT TaskbarStyleChanges::DetachTrays(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = trays.size();
    while (index > 0) {
        --index;
        if (!all && trays[index].handle != handle) {
            continue;
        }
        HRESULT layoutResult = trays[index].layout->Detach();
        if (FAILED(layoutResult)) {
            result = layoutResult;
        }
        HRESULT detached = trays[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        trays.erase(trays.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Attaches or updates the text-baseline state associated with a tray element.
void TaskbarStyleChanges::ApplyBaseline(InstanceHandle handle, const TextBlock& label) {
    for (const TaskbarBaselineChange& existing : baselines) {
        if (existing.handle == handle) {
            return;
        }
    }
    std::shared_ptr<TaskbarTextBaseline> style = std::make_shared<TaskbarTextBaseline>(label);
    TaskbarBaselineChange change{ handle, 0, style };
    for (const std::pair<InstanceHandle, TextBlock>& clock : clocks) {
        if (style->SetReference(clock.second)) {
            change.clock = clock.first;
            break;
        }
    }
    baselines.push_back(change);
    OverrideProperty(handle, label, UIElement::RenderTransformProperty(), style->GetTransform());
    style->Attach();
}

/// Records the native clock used as a text-baseline reference.
void TaskbarStyleChanges::RecordClock(InstanceHandle handle, const TextBlock& clock) {
    for (const std::pair<InstanceHandle, TextBlock>& existing : clocks) {
        if (existing.first == handle) {
            return;
        }
    }
    clocks.emplace_back(handle, clock);
    ApplyBaseline(handle, clock);
    for (TaskbarBaselineChange& change : baselines) {
        if (change.style->SetReference(clock)) {
            change.clock = handle;
        }
    }
}

/// Detaches recorded tray-text baseline corrections.
HRESULT TaskbarStyleChanges::DetachBaselines(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = baselines.size();
    while (index > 0) {
        --index;
        TaskbarBaselineChange& change = baselines[index];
        if (!all && change.handle != handle) {
            if (change.clock == handle) {
                change.style->SetReference(nullptr);
                change.clock = 0;
            }
            continue;
        }
        HRESULT detached = change.style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        baselines.erase(baselines.begin() + static_cast<ptrdiff_t>(index));
    }
    index = clocks.size();
    while (index > 0) {
        --index;
        if (all || clocks[index].first == handle) {
            clocks.erase(clocks.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    return result;
}

/// Attaches or refreshes the width state associated with a taskbar button.
void TaskbarStyleChanges::ApplyButtonWidth(InstanceHandle handle, const Grid& panel) {
    FrameworkElement button = TaskButton(panel);
    if (!button) {
        return;
    }
    for (const TaskbarSizingChange& existing : sizes) {
        if (existing.style->Button() == button) {
            return;
        }
    }
    std::shared_ptr<TaskbarButtonSizing> style =
        std::make_shared<TaskbarButtonSizing>(*this, handle, button, panel);
    TaskbarSizingChange change{ handle, style };
    sizes.push_back(change);
    OverrideProperty(handle, button, UIElement::RenderTransformProperty(), style->GetTransform());
    style->Attach();
}

/// Detaches recorded button-width adjustments and restores their owned properties.
HRESULT TaskbarStyleChanges::DetachButtonWidths(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = sizes.size();
    while (index > 0) {
        --index;
        if (!all && sizes[index].handle != handle) {
            continue;
        }
        HRESULT detached = sizes[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        sizes.erase(sizes.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Attaches or refreshes the Start icon's native-state and alignment integration.
void TaskbarStyleChanges::AlignStartIcon(InstanceHandle handle, const FrameworkElement& icon) {
    for (const TaskbarStartChange& existing : startIcons) {
        if (existing.handle == handle) {
            return;
        }
    }
    FrameworkElement button = StartButton(icon);
    std::shared_ptr<TaskbarStartIconAlignment> style =
        std::make_shared<TaskbarStartIconAlignment>(icon, button);
    TaskbarStartChange change{ handle, style };
    startIcons.push_back(change);
    if (!icon.try_as<INativeAnimatedVisualPlayer>()) {
        OverrideProperty(handle, icon, UIElement::RenderTransformProperty(), style->GetTransform());
    }
    style->Attach();
}

/// Detaches recorded Start-icon replacements and restores their owned properties.
HRESULT TaskbarStyleChanges::DetachStartIcons(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = startIcons.size();
    while (index > 0) {
        --index;
        if (!all && startIcons[index].handle != handle) {
            continue;
        }
        HRESULT detached = startIcons[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        startIcons.erase(startIcons.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Applies the requested layout properties to a native tray overflow grid.
void TaskbarStyleChanges::ApplyOverflowGrid(InstanceHandle handle, const WrapGrid& grid) {
    for (const TaskbarOverflowChange& existing : overflows) {
        if (existing.handle == handle) {
            return;
        }
    }
    DependencyObject parent = VisualTreeHelper::GetParent(grid);
    ItemsControl items{ nullptr };
    for (int depth = 0; parent && depth < 8; ++depth) {
        items = parent.try_as<ItemsControl>();
        if (items) {
            break;
        }
        parent = VisualTreeHelper::GetParent(parent);
    }
    if (!items) {
        return;
    }
    std::shared_ptr<TaskbarOverflowLayout> style = std::make_shared<TaskbarOverflowLayout>(grid, items);
    TaskbarOverflowChange change{ handle, style };
    overflows.push_back(change);
    OverrideProperty(handle, grid, FrameworkElement::MarginProperty(),
        grid.GetValue(FrameworkElement::MarginProperty()));
    OverrideProperty(handle, grid, WrapGrid::ItemWidthProperty(),
        grid.GetValue(WrapGrid::ItemWidthProperty()));
    OverrideProperty(handle, grid, WrapGrid::ItemHeightProperty(),
        grid.GetValue(WrapGrid::ItemHeightProperty()));
    OverrideProperty(handle, grid, WrapGrid::MaximumRowsOrColumnsProperty(),
        grid.GetValue(WrapGrid::MaximumRowsOrColumnsProperty()));
    OverrideProperty(handle, grid, WrapGrid::OrientationProperty(),
        grid.GetValue(WrapGrid::OrientationProperty()));
    OverrideProperty(handle, items, FrameworkElement::WidthProperty(),
        items.GetValue(FrameworkElement::WidthProperty()));
    OverrideProperty(handle, items, FrameworkElement::HeightProperty(),
        items.GetValue(FrameworkElement::HeightProperty()));
    style->Attach();
}

/// Attaches or refreshes the layout state associated with the tray overflow.
void TaskbarStyleChanges::ApplyOverflow(InstanceHandle handle, const std::wstring& type,
        const std::wstring& name, const FrameworkElement& element) {
    Thickness empty{};
    if (name == L"OverflowRootGrid") {
        Grid grid = element.as<Grid>();
        OverrideProperty(handle, grid, Grid::PaddingProperty(), winrt::box_value(empty));
        OverrideProperty(handle, grid, FrameworkElement::MarginProperty(), winrt::box_value(empty));
    } else if (name == L"OverflowFlyoutBackgroundBorder") {
        Border border = element.as<Border>();
        CornerRadius radius{};
        Thickness edge{ 1, 1, 1, 0 };
        OverrideProperty(handle, border, Border::CornerRadiusProperty(), winrt::box_value(radius));
        OverrideProperty(handle, border, Border::PaddingProperty(), winrt::box_value(empty));
        OverrideProperty(handle, border, FrameworkElement::MarginProperty(), winrt::box_value(empty));
        OverrideProperty(handle, border, Border::BorderThicknessProperty(), winrt::box_value(edge));
        OverrideProperty(handle, border, Border::BackgroundProperty(), OverflowBackground(border));
        OverrideProperty(handle, border, Border::BorderBrushProperty(), OverflowBorder());
    } else if (name == L"OverflowItemsControl") {
        ItemsControl items = element.as<ItemsControl>();
        Thickness inset{ 1, 1, 1, 1 };
        OverrideProperty(handle, items, FrameworkElement::MarginProperty(), winrt::box_value(inset));
        OverrideProperty(handle, items, Control::PaddingProperty(), winrt::box_value(empty));
        OverrideProperty(handle, items, FrameworkElement::MinWidthProperty(), winrt::box_value(0.0));
        OverrideProperty(handle, items, FrameworkElement::MinHeightProperty(), winrt::box_value(0.0));
    } else if (type == L"Windows.UI.Xaml.Controls.WrapGrid") {
        ApplyOverflowGrid(handle, element.as<WrapGrid>());
    } else if (type == L"SystemTray.NotifyIconView" || type == L"SystemTray.ImageIconContent") {
        TaskbarOverflowMetrics metrics;
        winrt::check_hresult(LoadTaskbarOverflowMetrics(metrics));
        OverrideProperty(handle, element, FrameworkElement::WidthProperty(),
            winrt::box_value(metrics.itemWidth));
        OverrideProperty(handle, element, FrameworkElement::HeightProperty(),
            winrt::box_value(metrics.itemHeight));
        OverrideProperty(handle, element, FrameworkElement::MinWidthProperty(), winrt::box_value(0.0));
        OverrideProperty(handle, element, FrameworkElement::MinHeightProperty(), winrt::box_value(0.0));
    } else if (type == L"Windows.UI.Xaml.Controls.Border") {
        Border border = element.as<Border>();
        CornerRadius radius{};
        OverrideProperty(handle, border, Border::CornerRadiusProperty(), winrt::box_value(radius));
    }
}

/// Detaches recorded overflow layouts and restores their owned properties.
HRESULT TaskbarStyleChanges::DetachOverflows(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = overflows.size();
    while (index > 0) {
        --index;
        if (!all && overflows[index].handle != handle) {
            continue;
        }
        HRESULT detached = overflows[index].style->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        overflows.erase(overflows.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Records the native thumbnail frame needed by later child-element styling.
void TaskbarStyleChanges::RecordThumbnailFrame(InstanceHandle handle, const FrameworkElement& element) {
    for (const std::pair<InstanceHandle, FrameworkElement>& frame : thumbnailFrames) {
        if (frame.first == handle) {
            return;
        }
    }
    thumbnailFrames.emplace_back(handle, element);
}

/// Finds the frame and background elements needed to anchor a native taskbar thumbnail.
static void FindThumbnailPlacementParts(const DependencyObject& parent, int depth, FrameworkElement& grid,
        FrameworkElement& background) {
    if (depth >= 24 || grid && background) {
        return;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int index = 0; index < count; ++index) {
        DependencyObject child = VisualTreeHelper::GetChild(parent, index);
        if (IsTaskbarThumbnailType(winrt::get_class_name(child))) {
            continue;
        }
        FrameworkElement element = child.try_as<FrameworkElement>();
        if (element) {
            if (element.Name() == L"HoverFlyoutGrid") {
                grid = element;
            } else if (element.Name() == L"HoverFlyoutBackground") {
                background = element;
            }
        }
        FindThumbnailPlacementParts(child, depth + 1, grid, background);
    }
}

/// Attaches or refreshes placement tracking for a native thumbnail frame.
void TaskbarStyleChanges::ApplyThumbnailPlacement(InstanceHandle handle, const FrameworkElement& element) {
    FrameworkElement grid{ nullptr };
    FrameworkElement background{ nullptr };
    FindThumbnailPlacementParts(element, 0, grid, background);
    if (!grid || !background) {
        return;
    }
    for (const std::pair<InstanceHandle, std::shared_ptr<TaskbarThumbnailPlacement>>& placement :
            thumbnailPlacements) {
        if (placement.first == handle && placement.second->Matches(grid, background)) {
            return;
        }
    }
    winrt::check_hresult(DetachThumbnailPlacements(handle, false));
    std::shared_ptr<TaskbarThumbnailPlacement> placement =
        std::make_shared<TaskbarThumbnailPlacement>(grid, background);
    placement->Attach();
    thumbnailPlacements.emplace_back(handle, placement);
}

/// Detaches recorded thumbnail-placement corrections.
HRESULT TaskbarStyleChanges::DetachThumbnailPlacements(InstanceHandle handle, bool all) {
    HRESULT result = S_OK;
    size_t index = thumbnailPlacements.size();
    while (index > 0) {
        --index;
        if (!all && thumbnailPlacements[index].first != handle) {
            continue;
        }
        HRESULT detached = thumbnailPlacements[index].second->Detach();
        if (FAILED(detached)) {
            result = detached;
        }
        thumbnailPlacements.erase(thumbnailPlacements.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Applies the requested frame properties to supported thumbnail children.
void TaskbarStyleChanges::ApplyThumbnailFrameChildren(InstanceHandle handle, const DependencyObject& parent,
        int depth) {
    if (depth >= 24) {
        return;
    }
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int index = 0; index < count; ++index) {
        DependencyObject child = VisualTreeHelper::GetChild(parent, index);
        if (IsTaskbarThumbnailType(winrt::get_class_name(child))) {
            continue;
        }
        Border border = child.try_as<Border>();
        Grid grid = child.try_as<Grid>();
        Control control = child.try_as<Control>();
        CornerRadius square{};
        InspectableValue value = winrt::box_value(square);
        FrameworkElement element = child.try_as<FrameworkElement>();
        if (element && IsTaskbarThumbnailBackground(std::wstring(element.Name()))) {
            ApplyTaskbarThumbnailElement(*this, handle, std::wstring(winrt::get_class_name(child)),
                std::wstring(element.Name()), element);
        } else if (border) {
            OverrideProperty(handle, border, Border::CornerRadiusProperty(), value);
        } else if (grid) {
            OverrideProperty(handle, grid, Grid::CornerRadiusProperty(), value);
        } else if (control) {
            OverrideProperty(handle, control, Control::CornerRadiusProperty(), value);
        }
        ApplyThumbnailFrameChildren(handle, child, depth + 1);
    }
}

/// Applies the requested frame properties to supported thumbnail ancestors.
void TaskbarStyleChanges::ApplyThumbnailAncestors(const FrameworkElement& element) {
    DependencyObject current = VisualTreeHelper::GetParent(element);
    for (int depth = 0; current && depth < 24; ++depth) {
        for (const std::pair<InstanceHandle, FrameworkElement>& frame : thumbnailFrames) {
            if (frame.second == current) {
                ApplyTaskbarThumbnailElement(*this, frame.first, L"Taskbar.FlyoutFrame", L"", frame.second);
                ApplyThumbnailFrameChildren(frame.first, frame.second, 0);
                ApplyThumbnailPlacement(frame.first, frame.second);
                return;
            }
        }
        current = VisualTreeHelper::GetParent(current);
    }
}

/// Dispatches styling for a newly observed native taskbar XAML element.
HRESULT TaskbarStyleChanges::Apply(InstanceHandle handle, const std::wstring& type, const std::wstring& name,
        const winrt::Windows::Foundation::IInspectable& value) {
    try {
        FrameworkElement element = value.try_as<FrameworkElement>();
        if (!element) {
            return S_FALSE;
        }
        if (type == L"Taskbar.FlyoutFrame") {
            RecordThumbnailFrame(handle, element);
        }
        if (IsTaskbarThumbnailType(winrt::hstring(type)) || IsTaskbarThumbnailElement(element)) {
            ApplyThumbnailAncestors(element);
            if (!IsTaskbarThumbnailBackground(name)) {
                ApplyTaskbarThumbnailElement(*this, handle, type, name, element);
            }
            return S_OK;
        }
        if (IsOverflowElement(element)
                || name == L"OverflowRootGrid"
                || name == L"OverflowFlyoutBackgroundBorder"
                || name == L"OverflowItemsControl") {
            ApplyOverflow(handle, type, name, element);
            return S_OK;
        }
        if (type == L"Windows.UI.Xaml.Shapes.Rectangle" && name == L"BackgroundFill") {
            DependencyObject parent = VisualTreeHelper::GetParent(element);
            for (int depth = 0; parent && depth < 4; ++depth) {
                if (winrt::get_class_name(parent) == L"Taskbar.TaskbarBackground") {
                    XamlRectangle rectangle = element.as<XamlRectangle>();
                    OverrideProperty(handle, rectangle,
                        winrt::Windows::UI::Xaml::Shapes::Shape::FillProperty(), nullptr, true);
                    break;
                }
                parent = VisualTreeHelper::GetParent(parent);
            }
        } else if (type == L"Windows.UI.Xaml.Shapes.Rectangle"
                && (name == L"BackgroundStroke" || name == L"ScreenEdgeStroke")) {
            DependencyObject parent = VisualTreeHelper::GetParent(element);
            for (int depth = 0; parent && depth < 4; ++depth) {
                winrt::hstring parentType = winrt::get_class_name(parent);
                if (parentType == L"Taskbar.TaskbarBackground" || parentType == L"Taskbar.TaskbarFrame") {
                    InspectableValue hidden =
                        winrt::box_value(winrt::Windows::UI::Xaml::Visibility::Collapsed);
                    OverrideProperty(handle, element, UIElement::VisibilityProperty(), hidden);
                    break;
                }
                parent = VisualTreeHelper::GetParent(parent);
            }
        } else if (type == L"Taskbar.AugmentedEntryPointButton") {
            OverrideProperty(handle, element, UIElement::VisibilityProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::Visibility::Collapsed));
        } else if (type == L"Taskbar.ExperienceToggleButton" && name == L"LaunchListButton") {
            ApplyStart(handle, element);
        } else if (name == L"ExperienceToggleButtonRootPanel" && StartButton(element)) {
            ApplyStart(handle, element);
        } else if (name == L"TimeInnerTextBlock") {
            TextBlock clock = element.try_as<TextBlock>();
            if (clock) {
                RecordClock(handle, clock);
            }
        } else if (name == L"InnerTextBlock" && IsTrayLanguage(element)) {
            TextBlock label = element.try_as<TextBlock>();
            if (label) {
                ApplyBaseline(handle, label);
            }
        } else if (type == L"Taskbar.TaskListButton") {
            ApplyButton(handle, element);
        } else if (type == L"SystemTray.SystemTrayFrame") {
            ApplyTray(handle, element);
        } else if (type == L"Taskbar.TaskbarFrame") {
            if (VisualTreeHelper::GetChildrenCount(element)) {
                Panel background = VisualTreeHelper::GetChild(element, 0).try_as<Panel>();
                if (background) {
                    OverrideProperty(handle, background, Panel::BackgroundProperty(),
                        TaskbarBackground(element), true);
                }
            }
            ApplyFrameGeometry(handle, element);
        } else if (StartButton(element)) {
            if (name == L"Icon") {
                AlignStartIcon(handle, element);
            } else if (name == L"BackgroundElement") {
                OverrideProperty(handle, element, UIElement::VisibilityProperty(),
                    winrt::box_value(winrt::Windows::UI::Xaml::Visibility::Collapsed));
            }
        } else if (TaskButton(element)) {
            if (name == L"IconPanel") {
                ApplyButtonWidth(handle, element.as<Grid>());
                ApplyButtonAppearance(handle, element);
            } else {
                ApplyContent(handle, name, element);
            }
        }
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        return StyleError(L"apply", error);
    } catch (const std::bad_alloc&) {
        OutputDebugStringW(L"Pilox taskbar apply: out of memory.\n");
        return E_OUTOFMEMORY;
    }
}

/// Restores a recorded dependency property, binding or originally unset value.
void TaskbarStyleChanges::RestoreProperty(InstanceHandle handle, const DependencyObject& object,
        const DependencyProperty& property) {
    size_t index = changes.size();
    while (index > 0) {
        --index;
        const TaskbarPropertyChange& change = changes[index];
        if (change.handle == handle && change.object == object && change.property == property) {
            RestoreChange(change);
            changes.erase(changes.begin() + static_cast<ptrdiff_t>(index));
        }
    }
}

/// Restores the recorded properties associated with a native XAML object.
void TaskbarStyleChanges::RestoreObject(InstanceHandle handle, const DependencyObject& object) {
    size_t index = changes.size();
    while (index > 0) {
        --index;
        const TaskbarPropertyChange& change = changes[index];
        if (change.handle == handle && change.object == object) {
            RestoreChange(change);
            changes.erase(changes.begin() + static_cast<ptrdiff_t>(index));
        }
    }
}

/// Restores one recorded property change and releases its template override.
void TaskbarStyleChanges::RestoreChange(const TaskbarPropertyChange& change) {
    if (change.templateOverride) {
        change.templateOverride->Detach();
    } else if (change.binding) {
        change.object.ClearValue(change.property);
        FrameworkElement framework = change.object.as<FrameworkElement>();
        framework.SetBinding(change.property, change.binding);
    } else if (change.wasUnset) {
        change.object.ClearValue(change.property);
    } else {
        change.object.SetValue(change.property, change.previous);
    }
}

/// Removes a native element's recorded styles and restores owned changes.
HRESULT TaskbarStyleChanges::Remove(InstanceHandle handle) {
    HRESULT placementResult = DetachThumbnailPlacements(handle, false);
    size_t frameIndex = thumbnailFrames.size();
    while (frameIndex > 0) {
        --frameIndex;
        if (thumbnailFrames[frameIndex].first == handle) {
            thumbnailFrames.erase(thumbnailFrames.begin() + static_cast<ptrdiff_t>(frameIndex));
        }
    }
    HRESULT iconResult = DetachButtonIcons(handle, false);
    HRESULT appearanceResult = DetachButtonAppearances(handle, false);
    HRESULT overflowResult = DetachOverflows(handle, false);
    HRESULT startResult = DetachStartIcons(handle, false);
    HRESULT sizingResult = DetachButtonWidths(handle, false);
    HRESULT baselineResult = DetachBaselines(handle, false);
    HRESULT result = S_OK;
    if (FAILED(placementResult)) {
        result = placementResult;
    }
    if (FAILED(iconResult)) {
        result = iconResult;
    }
    if (FAILED(appearanceResult)) {
        result = appearanceResult;
    }
    if (FAILED(overflowResult)) {
        result = overflowResult;
    }
    if (FAILED(startResult)) {
        result = startResult;
    }
    if (FAILED(sizingResult)) {
        result = sizingResult;
    }
    if (FAILED(baselineResult)) {
        result = baselineResult;
    }
    HRESULT trayResult = DetachTrays(handle, false);
    if (FAILED(trayResult)) {
        result = trayResult;
    }
    size_t index = changes.size();
    while (index > 0) {
        --index;
        if (changes[index].handle != handle) {
            continue;
        }
        try {
            RestoreChange(changes[index]);
        } catch (const winrt::hresult_error& error) {
            result = StyleError(L"restore removed element", error);
            continue;
        }
        changes.erase(changes.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Completes deferred layout adjustments after pending elements are applied.
HRESULT TaskbarStyleChanges::CompleteLayout() {
    for (const TaskbarPropertyChange& change : changes) {
        FrameworkElement frame = change.object.try_as<FrameworkElement>();
        if (frame && winrt::get_class_name(frame) == L"Taskbar.TaskbarFrame") {
            frame.UpdateLayout();
            return S_OK;
        }
    }
    return S_FALSE;
}

/// Refreshes font-dependent button, tray and thumbnail style state.
HRESULT TaskbarStyleChanges::RefreshFonts() {
    try {
        for (const TaskbarTrayChange& tray : trays) {
            tray.layout->Refresh();
        }
        for (const TaskbarButtonAppearanceChange& appearance : appearances) {
            appearance.style->Refresh();
        }
        for (const TaskbarStartChange& start : startIcons) {
            start.style->Refresh();
        }
        for (const TaskbarPropertyChange& change : changes) {
            FrameworkElement element = change.object.try_as<FrameworkElement>();
            if (element
                && IsTaskbarThumbnailElement(element)
                && (change.property == Border::BackgroundProperty()
                    || change.property == Control::BackgroundProperty()
                    || change.property == Border::BorderBrushProperty()
                    || change.property == Border::BorderThicknessProperty()
                    || change.property == Control::BorderBrushProperty()
                    || change.property == Control::BorderThicknessProperty())) {
                InspectableValue value = TaskbarThumbnailFrameValue(element, change.property);
                if (change.templateOverride) {
                    change.templateOverride->SetValue(value);
                } else {
                    change.object.SetValue(change.property, value);
                }
                continue;
            }
            if (change.property == Panel::BackgroundProperty()) {
                Panel panel = change.object.as<Panel>();
                Brush background = TaskbarBackground(panel);
                if (change.templateOverride) {
                    change.templateOverride->SetValue(background);
                } else {
                    panel.Background(background);
                }
                continue;
            }
            if (change.property == Border::BackgroundProperty()) {
                Border border = change.object.as<Border>();
                border.Background(OverflowBackground(border));
                continue;
            }
            if (change.property == Border::BorderBrushProperty()) {
                Border border = change.object.as<Border>();
                border.BorderBrush(OverflowBorder());
                continue;
            }
            if (change.property != TextBlock::FontFamilyProperty()
                    && change.property != TextBlock::FontSizeProperty()
                    && change.property != TextBlock::FontWeightProperty()) {
                continue;
            }
            TextBlock label = change.object.try_as<TextBlock>();
            if (label && label.Name() == L"DisplayNameTextBlock") {
                RefreshTaskbarThumbnailFont(label, change.property);
                continue;
            }
            if (!label || label.Name() != L"LabelControl") {
                continue;
            }
            double scale = label.XamlRoot() ? label.XamlRoot().RasterizationScale() : 1.0;
            UINT dpi = static_cast<UINT>(std::lround(scale * 96));
            LOGFONTW font{};
            bool light = label.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
            winrt::check_hresult(ReadTaskbarButtonFont(dpi, light, font));
            if (change.property == TextBlock::FontFamilyProperty()) {
                FontFamily family(font.lfFaceName);
                label.FontFamily(family);
            } else if (change.property == TextBlock::FontSizeProperty()) {
                label.FontSize(std::abs(font.lfHeight) / scale);
            } else {
                winrt::Windows::UI::Text::FontWeight weight{ static_cast<uint16_t>(font.lfWeight) };
                label.FontWeight(weight);
            }
        }
        for (const TaskbarSizingChange& sizing : sizes) {
            sizing.style->Refresh();
        }
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        return StyleError(L"font refresh", error);
    }
}

/// Detaches recorded style objects and restores all properties owned by this session.
HRESULT TaskbarStyleChanges::Restore() {
    HRESULT trayResult = DetachTrays(0, true);
    HRESULT placementResult = DetachThumbnailPlacements(0, true);
    thumbnailFrames.clear();
    HRESULT iconResult = DetachButtonIcons(0, true);
    HRESULT appearanceResult = DetachButtonAppearances(0, true);
    HRESULT overflowResult = DetachOverflows(0, true);
    HRESULT startResult = DetachStartIcons(0, true);
    HRESULT sizingResult = DetachButtonWidths(0, true);
    HRESULT baselineResult = DetachBaselines(0, true);
    HRESULT result = S_OK;
    if (FAILED(placementResult)) {
        result = placementResult;
    }
    if (FAILED(iconResult)) {
        result = iconResult;
    }
    if (FAILED(appearanceResult)) {
        result = appearanceResult;
    }
    if (FAILED(overflowResult)) {
        result = overflowResult;
    }
    if (FAILED(startResult)) {
        result = startResult;
    }
    if (FAILED(sizingResult)) {
        result = sizingResult;
    }
    if (FAILED(baselineResult)) {
        result = baselineResult;
    }
    if (FAILED(trayResult)) {
        result = trayResult;
    }
    diagnostic.clear();
    size_t index = changes.size();
    while (index > 0) {
        --index;
        try {
            RestoreChange(changes[index]);
        } catch (const winrt::hresult_error& error) {
            result = StyleError(L"restore", error);
            if (diagnostic.empty()) {
                diagnostic = changes[index].name + L"; original type=" + changes[index].valueType;
                diagnostic += changes[index].wasUnset ? L"; unset=1" : L"; unset=0";
                diagnostic += changes[index].binding ? L"; binding=1" : L"; binding=0";
            }
            continue;
        }
        changes.erase(changes.begin() + static_cast<ptrdiff_t>(index));
    }
    return result;
}

/// Returns the number of native property changes recorded by this style state.
size_t TaskbarStyleChanges::Count() const {
    return changes.size();
}

/// Describes the current recorded style state for diagnostics.
const wchar_t* TaskbarStyleChanges::Diagnostic() const {
    return diagnostic.c_str();
}

/// Retains the native XAML site and dispatcher used by a taskbar UI session.
TaskbarUiSession::TaskbarUiSession(const winrt::Windows::UI::Core::CoreDispatcher& suppliedDispatcher)
        : dispatcher(suppliedDispatcher) {
    restored = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!restored) {
        winrt::throw_last_error();
    }
    applied = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!applied) {
        DWORD error = GetLastError();
        CloseHandle(restored);
        winrt::throw_hresult(HRESULT_FROM_WIN32(error));
    }
}

/// Releases the taskbar UI session's owned synchronization resources.
TaskbarUiSession::~TaskbarUiSession() {
    CloseHandle(restored);
    CloseHandle(applied);
}

/// Queues a native element for application on the session's owning UI thread.
HRESULT TaskbarUiSession::Apply(InstanceHandle handle, const std::wstring& type, const std::wstring& name,
        const winrt::Windows::Foundation::IInspectable& value) {
    UNREFERENCED_PARAMETER(name);
    if (!active) {
        return S_FALSE;
    }
    pending.push_back(TaskbarPendingElement{ handle, type, value });
    if (!applyQueued) {
        std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarUiSession::ApplyPendingOnThread);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
        applyQueued = true;
    }
    return S_OK;
}

/// Applies queued native elements on the owning UI thread.
void TaskbarUiSession::ApplyPendingOnThread() {
    applyQueued = false;
    std::vector<TaskbarPendingElement> elements;
    elements.swap(pending);
    if (!active) {
        return;
    }
    for (const TaskbarPendingElement& element : elements) {
        try {
            winrt::Windows::UI::Xaml::FrameworkElement framework =
                element.value.try_as<winrt::Windows::UI::Xaml::FrameworkElement>();
            if (!framework) {
                continue;
            }
            winrt::hstring name = framework.Name();
            HRESULT result = changes.Apply(element.handle, element.type, std::wstring(name), framework);
            if (FAILED(result)) {
                pendingResult = result;
                wchar_t message[160]{};
                swprintf_s(message, L"Pilox completed taskbar element %.80s failed: 0x%08lX\n", name.c_str(),
                    result);
                OutputDebugStringW(message);
            }
        } catch (const winrt::hresult_error& failure) {
            pendingResult = failure.code();
            pendingDiagnostic = failure.message().c_str();
            OutputDebugStringW(failure.message().c_str());
        } catch (...) {
            pendingResult = winrt::to_hresult();
            OutputDebugStringW(L"Pilox completed taskbar element failed with an unexpected exception.\n");
        }
    }
}

/// Dispatches pending element changes to the owning UI thread.
HRESULT TaskbarUiSession::FlushPending(const winrt::Windows::UI::Xaml::FrameworkElement& frame) {
    if (!dispatcher.HasThreadAccess()) {
        return RPC_E_WRONG_THREAD;
    }
    ApplyPendingOnThread();
    try {
        if (SUCCEEDED(pendingResult)) {
            frame.UpdateLayout();
        }
    } catch (const winrt::hresult_error& failure) {
        pendingResult = failure.code();
        pendingDiagnostic = failure.message().c_str();
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        pendingResult = winrt::to_hresult();
        OutputDebugStringW(L"Pilox thumbnail layout before display failed with an unexpected exception.\n");
    }
    return pendingResult;
}

/// Completes layout changes and publishes the pending-apply result.
void TaskbarUiSession::CompleteApplyOnThread() {
    if (active && SUCCEEDED(pendingResult)) {
        try {
            pendingResult = changes.CompleteLayout();
        } catch (const winrt::hresult_error& failure) {
            pendingResult = failure.code();
            pendingDiagnostic = failure.message().c_str();
            OutputDebugStringW(failure.message().c_str());
        } catch (...) {
            pendingResult = winrt::to_hresult();
            OutputDebugStringW(L"Pilox completed taskbar layout failed with an unexpected exception.\n");
        }
    }
    SetEvent(applied);
}

/// Waits for the queued UI-thread application to finish.
HRESULT TaskbarUiSession::WaitForApply() {
    if (!ResetEvent(applied)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    try {
        std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarUiSession::CompleteApplyOnThread);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(failure.message().c_str());
        return failure.code();
    }
    DWORD waited = WaitForSingleObject(applied, 5000);
    if (waited != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(waited == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
    }
    return pendingResult;
}

/// Removes the recorded styles associated with a native element.
HRESULT TaskbarUiSession::Remove(InstanceHandle handle) {
    size_t index = pending.size();
    while (index > 0) {
        --index;
        if (pending[index].handle == handle) {
            pending.erase(pending.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    return changes.Remove(handle);
}

/// Observes an element once and releases its styles when the native element unloads.
HRESULT TaskbarUiSession::ObserveNative(const FrameworkElement& element) {
    if (!active) {
        return S_FALSE;
    }
    winrt::com_ptr<IUnknown> identity = element.as<IUnknown>();
    InstanceHandle handle = reinterpret_cast<InstanceHandle>(identity.get());
    if (nativeElements.contains(handle)) {
        return S_FALSE;
    }
    std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
    winrt::Windows::UI::Xaml::RoutedEventHandler callback(std::move(reference),
        &TaskbarUiSession::NativeElementUnloaded);
    TaskbarNativeElement observation{ winrt::make_weak(element), element.Unloaded(callback) };
    try {
        nativeElements.emplace(handle, observation);
    } catch (...) {
        element.Unloaded(observation.unloaded);
        throw;
    }
    return S_OK;
}

/// Removes an unloaded element's observation and restores its recorded property values.
void TaskbarUiSession::NativeElementUnloaded(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(arguments);
    try {
        FrameworkElement element = sender.as<FrameworkElement>();
        winrt::com_ptr<IUnknown> identity = element.as<IUnknown>();
        InstanceHandle handle = reinterpret_cast<InstanceHandle>(identity.get());
        std::map<InstanceHandle, TaskbarNativeElement>::iterator found = nativeElements.find(handle);
        if (found != nativeElements.end()) {
            element.Unloaded(found->second.unloaded);
            nativeElements.erase(found);
            HRESULT result = Remove(handle);
            if (FAILED(result)) {
                winrt::throw_hresult(result);
            }
        }
    } catch (...) {
        HRESULT result = winrt::to_hresult();
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox unloaded taskbar element restoration failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Restores the session's recorded appearance changes on its owning UI thread.
void TaskbarUiSession::RestoreOnThread() {
    active = false;
    pending.clear();
    CloseLegacyInputSwitcher();
    HRESULT result = S_OK;
    try {
        for (const std::pair<const InstanceHandle, TaskbarNativeElement>& entry : nativeElements) {
            FrameworkElement element = entry.second.element.get();
            if (element) {
                element.Unloaded(entry.second.unloaded);
            }
        }
        nativeElements.clear();
        result = changes.Restore();
    } catch (const winrt::hresult_error& error) {
        result = error.code();
        OutputDebugStringW(error.message().c_str());
    } catch (...) {
        result = winrt::to_hresult();
        OutputDebugStringW(L"Pilox taskbar UI restore failed with an unexpected exception.\n");
    }
    if (SUCCEEDED(result) && FAILED(pendingResult)) {
        result = pendingResult;
    }
    HRESULT inputStopped = TaskbarTrayInput::StopThread();
    if (FAILED(inputStopped) && SUCCEEDED(result)) {
        result = inputStopped;
    }
    restoreResult.store(result);
    SetEvent(restored);
}

/// Queues restoration on the native UI dispatcher.
HRESULT TaskbarUiSession::QueueRestore() {
    try {
        std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarUiSession::RestoreOnThread);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(error.message().c_str());
        restoreResult.store(error.code());
        SetEvent(restored);
        return error.code();
    }
}

/// Initializes requested native tray integration on the owning UI thread.
void TaskbarUiSession::PrepareTrayOnThread() const {
    if (!active) {
        return;
    }
    HRESULT result = PrepareLegacyInputSwitcher();
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox language switcher initialization failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Queues native tray integration on the session's UI dispatcher.
HRESULT TaskbarUiSession::QueueTrayInitialization() {
    try {
        std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarUiSession::PrepareTrayOnThread);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
}

/// Refreshes font-dependent session state on the owning UI thread.
void TaskbarUiSession::RefreshFontsOnThread() {
    if (active) {
        HRESULT result = changes.RefreshFonts();
        if (FAILED(result)) {
            wchar_t message[96]{};
            swprintf_s(message, L"Pilox taskbar font refresh failed: 0x%08lX\n", result);
            OutputDebugStringW(message);
        }
    }
}

/// Queues a font refresh on the native UI dispatcher.
HRESULT TaskbarUiSession::QueueFontRefresh() {
    try {
        std::shared_ptr<TaskbarUiSession> reference = shared_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarUiSession::RefreshFontsOnThread);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
        return S_OK;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(error.message().c_str());
        return error.code();
    }
}

/// Waits for the queued native-state restoration to finish.
HRESULT TaskbarUiSession::WaitForRestore() {
    DWORD result = WaitForSingleObject(restored, 5000);
    if (result != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(result == WAIT_TIMEOUT ? ERROR_TIMEOUT : GetLastError());
    }
    return restoreResult.load();
}

/// Returns the session's recorded native-property change count.
size_t TaskbarUiSession::Count() const {
    return changes.Count();
}

/// Returns a diagnostic description of the session's current style state.
const wchar_t* TaskbarUiSession::Diagnostic() const {
    if (pendingDiagnostic.empty()) {
        return changes.Diagnostic();
    }
    return pendingDiagnostic.c_str();
}
