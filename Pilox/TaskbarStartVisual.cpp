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
 * Last modified for version 1.1.0.0
 */

#include "TaskbarModel.h"
#include "TaskbarStartVisual.h"
#include <activation.h>
#include <cmath>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <algorithm>
#include <string_view>
#include <wrl/client.h>

/// WinRT animation, composition and XAML types used by the Start button.
using winrt::Windows::Foundation::EventHandler;
using winrt::Windows::Foundation::IClosable;
using winrt::Windows::Foundation::Numerics::float2;
using winrt::Windows::Foundation::Numerics::float3;
using winrt::Windows::Foundation::Point;
using winrt::Windows::UI::Composition::AnimationIterationBehavior;
using winrt::Windows::UI::Composition::Compositor;
using winrt::Windows::UI::Composition::ScalarKeyFrameAnimation;
using winrt::Windows::UI::Composition::SpriteVisual;
using winrt::Windows::UI::Composition::Visual;
using winrt::Windows::UI::Xaml::Controls::Canvas;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview;
using winrt::Windows::UI::Xaml::Media::Transform;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::UIElement;
using winrt::Windows::UI::Xaml::VisualState;
using winrt::Windows::UI::Xaml::VisualStateChangedEventHandler;
using winrt::Windows::UI::Xaml::VisualStateGroup;
using winrt::Windows::UI::Xaml::VisualStateManager;

/// Native entry-point and value types.
using InspectableValue = winrt::Windows::Foundation::IInspectable;
using StartFactoryFunction = HRESULT(WINAPI*)(HSTRING classId, IActivationFactory** factory);
using AnimatedFactoryFunction = HRESULT(WINAPI*)(HSTRING classId, IActivationFactory** factory);

/// Loads the native animated Start visual and initializes its animation state.
void TaskbarStartVisual::Open(const Compositor& suppliedCompositor, bool light) {
    Close();
    HMODULE module = GetModuleHandleW(L"Taskbar.View.dll");
    StartFactoryFunction getFactory;
    if (module) {
        getFactory = reinterpret_cast<StartFactoryFunction>(GetProcAddress(module,
            "DllGetActivationFactory"));
    } else {
        getFactory = nullptr;
    }
    if (!getFactory) {
        winrt::throw_hresult(HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND));
    }
    winrt::hstring name = light ? L"AnimatedVisuals.StartLight" : L"AnimatedVisuals.StartDark";
    winrt::com_ptr<IActivationFactory> factory;
    winrt::check_hresult(getFactory(reinterpret_cast<HSTRING>(winrt::get_abi(name)), factory.put()));
    InspectableValue instance{ nullptr };
    winrt::check_hresult(factory->ActivateInstance(
        reinterpret_cast<IInspectable**>(winrt::put_abi(instance))));
    source = instance.as<INativeAnimatedVisualSource>();
    winrt::com_ptr<INativeAnimatedVisualSource2> source2 = instance.as<INativeAnimatedVisualSource2>();
    InspectableValue markerValues{ nullptr };
    winrt::check_hresult(source2->get_Markers(
        reinterpret_cast<IInspectable**>(winrt::put_abi(markerValues))));
    markers = markerValues.as<winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, double>>();
    InspectableValue diagnostics{ nullptr };
    winrt::check_hresult(
        source->TryCreateAnimatedVisual(reinterpret_cast<IInspectable*>(winrt::get_abi(suppliedCompositor)),
            reinterpret_cast<IInspectable**>(winrt::put_abi(diagnostics)), visual.put()));
    if (!visual) {
        winrt::throw_hresult(E_UNEXPECTED);
    }
    InspectableValue rootValue{ nullptr };
    winrt::check_hresult(visual->get_RootVisual(reinterpret_cast<IInspectable**>(winrt::put_abi(rootValue))));
    winrt::check_hresult(visual->get_Size(&size));
    winrt::check_hresult(visual->get_Duration(&duration));
    root = rootValue.as<Visual>();
    root.BorderMode(winrt::Windows::UI::Composition::CompositionBorderMode::Soft);
    compositor = suppliedCompositor;
    easing = compositor.CreateLinearEasingFunction();
    state = L"PointerOverOff";
    Animate(L"NormalOff");
}

