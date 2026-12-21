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
#include "TaskbarTemplateProperty.h"
#include <winrt/Windows.Foundation.Collections.h>
#include <cstdio>

/// WinRT property types used to preserve native template values.
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::CornerRadius;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::DependencyProperty;
using winrt::Windows::UI::Xaml::DependencyPropertyChangedCallback;
using winrt::Windows::UI::Xaml::Media::Animation::DiscreteObjectKeyFrame;
using winrt::Windows::UI::Xaml::Media::Animation::ObjectAnimationUsingKeyFrames;
using winrt::Windows::UI::Xaml::Media::Animation::Storyboard;
using winrt::Windows::UI::Xaml::Thickness;
using winrt::Windows::UI::Xaml::UIElement;

/// Creates the discrete animation used to retain a requested template property value.
TaskbarTemplateProperty::TaskbarTemplateProperty(const DependencyObject& suppliedObject,
        const DependencyProperty& suppliedProperty, const std::wstring& suppliedName,
        const winrt::Windows::Foundation::IInspectable& suppliedValue)
        : object(suppliedObject),
        property(suppliedProperty),
        value(suppliedValue),
        name(suppliedName),
        storyboard() {
    DiscreteObjectKeyFrame key;
    key.Value(value);
    ObjectAnimationUsingKeyFrames animation;
    if (name == L"Width") {
        animation.EnableDependentAnimation(true);
    }
    animation.KeyFrames().Append(key);
    Storyboard::SetTarget(animation, object);
    Storyboard::SetTargetProperty(animation, name);
    storyboard.Children().Append(animation);
}

/// Removes the template-property subscription and reports cleanup failures.
TaskbarTemplateProperty::~TaskbarTemplateProperty() {
    try {
        Detach();
    } catch (const winrt::hresult_error& error) {
        wchar_t message[160]{};
        swprintf_s(message, L"Pilox thumbnail template cleanup failed: 0x%08lX\n", error.code().value);
        OutputDebugStringW(message);
    }
}

/// Subscribes to the template property and applies its requested value.
void TaskbarTemplateProperty::Attach() {
    if (subscribed) {
        return;
    }
    DependencyPropertyChangedCallback callback(weak_from_this(), &TaskbarTemplateProperty::Changed);
    token = object.RegisterPropertyChangedCallback(property, callback);
    subscribed = true;
    Update();
}

/// Removes the property subscription and stops the overriding storyboard.
void TaskbarTemplateProperty::Detach() {
    if (!subscribed) {
        return;
    }
    object.UnregisterPropertyChangedCallback(property, token);
    subscribed = false;
    storyboard.Stop();
}

/// Reads the current corner radius from the supported border or control.
CornerRadius TaskbarTemplateProperty::CurrentRadius() const {
    Border border = object.try_as<Border>();
    if (border) {
        return border.CornerRadius();
    }
    Grid grid = object.try_as<Grid>();
    if (grid) {
        return grid.CornerRadius();
    }
    return object.as<Control>().CornerRadius();
}

/// Reads the current border thickness from the supported element.
Thickness TaskbarTemplateProperty::CurrentThickness() const {
    Border border = object.try_as<Border>();
    if (border) {
        return border.BorderThickness();
    }
    return object.as<Control>().BorderThickness();
}

/// Checks whether the native template property already equals the requested value.
bool TaskbarTemplateProperty::Matches() const {
    if (name == L"Width") {
        return object.as<winrt::Windows::UI::Xaml::FrameworkElement>().Width()
            == winrt::unbox_value<double>(value);
    }
    if (name == L"CornerRadius") {
        return CurrentRadius() == winrt::unbox_value<CornerRadius>(value);
    }
    if (name == L"BorderThickness") {
        return CurrentThickness() == winrt::unbox_value<Thickness>(value);
    }
    if (name == L"Visibility") {
        return object.as<UIElement>().Visibility()
            == winrt::unbox_value<winrt::Windows::UI::Xaml::Visibility>(value);
    }
    return object.GetValue(property) == value;
}

/// Updates the stored property value and its discrete animation key frame.
void TaskbarTemplateProperty::SetValue(const winrt::Windows::Foundation::IInspectable& suppliedValue) {
    value = suppliedValue;
    ObjectAnimationUsingKeyFrames animation =
        storyboard.Children().GetAt(0).as<ObjectAnimationUsingKeyFrames>();
    animation.KeyFrames().GetAt(0).Value(value);
    Update();
}

/// Reapplies a changed template property while preventing recursive updates.
void TaskbarTemplateProperty::Update() {
    if (updating || Matches()) {
        return;
    }
    updating = true;
    try {
        storyboard.Begin();
        storyboard.SkipToFill();
        updating = false;
    } catch (...) {
        updating = false;
        throw;
    }
}

/// Refreshes the retained template value and records property-callback failures.
void TaskbarTemplateProperty::Changed(const DependencyObject& sender,
        const DependencyProperty& changedProperty) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(changedProperty);
    try {
        Update();
    } catch (const winrt::hresult_error& error) {
        wchar_t message[160]{};
        swprintf_s(message, L"Pilox thumbnail template update failed: 0x%08lX\n", error.code().value);
        OutputDebugStringW(message);
        OutputDebugStringW(error.message().c_str());
    }
}