/// Stops the Start visual's animation and releases its composition resources.
void TaskbarStartVisual::Close() {
    if (root) {
        root.Properties().StopAnimation(L"Progress");
    }
    if (visual) {
        IClosable closable = visual.try_as<IClosable>();
        if (closable) {
            closable.Close();
        }
    }
    root = nullptr;
    easing = nullptr;
    markers = nullptr;
    source = nullptr;
    visual = nullptr;
    compositor = nullptr;
    size = float2{};
    duration = ABI::Windows::Foundation::TimeSpan{};
    state.clear();
}

/// Updates the native animated Start visual's composition size and offset.
void TaskbarStartVisual::Resize(float width, float height, float scale, float left, float top) {
    if (!root) {
        return;
    }
    float3 scaled{ scale, scale, 1 };
    float3 position{ left + (width - size.x * scale) / 2, top + (height - size.y * scale) / 2, 0 };
    if (root.Scale() != scaled) {
        root.Scale(scaled);
    }
    if (root.Offset() != position) {
        root.Offset(position);
    }
}

/// Selects the Start visual animation state from activation, hover and press state.
void TaskbarStartVisual::SetState(bool hovered, bool pressed, bool active) {
    const wchar_t* target = L"NormalOff";
    if (active) {
        if (pressed) {
            target = L"PressedOn";
        } else if (hovered) {
            target = L"PointerOverOn";
        } else {
            target = L"NormalOn";
        }
    } else if (pressed) {
        target = L"PressedOff";
    } else if (hovered) {
        target = L"PointerOverOff";
    }
    Animate(target);
}

/// Transitions the Start visual to the requested named animation state.
void TaskbarStartVisual::Animate(const wchar_t* target) {
    if (state == target) {
        return;
    }
    std::wstring beginName = state + L"To" + target + L"_Start";
    std::wstring endName = state + L"To" + target + L"_End";
    bool hasBegin = markers.HasKey(beginName);
    bool hasEnd = markers.HasKey(endName);
    double begin = hasBegin ? markers.Lookup(beginName) : 0;
    double end = hasEnd ? markers.Lookup(endName) : begin;
    if (!hasBegin || !hasEnd || begin == end) {
        root.Properties().InsertScalar(L"Progress", static_cast<float>(end));
    } else {
        ScalarKeyFrameAnimation animation = compositor.CreateScalarKeyFrameAnimation();
        int64_t ticks = static_cast<int64_t>(std::abs(end - begin) * duration.Duration);
        animation.Duration(winrt::Windows::Foundation::TimeSpan{ ticks });
        animation.IterationBehavior(AnimationIterationBehavior::Count);
        animation.IterationCount(1);
        animation.InsertKeyFrame(0, static_cast<float>(begin), easing);
        animation.InsertKeyFrame(1, static_cast<float>(end), easing);
        root.Properties().StartAnimation(L"Progress", animation);
    }
    state = target;
}

/// Returns the root composition visual owned by the animated Start icon.
Visual TaskbarStartVisual::Root() const {
    return root;
}

/// Returns the native size of the loaded Start animation.
float2 TaskbarStartVisual::Size() const {
    return size;
}

/// Returns the Start visual's currently selected animation-state name.
std::wstring TaskbarStartVisual::State() const {
    return state;
}

/// Collects the native Start button's relevant visual-state groups.
static void CollectStartStateGroups(const FrameworkElement& element, std::vector<VisualStateGroup>& groups) {
    for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(element)) {
        if (group.Name() == L"CommonStates") {
            groups.push_back(group);
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        if (child) {
            CollectStartStateGroups(child, groups);
        }
    }
}

/// Records the Start icon and initializes its layout-adjustment transform.
TaskbarStartIconAlignment::TaskbarStartIconAlignment(const FrameworkElement& suppliedIcon,
    const UIElement& suppliedButton)
        : icon(suppliedIcon),
        button(suppliedButton),
        adjustment(),
        transform() {
    player = icon.try_as<INativeAnimatedVisualPlayer>();
    if (!player) {
        Transform original = icon.RenderTransform();
        if (original) {
            transform.Children().Append(original);
        }
    }
    transform.Children().Append(adjustment);
}

/// Returns the transform group used to align the Start icon.
Transform TaskbarStartIconAlignment::GetTransform() const {
    return transform;
}

/// Subscribes to Start-button layout and visual-state changes and initializes alignment.
void TaskbarStartIconAlignment::Attach() {
    if (attached) {
        return;
    }
    std::weak_ptr<TaskbarStartIconAlignment> reference = weak_from_this();
    EventHandler<InspectableValue> callback(std::move(reference),
        &TaskbarStartIconAlignment::OnLayoutUpdated);
    layoutToken = icon.LayoutUpdated(callback);
    attached = true;
    Update();
}

/// Creates or refreshes the Start icon replacement for the current native theme.
void TaskbarStartIconAlignment::BuildAnimatedIcon() {
    if (!player) {
        return;
    }
    winrt::Windows::UI::Xaml::ElementTheme currentTheme = icon.ActualTheme();
    bool light = currentTheme == winrt::Windows::UI::Xaml::ElementTheme::Light;
    if (replacement && theme == currentTheme) {
        return;
    }
    if (!replacement) {
        winrt::Windows::UI::Xaml::DependencyObject ancestor = VisualTreeHelper::GetParent(button);
        Grid parent{ nullptr };
        while (ancestor && !parent) {
            parent = ancestor.try_as<Grid>();
            ancestor = VisualTreeHelper::GetParent(ancestor);
        }
        if (!parent) {
            return;
        }
        Grid host;
        host.Name(L"PiloxAnimatedStartIcon");
        host.IsHitTestVisible(false);
        Grid::SetColumnSpan(host, std::max(1U, parent.ColumnDefinitions().Size()));
        Grid::SetRowSpan(host, std::max(1U, parent.RowDefinitions().Size()));
        Canvas::SetZIndex(host, Canvas::GetZIndex(icon));
        nativeVisual = ElementCompositionPreview::GetElementVisual(icon);
        originalVisible = nativeVisual.IsVisible();
        animation.Open(nativeVisual.Compositor(), light);
        background.Open(nativeVisual.Compositor(), light);
        layer = nativeVisual.Compositor().CreateContainerVisual();
        layer.Children().InsertAtTop(background.Root());
        layer.Children().InsertAtTop(animation.Root());
        ElementCompositionPreview::SetElementChildVisual(host, layer);
        parent.Children().Append(host);
        panel = parent;
        replacement = host;
        nativeVisual.IsVisible(false);
    } else {
        ElementCompositionPreview::SetElementChildVisual(replacement, nullptr);
        layer.Children().RemoveAll();
        animation.Open(nativeVisual.Compositor(), light);
        background.Open(nativeVisual.Compositor(), light);
        layer.Children().InsertAtTop(background.Root());
        layer.Children().InsertAtTop(animation.Root());
        ElementCompositionPreview::SetElementChildVisual(replacement, layer);
    }
    theme = currentTheme;
}

/// Registers state-change handlers on the Start button's native state groups.
void TaskbarStartIconAlignment::SubscribeVisualStates() {
    std::vector<VisualStateGroup> groups;
    CollectStartStateGroups(button.as<FrameworkElement>(), groups);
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
        std::weak_ptr<TaskbarStartIconAlignment> stateWeak = weak_from_this();
        VisualStateChangedEventHandler changed(std::move(stateWeak),
            &TaskbarStartIconAlignment::OnStateChanged);
        std::weak_ptr<TaskbarStartIconAlignment> changingWeak = weak_from_this();
        VisualStateChangedEventHandler changing(std::move(changingWeak),
            &TaskbarStartIconAlignment::OnStateChanging);
        TaskbarVisualStateSubscription subscription;
        subscription.group = group;
        subscription.token = group.CurrentStateChanged(changed);
        subscription.changingToken = group.CurrentStateChanging(changing);
        stateEvents.push_back(subscription);
    }
}

/// Synchronizes the replacement Start visual with the native button state.
void TaskbarStartIconAlignment::UpdateState() {
    for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
        VisualState state = subscription.pending ? subscription.pending : subscription.group.CurrentState();
        if (!state) {
            continue;
        }
        winrt::hstring name = state.Name();
        std::wstring_view value(name);
        bool active = value.starts_with(L"Active");
        bool hovered = value.find(L"PointerOver") != std::wstring_view::npos;
        bool pressed = value.find(L"Pressed") != std::wstring_view::npos;
        animation.SetState(hovered, pressed, active);
        background.SetState(hovered, pressed, active);
        return;
    }
}

/// Removes layout and state subscriptions and restores properties owned by the Start replacement.
HRESULT TaskbarStartIconAlignment::Detach() {
    try {
        if (attached) {
            icon.LayoutUpdated(layoutToken);
            attached = false;
        }
        for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
            subscription.group.CurrentStateChanging(subscription.changingToken);
            subscription.group.CurrentStateChanged(subscription.token);
        }
        stateEvents.clear();
        if (replacement) {
            ElementCompositionPreview::SetElementChildVisual(replacement, nullptr);
            animation.Close();
            background.Close();
            layer.Children().RemoveAll();
            layer = nullptr;
            uint32_t index = 0;
            if (panel.Children().IndexOf(replacement, index)) {
                panel.Children().RemoveAt(index);
            }
            nativeVisual.IsVisible(originalVisible);
            replacement = nullptr;
            panel = nullptr;
            nativeVisual = nullptr;
        }
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    }
    return error;
}

/// Rebuilds theme-dependent Start visuals and updates their placement.
void TaskbarStartIconAlignment::Refresh() {
    if (replacement) {
        layer.Children().Remove(background.Root());
        bool light = icon.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
        background.Open(nativeVisual.Compositor(), light);
        layer.Children().InsertAtBottom(background.Root());
    }
    Update();
}

/// Synchronizes the Start icon's animation, composition placement and alignment transform.
void TaskbarStartIconAlignment::Update() {
    BuildAnimatedIcon();
    if (player) {
        if (!replacement) {
            return;
        }
        if (nativeVisual.IsVisible()) {
            nativeVisual.IsVisible(false);
        }
        if (replacement.Opacity() != icon.Opacity()) {
            replacement.Opacity(icon.Opacity());
        }
        if (replacement.Visibility() != icon.Visibility()) {
            replacement.Visibility(icon.Visibility());
        }
        Point origin{};
        origin = button.TransformToVisual(replacement).TransformPoint(origin);
        layer.Size(replacement.ActualSize());
        animation.Resize(button.ActualSize().x, button.ActualSize().y, 2.0F / 3.0F, origin.X, origin.Y);
        float scale = replacement.XamlRoot()
            ? static_cast<float>(replacement.XamlRoot().RasterizationScale())
            : 1.0F;
        background.Resize(button.ActualSize().x, button.ActualSize().y, origin.X, origin.Y, scale);
        SubscribeVisualStates();
        UpdateState();
        return;
    }
    if (icon.ActualWidth() <= 0
            || icon.ActualHeight() <= 0
            || button.ActualSize().x <= 0
            || button.ActualSize().y <= 0) {
        return;
    }
    Point center{ static_cast<float>(icon.ActualWidth() / 2), static_cast<float>(icon.ActualHeight() / 2) };
    Point target{ button.ActualSize().x / 2, button.ActualSize().y / 2 };
    target = button.TransformToVisual(icon).TransformPoint(target);
    center = transform.TransformPoint(center);
    target = transform.TransformPoint(target);
    double x = adjustment.X() + target.X - center.X;
    double y = adjustment.Y() + target.Y - center.Y;
    if (std::abs(x - adjustment.X()) > 0.001) {
        adjustment.X(x);
    }
    if (std::abs(y - adjustment.Y()) > 0.001) {
        adjustment.Y(y);
    }
}

/// Records the incoming Start visual state and refreshes the replacement.
void TaskbarStartIconAlignment::OnStateChanging(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments) {
    for (TaskbarVisualStateSubscription& subscription : stateEvents) {
        if (subscription.group == sender) {
            subscription.pending = arguments.NewState();
            break;
        }
    }
    OnLayoutUpdated(nullptr, nullptr);
}

/// Commits the Start visual-state change and refreshes the replacement.
void TaskbarStartIconAlignment::OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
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

/// Updates Start icon alignment after layout and records callback failures.
void TaskbarStartIconAlignment::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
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
        OutputDebugStringW(L"Pilox taskbar Start alignment failed with an unexpected exception.\n");
    }
}

/// Converts a packed native color to a WinRT color value.
static winrt::Windows::UI::Color StartColor(DWORD value) {
    return winrt::Windows::UI::Color{
        static_cast<BYTE>(value >> 24),
        GetRValue(value),
        GetGValue(value),
        GetBValue(value)
    };
}

/// Creates the composition layers used by the Start button background and outline.
void TaskbarStartBackground::Open(const Compositor& suppliedCompositor, bool suppliedLight) {
    Close();
    compositor = suppliedCompositor;
    light = suppliedLight;
    winrt::check_hresult(palette.Load());
    animation = LoadTaskbarAnimationSettings();
    DWORD transparency = 1;
    DWORD prevalence = 0;
    DWORD bytes = sizeof(DWORD);
    constexpr wchar_t key[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize";
    RegGetValueW(HKEY_CURRENT_USER, key, L"EnableTransparency", RRF_RT_REG_DWORD, nullptr, &transparency,
        &bytes);
    bytes = sizeof(DWORD);
    RegGetValueW(HKEY_CURRENT_USER, key, L"ColorPrevalence", RRF_RT_REG_DWORD, nullptr, &prevalence, &bytes);
    transparent = transparency != 0;
    accent = prevalence != 0;
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    winrt::check_bool(SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0));
    highContrast = (contrast.dwFlags & HCF_HIGHCONTRASTON) != 0;
    root = compositor.CreateContainerVisual();
    root.Opacity(0);
    fill = compositor.CreateSpriteVisual();
    brush = compositor.CreateColorBrush();
    fill.Brush(brush);
    root.Children().InsertAtTop(fill);
    for (SpriteVisual& edge : edges) {
        edge = compositor.CreateSpriteVisual();
        edge.Brush(compositor.CreateColorBrush(StartColor(0xFF000000 | GetSysColor(COLOR_BTNTEXT))));
        edge.IsVisible(false);
        root.Children().InsertAtTop(edge);
    }
    SetState(false, false, false);
}

/// Stops background animations and releases owned composition layers.
void TaskbarStartBackground::Close() {
    if (root) {
        root.StopAnimation(L"Opacity");
        root.Children().RemoveAll();
    }
    for (SpriteVisual& edge : edges) {
        edge = nullptr;
    }
    fill = nullptr;
    brush = nullptr;
    root = nullptr;
    compositor = nullptr;
    initialized = false;
}

/// Positions the Start button's background and outline layers.
void TaskbarStartBackground::Resize(float width, float height, float left, float top, float scale) {
    root.Size(float2{ width, height });
    root.Offset(float3{ left, top, 0 });
    fill.Size(float2{ width, height });
    float line = 1 / scale;
    edges[0].Size(float2{ width, line });
    edges[1].Size(float2{ width, line });
    edges[1].Offset(float3{ 0, height - line, 0 });
    edges[2].Size(float2{ line, height });
    edges[3].Size(float2{ line, height });
    edges[3].Offset(float3{ width - line, 0, 0 });
}

/// Updates Start background opacity from activation, hover and press state.
void TaskbarStartBackground::SetState(bool suppliedHovered, bool suppliedPressed, bool suppliedActive) {
    if (initialized && hovered == suppliedHovered && pressed == suppliedPressed && active == suppliedActive) {
        return;
    }
    bool fade = initialized && !pressed && !active && !suppliedPressed && !suppliedActive;
    hovered = suppliedHovered;
    pressed = suppliedPressed;
    active = suppliedActive;
    initialized = true;
    DWORD color = palette.Color(light ? 0x143 : 0x12A);
    float opacity = hovered ? 1.0F : 0.0F;
    if (active) {
        DWORD type = 0x130;
        if (light) {
            type = 0x143;
        } else if (transparent) {
            type = 0x12B;
        } else if (accent) {
            type = 5;
        }
        color = palette.Color(type);
        opacity = light ? 128.0F / 255.0F : 1.0F;
    } else if (pressed) {
        opacity = 128.0F / 255.0F;
    }
    if (highContrast) {
        int index = COLOR_WINDOW;
        if (active || pressed) {
            index = COLOR_HIGHLIGHT;
        } else if (hovered) {
            index = COLOR_HOTLIGHT;
        }
        color = 0xFF000000 | GetSysColor(index);
        opacity = 1;
        fade = false;
    }
    brush.Color(StartColor(color));
    for (const SpriteVisual& edge : edges) {
        edge.IsVisible(highContrast && !active && !pressed && !hovered);
    }
    if (fade && animation.enabled) {
        ScalarKeyFrameAnimation transition = compositor.CreateScalarKeyFrameAnimation();
        int milliseconds = hovered ? animation.hoverInDuration : animation.hoverOutDuration;
        transition.Duration(winrt::Windows::Foundation::TimeSpan{ milliseconds * 10000LL });
        transition.InsertKeyFrame(1, opacity, compositor.CreateLinearEasingFunction());
        root.StartAnimation(L"Opacity", transition);
    } else {
        root.StopAnimation(L"Opacity");
        root.Opacity(opacity);
    }
}

/// Returns the root composition visual owned by the Start background.
Visual TaskbarStartBackground::Root() const {
    return root;
}

/// Obtains the native animated-visual player's playing-state dependency property.
HRESULT GetAnimatedVisualPlayingProperty(winrt::Windows::UI::Xaml::DependencyProperty& property) {
    HMODULE module = GetModuleHandleW(L"Microsoft.UI.Xaml.dll");
    AnimatedFactoryFunction getFactory;
    if (module) {
        getFactory = reinterpret_cast<AnimatedFactoryFunction>(GetProcAddress(module,
            "DllGetActivationFactory"));
    } else {
        getFactory = nullptr;
    }
    if (!getFactory) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    winrt::hstring name(L"Microsoft.UI.Xaml.Controls.AnimatedVisualPlayer");
    Microsoft::WRL::ComPtr<IActivationFactory> factory;
    HRESULT result = getFactory(reinterpret_cast<HSTRING>(winrt::get_abi(name)), &factory);
    Microsoft::WRL::ComPtr<INativeAnimatedVisualPlayerStatics> statics;
    if (SUCCEEDED(result)) {
        result = factory.As(&statics);
    }
    winrt::Windows::Foundation::IInspectable value{ nullptr };
    if (SUCCEEDED(result)) {
        result = statics->get_IsPlayingProperty(reinterpret_cast<IInspectable**>(winrt::put_abi(value)));
    }
    if (SUCCEEDED(result)) {
        property = value.try_as<winrt::Windows::UI::Xaml::DependencyProperty>();
        if (!property) {
            result = E_NOINTERFACE;
        }
    }
    return result;
}
