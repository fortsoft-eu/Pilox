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
#include "SettingsStorage.h"
#include "TaskbarTray.h"
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <robuffer.h>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <uxtheme.h>
#include "TaskbarButton.h"
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <servprov.h>
#include <wrl/client.h>
#include "Localization.h"
#include <mutex>
#include <winrt/Windows.UI.Core.h>
#include <array>
#include <exception>
#include <vssym32.h>
#include "TaskbarStyleChanges.h"
#include <winrt/Windows.UI.Text.h>
#include <cwchar>
#include "LegacyTray.h"
#include <windowsx.h>
#include <commctrl.h>

/// WinRT controls, events, composition and media used by the notification area.
using Windows::Storage::Streams::IBufferByteAccess;
using winrt::Windows::Foundation::EventHandler;
using winrt::Windows::Foundation::Point;
using winrt::Windows::Foundation::TypedEventHandler;
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Button;
using winrt::Windows::UI::Xaml::Controls::Canvas;
using winrt::Windows::UI::Xaml::Controls::ContentPresenter;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::ControlTemplate;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::Image;
using winrt::Windows::UI::Xaml::Controls::ItemsControl;
using winrt::Windows::UI::Xaml::Controls::ItemsPresenter;
using winrt::Windows::UI::Xaml::Controls::Orientation;
using winrt::Windows::UI::Xaml::Controls::Panel;
using winrt::Windows::UI::Xaml::Controls::Primitives::LayoutInformation;
using winrt::Windows::UI::Xaml::Controls::StackPanel;
using winrt::Windows::UI::Xaml::Controls::TextBlock;
using winrt::Windows::UI::Xaml::Controls::WrapGrid;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview;
using winrt::Windows::UI::Xaml::Input::PointerEventHandler;
using winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs;
using winrt::Windows::UI::Xaml::Media::Animation::Storyboard;
using winrt::Windows::UI::Xaml::Media::FontFamily;
using winrt::Windows::UI::Xaml::Media::Imaging::WriteableBitmap;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::Transform;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::RoutedEvent;
using winrt::Windows::UI::Xaml::Shapes::Shape;
using winrt::Windows::UI::Xaml::Thickness;
using winrt::Windows::UI::Xaml::UIElement;
using winrt::Windows::UI::Xaml::Visibility;
using winrt::Windows::UI::Xaml::VisualState;
using winrt::Windows::UI::Xaml::VisualStateChangedEventArgs;
using winrt::Windows::UI::Xaml::VisualStateChangedEventHandler;
using winrt::Windows::UI::Xaml::VisualStateGroup;
using winrt::Windows::UI::Xaml::VisualStateManager;

/// Inspectable, rectangle, battery-query and theme-opening types.
using InspectableValue = winrt::Windows::Foundation::IInspectable;
using QueryNativeBattery = BOOL(WINAPI*)(UINT* size, void* buffer);
using TrayRectangle = winrt::Windows::UI::Xaml::Shapes::Rectangle;
using TrayThemeForDpi = HTHEME(WINAPI*)(HWND window, LPCWSTR classList, UINT dpi);

/// Notification request lifetime and per-thread tray input state.
struct NativeNotificationRequest {
    HMODULE module = nullptr;
    std::shared_ptr<NativeNotificationCenter> service;
};

struct TaskbarNativeInputState {
    HWND capture = nullptr;
    HHOOK messages = nullptr;
    HHOOK mouse = nullptr;
    HHOOK activation = nullptr;
    UINT invoke = 0;
    UINT32 pointer = 0;
    HRESULT error = S_OK;
    std::weak_ptr<TaskbarTrayInput> pressed;
    std::vector<std::weak_ptr<TaskbarTrayInput>> controls;
    std::vector<HWND> windows;
};

/// Native shell, notification service and power icon identifiers.
constexpr CLSID NativeImmersiveShell{
    0xC2F03A33,
    0x21F5,
    0x47FA,
    { 0xB4, 0xBB, 0x15, 0x63, 0x62, 0xA2, 0xF2, 0x39 }
};

constexpr CLSID NativeNotificationStatusClass{
    0x38086A84,
    0x31E7,
    0x4C8E,
    { 0xBB, 0x0E, 0x97, 0x58, 0xD6, 0x34, 0xC7, 0xE1 }
};

constexpr GUID NativePowerIcon{
    0x7820AE75,
    0x23E3,
    0x4229,
    { 0x82, 0xC1, 0xE4, 0x1C, 0xB6, 0x7D, 0x5B, 0x9C }
};

/// Native tray input subclass identifier.
constexpr UINT_PTR NativeTrayInputSubclass = 0x504C4F58;

/// Cached battery icon and containing module image.
static HICON cachedIcon = nullptr;
extern "C" IMAGE_DOS_HEADER __ImageBase;

/// Native notification-icon entry points and feed state.
static TaskbarNotifyFunction notifyEntry = nullptr;
static TaskbarNotifyFunction notifyOriginal = nullptr;
static ULONGLONG iconGeneration = 0;
static bool feedActive = false;

/// Notification services, subscribers and input state, in initialization order.
static std::mutex notificationLanguageGate;
static std::mutex notificationCommandGate;
static std::shared_ptr<NativeNotificationCenter> notificationCommands;
static std::mutex notificationGate;
static std::mutex iconGate;
static std::vector<std::weak_ptr<TaskbarTrayPowerIcon>> subscribers;
static thread_local TaskbarNativeInputState nativeTrayInput;

/// Notification-center lifetime and thread-pool callback.
static std::shared_ptr<NativeNotificationCenter> GetNativeNotificationCenter();
static void CALLBACK NotificationCenterCallback(PTP_CALLBACK_INSTANCE instance, void* context);

/// Finds the tray chevron's native text-icon content.
static FrameworkElement FindChevronContent(const FrameworkElement& root) {
    if (winrt::get_class_name(root) == L"SystemTray.TextIconContent" || root.Name() == L"TextIconContent") {
        return root;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        FrameworkElement found = child ? FindChevronContent(child) : nullptr;
        if (found) {
            return found;
        }
    }
    return nullptr;
}

/// Records the chevron view and initializes its stored animation preference.
TaskbarTrayChevron::TaskbarTrayChevron(const FrameworkElement& suppliedView) : view(suppliedView) {
    Refresh();
}

/// Returns the native tray chevron view associated with this state.
FrameworkElement TaskbarTrayChevron::View() const {
    return view;
}

/// Synchronizes the chevron replacement with native content, DPI and appearance.
void TaskbarTrayChevron::Update() {
    FrameworkElement found = FindChevronContent(view);
    if (image && found != content) {
        Detach();
    }
    if (!image) {
        if (!found) {
            return;
        }
        Panel container = VisualTreeHelper::GetParent(found).try_as<Panel>();
        if (!container) {
            return;
        }
        Image replacement;
        replacement.Name(L"PiloxTrayChevron");
        replacement.Width(24);
        replacement.Height(30);
        replacement.IsHitTestVisible(false);
        native = ElementCompositionPreview::GetElementVisual(found);
        content = found;
        visible = native.IsVisible();
        container.Children().Append(replacement);
        parent = container;
        image = replacement;
    }
    native.IsVisible(false);
    SubscribeVisualStates();
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(scale * 96));
    bool currentLight = view.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    if (currentDpi == dpi && currentLight == light) {
        return;
    }
    SIZE size{};
    std::vector<BYTE> pixels;
    winrt::check_hresult(ReadTaskbarChevronPixels(currentDpi, currentLight, size, pixels));
    WriteableBitmap bitmap(size.cx, size.cy);
    winrt::com_ptr<IBufferByteAccess> access = bitmap.PixelBuffer().as<IBufferByteAccess>();
    BYTE* data = nullptr;
    winrt::check_hresult(access->Buffer(&data));
    std::memcpy(data, pixels.data(), pixels.size());
    bitmap.Invalidate();
    image.Source(bitmap);
    dpi = currentDpi;
    light = currentLight;
}

/// Removes state subscriptions and restores the chevron elements owned by this object.
void TaskbarTrayChevron::Detach() {
    for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
        subscription.group.CurrentStateChanged(subscription.token);
    }
    stateEvents.clear();
    if (!image) {
        return;
    }
    uint32_t index = 0;
    if (parent.Children().IndexOf(image, index)) {
        parent.Children().RemoveAt(index);
    }
    native.IsVisible(visible);
    image = nullptr;
    parent = nullptr;
    native = nullptr;
    content = nullptr;
    dpi = 0;
}

/// Reads the persisted appearance flags shared by the tray controls.
static DWORD ReadTrayAppearanceFlags() {
    DWORD flags = 0;
    DWORD size = sizeof(flags);
    LSTATUS result = ReadSettingsValue(HKEY_CURRENT_USER, L"Software\\FortSoft\\Pilox", L"Options",
        RRF_RT_REG_DWORD, nullptr, &flags, &size);
    if (result != ERROR_SUCCESS && result != ERROR_FILE_NOT_FOUND && result != ERROR_PATH_NOT_FOUND) {
        winrt::throw_hresult(HRESULT_FROM_WIN32(result));
    }
    return flags;
}

/// Reads the persisted chevron-animation preference and updates animation handling.
void TaskbarTrayChevron::Refresh() {
    SetAnimationEnabled((ReadTrayAppearanceFlags() & DisableTrayChevronAnimationFlag) == 0);
}

/// Updates whether native chevron animation is allowed and reconciles the current state.
void TaskbarTrayChevron::SetAnimationEnabled(bool enabled) {
    bool resume = enabled && !animationEnabled;
    animationEnabled = enabled;
    UpdateAnimation(resume);
}

/// Collects the chevron's relevant native visual-state groups.
static void CollectChevronStates(const FrameworkElement& root, std::vector<VisualStateGroup>& groups) {
    for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(root)) {
        bool checked = false;
        bool unchecked = false;
        for (const VisualState& state : group.States()) {
            checked = checked || state.Name() == L"Checked";
            unchecked = unchecked || state.Name() == L"Unchecked";
        }
        if (checked && unchecked) {
            groups.push_back(group);
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        if (child) {
            CollectChevronStates(child, groups);
        }
    }
}

/// Registers chevron state-change handlers and applies the current animation preference.
void TaskbarTrayChevron::SubscribeVisualStates() {
    std::vector<VisualStateGroup> groups;
    CollectChevronStates(view, groups);
    size_t index = stateEvents.size();
    while (index > 0) {
        --index;
        TaskbarVisualStateSubscription& subscription = stateEvents[index];
        if (std::find(groups.begin(), groups.end(), subscription.group) == groups.end()) {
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
        if (!subscribed) {
            std::weak_ptr<TaskbarTrayChevron> reference = weak_from_this();
            VisualStateChangedEventHandler changed(std::move(reference), &TaskbarTrayChevron::OnStateChanged);
            TaskbarVisualStateSubscription subscription;
            subscription.group = group;
            subscription.token = group.CurrentStateChanged(changed);
            stateEvents.push_back(subscription);
        }
    }
    UpdateAnimation(false);
}

/// Reconciles the current chevron storyboards with the selected animation preference.
void TaskbarTrayChevron::UpdateAnimation(bool resume) {
    for (const TaskbarVisualStateSubscription& subscription : stateEvents) {
        VisualState state = subscription.group.CurrentState();
        Storyboard animation = state ? state.Storyboard() : nullptr;
        if (animation) {
            if (!animationEnabled) {
                animation.Stop();
            } else if (resume) {
                animation.Begin();
            }
        }
    }
}

/// Updates chevron animation handling after a native visual-state change.
void TaskbarTrayChevron::OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const VisualStateChangedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    UpdateAnimation(false);
    if (!animationEnabled) {
        std::weak_ptr<TaskbarTrayChevron> reference = weak_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(reference),
            &TaskbarTrayChevron::StopAnimationOnThread);
        view.Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::High, callback);
    }
}

/// Stops disallowed chevron animation on its owning UI thread.
void TaskbarTrayChevron::StopAnimationOnThread() {
    if (!animationEnabled) {
        UpdateAnimation(false);
    }
}

/// Records the native tray view used by the replacement highlight.
TaskbarTrayIconHighlight::TaskbarTrayIconHighlight(const FrameworkElement& suppliedView)
        : view(suppliedView) {}

/// Returns the tray view associated with this highlight state.
FrameworkElement TaskbarTrayIconHighlight::View() const {
    return view;
}

/// Registers the native pointer handlers used to track tray-icon interaction.
void TaskbarTrayIconHighlight::AttachPointers() {
    const RoutedEvent events[]{
        UIElement::PointerEnteredEvent(),
        UIElement::PointerExitedEvent(),
        UIElement::PointerPressedEvent(),
        UIElement::PointerReleasedEvent(),
        UIElement::PointerCanceledEvent(),
        UIElement::PointerCaptureLostEvent()
    };
    const PointerHandlerMethod methods[]{
        &TaskbarTrayIconHighlight::OnPointerEntered,
        &TaskbarTrayIconHighlight::OnPointerExited,
        &TaskbarTrayIconHighlight::OnPointerPressed,
        &TaskbarTrayIconHighlight::OnPointerReleased,
        &TaskbarTrayIconHighlight::OnPointerCanceled,
        &TaskbarTrayIconHighlight::OnPointerReleased
    };
    for (size_t index = 0; index < pointerHandlers.size(); ++index) {
        std::weak_ptr<TaskbarTrayIconHighlight> weak = weak_from_this();
        PointerHandlerMethod method = methods[index];
        PointerEventHandler callback(std::move(weak), std::move(method));
        pointerHandlers[index] = winrt::box_value(callback);
        view.AddHandler(events[index], pointerHandlers[index], true);
    }
}

/// Removes the pointer handlers owned by this highlight state.
void TaskbarTrayIconHighlight::DetachPointers() {
    const RoutedEvent events[]{
        UIElement::PointerEnteredEvent(),
        UIElement::PointerExitedEvent(),
        UIElement::PointerPressedEvent(),
        UIElement::PointerReleasedEvent(),
        UIElement::PointerCanceledEvent(),
        UIElement::PointerCaptureLostEvent()
    };
    for (size_t index = 0; index < pointerHandlers.size(); ++index) {
        if (pointerHandlers[index]) {
            view.RemoveHandler(events[index], pointerHandlers[index]);
            pointerHandlers[index] = nullptr;
        }
    }
}

/// Invalidates cached DPI-dependent highlight measurements.
void TaskbarTrayIconHighlight::Refresh() {
    dpi = 0;
}

/// Synchronizes the native-themed highlight image with the tray icon's current bounds and state.
void TaskbarTrayIconHighlight::Update() {
    if (!VisualTreeHelper::GetChildrenCount(view)) {
        return;
    }
    Grid root = VisualTreeHelper::GetChild(view, 0).try_as<Grid>();
    if (!root) {
        return;
    }
    if (parent && parent != root) {
        Detach();
    }
    if (!parent) {
        Image replacement;
        replacement.Name(L"PiloxTrayIconHighlight");
        replacement.IsHitTestVisible(false);
        root.Children().InsertAt(0, replacement);
        parent = root;
        image = replacement;
        AttachPointers();
    }
    Grid::SetRowSpan(image, std::max(1, static_cast<int>(parent.RowDefinitions().Size())));
    Grid::SetColumnSpan(image, std::max(1, static_cast<int>(parent.ColumnDefinitions().Size())));
    int current = 0;
    if (pointerOver) {
        current = pointerDown ? 3 : 2;
    }
    if (!current) {
        image.Opacity(0);
        state = 0;
        return;
    }
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(96 * scale));
    SIZE currentSize{
        static_cast<LONG>(std::lround(view.ActualWidth() * scale)),
        static_cast<LONG>(std::lround(view.ActualHeight() * scale))
    };
    if (currentSize.cx <= 0 || currentSize.cy <= 0) {
        return;
    }
    if (state != current || dpi != currentDpi || size.cx != currentSize.cx || size.cy != currentSize.cy) {
        std::vector<BYTE> pixels;
        winrt::check_hresult(ReadTaskbarTrayHighlightPixels(currentDpi, current, currentSize, pixels));
        WriteableBitmap bitmap(currentSize.cx, currentSize.cy);
        winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> access =
            bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>();
        BYTE* destination = nullptr;
        winrt::check_hresult(access->Buffer(&destination));
        std::memcpy(destination, pixels.data(), pixels.size());
        bitmap.Invalidate();
        image.Width(currentSize.cx / scale);
        image.Height(currentSize.cy / scale);
        image.Source(bitmap);
        state = current;
        dpi = currentDpi;
        size = currentSize;
    }
    image.Opacity(1);
}

/// Stores hover and press state and updates highlight painting.
void TaskbarTrayIconHighlight::SetPointerState(bool over, bool down) {
    pointerOver = over;
    pointerDown = down;
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox individual tray highlight update failed: ");
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        HRESULT result = winrt::to_hresult();
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox individual tray highlight update failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Marks the icon as hovered while preserving its current pressed state.
void TaskbarTrayIconHighlight::OnPointerEntered(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    SetPointerState(true, pointerDown);
}

/// Clears icon hover while preserving its current pressed state.
void TaskbarTrayIconHighlight::OnPointerExited(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    SetPointerState(false, pointerDown);
}

/// Marks the tray icon as hovered and pressed.
void TaskbarTrayIconHighlight::OnPointerPressed(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    SetPointerState(true, true);
}

/// Clears the tray icon's pressed state.
void TaskbarTrayIconHighlight::OnPointerReleased(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    SetPointerState(pointerOver, false);
}

/// Clears the tray icon's hover and press state after canceled input.
void TaskbarTrayIconHighlight::OnPointerCanceled(const winrt::Windows::Foundation::IInspectable& sender,
        const PointerRoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    SetPointerState(false, false);
}

/// Removes input handlers and releases the highlight's owned visual state.
void TaskbarTrayIconHighlight::Detach() {
    DetachPointers();
    if (parent) {
        uint32_t index = 0;
        if (parent.Children().IndexOf(image, index)) {
            parent.Children().RemoveAt(index);
        }
    }
    image = nullptr;
    parent = nullptr;
    state = 0;
    dpi = 0;
    pointerOver = false;
    pointerDown = false;
}

/// Renders the native tray-toolbar highlight into a pixel buffer at the requested DPI.
HRESULT ReadTaskbarTrayHighlightPixels(UINT dpi, int state, const SIZE& size, std::vector<BYTE>& pixels) {
    HTHEME theme = OpenThemeDataForDpi(nullptr, L"TrayNotify::Toolbar", dpi);
    if (!theme) {
        return E_FAIL;
    }
    HDC dc = CreateCompatibleDC(nullptr);
    BITMAPINFO information{};
    information.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    information.bmiHeader.biWidth = size.cx;
    information.bmiHeader.biHeight = -size.cy;
    information.bmiHeader.biPlanes = 1;
    information.bmiHeader.biBitCount = 32;
    void* buffer = nullptr;
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &information, DIB_RGB_COLORS, &buffer, nullptr, 0) : nullptr;
    if (!bitmap) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        if (dc) {
            DeleteDC(dc);
        }
        CloseThemeData(theme);
        if (FAILED(result)) {
            return result;
        }
        return E_OUTOFMEMORY;
    }
    size_t bytes = static_cast<size_t>(size.cx) * size.cy * 4;
    std::memset(buffer, 0, bytes);
    HGDIOBJ original = SelectObject(dc, bitmap);
    RECT bounds{ 0, 0, size.cx, size.cy };
    HRESULT result = DrawThemeBackground(theme, dc, 1, state, &bounds, nullptr);
    if (SUCCEEDED(result)) {
        GdiFlush();
        const BYTE* source = static_cast<const BYTE*>(buffer);
        pixels.assign(source, source + bytes);
    }
    SelectObject(dc, original);
    DeleteObject(bitmap);
    DeleteDC(dc);
    CloseThemeData(theme);
    return result;
}

/// Finds a named native child within the tray icon hierarchy.
static FrameworkElement FindTrayIconPart(const FrameworkElement& root, const wchar_t* name) {
    if (root.Name() == name || winrt::get_class_name(root) == name) {
        return root;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        FrameworkElement found = child ? FindTrayIconPart(child, name) : nullptr;
        if (found) {
            return found;
        }
    }
    return nullptr;
}

/// Reads the single-character glyph represented by a native tray text element.
static wchar_t ReadTrayIconGlyph(const FrameworkElement& root) {
    TextBlock text = root.try_as<TextBlock>();
    if (text) {
        if (text.Text().size() == 1) {
            return text.Text()[0];
        }
        return 0;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        wchar_t found = child ? ReadTrayIconGlyph(child) : 0;
        if (found) {
            return found;
        }
    }
    return 0;
}

/// Finds a named tray icon part and reads its current glyph.
static wchar_t ReadTrayIconPartGlyph(const FrameworkElement& root, const wchar_t* name) {
    FrameworkElement part = FindTrayIconPart(root, name);
    if (part) {
        return ReadTrayIconGlyph(part);
    }
    return 0;
}

/// Records the native network view and its property-change owner.
TaskbarTrayNetworkIcon::TaskbarTrayNetworkIcon(const FrameworkElement& suppliedView) : view(suppliedView) {}

/// Returns the native tray network view associated with this state.
FrameworkElement TaskbarTrayNetworkIcon::View() const {
    return view;
}

/// Synchronizes the network-icon replacement with its native glyph and current dimensions.
void TaskbarTrayNetworkIcon::Update() {
    FrameworkElement found = FindTrayIconPart(view, L"SystemTray.TextIconContent");
    if (!found) {
        found = FindTrayIconPart(view, L"TextIconContent");
    }
    if (image && found != content) {
        Detach();
    }
    UINT current = 0;
    if (found) {
        wchar_t base = ReadTrayIconPartGlyph(found, L"Base");
        wchar_t underlay = ReadTrayIconPartGlyph(found, L"Underlay");
        wchar_t overlay = ReadTrayIconPartGlyph(found, L"AccentOverlay");
        current = TaskbarNetworkResource(base, underlay, overlay);
    }
    if (!current) {
        if (image) {
            native.IsVisible(visible);
            image.Opacity(0);
        }
        return;
    }
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(96 * scale));
    bool currentLight = view.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    if (image && identifier == current && dpi == currentDpi && light == currentLight) {
        native.IsVisible(false);
        image.Opacity(1);
        return;
    }
    UINT pixels = GetSystemMetricsForDpi(SM_CXSMICON, currentDpi);
    std::vector<BYTE> data;
    winrt::check_hresult(ReadTaskbarNetworkIconPixels(current, pixels, currentLight, data));
    WriteableBitmap bitmap{ nullptr };
    winrt::check_hresult(CreateTaskbarSmallIconBitmap(pixels, data, bitmap));
    if (!image) {
        Panel container = VisualTreeHelper::GetParent(found).try_as<Panel>();
        if (!container) {
            return;
        }
        Image replacement;
        replacement.Name(L"PiloxNetworkIcon");
        replacement.IsHitTestVisible(false);
        native = ElementCompositionPreview::GetElementVisual(found);
        visible = native.IsVisible();
        container.Children().Append(replacement);
        parent = container;
        image = replacement;
        content = found;
    }
    image.Width(pixels / scale);
    image.Height(pixels / scale);
    image.Source(bitmap);
    image.Opacity(1);
    native.IsVisible(false);
    identifier = current;
    dpi = currentDpi;
    light = currentLight;
}

/// Removes the network replacement and restores its recorded native properties.
void TaskbarTrayNetworkIcon::Detach() {
    if (image) {
        uint32_t index = 0;
        if (parent.Children().IndexOf(image, index)) {
            parent.Children().RemoveAt(index);
        }
        native.IsVisible(visible);
    }
    native = nullptr;
    image = nullptr;
    parent = nullptr;
    content = nullptr;
    identifier = 0;
    dpi = 0;
}

/// Recognizes the native stack containing the microphone activity indicator.
static bool IsMainTrayIcon(const FrameworkElement& view) {
    DependencyObject parent = VisualTreeHelper::GetParent(view);
    while (parent) {
        FrameworkElement element = parent.try_as<FrameworkElement>();
        if (element && element.Name() == L"MainStack") {
            return true;
        }
        parent = VisualTreeHelper::GetParent(parent);
    }
    return false;
}

/// Finds the native text content rendered by a tray icon.
static FrameworkElement FindTrayAudioContent(const FrameworkElement& view) {
    FrameworkElement content = FindTrayIconPart(view, L"SystemTray.TextIconContent");
    if (!content) {
        content = FindTrayIconPart(view, L"TextIconContent");
    }
    return content;
}

/// Maps standalone microphone glyphs to the corresponding legacy audio resources.
static UINT FindMicrophoneResource(const FrameworkElement& content) {
    switch (ReadTrayIconPartGlyph(content, L"Base")) {
        case 0xE720:
            return 140;
        case 0xEC71:
            return 141;
        default:
            return 0;
    }
}

/// Maps the current native volume glyph to its shell icon resource.
static UINT FindVolumeResource(const FrameworkElement& root) {
    TextBlock text = root.try_as<TextBlock>();
    if (text && text.Text().size() == 1) {
        wchar_t value = text.Text()[0];
        if (value == 0xE74F) {
            return 120;
        }
        if (value >= 0xE992 && value <= 0xE995) {
            return 121 + value - 0xE992;
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        UINT found = child ? FindVolumeResource(child) : 0;
        if (found) {
            return found;
        }
    }
    return 0;
}

/// Records the native view that owns the sound icon.
TaskbarTrayAudioIcon::TaskbarTrayAudioIcon(const FrameworkElement& suppliedView,
    TaskbarTrayAudioIconKind suppliedKind) : view(suppliedView), kind(suppliedKind) {}

/// Releases resources owned by the sound icon replacement.
TaskbarTrayAudioIcon::~TaskbarTrayAudioIcon() {
    if (resources) {
        FreeLibrary(resources);
    }
}

/// Returns the native tray view associated with this icon.
FrameworkElement TaskbarTrayAudioIcon::View() const {
    return view;
}

/// Returns the kind of sound icon represented by the native view.
TaskbarTrayAudioIconKind TaskbarTrayAudioIcon::Kind() const {
    return kind;
}

/// Synchronizes the replacement with the native glyph, theme and dimensions.
void TaskbarTrayAudioIcon::Update() {
    FrameworkElement found = FindTrayAudioContent(view);
    if (image && found != content) {
        Detach();
    }
    bool microphone = kind == TaskbarTrayAudioIconKind::Microphone;
    UINT current = 0;
    if (found && microphone && found.Visibility() == Visibility::Visible) {
        current = FindMicrophoneResource(found);
    } else if (found && !microphone) {
        current = FindVolumeResource(found);
    }
    if (!current) {
        if (microphone) {
            Detach();
        } else if (image) {
            native.IsVisible(visible);
            image.Opacity(0);
        }
        return;
    }
    bool currentLight = view.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(96 * scale));
    if (image && identifier == current && dpi == currentDpi && light == currentLight) {
        native.IsVisible(false);
        image.Opacity(1);
        return;
    }
    if (!resources) {
        wchar_t path[MAX_PATH]{};
        winrt::check_bool(GetSystemDirectoryW(path, ARRAYSIZE(path)) != 0);
        wcscat_s(path, L"\\SndVolSSO.dll");
        resources = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
        winrt::check_bool(resources != nullptr);
    }
    UINT pixels = GetSystemMetricsForDpi(SM_CXSMICON, currentDpi);
    HICON icon = static_cast<HICON>(LoadImageW(resources, MAKEINTRESOURCEW(current), IMAGE_ICON,
        pixels, pixels, 0));
    if (!icon) {
        DWORD error = GetLastError();
        if (microphone && error == ERROR_RESOURCE_NAME_NOT_FOUND) {
            Detach();
            return;
        }
        winrt::throw_hresult(HRESULT_FROM_WIN32(error));
    }
    std::vector<BYTE> data;
    HRESULT result = ReadTaskbarSmallIconPixels(icon, pixels, data);
    DestroyIcon(icon);
    winrt::check_hresult(result);
    if (currentLight) {
        for (size_t position = 0; position < data.size(); position += 4) {
            for (size_t channel = 0; channel < 3; ++channel) {
                data[position + channel] = static_cast<BYTE>(data[position + 3] - data[position + channel]);
            }
        }
    }
    WriteableBitmap bitmap{ nullptr };
    winrt::check_hresult(CreateTaskbarSmallIconBitmap(pixels, data, bitmap));
    if (!image) {
        Panel container = VisualTreeHelper::GetParent(found).try_as<Panel>();
        if (!container) {
            return;
        }
        Image replacement;
        if (microphone) {
            replacement.Name(L"PiloxMicrophoneIcon");
        } else {
            replacement.Name(L"PiloxVolumeIcon");
        }
        replacement.Width(pixels / scale);
        replacement.Height(pixels / scale);
        replacement.IsHitTestVisible(false);
        native = ElementCompositionPreview::GetElementVisual(found);
        visible = native.IsVisible();
        container.Children().Append(replacement);
        parent = container;
        image = replacement;
        content = found;
    }
    image.Width(pixels / scale);
    image.Height(pixels / scale);
    image.Source(bitmap);
    image.Opacity(1);
    native.IsVisible(false);
    identifier = current;
    dpi = currentDpi;
    light = currentLight;
}

/// Removes the sound icon replacement and restores native visibility.
void TaskbarTrayAudioIcon::Detach() {
    if (image) {
        uint32_t index = 0;
        if (parent.Children().IndexOf(image, index)) {
            parent.Children().RemoveAt(index);
        }
        native.IsVisible(visible);
    }
    native = nullptr;
    image = nullptr;
    parent = nullptr;
    content = nullptr;
    identifier = 0;
    dpi = 0;
}

/// Finds the native content associated with a tray notification icon.
static FrameworkElement FindNotificationContent(const FrameworkElement& element) {
    if (winrt::get_class_name(element) == L"SystemTray.TextIconContent"
            || element.Name() == L"TextIconContent") {
        return element;
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        FrameworkElement found = child ? FindNotificationContent(child) : nullptr;
        if (found) {
            return found;
        }
    }
    return nullptr;
}

/// Finds the native glyph element associated with notification-center status.
static TextBlock FindNotificationGlyph(const FrameworkElement& element) {
    TextBlock text = element.try_as<TextBlock>();
    if (text) {
        return text;
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        TextBlock found = child ? FindNotificationGlyph(child) : nullptr;
        if (found) {
            return found;
        }
    }
    return nullptr;
}

/// Records the native notification view and its property-change owner.
TaskbarTrayNotificationIcon::TaskbarTrayNotificationIcon(const FrameworkElement& suppliedView,
    bool suppliedMonitor)
        : view(suppliedView),
        dispatcher(suppliedView.Dispatcher()),
        monitorNotifications(suppliedMonitor) {}

/// Returns the native notification view associated with this state.
FrameworkElement TaskbarTrayNotificationIcon::View() const {
    return view;
}

/// Creates the replacement button used to activate the native notification center.
void TaskbarTrayNotificationIcon::CreateButton(const Panel& container) {
    Image outline;
    outline.Name(L"PiloxNotificationIcon");
    outline.Width(16);
    outline.Height(16);
    outline.IsHitTestVisible(false);
    Button button;
    button.Name(L"PiloxNotificationButton");
    button.AllowFocusOnInteraction(false);
    button.Width(48);
    button.Height(30);
    button.MinWidth(0);
    button.MinHeight(0);
    button.Padding(winrt::Windows::UI::Xaml::Thickness{});
    button.BorderThickness(winrt::Windows::UI::Xaml::Thickness{});
    winrt::Windows::UI::Color transparent{};
    button.Background(SolidColorBrush(transparent));
    hover = SolidColorBrush(transparent);
    pressed = SolidColorBrush(transparent);
    constexpr wchar_t markup[] =
        L"<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' "
        L"xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='Button'><Grid "
        L"x:Name='BackgroundRoot' Background='{TemplateBinding Background}'>"
        L"<VisualStateManager.VisualStateGroups><VisualStateGroup x:Name='CommonStates'><VisualState "
        L"x:Name='Normal'/><VisualState x:Name='PointerOver'><VisualState.Setters><Setter "
        L"Target='HoverVisual.Opacity' Value='1'/></VisualState.Setters></VisualState><VisualState "
        L"x:Name='Pressed'><VisualState.Setters><Setter Target='PressedVisual.Opacity' Value='1'/>"
        L"</VisualState.Setters></VisualState><VisualState x:Name='Disabled'/></VisualStateGroup>"
        L"</VisualStateManager.VisualStateGroups><Rectangle x:Name='HoverVisual' Fill='Transparent' "
        L"Opacity='0' IsHitTestVisible='False'/><Rectangle x:Name='PressedVisual' Fill='Transparent' "
        L"Opacity='0' IsHitTestVisible='False'/><ContentPresenter Content='{TemplateBinding Content}' "
        L"HorizontalAlignment='Center' VerticalAlignment='Center' Margin='0,0,8,0'/></Grid>"
        L"</ControlTemplate>";
    button.Template(winrt::Windows::UI::Xaml::Markup::XamlReader::Load(markup).as<ControlTemplate>());
    button.Content(outline);
    std::weak_ptr<TaskbarTrayNotificationIcon> weak = weak_from_this();
    winrt::Windows::UI::Xaml::RoutedEventHandler callback(std::move(weak),
        &TaskbarTrayNotificationIcon::OnClick);
    clickToken = button.Click(callback);
    uint32_t index = 0;
    if (!container.Children().IndexOf(view, index)) {
        winrt::throw_hresult(E_UNEXPECTED);
    }
    container.Children().InsertAt(index + 1, button);
    button.ApplyTemplate();
    FrameworkElement root = VisualTreeHelper::GetChild(button, 0).as<FrameworkElement>();
    root.FindName(L"HoverVisual").as<winrt::Windows::UI::Xaml::Shapes::Shape>().Fill(hover);
    root.FindName(L"PressedVisual").as<winrt::Windows::UI::Xaml::Shapes::Shape>().Fill(pressed);
    parent = container;
    replacement = button;
    Grid grid = container.try_as<Grid>();
    if (grid) {
        InsertColumn(grid);
    }
    if (monitorNotifications) {
        input = std::make_shared<TaskbarTrayInput>(button, TaskbarTrayAction::Notifications);
        input->Attach();
    }
    image = outline;
    if (monitorNotifications) {
        status = Microsoft::WRL::Make<NativeNotificationStatus>();
        winrt::check_bool(status != nullptr);
        HRESULT result = status->Start(weak_from_this());
        if (FAILED(result)) {
            wchar_t message[96]{};
            swprintf_s(message, L"Pilox notification status subscription failed: 0x%08lX\n", result);
            OutputDebugStringW(message);
        }
    }
}

/// Gives the notification button its own native grid column immediately after the clock.
void TaskbarTrayNotificationIcon::InsertColumn(const Grid& grid) {
    int position = Grid::GetColumn(view) + Grid::GetColumnSpan(view);
    if (position < 0 || static_cast<uint32_t>(position) > grid.ColumnDefinitions().Size()) {
        winrt::throw_hresult(E_UNEXPECTED);
    }
    for (const UIElement& child : grid.Children()) {
        FrameworkElement element = child.try_as<FrameworkElement>();
        if (element && element != replacement && Grid::GetColumn(element) >= position) {
            int original = Grid::GetColumn(element);
            shiftedColumns.push_back(std::pair<FrameworkElement, int>{ element, original });
            Grid::SetColumn(element, original + 1);
        }
    }
    winrt::Windows::UI::Xaml::Controls::ColumnDefinition definition;
    definition.Width(winrt::Windows::UI::Xaml::GridLengthHelper::Auto());
    grid.ColumnDefinitions().InsertAt(static_cast<uint32_t>(position), definition);
    column = definition;
    Grid::SetColumn(replacement, position);
    Grid::SetRow(replacement, Grid::GetRow(view));
    Grid::SetRowSpan(replacement, Grid::GetRowSpan(view));
}

/// Removes the owned grid column and restores the original native child positions.
void TaskbarTrayNotificationIcon::RestoreColumn() {
    Grid grid = parent.try_as<Grid>();
    if (grid && column) {
        uint32_t index = 0;
        if (grid.ColumnDefinitions().IndexOf(column, index)) {
            grid.ColumnDefinitions().RemoveAt(index);
        }
    }
    for (const std::pair<FrameworkElement, int>& shifted : shiftedColumns) {
        if (shifted.first.Parent() == parent && Grid::GetColumn(shifted.first) == shifted.second + 1) {
            Grid::SetColumn(shifted.first, shifted.second);
        }
    }
    shiftedColumns.clear();
    column = nullptr;
}

/// Synchronizes notification icon content, placement and input handling.
void TaskbarTrayNotificationIcon::Update() {
    if (input) {
        input->Attach();
    }
    FrameworkElement found = FindNotificationContent(view);
    if (content != found) {
        if (native) {
            native.IsVisible(visible);
        }
        content = found;
        native = found ? ElementCompositionPreview::GetElementVisual(found) : nullptr;
        if (native) {
            visible = native.IsVisible();
        }
    }
    if (!replacement) {
        Panel container = VisualTreeHelper::GetParent(view).try_as<Panel>();
        if (!container) {
            return;
        }
        CreateButton(container);
    }
    TextBlock text = found ? FindNotificationGlyph(found) : nullptr;
    winrt::hstring value = text ? text.Text() : L"";
    wchar_t state = value.empty() ? 0 : value[0];
    bool unread = state == 0xF2A5 || state == 0xF2A8;
    ULONGLONG count = 0;
    if (status && status->ReadCount(count)) {
        unread = count != 0;
    }
    bool quietHours = state == 0xF285 || state == 0xF2A8;
    bool currentLight = view.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    UINT current = 20101 + static_cast<UINT>(quietHours) + 2 * static_cast<UINT>(unread);
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UpdateImage(current, static_cast<UINT>(std::lround(96.0 * scale)), currentLight);
    if (!colorsLoaded || light != currentLight) {
        std::wstring title = ReadNativeNotificationCaption();
        winrt::Windows::UI::Xaml::Automation::AutomationProperties::SetName(replacement, title);
        winrt::Windows::UI::Xaml::Controls::ToolTipService::SetToolTip(replacement, winrt::box_value(title));
        TaskbarButtonPalette palette;
        winrt::check_hresult(palette.Load());
        DWORD color = palette.Color(currentLight ? 0x143 : 0x12A);
        winrt::Windows::UI::Color hoverColor{ static_cast<BYTE>(color >> 24), GetRValue(color),
            GetGValue(color), GetBValue(color) };
        hover.Color(hoverColor);
        hoverColor.A = static_cast<BYTE>(hoverColor.A / 2);
        pressed.Color(hoverColor);
        light = currentLight;
        colorsLoaded = true;
    }
    if (native) {
        native.IsVisible(false);
    }
}

/// Refreshes the notification image from its current native status.
void TaskbarTrayNotificationIcon::UpdateImage(UINT resource, UINT currentDpi, bool currentLight) {
    if (identifier == resource && dpi == currentDpi && light == currentLight && image.Source()) {
        return;
    }
    UINT pixels = static_cast<UINT>(MulDiv(16, currentDpi, 96));
    HICON icon = nullptr;
    winrt::check_hresult(LoadShellImage(resource, pixels, icon));
    std::vector<BYTE> data;
    HRESULT result = ReadTaskbarSmallIconPixels(icon, pixels, data);
    DestroyIcon(icon);
    winrt::check_hresult(result);
    if (currentLight) {
        for (size_t position = 0; position < data.size(); position += 4) {
            if (data[position] == data[position + 1] && data[position] == data[position + 2]) {
                BYTE value = static_cast<BYTE>(data[position + 3] - data[position]);
                data[position] = value;
                data[position + 1] = value;
                data[position + 2] = value;
            }
        }
    }
    WriteableBitmap bitmap{ nullptr };
    winrt::check_hresult(CreateTaskbarSmallIconBitmap(pixels, data, bitmap));
    image.Source(bitmap);
    identifier = resource;
    dpi = currentDpi;
}

/// Queues notification-icon refresh on the view's owning dispatcher.
void TaskbarTrayNotificationIcon::QueueUpdate() {
    try {
        std::weak_ptr<TaskbarTrayNotificationIcon> weak = weak_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(weak),
            &TaskbarTrayNotificationIcon::OnQueuedUpdate);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox could not queue a notification icon update: ");
        OutputDebugStringW(failure.message().c_str());
    }
}

/// Performs the queued notification-icon update and records callback failures.
void TaskbarTrayNotificationIcon::OnQueuedUpdate() {
    if (!replacement) {
        return;
    }
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox notification icon update failed: ");
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        OutputDebugStringW(L"Pilox notification icon update failed with an unexpected exception.\n");
    }
}

/// Invalidates appearance-dependent notification state and requests an update.
void TaskbarTrayNotificationIcon::Refresh() {
    colorsLoaded = false;
}

/// Routes the replacement notification button to native notification-center activation.
void TaskbarTrayNotificationIcon::OnClick(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    HRESULT result = ToggleNativeNotificationCenter();
    if (FAILED(result)) {
        wchar_t message[96]{};
        swprintf_s(message, L"Pilox notification center activation failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Removes input handling owned by the notification-button replacement.
void TaskbarTrayNotificationIcon::StopInput() {
    if (input) {
        input->Detach();
        input.reset();
    }
}

/// Removes notification subscriptions and restores the native properties owned by this object.
void TaskbarTrayNotificationIcon::Detach() {
    StopInput();
    if (!replacement) {
        return;
    }
    if (status) {
        status->Stop();
        status.Reset();
    }
    replacement.Click(clickToken);
    uint32_t index = 0;
    if (parent.Children().IndexOf(replacement, index)) {
        parent.Children().RemoveAt(index);
    }
    RestoreColumn();
    if (native) {
        native.IsVisible(visible);
    }
    replacement = nullptr;
    image = nullptr;
    identifier = 0;
    dpi = 0;
    hover = nullptr;
    pressed = nullptr;
    native = nullptr;
    parent = nullptr;
    content = nullptr;
}

/// Reads the localized caption used by native notification-center integration.
std::wstring ReadNativeNotificationCaption() {
    std::lock_guard<std::mutex> guard(notificationLanguageGate);
    LoadApplicationLanguage();
    return GetLocalizedText(appLanguage, TXT_NOTIFICATION_CENTER);
}

/// Obtains the native notification-center interface used by the replacement button.
HRESULT AcquireNativeNotificationCenter(INativeActionCenterManager** manager) {
    if (!manager) {
        return E_POINTER;
    }
    *manager = nullptr;
    Microsoft::WRL::ComPtr<IServiceProvider> services;
    HRESULT result = CoCreateInstance(NativeImmersiveShell, nullptr, CLSCTX_LOCAL_SERVER,
        IID_PPV_ARGS(&services));
    Microsoft::WRL::ComPtr<INativeExperienceFactory> factory;
    if (SUCCEEDED(result)) {
        result = services->QueryService(__uuidof(INativeExperienceFactory), IID_PPV_ARGS(&factory));
    }
    Microsoft::WRL::ComPtr<IInspectable> experience;
    if (SUCCEEDED(result)) {
        winrt::hstring name(L"Windows.Internal.ShellExperience.ActionCenter");
        result = factory->GetExperienceManager(static_cast<HSTRING>(winrt::get_abi(name)), &experience);
    }
    if (SUCCEEDED(result)) {
        result = experience->QueryInterface(IID_PPV_ARGS(manager));
    }
    return result;
}

/// Stops the owned notification-center service connection.
NativeNotificationCenter::~NativeNotificationCenter() {
    manager.Reset();
    if (cookie) {
        HRESULT result = CoDecrementMTAUsage(cookie);
        if (FAILED(result)) {
            wchar_t message[112]{};
            swprintf_s(message, L"Pilox notification apartment release failed: 0x%08lX\n", result);
            OutputDebugStringW(message);
        }
    }
}

/// Releases notification-center interfaces and activation state.
void NativeNotificationCenter::Stop() {
    stopped.store(true);
}

/// Returns or creates the synchronized native notification-center connection.
static std::shared_ptr<NativeNotificationCenter> GetNativeNotificationCenter() {
    std::lock_guard<std::mutex> guard(notificationCommandGate);
    if (!notificationCommands) {
        notificationCommands = std::make_shared<NativeNotificationCenter>();
    }
    return notificationCommands;
}

/// Closes the shared native notification-center connection.
void CloseNativeNotificationCenter() {
    std::shared_ptr<NativeNotificationCenter> previous;
    std::lock_guard<std::mutex> guard(notificationCommandGate);
    previous.swap(notificationCommands);
    if (previous) {
        previous->Stop();
    }
}

/// Requests the native notification center to toggle at the supplied anchor.
HRESULT NativeNotificationCenter::Toggle() {
    std::lock_guard<std::mutex> guard(gate);
    if (stopped.load()) {
        return E_ABORT;
    }
    Microsoft::WRL::ComPtr<INativeActionCenterManager> control;
    HRESULT result = S_OK;
    if (!manager) {
        result = AcquireNativeNotificationCenter(&control);
        Microsoft::WRL::ComPtr<IAgileReference> reference;
        if (SUCCEEDED(result)) {
            result = RoGetAgileReference(AGILEREFERENCE_DEFAULT, __uuidof(INativeActionCenterManager),
                control.Get(), &reference);
        }
        if (SUCCEEDED(result)) {
            result = CoIncrementMTAUsage(&cookie);
        }
        if (FAILED(result)) {
            return result;
        }
        manager = std::move(reference);
    } else {
        result = manager->Resolve(IID_PPV_ARGS(&control));
    }
    if (FAILED(result)) {
        return result;
    }
    Microsoft::WRL::ComPtr<INativeNotificationVisibility> visibility;
    HRESULT observed = control.As(&visibility);
    boolean visible = false;
    if (SUCCEEDED(observed)) {
        observed = visibility->get_IsVisible(&visible);
    }
    if (stopped.load()) {
        return E_ABORT;
    }
    HRESULT toggled = control->Toggle(0);
    wchar_t trace[160]{};
    swprintf_s(trace, L"Pilox tray notification visible-before=%d observation=0x%08lX toggle=0x%08lX\n",
        visible, observed, toggled);
    OutputDebugStringW(trace);
    return toggled;
}

/// Performs queued notification-center activation and releases the owned request.
static void CALLBACK NotificationCenterCallback(PTP_CALLBACK_INSTANCE instance, void* context) {
    std::unique_ptr<NativeNotificationRequest> request(static_cast<NativeNotificationRequest*>(context));
    FreeLibraryWhenCallbackReturns(instance, request->module);
    HRESULT initialized = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HRESULT result = initialized;
    if (SUCCEEDED(initialized)) {
        try {
            result = request->service->Toggle();
        } catch (const winrt::hresult_error& failure) {
            result = failure.code();
            OutputDebugStringW(failure.message().c_str());
        } catch (const std::exception& failure) {
            result = E_FAIL;
            OutputDebugStringA(failure.what());
        }
        request.reset();
        CoUninitialize();
    }
    if (FAILED(result)) {
        wchar_t message[112]{};
        swprintf_s(message, L"Pilox asynchronous notification center activation failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
}

/// Queues notification-center activation using the selected tray anchor.
HRESULT ToggleNativeNotificationCenter() {
    HMODULE module = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(NotificationCenterCallback), &module)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::shared_ptr<NativeNotificationCenter> service;
    NativeNotificationRequest* request = nullptr;
    try {
        service = GetNativeNotificationCenter();
        request = new NativeNotificationRequest{ module, service };
    } catch (const std::bad_alloc&) {
        FreeLibrary(module);
        return E_OUTOFMEMORY;
    }
    if (!TrySubmitThreadpoolCallback(NotificationCenterCallback, request, nullptr)) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        delete request;
        FreeLibrary(module);
        return result;
    }
    return S_OK;
}

/// Connects native notification status and subscribes to count changes.
HRESULT NativeNotificationStatus::Start(const std::weak_ptr<TaskbarTrayNotificationIcon>& suppliedIcon) {
    icon.store(suppliedIcon);
    HRESULT result = CoCreateInstance(NativeNotificationStatusClass, nullptr, CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&service));
    if (SUCCEEDED(result)) {
        result = service->Initialize(this);
    }
    if (FAILED(result)) {
        Stop();
    }
    return result;
}

/// Unsubscribes native notification status and releases its interfaces.
void NativeNotificationStatus::Stop() {
    icon.store(std::weak_ptr<TaskbarTrayNotificationIcon>());
    service.Reset();
    current.store(false, std::memory_order_release);
}

/// Reads the current native notification count.
bool NativeNotificationStatus::ReadCount(ULONGLONG& outputCount) const {
    if (!current.load(std::memory_order_acquire)) {
        return false;
    }
    outputCount = count.load(std::memory_order_relaxed);
    return true;
}

/// Refreshes notification status after the native count changes.
HRESULT NativeNotificationStatus::OnStatusChanged(int messages, int state, ULONGLONG suppliedCount) {
    UNREFERENCED_PARAMETER(messages);
    UNREFERENCED_PARAMETER(state);
    count.store(suppliedCount, std::memory_order_relaxed);
    current.store(true, std::memory_order_release);
    std::shared_ptr<TaskbarTrayNotificationIcon> owner = icon.load().lock();
    if (owner) {
        owner->QueueUpdate();
    }
    return S_OK;
}

/// Checks whether the native tray data model identifies a power icon.
bool IsTaskbarPowerIcon(const FrameworkElement& element) {
    return ReadNativeTrayIconRole(element) == NativeTrayIconRole::Power;
}

/// Finds the native text-icon content belonging to the tray power view.
static FrameworkElement FindPowerContent(const FrameworkElement& root) {
    if (winrt::get_class_name(root) == L"SystemTray.TextIconContent" || root.Name() == L"TextIconContent") {
        return root;
    }
    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(root, index).try_as<FrameworkElement>();
        FrameworkElement found = child ? FindPowerContent(child) : nullptr;
        if (found) {
            return found;
        }
    }
    return nullptr;
}

/// Records the native power-icon view and its property-change owner.
TaskbarTrayPowerIcon::TaskbarTrayPowerIcon(const FrameworkElement& suppliedView)
        : view(suppliedView),
        dispatcher(suppliedView.Dispatcher()) {}

/// Returns the native tray power view associated with this state.
FrameworkElement TaskbarTrayPowerIcon::View() const {
    return view;
}

/// Subscribes the power-icon replacement to native battery-icon updates.
void TaskbarTrayPowerIcon::Attach() {
    if (!attached) {
        attached = true;
        SubscribeTaskbarPowerIcon(weak_from_this());
    }
    Update();
}

/// Synchronizes power-icon pixels and placement with the current native icon generation.
void TaskbarTrayPowerIcon::Update() {
    if (!attached) {
        return;
    }
    if (!IsTaskbarPowerIcon(view)) {
        Detach();
        return;
    }
    FrameworkElement found = FindPowerContent(view);
    if (image && found != content) {
        Detach();
        Attach();
        return;
    }
    if (!found) {
        return;
    }
    double scale = view.XamlRoot() ? view.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(96 * scale));
    UINT pixels = GetSystemMetricsForDpi(SM_CXSMICON, currentDpi);
    ULONGLONG current = TaskbarPowerIconGeneration();
    if (image && generation == current && dpi == currentDpi) {
        native.IsVisible(false);
        image.Opacity(1);
        return;
    }
    std::vector<BYTE> data;
    HRESULT result = ReadTaskbarPowerIcon(pixels, current, data);
    if (result != S_OK) {
        if (native) {
            native.IsVisible(visible);
            image.Opacity(0);
        }
        if (FAILED(result)) {
            winrt::throw_hresult(result);
        }
        return;
    }
    WriteableBitmap bitmap{ nullptr };
    winrt::check_hresult(CreateTaskbarSmallIconBitmap(pixels, data, bitmap));
    if (!image) {
        Panel container = VisualTreeHelper::GetParent(found).try_as<Panel>();
        if (!container) {
            return;
        }
        Image replacement;
        replacement.Name(L"PiloxPowerIcon");
        replacement.Width(pixels / scale);
        replacement.Height(pixels / scale);
        replacement.IsHitTestVisible(false);
        native = ElementCompositionPreview::GetElementVisual(found);
        visible = native.IsVisible();
        container.Children().Append(replacement);
        parent = container;
        image = replacement;
        content = found;
    }
    image.Source(bitmap);
    image.Opacity(1);
    native.IsVisible(false);
    dpi = currentDpi;
    generation = current;
}

/// Queues a power-icon refresh on the view's owning dispatcher.
void TaskbarTrayPowerIcon::QueueUpdate() {
    try {
        std::weak_ptr<TaskbarTrayPowerIcon> weak = weak_from_this();
        winrt::Windows::UI::Core::DispatchedHandler callback(std::move(weak),
            &TaskbarTrayPowerIcon::OnQueuedUpdate);
        dispatcher.RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Normal, callback);
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox could not queue a native battery icon update: ");
        OutputDebugStringW(failure.message().c_str());
    }
}

/// Performs the queued power-icon refresh and records callback failures.
void TaskbarTrayPowerIcon::OnQueuedUpdate() {
    try {
        Update();
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox native battery image update failed: ");
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        OutputDebugStringW(L"Pilox native battery icon update failed with an unexpected exception.\n");
    }
}

/// Unsubscribes the power icon and restores the visual properties owned by its replacement.
void TaskbarTrayPowerIcon::Detach() {
    attached = false;
    UnsubscribeTaskbarPowerIcon(this);
    if (image) {
        uint32_t index = 0;
        if (parent.Children().IndexOf(image, index)) {
            parent.Children().RemoveAt(index);
        }
        native.IsVisible(visible);
    }
    native = nullptr;
    image = nullptr;
    parent = nullptr;
    content = nullptr;
    generation = 0;
    dpi = 0;
}

/// Replaces the synchronized cached native power icon and releases the previous icon handle.
static void SetPowerIcon(HICON icon) {
    std::lock_guard<std::mutex> guard(iconGate);
    HICON old = cachedIcon;
    cachedIcon = icon;
    ++iconGeneration;
    if (old) {
        DestroyIcon(old);
    }
}

/// Reads the native battery icon used to initialize the power-icon feed.
static void ReadInitialPowerIcon() {
    HMODULE module = GetModuleHandleW(L"batmeter.dll");
    QueryNativeBattery query;
    if (module) {
        query = reinterpret_cast<QueryNativeBattery>(GetProcAddress(module, "QueryBatteryData"));
    } else {
        query = nullptr;
    }
    if (!query) {
        return;
    }
    alignas(void*) std::array<BYTE, 128> state{};
    DWORD size = static_cast<DWORD>(state.size());
    std::memcpy(state.data(), &size, sizeof(size));
    UINT count = 0;
    if (!query(&count, state.data()) || !count) {
        return;
    }
    HICON supplied = nullptr;
    std::memcpy(&supplied, state.data() + 0x40, sizeof(supplied));
    if (supplied) {
        HICON copy = CopyIcon(supplied);
        if (copy) {
            SetPowerIcon(copy);
        }
    }
}

/// Queues refreshes for live subscribed power-icon replacements.
static void NotifyPowerIcons() {
    std::vector<std::shared_ptr<TaskbarTrayPowerIcon>> targets;
    std::unique_lock<std::mutex> guard(iconGate);
    size_t index = subscribers.size();
    while (index > 0) {
        --index;
        std::shared_ptr<TaskbarTrayPowerIcon> target = subscribers[index].lock();
        if (target) {
            targets.push_back(target);
        } else {
            subscribers.erase(subscribers.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    guard.unlock();
    for (const std::shared_ptr<TaskbarTrayPowerIcon>& target : targets) {
        target->QueueUpdate();
    }
}

/// Records the native notification hook and initializes the battery-icon feed.
void StartTaskbarPowerIconFeed(TaskbarNotifyFunction entry, TaskbarNotifyFunction original) {
    std::lock_guard<std::mutex> guard(notificationGate);
    notifyEntry = entry;
    notifyOriginal = original;
    feedActive = true;
    ReadInitialPowerIcon();
}

/// Stops the native power-icon feed and releases its cached icon.
void StopTaskbarPowerIconFeed() {
    std::lock_guard<std::mutex> guard(notificationGate);
    feedActive = false;
    notifyOriginal = nullptr;
    SetPowerIcon(nullptr);
}

/// Observes native power-icon notifications while preserving the original call's last-error result.
BOOL WINAPI TaskbarPowerNotifyHook(DWORD message, PNOTIFYICONDATAW data) {
    BOOL result = FALSE;
    DWORD savedError = ERROR_SUCCESS;
    try {
        std::unique_lock<std::mutex> guard(notificationGate);
        if (!feedActive) {
            if (notifyEntry) {
                return notifyEntry(message, data);
            }
            return FALSE;
        }
        result = notifyOriginal ? notifyOriginal(message, data) : FALSE;
        savedError = GetLastError();
        bool updated = false;
        if (result
                && data
                && data->cbSize >= offsetof(NOTIFYICONDATAW, guidItem) + sizeof(GUID)
                && (data->uFlags & NIF_GUID) != 0
                && data->guidItem == NativePowerIcon) {
            if (message == NIM_DELETE) {
                SetPowerIcon(nullptr);
                updated = true;
            } else if ((data->uFlags & NIF_ICON) != 0 && data->hIcon) {
                HICON copy = CopyIcon(data->hIcon);
                if (copy) {
                    SetPowerIcon(copy);
                    updated = true;
                }
            }
        }
        guard.unlock();
        if (updated) {
            NotifyPowerIcons();
        }
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox native power notification failed: ");
        OutputDebugStringW(failure.message().c_str());
    } catch (const std::exception& failure) {
        OutputDebugStringA("Pilox native power notification failed: ");
        OutputDebugStringA(failure.what());
    } catch (...) {
        OutputDebugStringW(L"Pilox native power notification failed with an unexpected exception.\n");
    }
    SetLastError(savedError);
    return result;
}

/// Returns the synchronized generation number of the cached power icon.
ULONGLONG TaskbarPowerIconGeneration() {
    std::lock_guard<std::mutex> guard(iconGate);
    return iconGeneration;
}

/// Removes a power-icon replacement from the synchronized subscriber list.
void UnsubscribeTaskbarPowerIcon(const TaskbarTrayPowerIcon* icon) {
    std::lock_guard<std::mutex> guard(iconGate);
    size_t index = subscribers.size();
    while (index > 0) {
        --index;
        std::shared_ptr<TaskbarTrayPowerIcon> current = subscribers[index].lock();
        if (!current || current.get() == icon) {
            subscribers.erase(subscribers.begin() + static_cast<ptrdiff_t>(index));
        }
    }
}

/// Adds a weak power-icon subscription without taking ownership of the replacement.
void SubscribeTaskbarPowerIcon(const std::weak_ptr<TaskbarTrayPowerIcon>& icon) {
    std::lock_guard<std::mutex> guard(iconGate);
    subscribers.push_back(icon);
}

/// Copies the cached native power icon and returns its pixels and generation.
HRESULT ReadTaskbarPowerIcon(UINT pixels, ULONGLONG& generation, std::vector<BYTE>& data) {
    std::unique_lock<std::mutex> guard(iconGate);
    generation = iconGeneration;
    HICON copy = cachedIcon ? CopyIcon(cachedIcon) : nullptr;
    guard.unlock();
    if (!copy) {
        return S_FALSE;
    }
    HRESULT result = ReadTaskbarSmallIconPixels(copy, pixels, data);
    DestroyIcon(copy);
    return result;
}

/// Records the native tray label and its property-change owner.
TaskbarTrayText::TaskbarTrayText(const TextBlock& suppliedLabel) : label(suppliedLabel) {}

/// Closes the native theme owned by the tray-text painter.
TaskbarTrayText::~TaskbarTrayText() {
    if (theme) {
        CloseThemeData(theme);
    }
}

/// Returns the native text label associated with this tray-text replacement.
TextBlock TaskbarTrayText::Label() const {
    return label;
}

/// Finds and captures the native text surface used by the tray-text replacement.
bool TaskbarTrayText::Attach() {
    FrameworkElement element = label;
    while (element) {
        if (winrt::get_class_name(element) == L"SystemTray.IconView"
                || element.Name() == L"SystemTrayIcon") {
            owner = element;
            break;
        }
        element = VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    }
    if (!owner || !VisualTreeHelper::GetChildrenCount(owner)) {
        return false;
    }
    Grid root = VisualTreeHelper::GetChild(owner, 0).try_as<Grid>();
    if (!root) {
        return false;
    }
    Canvas painting;
    painting.Name(L"PiloxTrayTextPainting");
    painting.IsHitTestVisible(false);
    painting.HorizontalAlignment(winrt::Windows::UI::Xaml::HorizontalAlignment::Left);
    painting.VerticalAlignment(winrt::Windows::UI::Xaml::VerticalAlignment::Top);
    Image replacement;
    replacement.IsHitTestVisible(false);
    painting.Children().Append(replacement);
    root.Children().Append(painting);
    parent = root;
    surface = painting;
    image = replacement;
    native = ElementCompositionPreview::GetElementVisual(label);
    visible = native.IsVisible();
    return true;
}

/// Invalidates cached DPI-dependent tray-text rendering state.
void TaskbarTrayText::Refresh() {
    dpi = 0;
}

/// Synchronizes replacement tray text with its current native font, bounds and appearance.
void TaskbarTrayText::Update() {
    if (!surface && !Attach()) {
        return;
    }
    double scale = owner.XamlRoot() ? owner.XamlRoot().RasterizationScale() : 1.0;
    UINT currentDpi = static_cast<UINT>(std::lround(scale * 96));
    SIZE currentSize{ static_cast<LONG>(std::lround(owner.ActualWidth() * scale)),
        static_cast<LONG>(std::lround(owner.ActualHeight() * scale)) };
    if (currentSize.cx <= 0 || currentSize.cy <= 0) {
        return;
    }
    bool currentLight = owner.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    bool changed = dpi != currentDpi || light != currentLight;
    if (changed) {
        if (theme) {
            CloseThemeData(theme);
        }
        theme = OpenTaskbarTrayTheme(currentDpi, currentLight);
        if (!theme) {
            winrt::throw_hresult(E_FAIL);
        }
    }
    std::wstring current(label.Text());
    if (label.Name() == L"TimeInnerTextBlock") {
        LOGFONTW font{};
        winrt::check_hresult(GetThemeFont(theme, nullptr, 5, 0, TMT_FONT, &font));
        if (UseTaskbarClockRatio(font)) {
            std::replace(current.begin(), current.end(), L':', L'\u2236');
        }
    }
    Grid::SetRowSpan(surface, std::max(1, static_cast<int>(parent.RowDefinitions().Size())));
    Grid::SetColumnSpan(surface, std::max(1, static_cast<int>(parent.ColumnDefinitions().Size())));
    winrt::Windows::UI::Xaml::Thickness padding = parent.Padding();
    winrt::Windows::UI::Xaml::Thickness margin{ -padding.Left, -padding.Top, 0, 0 };
    if (surface.Margin() != margin) {
        surface.Margin(margin);
    }
    if (!changed && current == text && currentSize.cx == size.cx && currentSize.cy == size.cy) {
        native.IsVisible(false);
        return;
    }
    std::vector<BYTE> pixels;
    winrt::check_hresult(ReadTaskbarButtonTextPixels(theme, 0, current, currentSize, pixels,
        DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX));
    WriteableBitmap bitmap(currentSize.cx, currentSize.cy);
    winrt::com_ptr<::Windows::Storage::Streams::IBufferByteAccess> access =
        bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>();
    BYTE* destination = nullptr;
    winrt::check_hresult(access->Buffer(&destination));
    std::memcpy(destination, pixels.data(), pixels.size());
    bitmap.Invalidate();
    image.Source(bitmap);
    image.Width(currentSize.cx / scale);
    image.Height(currentSize.cy / scale);
    native.IsVisible(false);
    text = std::move(current);
    size = currentSize;
    dpi = currentDpi;
    light = currentLight;
}

/// Removes the replacement text surface and restores its recorded native visual state.
void TaskbarTrayText::Detach() {
    if (surface) {
        uint32_t index = 0;
        if (parent.Children().IndexOf(surface, index)) {
            parent.Children().RemoveAt(index);
        }
        native.IsVisible(visible);
    }
    surface = nullptr;
    image = nullptr;
    parent = nullptr;
    owner = nullptr;
    native = nullptr;
    dpi = 0;
}

/// Finds the native row containing the tray text label.
static UIElement FindBaselineRow(const TextBlock& label) {
    DependencyObject ancestor = label;
    DependencyObject parent = VisualTreeHelper::GetParent(ancestor);
    while (parent) {
        ancestor = parent;
        winrt::hstring type = winrt::get_class_name(ancestor);
        winrt::Windows::UI::Xaml::FrameworkElement element =
            ancestor.try_as<winrt::Windows::UI::Xaml::FrameworkElement>();
        if (type == L"Taskbar.TaskListButton"
                || type == L"SystemTray.IconView"
                || element && element.Name() == L"SystemTrayIcon") {
            break;
        }
        parent = VisualTreeHelper::GetParent(ancestor);
    }
    return ancestor.as<UIElement>();
}

/// Retains the label's original transform and initializes its baseline adjustment.
TaskbarTextBaseline::TaskbarTextBaseline(const TextBlock& suppliedLabel)
    : label(suppliedLabel), adjustment(), transform() {
    Transform original = label.RenderTransform();
    if (original) {
        transform.Children().Append(original);
    }
    transform.Children().Append(adjustment);
    root = FindBaselineRow(label);
}

/// Returns the transform group used by the tray-text baseline correction.
Transform TaskbarTextBaseline::GetTransform() const {
    return transform;
}

/// Sets a baseline reference only when it belongs to the same XAML root.
bool TaskbarTextBaseline::SetReference(const TextBlock& value) {
    if (value && label.XamlRoot() != value.XamlRoot()) {
        return false;
    }
    reference = value;
    if (!reference && adjustment.Y() != 0.0) {
        adjustment.Y(0.0);
    }
    return true;
}

/// Subscribes to layout updates for the tray-text baseline correction.
void TaskbarTextBaseline::Attach() {
    if (attached) {
        return;
    }
    std::weak_ptr<TaskbarTextBaseline> weak = weak_from_this();
    EventHandler<InspectableValue> callback(std::move(weak), &TaskbarTextBaseline::OnLayoutUpdated);
    layoutToken = label.LayoutUpdated(callback);
    attached = true;
}

/// Removes the layout subscription and restores baseline-related properties owned by this object.
HRESULT TaskbarTextBaseline::Detach() {
    if (attached) {
        try {
            label.LayoutUpdated(layoutToken);
            attached = false;
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    return error;
}

/// Measures the native font baseline within the current tray row.
double TaskbarTextBaseline::NativeBaseline() {
    double scale = label.XamlRoot() ? label.XamlRoot().RasterizationScale() : 1.0;
    TextBlock source = reference ? reference : label;
    LOGFONTW font{};
    font.lfHeight = -static_cast<LONG>(std::lround(source.FontSize() * scale));
    font.lfWeight = source.FontWeight().Weight;
    winrt::hstring family = source.FontFamily().Source();
    wcsncpy_s(font.lfFaceName, family.c_str(), _TRUNCATE);
    if (!nativeHeight || std::memcmp(&nativeFont, &font, sizeof(font)) != 0) {
        HFONT handle = CreateFontIndirectW(&font);
        HDC context = CreateCompatibleDC(nullptr);
        if (!handle || !context) {
            if (handle) {
                DeleteObject(handle);
            }
            if (context) {
                DeleteDC(context);
            }
            winrt::throw_hresult(E_OUTOFMEMORY);
        }
        HGDIOBJ previous = SelectObject(context, handle);
        TEXTMETRICW metrics{};
        BOOL measured = GetTextMetricsW(context, &metrics);
        SelectObject(context, previous);
        DeleteDC(context);
        DeleteObject(handle);
        if (!measured) {
            winrt::throw_last_error();
        }
        nativeFont = font;
        nativeHeight = metrics.tmHeight;
        nativeAscent = metrics.tmAscent;
    }
    double height = root.ActualSize().y * scale;
    return (std::floor((height - nativeHeight) / 2) + nativeAscent) / scale;
}

/// Adjusts the label's vertical transform to the measured native baseline.
void TaskbarTextBaseline::Update() {
    if (label.ActualHeight() <= 0 || reference && label.XamlRoot() != reference.XamlRoot()) {
        return;
    }
    root = FindBaselineRow(label);
    Point labelPoint{ 0, static_cast<float>(label.BaselineOffset()) };
    Point referencePoint{ 0, static_cast<float>(NativeBaseline()) };
    labelPoint = label.TransformToVisual(root).TransformPoint(labelPoint);
    double offset = adjustment.Y();
    double baseline = labelPoint.Y;
    if (root != label) {
        baseline -= offset;
    }
    double desired = 0.0;
    if (baseline >= 0
            && baseline <= root.ActualSize().y
            && referencePoint.Y >= 0
            && referencePoint.Y <= root.ActualSize().y) {
        double difference = referencePoint.Y - baseline;
        double limit = label.ActualHeight();
        if (std::abs(difference) <= limit) {
            desired = difference;
        }
    }
    if (std::abs(offset - desired) > 0.001) {
        adjustment.Y(desired);
    }
}

/// Refreshes the tray-text baseline after layout and records callback failures.
void TaskbarTextBaseline::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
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
        OutputDebugStringW(L"Pilox taskbar text baseline update failed with an unexpected exception.\n");
    }
}

/// Records the tray content and action used by native input routing.
TaskbarTrayInput::TaskbarTrayInput(const FrameworkElement& suppliedContent, TaskbarTrayAction suppliedAction)
        : content(suppliedContent),
        target(suppliedContent),
        action(suppliedAction) {
    if (action == TaskbarTrayAction::Clock) {
        FrameworkElement parent = VisualTreeHelper::GetParent(content).try_as<FrameworkElement>();
        while (parent) {
            if (parent.Name() == L"SystemTrayIcon" || parent.Name() == L"NotificationCenterButton") {
                target = parent;
            }
            if (parent.Name() == L"NotificationCenterButton") {
                break;
            }
            parent = VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>();
        }
    }
}

/// Releases the tray-input object's owned lifetime state.
TaskbarTrayInput::~TaskbarTrayInput() {
    Detach();
}

/// Returns the native tray content associated with this input state.
FrameworkElement TaskbarTrayInput::Content() const {
    return content;
}

/// Finds the native window used to route input for the tray view.
BOOL CALLBACK TaskbarTrayInput::AttachWindow(HWND window, LPARAM parameter) {
    if (GetWindowThreadProcessId(window, nullptr) != GetCurrentThreadId()) {
        return TRUE;
    }
    HWND root = reinterpret_cast<HWND>(parameter);
    if (window != root) {
        return TRUE;
    }
    if (std::find(nativeTrayInput.windows.begin(), nativeTrayInput.windows.end(), window)
            != nativeTrayInput.windows.end()) {
        return TRUE;
    }
    if (!SetWindowSubclass(window, WindowProcedure, NativeTrayInputSubclass, 0)) {
        DWORD error = GetLastError();
        nativeTrayInput.error = HRESULT_FROM_WIN32(error ? error : ERROR_INVALID_FUNCTION);
        return FALSE;
    }
    try {
        nativeTrayInput.windows.push_back(window);
    } catch (const std::bad_alloc&) {
        if (!RemoveWindowSubclass(window, WindowProcedure, NativeTrayInputSubclass)) {
            OutputDebugStringW(L"Pilox could not undo an unregistered native tray input subclass.\n");
        }
        nativeTrayInput.error = E_OUTOFMEMORY;
        return FALSE;
    }
    return TRUE;
}

/// Installs the window and input hooks needed by this tray action.
void TaskbarTrayInput::Attach() {
    if (registered) {
        Update();
        return;
    }
    Update();
    if (!owner) {
        return;
    }
    nativeTrayInput.error = S_OK;
    AttachWindow(owner, reinterpret_cast<LPARAM>(owner));
    winrt::check_hresult(nativeTrayInput.error);
    if (nativeTrayInput.windows.empty()) {
        winrt::throw_hresult(HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE));
    }
    if (!nativeTrayInput.messages) {
        nativeTrayInput.messages =
            SetWindowsHookExW(WH_GETMESSAGE, MessageProcedure, nullptr, GetCurrentThreadId());
        winrt::check_bool(nativeTrayInput.messages != nullptr);
    }
    if (!nativeTrayInput.mouse) {
        nativeTrayInput.mouse = SetWindowsHookExW(WH_MOUSE, MouseProcedure, nullptr, GetCurrentThreadId());
        winrt::check_bool(nativeTrayInput.mouse != nullptr);
    }
    if (!nativeTrayInput.activation) {
        nativeTrayInput.activation =
            SetWindowsHookExW(WH_CBT, ActivationProcedure, nullptr, GetCurrentThreadId());
        winrt::check_bool(nativeTrayInput.activation != nullptr);
    }
    if (!nativeTrayInput.invoke) {
        nativeTrayInput.invoke = RegisterWindowMessageW(L"Pilox.TrayPopup.Invoke");
        winrt::check_bool(nativeTrayInput.invoke != 0);
    }
    nativeTrayInput.controls.push_back(weak_from_this());
    if (action == TaskbarTrayAction::Clock) {
        RegisterLegacyClockPointer(true);
    }
    registered = true;
    wchar_t trace[192]{};
    swprintf_s(trace, L"Pilox tray attach role=%u thread=%lu owner=%p bounds=%ld,%ld,%ld,%ld\n",
        static_cast<unsigned>(action), GetCurrentThreadId(), owner, bounds.left, bounds.top, bounds.right,
        bounds.bottom);
    OutputDebugStringW(trace);
}

/// Stops input routing and removes the native hooks owned by this object.
void TaskbarTrayInput::Detach() {
    if (registered && action == TaskbarTrayAction::Clock) {
        RegisterLegacyClockPointer(false);
    }
    registered = false;
    size_t index = nativeTrayInput.controls.size();
    while (index > 0) {
        --index;
        std::shared_ptr<TaskbarTrayInput> item = nativeTrayInput.controls[index].lock();
        if (!item || item.get() == this) {
            nativeTrayInput.controls.erase(nativeTrayInput.controls.begin() + static_cast<ptrdiff_t>(index));
        }
    }
    std::shared_ptr<TaskbarTrayInput> pressed = nativeTrayInput.pressed.lock();
    if (!pressed || pressed.get() == this) {
        nativeTrayInput.pressed.reset();
        nativeTrayInput.pointer = 0;
        if (nativeTrayInput.capture && GetCapture() == nativeTrayInput.capture) {
            ReleaseCapture();
        }
        nativeTrayInput.capture = nullptr;
    }
    if (nativeTrayInput.controls.empty()) {
        RemoveHooks();
    }
}

/// Removes the thread input hooks owned by this tray-input state.
void TaskbarTrayInput::RemoveHooks() {
    if (nativeTrayInput.mouse) {
        if (!UnhookWindowsHookEx(nativeTrayInput.mouse)) {
            nativeTrayInput.error = HRESULT_FROM_WIN32(GetLastError());
            OutputDebugStringW(L"Pilox could not remove its tray mouse hook.\n");
        }
        nativeTrayInput.mouse = nullptr;
    }
    if (nativeTrayInput.activation) {
        if (!UnhookWindowsHookEx(nativeTrayInput.activation)) {
            nativeTrayInput.error = HRESULT_FROM_WIN32(GetLastError());
            OutputDebugStringW(L"Pilox could not remove its tray activation hook.\n");
        }
        nativeTrayInput.activation = nullptr;
    }
    if (nativeTrayInput.messages) {
        if (!UnhookWindowsHookEx(nativeTrayInput.messages)) {
            nativeTrayInput.error = HRESULT_FROM_WIN32(GetLastError());
            OutputDebugStringW(L"Pilox could not remove its tray input message hook.\n");
        }
        nativeTrayInput.messages = nullptr;
    }
    for (HWND window : nativeTrayInput.windows) {
        DWORD_PTR reference = 0;
        if (GetWindowSubclass(window, WindowProcedure, NativeTrayInputSubclass, &reference)
                && !RemoveWindowSubclass(window, WindowProcedure, NativeTrayInputSubclass)) {
            nativeTrayInput.error = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
            OutputDebugStringW(L"Pilox could not remove a native tray input subclass.\n");
        }
    }
    nativeTrayInput.windows.clear();
}

/// Requests shutdown of the tray-input thread and releases its handles.
HRESULT TaskbarTrayInput::StopThread() {
    while (!nativeTrayInput.controls.empty()) {
        std::shared_ptr<TaskbarTrayInput> control = nativeTrayInput.controls.back().lock();
        if (control) {
            control->Detach();
        } else {
            nativeTrayInput.controls.pop_back();
        }
    }
    RemoveHooks();
    ResetLegacyClockPointerOwners();
    return nativeTrayInput.error;
}

/// Refreshes tray input bounds and the associated native window.
void TaskbarTrayInput::Update() {
    owner = FindWindowW(L"Shell_TrayWnd", nullptr);
    bounds = RECT{};
    if (!owner
            || target.ActualWidth() <= 0
            || target.ActualHeight() <= 0
            || target.Visibility() != Visibility::Visible) {
        return;
    }
    winrt::Windows::Foundation::Rect local{
        0,
        0,
        static_cast<float>(target.ActualWidth()),
        static_cast<float>(target.ActualHeight())
    };
    winrt::Windows::Foundation::Rect root = target.TransformToVisual(nullptr).TransformBounds(local);
    ABI::Windows::Foundation::Rect rectangle{ root.X, root.Y, root.Width, root.Height };
    double scale = target.XamlRoot() ? target.XamlRoot().RasterizationScale() : 1.0;
    POINT origin{};
    winrt::check_hresult(CalculateTrayPopupAnchor(rectangle, origin,
        static_cast<UINT>(std::lround(scale * 96.0)), bounds));
}

/// Checks whether a screen point belongs to the tray content's current native bounds.
std::shared_ptr<TaskbarTrayInput> TaskbarTrayInput::HitTest(POINT screen) {
    for (const std::weak_ptr<TaskbarTrayInput>& reference : nativeTrayInput.controls) {
        std::shared_ptr<TaskbarTrayInput> item = reference.lock();
        if (item) {
            POINT client = screen;
            if (ScreenToClient(item->owner, &client) && PtInRect(&item->bounds, client)) {
                return item;
            }
        }
    }
    return nullptr;
}

/// Queues the selected tray action outside the native input-hook callback.
void TaskbarTrayInput::QueueInvoke() {
    if (!PostMessageW(owner, nativeTrayInput.invoke, reinterpret_cast<WPARAM>(this), 0)) {
        wchar_t trace[112]{};
        swprintf_s(trace, L"Pilox tray queue role=%u failed: %lu\n", static_cast<unsigned>(action),
            GetLastError());
        OutputDebugStringW(trace);
    }
}

/// Executes the selected tray action at its current anchor.
void TaskbarTrayInput::Invoke() const {
    try {
        if (action == TaskbarTrayAction::Notifications) {
            winrt::check_hresult(ToggleNativeNotificationCenter());
            return;
        }
        POINT origin{};
        winrt::check_bool(ClientToScreen(owner, &origin));
        RECT anchor = bounds;
        OffsetRect(&anchor, origin.x, origin.y);
        HRESULT shown = ShowLegacyTrayClock(owner, anchor);
        wchar_t trace[192]{};
        swprintf_s(trace, L"Pilox tray clock result=0x%08lX anchor=%ld,%ld,%ld,%ld sync=%lu\n", shown,
            anchor.left, anchor.top, anchor.right, anchor.bottom, InSendMessageEx(nullptr));
        OutputDebugStringW(trace);
        winrt::check_hresult(shown);
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox native tray activation failed: ");
        OutputDebugStringW(failure.message().c_str());
    }
}

/// Updates the tray input's pressed state and the associated native feedback.
void TaskbarTrayInput::SetPressed(bool pressed, bool over) {
    if (action != TaskbarTrayAction::Notifications) {
        return;
    }
    try {
        Control control = target.try_as<Control>();
        if (control) {
            const wchar_t* state = L"Normal";
            if (pressed) {
                state = L"Pressed";
            } else if (over) {
                state = L"PointerOver";
            }
            winrt::Windows::UI::Xaml::VisualStateManager::GoToState(control, state, false);
        }
    } catch (const winrt::hresult_error& failure) {
        OutputDebugStringW(L"Pilox native tray pressed-state update failed: ");
        OutputDebugStringW(failure.message().c_str());
    }
}

/// Routes supported pointer input to the selected tray action.
bool TaskbarTrayInput::ProcessInput(HWND window, UINT message, WPARAM value, LPARAM data, LRESULT& result,
        ULONG_PTR extraInfo) {
    result = 0;
    if (message == WM_MOUSEACTIVATE) {
        POINT point{};
        if (GetCursorPos(&point) && HitTest(point)) {
            result = MA_NOACTIVATE;
            return true;
        }
    }
    if (message == WM_POINTERACTIVATE) {
        POINTER_INFO information{};
        BOOL available = GetPointerInfo(GET_POINTERID_WPARAM(value), &information);
        if (available && HitTest(information.ptPixelLocation)) {
            result = PA_NOACTIVATE;
            return true;
        }
    }
    if (message == WM_CAPTURECHANGED || message == WM_POINTERCAPTURECHANGED) {
        std::shared_ptr<TaskbarTrayInput> pressed = nativeTrayInput.pressed.lock();
        nativeTrayInput.pressed.reset();
        nativeTrayInput.capture = nullptr;
        nativeTrayInput.pointer = 0;
        if (pressed) {
            pressed->SetPressed(false, false);
            return true;
        }
    }
    if (message == WM_CANCELMODE) {
        std::shared_ptr<TaskbarTrayInput> pressed = nativeTrayInput.pressed.lock();
        nativeTrayInput.pressed.reset();
        nativeTrayInput.pointer = 0;
        HWND capture = nativeTrayInput.capture;
        nativeTrayInput.capture = nullptr;
        if (capture && GetCapture() == capture) {
            ReleaseCapture();
        }
        if (pressed) {
            pressed->SetPressed(false, false);
            return true;
        }
    }
    bool pointer = message == WM_POINTERDOWN || message == WM_POINTERUP || message == WM_POINTERUPDATE;
    bool down = message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK || message == WM_POINTERDOWN;
    bool up = message == WM_LBUTTONUP || message == WM_POINTERUP;
    if (!pointer && !down && !up) {
        return false;
    }
    POINT screen{ static_cast<short>(LOWORD(data)), static_cast<short>(HIWORD(data)) };
    if (!pointer && !ClientToScreen(window, &screen)) {
        return false;
    }
    std::shared_ptr<TaskbarTrayInput> hit = HitTest(screen);
    std::shared_ptr<TaskbarTrayInput> pressed = nativeTrayInput.pressed.lock();
    if (!pointer && nativeTrayInput.pointer && (extraInfo & 0xFFFFFF00) == 0xFF515700) {
        return hit || pressed;
    }
    if (pointer && nativeTrayInput.pointer && GET_POINTERID_WPARAM(value) != nativeTrayInput.pointer) {
        return false;
    }
    if (pointer && IS_POINTER_CANCELED_WPARAM(value) && pressed) {
        nativeTrayInput.pressed.reset();
        nativeTrayInput.pointer = 0;
        pressed->SetPressed(false, false);
        return true;
    }
    if (down && hit) {
        if (pointer && !IS_POINTER_FIRSTBUTTON_WPARAM(value)) {
            return false;
        }
        nativeTrayInput.pressed = hit;
        nativeTrayInput.pointer = pointer ? GET_POINTERID_WPARAM(value) : 0;
        if (hit->action == TaskbarTrayAction::Clock) {
            hit->QueueInvoke();
        } else {
            hit->SetPressed(true, true);
            if (!pointer) {
                SetCapture(hit->owner);
                nativeTrayInput.capture = hit->owner;
            }
        }
        return true;
    }
    if (up && (hit || pressed)) {
        nativeTrayInput.pressed.reset();
        nativeTrayInput.pointer = 0;
        HWND capture = nativeTrayInput.capture;
        nativeTrayInput.capture = nullptr;
        if (capture && GetCapture() == capture) {
            ReleaseCapture();
        }
        if (pressed) {
            pressed->SetPressed(false, hit == pressed);
            if (hit == pressed && pressed->action == TaskbarTrayAction::Notifications) {
                pressed->QueueInvoke();
            }
        }
        return true;
    }
    if (pointer && pressed) {
        return true;
    }
    return false;
}

/// Observes mouse input for the tray view and forwards unhandled hook notifications.
LRESULT CALLBACK TaskbarTrayInput::MouseProcedure(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION
        && (message == WM_LBUTTONDOWN
            || message == WM_LBUTTONUP
            || message == WM_LBUTTONDBLCLK
            || message == WM_NCLBUTTONDOWN
            || message == WM_NCLBUTTONUP
            || message == WM_NCLBUTTONDBLCLK)) {
        const MOUSEHOOKSTRUCT* input = reinterpret_cast<const MOUSEHOOKSTRUCT*>(data);
        HWND root = GetAncestor(input->hwnd, GA_ROOTOWNER);
        bool taskbar = std::find(nativeTrayInput.windows.begin(), nativeTrayInput.windows.end(), root)
            != nativeTrayInput.windows.end();
        POINT point = input->pt;
        LRESULT result = 0;
        wchar_t trace[192]{};
        swprintf_s(trace, L"Pilox tray mouse msg=%04X window=%p root=%p taskbar=%d point=%ld,%ld\n",
            static_cast<UINT>(message), input->hwnd, root, taskbar, point.x, point.y);
        OutputDebugStringW(trace);
        UINT action = static_cast<UINT>(message);
        if (action >= WM_NCLBUTTONDOWN && action <= WM_NCLBUTTONDBLCLK) {
            action += WM_LBUTTONDOWN - WM_NCLBUTTONDOWN;
        }
        if (taskbar
            && ScreenToClient(input->hwnd, &point)
            && ProcessInput(input->hwnd, action, 0, MAKELPARAM(point.x, point.y), result,
                input->dwExtraInfo)) {
            return 1;
        }
    }
    return CallNextHookEx(nativeTrayInput.mouse, code, message, data);
}

/// Observes native activation changes relevant to tray-input routing.
LRESULT CALLBACK TaskbarTrayInput::ActivationProcedure(int code, WPARAM window, LPARAM data) {
    if (code == HCBT_ACTIVATE) {
        const CBTACTIVATESTRUCT* activation = reinterpret_cast<const CBTACTIVATESTRUCT*>(data);
        POINT point{};
        if (activation->fMouse && GetCursorPos(&point)) {
            std::shared_ptr<TaskbarTrayInput> hit = HitTest(point);
            HWND target = reinterpret_cast<HWND>(window);
            if (hit && (target == hit->owner || IsChild(hit->owner, target))) {
                OutputDebugStringW(L"Pilox tray mouse activation was kept on the open flyout.\n");
                return 1;
            }
        }
    }
    return CallNextHookEx(nativeTrayInput.activation, code, window, data);
}

/// Processes native thread messages used by tray-input routing.
LRESULT CALLBACK TaskbarTrayInput::MessageProcedure(int code, WPARAM removed, LPARAM data) {
    if (code >= 0 && removed == PM_REMOVE) {
        MSG* message = reinterpret_cast<MSG*>(data);
        HWND root = GetAncestor(message->hwnd, GA_ROOT);
        if (message->message == WM_LBUTTONDOWN
                || message->message == WM_POINTERDOWN
                || message->message == WM_LBUTTONUP
                || message->message == WM_POINTERUP) {
            wchar_t trace[160]{};
            swprintf_s(trace, L"Pilox tray input msg=%04X window=%p root=%p data=%016llX\n", message->message,
                message->hwnd, root, static_cast<unsigned long long>(message->lParam));
            OutputDebugStringW(trace);
        }
        bool taskbar = std::find(nativeTrayInput.windows.begin(), nativeTrayInput.windows.end(), root)
            != nativeTrayInput.windows.end();
        LRESULT result = 0;
        if (taskbar
            && ProcessInput(message->hwnd, message->message, message->wParam, message->lParam, result,
                static_cast<ULONG_PTR>(GetMessageExtraInfo()))) {
            message->message = WM_NULL;
            message->wParam = 0;
            message->lParam = 0;
        }
    }
    return CallNextHookEx(nativeTrayInput.messages, code, removed, data);
}

/// Dispatches tray-input window messages and queued action requests.
LRESULT CALLBACK TaskbarTrayInput::WindowProcedure(HWND window, UINT message, WPARAM value, LPARAM data,
        UINT_PTR identifier, DWORD_PTR referenceData) {
    UNREFERENCED_PARAMETER(referenceData);
    if (message == WM_NCDESTROY) {
        RemoveWindowSubclass(window, WindowProcedure, identifier);
        nativeTrayInput.windows.erase(std::remove(nativeTrayInput.windows.begin(),
            nativeTrayInput.windows.end(), window), nativeTrayInput.windows.end());
        return DefSubclassProc(window, message, value, data);
    }
    if (message == WM_COPYDATA) {
        const COPYDATASTRUCT* packet = reinterpret_cast<const COPYDATASTRUCT*>(data);
        LRESULT rectangle = 0;
        if (HandleLegacyTrayVolumeQuery(window, packet, rectangle)) {
            return rectangle;
        }
    }
    if (nativeTrayInput.invoke && message == nativeTrayInput.invoke) {
        for (const std::weak_ptr<TaskbarTrayInput>& reference : nativeTrayInput.controls) {
            std::shared_ptr<TaskbarTrayInput> control = reference.lock();
            if (control && control->owner == window && reinterpret_cast<WPARAM>(control.get()) == value) {
                control->Invoke();
                break;
            }
        }
        return 0;
    }
    LRESULT result = 0;
    if (ProcessInput(window, message, value, data, result, static_cast<ULONG_PTR>(GetMessageExtraInfo()))) {
        return result;
    }
    return DefSubclassProc(window, message, value, data);
}

/// Updates the native clock layout for the compact taskbar.
void TaskbarTrayLayout::ApplyClock(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayInput>& clock : clocks) {
        if (clock->Content() == element) {
            return;
        }
    }
    std::shared_ptr<TaskbarTrayInput> clock = std::make_shared<TaskbarTrayInput>(element);
    clock->Attach();
    clocks.push_back(clock);
}

/// Records the tray root and the property-change owner used by its layout adjustments.
TaskbarTrayLayout::TaskbarTrayLayout(TaskbarStyleChanges& suppliedChanges, InstanceHandle suppliedHandle,
        const FrameworkElement& suppliedFrame)
        : changes(suppliedChanges),
        handle(suppliedHandle),
        frame(suppliedFrame) {
    winrt::Windows::Foundation::Rect empty{ -2, -2, 1, 1 };
    systemBackgroundClip.Rect(empty);
}

/// Applies a native dependency-property override after recording its original value.
void TaskbarTrayLayout::Set(const winrt::Windows::UI::Xaml::FrameworkElement& element,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value) {
    if (std::find(members.begin(), members.end(), element) == members.end()) {
        members.push_back(element);
    }
    bool nativeWidth = property == FrameworkElement::WidthProperty() && element.Name() == L"ShowDesktopStack";
    bool applied = changes.OverrideProperty(handle, element, property, value, nativeWidth);
    if (applied && !nativeWidth) {
        element.SetValue(property, value);
    }
}

/// Applies the requested native tray-element height through recorded property changes.
void TaskbarTrayLayout::SetHeight(const FrameworkElement& element, double height) {
    if (element.MaxHeight() < height) {
        Set(element, FrameworkElement::MaxHeightProperty(), winrt::box_value(height));
    }
    if (element.MinHeight() > height) {
        Set(element, FrameworkElement::MinHeightProperty(), winrt::box_value(height));
    }
    if (element.Height() != height) {
        Set(element, FrameworkElement::HeightProperty(), winrt::box_value(height));
    }
}

/// Applies the requested native tray-element width through recorded property changes.
void TaskbarTrayLayout::SetWidth(const FrameworkElement& element, double width) {
    if (element.MinWidth() > width) {
        Set(element, FrameworkElement::MinWidthProperty(), winrt::box_value(width));
    }
    if (element.Width() != width) {
        Set(element, FrameworkElement::WidthProperty(), winrt::box_value(width));
    }
}

/// Restores recorded child ordering within the native tray panel.
static void RestorePanelOrder(Panel& panel, std::vector<UIElement>& order) {
    if (!panel) {
        return;
    }
    uint32_t destination = 0;
    for (const UIElement& child : order) {
        uint32_t current = 0;
        if (panel.Children().IndexOf(child, current)) {
            if (current != destination) {
                panel.Children().RemoveAt(current);
                panel.Children().InsertAt(destination, child);
            }
            ++destination;
        }
    }
    order.clear();
    panel = nullptr;
}

/// Identifies a native tray element's system role for ordering.
static NativeTrayIconRole FindSystemRole(const FrameworkElement& element) {
    NativeTrayIconRole role = ReadNativeTrayIconRole(element);
    if (role != NativeTrayIconRole::Other) {
        return role;
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        if (child) {
            role = FindSystemRole(child);
            if (role != NativeTrayIconRole::Other) {
                return role;
            }
        }
    }
    return NativeTrayIconRole::Other;
}

/// Restores the child ordering recorded before the tray layout was changed.
void TaskbarTrayLayout::RestoreOrder() {
    RestoreSystemOrder();
    RestorePanelOrder(orderPanel, originalOrder);
}

/// Creates the placement transform used by a native system-tray element.
static winrt::Windows::UI::Xaml::Media::TransformGroup MakeSystemTransform(const FrameworkElement& element,
        const winrt::Windows::UI::Xaml::Media::TranslateTransform& offset) {
    winrt::Windows::UI::Xaml::Media::TransformGroup group;
    winrt::Windows::UI::Xaml::Media::Transform original = element.RenderTransform();
    if (original) {
        group.Children().Append(original);
    }
    group.Children().Append(offset);
    return group;
}

/// Restores recorded system-tray element ordering and transforms.
void TaskbarTrayLayout::RestoreSystemOrder() {
    if (volumeTarget) {
        changes.RestoreProperty(handle, volumeTarget, UIElement::RenderTransformProperty());
    }
    if (networkTarget) {
        changes.RestoreProperty(handle, networkTarget, UIElement::RenderTransformProperty());
    }
    volumeTarget = nullptr;
    networkTarget = nullptr;
    volumeOffset = nullptr;
    networkOffset = nullptr;
    systemOrderPanel = nullptr;
}

/// Applies the requested native system-tray ordering.
void TaskbarTrayLayout::ApplySystemOrder(const Panel& panel) {
    FrameworkElement volume{ nullptr };
    FrameworkElement network{ nullptr };
    for (const UIElement& item : panel.Children()) {
        FrameworkElement child = item.try_as<FrameworkElement>();
        NativeTrayIconRole role = child ? FindSystemRole(child) : NativeTrayIconRole::Other;
        if (role == NativeTrayIconRole::Volume) {
            volume = child;
        } else if (role == NativeTrayIconRole::Network) {
            network = child;
        }
    }
    if (!volume || !network) {
        if (panel == systemOrderPanel) {
            RestoreSystemOrder();
        }
        return;
    }
    if (volumeTarget != volume || networkTarget != network) {
        RestoreSystemOrder();
        volumeTarget = volume;
        networkTarget = network;
        systemOrderPanel = panel;
        volumeOffset = winrt::Windows::UI::Xaml::Media::TranslateTransform();
        networkOffset = winrt::Windows::UI::Xaml::Media::TranslateTransform();
        Set(volume, UIElement::RenderTransformProperty(), MakeSystemTransform(volume, volumeOffset));
        Set(network, UIElement::RenderTransformProperty(), MakeSystemTransform(network, networkOffset));
    }
    double volumeLeft = LayoutInformation::GetLayoutSlot(volume).X;
    double networkLeft = LayoutInformation::GetLayoutSlot(network).X;
    double distance = std::max(0.0, networkLeft - volumeLeft);
    if (volumeOffset.X() != distance) {
        volumeOffset.X(distance);
    }
    if (networkOffset.X() != -distance) {
        networkOffset.X(-distance);
    }
}

/// Applies the requested ordering to supported native tray children.
void TaskbarTrayLayout::ApplyOrder(const Panel& panel) {
    if (orderPanel && panel != orderPanel) {
        RestoreOrder();
    }
    if (!orderPanel) {
        orderPanel = panel;
        for (const UIElement& child : panel.Children()) {
            originalOrder.push_back(child);
        }
    }
    UIElement system{ nullptr };
    uint32_t inputIndex = 0;
    uint32_t systemIndex = 0;
    bool inputFound = false;
    for (uint32_t index = 0; index < panel.Children().Size(); ++index) {
        FrameworkElement child = panel.Children().GetAt(index).try_as<FrameworkElement>();
        if (child && child.Name() == L"ControlCenterButton") {
            system = child;
            systemIndex = index;
        } else if (child && child.Name() == L"NonActivatableStack") {
            inputIndex = index;
            inputFound = true;
        }
    }
    if (system && inputFound && systemIndex > inputIndex) {
        panel.Children().RemoveAt(systemIndex);
        panel.Children().InsertAt(inputIndex, system);
    }
}

/// Attaches the native-themed interaction highlight to a tray icon.
void TaskbarTrayLayout::ApplyIconHighlight(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayIconHighlight>& highlight : highlights) {
        if (highlight->View() == element) {
            return;
        }
    }
    highlights.push_back(std::make_shared<TaskbarTrayIconHighlight>(element));
}

/// Attaches the network-icon replacement to the supported native tray view.
void TaskbarTrayLayout::ApplyNetworkIcon(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayNetworkIcon>& icon : networkIcons) {
        if (icon->View() == element) {
            return;
        }
    }
    networkIcons.push_back(std::make_shared<TaskbarTrayNetworkIcon>(element));
}

/// Attaches a sound icon replacement to its native tray view.
void TaskbarTrayLayout::ApplyAudioIcon(const FrameworkElement& element, TaskbarTrayAudioIconKind kind) {
    for (const std::shared_ptr<TaskbarTrayAudioIcon>& icon : audioIcons) {
        if (icon->View() == element) {
            return;
        }
    }
    if (kind == TaskbarTrayAudioIconKind::Microphone) {
        FrameworkElement content = FindTrayAudioContent(element);
        if (!content || !FindMicrophoneResource(content)) {
            return;
        }
    }
    audioIcons.push_back(std::make_shared<TaskbarTrayAudioIcon>(element, kind));
}

/// Attaches the power-icon replacement to the supported native tray view.
void TaskbarTrayLayout::ApplyPowerIcon(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayPowerIcon>& power : powerIcons) {
        if (power->View() == element) {
            return;
        }
    }
    std::shared_ptr<TaskbarTrayPowerIcon> icon = std::make_shared<TaskbarTrayPowerIcon>(element);
    powerIcons.push_back(icon);
    icon->Attach();
}

/// Attaches chevron styling and animation handling to the native tray view.
void TaskbarTrayLayout::ApplyChevron(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayChevron>& chevron : chevrons) {
        if (chevron->View() == element) {
            return;
        }
    }
    chevrons.push_back(std::make_shared<TaskbarTrayChevron>(element));
}

/// Attaches notification-center icon and input integration to the native tray view.
void TaskbarTrayLayout::ApplyNotificationIcon(const FrameworkElement& element) {
    for (const std::shared_ptr<TaskbarTrayNotificationIcon>& icon : notificationIcons) {
        if (icon->View() == element) {
            return;
        }
    }
    notificationIcons.push_back(std::make_shared<TaskbarTrayNotificationIcon>(element));
}

/// Attaches native-themed text painting to a supported tray label.
void TaskbarTrayLayout::ApplyText(const TextBlock& label) {
    for (const std::shared_ptr<TaskbarTrayText>& text : labels) {
        if (text->Label() == label) {
            return;
        }
    }
    labels.push_back(std::make_shared<TaskbarTrayText>(label));
}

/// Applies the selected native text font through recorded property overrides.
void TaskbarTrayLayout::ApplyFont(const FrameworkElement& element) {
    double size = std::abs(metrics.font.lfHeight) * 96.0 / dpi;
    winrt::Windows::UI::Text::FontWeight weight{ static_cast<uint16_t>(metrics.font.lfWeight) };
    TextBlock label = element.try_as<TextBlock>();
    Control control = element.try_as<Control>();
    if (label) {
        if (label.FontFamily().Source() != family.Source()) {
            Set(label, TextBlock::FontFamilyProperty(), family);
        }
        if (label.FontSize() != size) {
            Set(label, TextBlock::FontSizeProperty(), winrt::box_value(size));
        }
        if (label.FontWeight() != weight) {
            Set(label, TextBlock::FontWeightProperty(), winrt::box_value(weight));
        }
    } else if (control) {
        if (control.FontFamily().Source() != family.Source()) {
            Set(control, Control::FontFamilyProperty(), family);
        }
        if (control.FontSize() != size) {
            Set(control, Control::FontSizeProperty(), winrt::box_value(size));
        }
        if (control.FontWeight() != weight) {
            Set(control, Control::FontWeightProperty(), winrt::box_value(weight));
        }
    }
}

/// Applies the native glyph font through recorded property overrides.
void TaskbarTrayLayout::ApplyGlyphFont(const FrameworkElement& element) {
    TextBlock label = element.try_as<TextBlock>();
    Control control = element.try_as<Control>();
    if (label && label.FontFamily().Source() != glyphFamily.Source()) {
        Set(label, TextBlock::FontFamilyProperty(), glyphFamily);
    } else if (control && control.FontFamily().Source() != glyphFamily.Source()) {
        Set(control, Control::FontFamilyProperty(), glyphFamily);
    }
}

/// Visits a native tray element and applies its role-specific layout and appearance.
void TaskbarTrayLayout::Visit(const FrameworkElement& element, bool text, bool glyph, bool chevron,
        bool notification, bool desktop, bool system, FrameworkElement notificationIcon,
        std::vector<FrameworkElement>& found) {
    found.push_back(element);
    winrt::hstring type = winrt::get_class_name(element);
    winrt::hstring name = element.Name();
    if (type == L"SystemTray.IconView" || name == L"SystemTrayIcon") {
        SetHeight(element, 30.0);
    }
    if (type == L"SystemTray.IconView" && IsTaskbarPowerIcon(element)) {
        ApplyPowerIcon(element);
    }
    if (type == L"SystemTray.IconView" && ReadNativeTrayIconRole(element) == NativeTrayIconRole::Volume) {
        ApplyAudioIcon(element, TaskbarTrayAudioIconKind::Volume);
    }
    if (type == L"SystemTray.IconView" && ReadNativeTrayIconRole(element) == NativeTrayIconRole::Network) {
        ApplyNetworkIcon(element);
    }
    if (classicMicrophone
            && (type == L"SystemTray.IconView" || name == L"SystemTrayIcon")
            && IsMainTrayIcon(element)) {
        ApplyAudioIcon(element, TaskbarTrayAudioIconKind::Microphone);
    }
    bool chevronRoot = type == L"SystemTray.ChevronIconView" || name == L"ChevronIconView";
    if (chevronRoot) {
        ApplyChevron(element);
    }
    chevron = chevron || chevronRoot;
    desktop = desktop || name == L"ShowDesktopStack";
    notification = notification || name == L"NotificationCenterButton";
    system = system || name == L"ControlCenterButton";
    if (system && type == L"SystemTray.IconView") {
        ApplyIconHighlight(element);
    }
    if (name == L"SystemTrayFrameGrid") {
        Panel panel = element.try_as<Panel>();
        if (panel) {
            ApplyOrder(panel);
        }
    }
    StackPanel stack = element.try_as<StackPanel>();
    if (system && stack) {
        ApplySystemOrder(stack);
    }
    if (stack && stack.Spacing() != 0) {
        Set(stack, StackPanel::SpacingProperty(), winrt::box_value(0.0));
    }
    if (system || notification || desktop || chevron) {
        Thickness zero{};
        if (element.Margin() != zero) {
            Set(element, FrameworkElement::MarginProperty(), winrt::box_value(zero));
        }
        Control control = element.try_as<Control>();
        if (control && control.Padding() != zero) {
            Set(control, Control::PaddingProperty(), winrt::box_value(zero));
        }
        ItemsPresenter items = element.try_as<ItemsPresenter>();
        ContentPresenter content = element.try_as<ContentPresenter>();
        Grid grid = element.try_as<Grid>();
        Border border = element.try_as<Border>();
        if (stack && stack.Padding() != zero) {
            Set(stack, StackPanel::PaddingProperty(), winrt::box_value(zero));
        }
        if (border && border.Padding() != zero) {
            Set(border, Border::PaddingProperty(), winrt::box_value(zero));
        }
        if (items && items.Padding() != zero) {
            Set(items, ItemsPresenter::PaddingProperty(), winrt::box_value(zero));
        }
        if (content && content.Padding() != zero) {
            Set(content, ContentPresenter::PaddingProperty(), winrt::box_value(zero));
        }
        if (grid && grid.Padding() != zero) {
            Set(grid, Grid::PaddingProperty(), winrt::box_value(zero));
        }
        if (notification
                && !text
                && (items || content || stack)
                && element.HorizontalAlignment() != winrt::Windows::UI::Xaml::HorizontalAlignment::Left) {
            Set(element, FrameworkElement::HorizontalAlignmentProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::HorizontalAlignment::Left));
        }
        if (name == L"NotificationCenterButton"
            && control
            && control.HorizontalContentAlignment()
                != winrt::Windows::UI::Xaml::HorizontalAlignment::Left) {
            Set(control, Control::HorizontalContentAlignmentProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::HorizontalAlignment::Left));
        }
    }
    if (system && type == L"SystemTray.IconView") {
        SetWidth(element, metrics.notification.cx * 96.0 / dpi);
    }
    bool clock = type == L"SystemTray.DateTimeIconContent" || name == L"DateTimeIconContent";
    bool language = type == L"SystemTray.LanguageTextIconContent" || name == L"LanguageTextIconContent";
    text = text || clock || language;
    bool glyphRoot = type == L"SystemTray.TextIconContent" || name == L"TextIconContent";
    glyph = glyph || glyphRoot;
    if (chevron
        && (glyphRoot || type == L"SystemTray.ChevronIconView"
            || name == L"ChevronIconView"
            || type == L"SystemTray.IconView"
            || name == L"ContainerGrid" || name == L"ContentGrid"
            || name == L"ContentPresenter")) {
        SetWidth(element, metrics.notification.cx * 96.0 / dpi);
    }
    if (notification && (type == L"SystemTray.IconView" || name == L"SystemTrayIcon")) {
        notificationIcon = element;
    }
    if (notification && clock && notificationIcon) {
        SetWidth(notificationIcon, metrics.clockWidth * 96.0 / dpi);
    }
    if (glyphRoot && notificationIcon) {
        SetWidth(notificationIcon, metrics.notificationCenterWidth * 96.0 / dpi);
        if (notificationIcon.Visibility() != Visibility::Collapsed) {
            Set(notificationIcon, UIElement::VisibilityProperty(), winrt::box_value(Visibility::Collapsed));
        }
    }
    if (name == L"NotificationCenterButton") {
        SetWidth(element, metrics.clockWidth * 96.0 / dpi);
        ApplyNotificationIcon(element);
    }
    if (desktop && name != L"ShowDesktopPipe") {
        SetWidth(element, metrics.desktopWidth * 96.0 / dpi);
        SetHeight(element, 30.0);
    }
    if (desktop && name == L"ShowDesktopPipe") {
        if (Grid::GetRow(element) != 0) {
            Set(element, Grid::RowProperty(), winrt::box_value(0));
        }
        Grid container = element.Parent().try_as<Grid>();
        int rows = container ? std::max(1, static_cast<int>(container.RowDefinitions().Size())) : 1;
        if (Grid::GetRowSpan(element) != rows) {
            Set(element, Grid::RowSpanProperty(), winrt::box_value(rows));
        }
        if (Grid::GetColumn(element) != 0) {
            Set(element, Grid::ColumnProperty(), winrt::box_value(0));
        }
        SetWidth(element, metrics.desktopDividerWidth * 96.0 / dpi);
        TrayRectangle rectangle = element.try_as<TrayRectangle>();
        if (rectangle && rectangle.RadiusX() != 0) {
            Set(rectangle, TrayRectangle::RadiusXProperty(), winrt::box_value(0.0));
        }
        if (rectangle && rectangle.RadiusY() != 0) {
            Set(rectangle, TrayRectangle::RadiusYProperty(), winrt::box_value(0.0));
        }
        Shape pipe = element.try_as<Shape>();
        if (pipe) {
            TaskbarButtonPalette palette;
            winrt::check_hresult(palette.Load());
            bool light = element.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
            DWORD value = palette.Color(light ? 0x13D : 0x121);
            winrt::Windows::UI::Color color{
                static_cast<BYTE>(value >> 24),
                GetRValue(value),
                GetGValue(value),
                GetBValue(value)
            };
            SolidColorBrush current = pipe.Fill().try_as<SolidColorBrush>();
            if (!current || current.Color() != color) {
                Set(pipe, Shape::FillProperty(), SolidColorBrush(color));
            }
        }
        if (element.HorizontalAlignment() != winrt::Windows::UI::Xaml::HorizontalAlignment::Left) {
            Set(element, FrameworkElement::HorizontalAlignmentProperty(),
                winrt::box_value(winrt::Windows::UI::Xaml::HorizontalAlignment::Left));
        }
        SetHeight(element, 30.0);
    }
    if (element == frame || element.Height() == 32.0) {
        SetHeight(element, 30.0);
    }
    if (clock) {
        ApplyClock(element);
        SetWidth(element, metrics.clockWidth * 96.0 / dpi);
    } else if (language) {
        SetWidth(element, metrics.inputWidth * 96.0 / dpi);
    } else if (type == L"SystemTray.NotifyIconView" || name == L"NotifyIconView") {
        SetWidth(element, metrics.notification.cx * 96.0 / dpi);
        SetHeight(element, 30.0);
    }
    if (text && !glyph) {
        if (name == L"DateInnerTextBlock" && element.Visibility() != Visibility::Collapsed) {
            Set(element, UIElement::VisibilityProperty(), winrt::box_value(Visibility::Collapsed));
        }
        ApplyFont(element);
        TextBlock label = element.try_as<TextBlock>();
        if (label && (name == L"TimeInnerTextBlock" || name == L"InnerTextBlock")) {
            ApplyText(label);
        }
        if (name == L"DateTimeStackPanel" || name == L"LanguageInnerTextBlock") {
            Thickness zero{};
            if (element.Margin() != zero) {
                Set(element, FrameworkElement::MarginProperty(), winrt::box_value(zero));
            }
        }
    }
    if (glyph && !chevron && !desktop) {
        ApplyGlyphFont(element);
    }
    if (chevron && glyph && name == L"InnerTextBlock") {
        TextBlock label = element.try_as<TextBlock>();
        if (label && label.FontSize() != 12.0) {
            Set(label, TextBlock::FontSizeProperty(), winrt::box_value(12.0));
        }
    }
    if (glyph
            && !chevron
            && !desktop
            && (name == L"Base" || name == L"Underlay" || name == L"AccentOverlay")) {
        Control control = element.try_as<Control>();
        double size = metrics.icon.cx * 96.0 / dpi;
        if (control && control.ActualWidth() > 0) {
            if (control.FontSize() != size) {
                Set(control, Control::FontSizeProperty(), winrt::box_value(size));
            }
            SetWidth(control, size);
            SetHeight(control, size);
        }
    }
    Border border = element.try_as<Border>();
    if (border && name == L"BackgroundBorder") {
        FrameworkElement parent = VisualTreeHelper::GetParent(border).try_as<FrameworkElement>();
        FrameworkElement owner = parent
            ? VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>()
            : nullptr;
        if (system
                && owner
                && owner.Name() == L"ControlCenterButton"
                && border.Clip() != systemBackgroundClip) {
            Set(border, UIElement::ClipProperty(), systemBackgroundClip);
        }
        winrt::Windows::UI::Xaml::CornerRadius square{};
        Thickness zero{};
        if (border.CornerRadius() != square) {
            Set(border, Border::CornerRadiusProperty(), winrt::box_value(square));
        }
        if (border.Margin() != zero) {
            Set(border, FrameworkElement::MarginProperty(), winrt::box_value(zero));
        }
        SetHeight(border, 30.0);
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        if (child) {
            Visit(child, text, glyph, chevron, notification, desktop, system, notificationIcon, found);
        }
    }
}

/// Initializes tray measurements and applies the requested layout to the native hierarchy.
void TaskbarTrayLayout::Attach() {
    if (attached) {
        return;
    }
    std::weak_ptr<TaskbarTrayLayout> weak = weak_from_this();
    EventHandler<InspectableValue> callback(std::move(weak), &TaskbarTrayLayout::OnLayoutUpdated);
    layoutToken = frame.LayoutUpdated(callback);
    attached = true;
    Refresh();
}

/// Detaches tray style objects and restores the recorded native layout properties.
HRESULT TaskbarTrayLayout::Detach() {
    bool wasAttached = attached;
    attached = false;
    for (const std::shared_ptr<TaskbarTrayInput>& clock : clocks) {
        clock->Detach();
    }
    clocks.clear();
    for (const std::shared_ptr<TaskbarTrayNotificationIcon>& icon : notificationIcons) {
        icon->StopInput();
    }
    if (wasAttached) {
        try {
            frame.LayoutUpdated(layoutToken);
            for (const std::shared_ptr<TaskbarTrayChevron>& chevron : chevrons) {
                chevron->Detach();
            }
            chevrons.clear();
            for (const std::shared_ptr<TaskbarTrayPowerIcon>& power : powerIcons) {
                power->Detach();
            }
            powerIcons.clear();
            for (const std::shared_ptr<TaskbarTrayAudioIcon>& icon : audioIcons) {
                icon->Detach();
            }
            audioIcons.clear();
            for (const std::shared_ptr<TaskbarTrayNetworkIcon>& icon : networkIcons) {
                icon->Detach();
            }
            networkIcons.clear();
            for (const std::shared_ptr<TaskbarTrayIconHighlight>& highlight : highlights) {
                highlight->Detach();
            }
            highlights.clear();
            for (const std::shared_ptr<TaskbarTrayNotificationIcon>& icon : notificationIcons) {
                icon->Detach();
            }
            notificationIcons.clear();
            for (const std::shared_ptr<TaskbarTrayText>& text : labels) {
                text->Detach();
            }
            labels.clear();
            RestoreOrder();
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    members.clear();
    return error;
}

/// Reloads native tray measurements and refreshes owned tray style objects.
void TaskbarTrayLayout::Refresh() {
    classicMicrophone = (ReadTrayAppearanceFlags() & ModernMicrophoneFlag) == 0;
    double scale = frame.XamlRoot() ? frame.XamlRoot().RasterizationScale() : 1.0;
    dpi = static_cast<UINT>(std::lround(scale * 96.0));
    bool light = frame.ActualTheme() == winrt::Windows::UI::Xaml::ElementTheme::Light;
    winrt::check_hresult(LoadTaskbarTrayMetrics(dpi, light, metrics));
    family = FontFamily(metrics.font.lfFaceName);
    for (const std::shared_ptr<TaskbarTrayText>& text : labels) {
        text->Refresh();
    }
    for (const std::shared_ptr<TaskbarTrayIconHighlight>& highlight : highlights) {
        highlight->Refresh();
    }
    for (const std::shared_ptr<TaskbarTrayNotificationIcon>& icon : notificationIcons) {
        icon->Refresh();
    }
    for (const std::shared_ptr<TaskbarTrayChevron>& chevron : chevrons) {
        chevron->Refresh();
    }
    Update();
}

/// Reconciles native tray dimensions, ordering, icon styling and text layout.
void TaskbarTrayLayout::Update() {
    if (!attached) {
        return;
    }
    double scale = frame.XamlRoot() ? frame.XamlRoot().RasterizationScale() : 1.0;
    if (static_cast<UINT>(std::lround(scale * 96.0)) != dpi) {
        Refresh();
        return;
    }
    std::vector<FrameworkElement> found;
    Visit(frame, false, false, false, false, false, false, nullptr, found);
    size_t clockIndex = clocks.size();
    while (clockIndex > 0) {
        --clockIndex;
        std::shared_ptr<TaskbarTrayInput> clock = clocks[clockIndex];
        if (std::find(found.begin(), found.end(), clock->Content()) == found.end()) {
            clock->Detach();
            clocks.erase(clocks.begin() + static_cast<ptrdiff_t>(clockIndex));
        } else {
            clock->Attach();
        }
    }
    size_t labelIndex = labels.size();
    while (labelIndex > 0) {
        --labelIndex;
        std::shared_ptr<TaskbarTrayText> text = labels[labelIndex];
        if (std::find(found.begin(), found.end(), text->Label()) == found.end()) {
            text->Detach();
            labels.erase(labels.begin() + static_cast<ptrdiff_t>(labelIndex));
        } else {
            text->Update();
        }
    }
    size_t chevronIndex = chevrons.size();
    while (chevronIndex > 0) {
        --chevronIndex;
        std::shared_ptr<TaskbarTrayChevron> chevron = chevrons[chevronIndex];
        if (std::find(found.begin(), found.end(), chevron->View()) == found.end()) {
            chevron->Detach();
            chevrons.erase(chevrons.begin() + static_cast<ptrdiff_t>(chevronIndex));
        } else {
            chevron->Update();
        }
    }
    size_t notificationIndex = notificationIcons.size();
    while (notificationIndex > 0) {
        --notificationIndex;
        std::shared_ptr<TaskbarTrayNotificationIcon> icon = notificationIcons[notificationIndex];
        if (std::find(found.begin(), found.end(), icon->View()) == found.end()) {
            icon->Detach();
            notificationIcons.erase(notificationIcons.begin() + static_cast<ptrdiff_t>(notificationIndex));
        } else {
            icon->Update();
        }
    }
    size_t highlightIndex = highlights.size();
    while (highlightIndex > 0) {
        --highlightIndex;
        std::shared_ptr<TaskbarTrayIconHighlight> highlight = highlights[highlightIndex];
        if (std::find(found.begin(), found.end(), highlight->View()) == found.end()) {
            highlight->Detach();
            highlights.erase(highlights.begin() + static_cast<ptrdiff_t>(highlightIndex));
        } else {
            highlight->Update();
        }
    }
    size_t networkIndex = networkIcons.size();
    while (networkIndex > 0) {
        --networkIndex;
        std::shared_ptr<TaskbarTrayNetworkIcon> icon = networkIcons[networkIndex];
        if (std::find(found.begin(), found.end(), icon->View()) == found.end()
                || ReadNativeTrayIconRole(icon->View()) != NativeTrayIconRole::Network) {
            icon->Detach();
            networkIcons.erase(networkIcons.begin() + static_cast<ptrdiff_t>(networkIndex));
        } else {
            icon->Update();
        }
    }
    size_t audioIndex = audioIcons.size();
    while (audioIndex > 0) {
        --audioIndex;
        std::shared_ptr<TaskbarTrayAudioIcon> icon = audioIcons[audioIndex];
        bool present = std::find(found.begin(), found.end(), icon->View()) != found.end();
        if (present && icon->Kind() == TaskbarTrayAudioIconKind::Microphone) {
            present = classicMicrophone && IsMainTrayIcon(icon->View());
        } else if (present) {
            present = ReadNativeTrayIconRole(icon->View()) == NativeTrayIconRole::Volume;
        }
        if (!present) {
            icon->Detach();
            audioIcons.erase(audioIcons.begin() + static_cast<ptrdiff_t>(audioIndex));
        } else {
            icon->Update();
        }
    }
    size_t powerIndex = powerIcons.size();
    while (powerIndex > 0) {
        --powerIndex;
        std::shared_ptr<TaskbarTrayPowerIcon> power = powerIcons[powerIndex];
        if (std::find(found.begin(), found.end(), power->View()) == found.end()
                || !IsTaskbarPowerIcon(power->View())) {
            power->Detach();
            powerIcons.erase(powerIcons.begin() + static_cast<ptrdiff_t>(powerIndex));
        } else {
            power->Update();
        }
    }
    size_t index = members.size();
    while (index > 0) {
        --index;
        if (std::find(found.begin(), found.end(), members[index]) == found.end()) {
            changes.RestoreObject(handle, members[index]);
            members.erase(members.begin() + static_cast<ptrdiff_t>(index));
        }
    }
}

/// Refreshes the tray layout after a native layout change.
void TaskbarTrayLayout::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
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
        OutputDebugStringW(L"Pilox taskbar tray layout failed with an unexpected exception.\n");
    }
}

/// Retains the tray view's native transform and initializes its alignment adjustment.
TaskbarTrayAlignment::TaskbarTrayAlignment(const FrameworkElement& suppliedFrame,
    const FrameworkElement& suppliedParent)
        : frame(suppliedFrame),
        parent(suppliedParent),
        adjustment(),
        transform() {
    Transform original = frame.RenderTransform();
    if (original) {
        transform.Children().Append(original);
    }
    transform.Children().Append(adjustment);
}

/// Returns the transform group used by this tray-alignment state.
Transform TaskbarTrayAlignment::GetTransform() const {
    return transform;
}

/// Subscribes to native tray layout updates and initializes alignment.
void TaskbarTrayAlignment::Attach() {
    if (attached) {
        return;
    }
    std::weak_ptr<TaskbarTrayAlignment> reference = weak_from_this();
    EventHandler<InspectableValue> callback(std::move(reference), &TaskbarTrayAlignment::OnLayoutUpdated);
    layoutToken = frame.LayoutUpdated(callback);
    attached = true;
    Update();
}

/// Removes the alignment subscription and restores the properties owned by this object.
HRESULT TaskbarTrayAlignment::Detach() {
    if (attached) {
        try {
            frame.LayoutUpdated(layoutToken);
            attached = false;
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    return error;
}

/// Updates the tray view's placement transform from native layout measurements.
void TaskbarTrayAlignment::Update() {
    if (!parent) {
        parent = VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
        if (!parent) {
            return;
        }
    }
    Point origin{};
    origin = frame.TransformToVisual(parent).TransformPoint(origin);
    double offset = adjustment.Y();
    double position = origin.Y - offset;
    double excess = std::max(0.0, frame.ActualHeight() - parent.ActualHeight());
    double desired = std::clamp(-position, 0.0, excess);
    if (offset != desired) {
        adjustment.Y(desired);
    }
}

/// Refreshes tray alignment after native layout and records callback failures.
void TaskbarTrayAlignment::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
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
        OutputDebugStringW(L"Pilox taskbar tray alignment failed with an unexpected exception.\n");
    }
}

/// Checks whether the selected native clock layout needs the measured width ratio.
bool UseTaskbarClockRatio(const LOGFONTW& font) {
    wchar_t scripts[8]{};
    return GetLocaleInfoEx(nullptr, LOCALE_SSCRIPTS, scripts, ARRAYSIZE(scripts)) > 0
        && _wcsicmp(scripts, L"Latn;") == 0
        && _wcsicmp(font.lfFaceName, L"Segoe UI") == 0;
}

/// Measures the clock width from native font and tray-layout metrics.
static HRESULT MeasureClockWidth(HTHEME theme, const LOGFONTW& font, int& width) {
    DWORD seconds = 0;
    DWORD bytes = sizeof(seconds);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
        L"ShowSecondsInSystemClock", RRF_RT_REG_DWORD, nullptr, &seconds, &bytes);
    bool ratio = UseTaskbarClockRatio(font);
    HDC screen = GetDC(nullptr);
    if (!screen) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    HRESULT result = S_OK;
    width = 0;
    constexpr WORD hours[]{ 11, 23 };
    for (WORD hour : hours) {
        SYSTEMTIME time{};
        time.wHour = hour;
        wchar_t text[40]{};
        if (!GetTimeFormatEx(nullptr, seconds ? 0 : TIME_NOSECONDS, &time, nullptr, text, 37)) {
            result = HRESULT_FROM_WIN32(GetLastError());
            break;
        }
        if (ratio) {
            for (wchar_t* character = text; *character; ++character) {
                if (*character == L':') {
                    *character = L'\u2236';
                }
            }
        }
        wcscat_s(text, L"00");
        DTTOPTS options{};
        options.dwSize = sizeof(options);
        options.dwFlags = DTT_CALCRECT;
        RECT bounds{};
        result = DrawThemeTextEx(theme, screen, 5, 0, text, -1, DT_CALCRECT, &bounds, &options);
        if (FAILED(result)) {
            break;
        }
        width = std::max(width, static_cast<int>(bounds.right - bounds.left));
    }
    ReleaseDC(nullptr, screen);
    return result;
}

/// Opens the native tray theme for the selected window and DPI.
HTHEME OpenTaskbarTrayTheme(UINT dpi, bool light) {
    HIGHCONTRASTW contrast{};
    contrast.cbSize = sizeof(contrast);
    if (!SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0)) {
        return nullptr;
    }
    const wchar_t* name = light
        ? L"TaskBand2CompositedSmallIconsLight::Taskband2"
        : L"TaskBand2CompositedSmallIcons::Taskband2";
    if (contrast.dwFlags & HCF_HIGHCONTRASTON) {
        name = L"TaskBand2SmallIcons::Taskband2";
    }
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        return nullptr;
    }
    TrayThemeForDpi open = reinterpret_cast<TrayThemeForDpi>(GetProcAddress(module, "OpenThemeDataForDpi"));
    if (open) {
        return open(nullptr, name, dpi);
    }
    return nullptr;
}

/// Loads native dimensions and text measurements used by compact tray layout.
HRESULT LoadTaskbarTrayMetrics(UINT dpi, bool light, TaskbarTrayMetrics& metrics) {
    HTHEME theme = OpenTaskbarTrayTheme(dpi, light);
    if (!theme) {
        return E_FAIL;
    }
    HRESULT result = GetThemeFont(theme, nullptr, 5, 0, TMT_FONT, &metrics.font);
    if (SUCCEEDED(result)) {
        result = MeasureClockWidth(theme, metrics.font, metrics.clockWidth);
    }
    CloseThemeData(theme);
    if (FAILED(result)) {
        return result;
    }
    metrics.icon = SIZE{
        GetSystemMetricsForDpi(SM_CXSMICON, dpi),
        GetSystemMetricsForDpi(SM_CYSMICON, dpi)
    };
    metrics.notification = SIZE{
        metrics.icon.cx + metrics.icon.cx / 2,
        metrics.icon.cy + metrics.icon.cy / 2
    };
    metrics.systemButton = SIZE{
        MulDiv(36, dpi, 96),
        MulDiv(30, dpi, 96)
    };
    int border = GetSystemMetrics(SM_CXBORDER);
    metrics.inputWidth = MulDiv(34 + border * 2, dpi, 96);
    metrics.notificationCenterWidth = MulDiv(48, dpi, 96);
    metrics.desktopWidth = MulDiv(5, dpi, 96);
    metrics.desktopDividerWidth = static_cast<int>(dpi / 96);
    HMODULE module = GetModuleHandleW(L"uxtheme.dll");
    if (!module) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    TrayThemeForDpi open = reinterpret_cast<TrayThemeForDpi>(GetProcAddress(module, "OpenThemeDataForDpi"));
    if (!open) {
        return HRESULT_FROM_WIN32(ERROR_PROC_NOT_FOUND);
    }
    HTHEME desktop = open(nullptr, L"TaskbarShowDesktop", dpi);
    if (desktop) {
        int width = 0;
        MARGINS margins{};
        HRESULT measured = GetThemeMetric(desktop, nullptr, 1, 0, TMT_WIDTH, &width);
        HRESULT divider = GetThemeMargins(desktop, nullptr, 2, 0, TMT_CONTENTMARGINS, nullptr, &margins);
        if (SUCCEEDED(divider)) {
            metrics.desktopDividerWidth = MulDiv(margins.cxRightWidth, dpi, 96);
        }
        if (SUCCEEDED(measured)) {
            metrics.desktopWidth = width + metrics.desktopDividerWidth;
        }
        CloseThemeData(desktop);
    }
    return S_OK;
}

/// Records the native overflow root and its property-change owner.
TaskbarOverflowLayout::TaskbarOverflowLayout(const WrapGrid& suppliedGrid, const ItemsControl& suppliedItems)
        : grid(suppliedGrid),
        items(suppliedItems) {
    winrt::check_hresult(LoadTaskbarOverflowMetrics(metrics));
}

/// Subscribes to native overflow layout and theme changes and initializes its measurements.
void TaskbarOverflowLayout::Attach() {
    if (layoutAttached || themeAttached) {
        return;
    }
    std::weak_ptr<TaskbarOverflowLayout> reference = weak_from_this();
    std::weak_ptr<TaskbarOverflowLayout> layoutReference = reference;
    EventHandler<InspectableValue> layout(std::move(layoutReference),
        &TaskbarOverflowLayout::OnLayoutUpdated);
    TypedEventHandler<FrameworkElement, InspectableValue> theme(std::move(reference),
        &TaskbarOverflowLayout::OnThemeChanged);
    layoutToken = grid.LayoutUpdated(layout);
    layoutAttached = true;
    themeToken = grid.ActualThemeChanged(theme);
    themeAttached = true;
    Update();
}

/// Removes overflow subscriptions and restores the recorded native properties.
HRESULT TaskbarOverflowLayout::Detach() {
    if (layoutAttached) {
        try {
            grid.LayoutUpdated(layoutToken);
            layoutAttached = false;
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    if (themeAttached) {
        try {
            grid.ActualThemeChanged(themeToken);
            themeAttached = false;
        } catch (const winrt::hresult_error& failure) {
            error = failure.code();
            OutputDebugStringW(failure.message().c_str());
        }
    }
    return error;
}

/// Reconciles overflow-grid dimensions and native-themed tray measurements.
void TaskbarOverflowLayout::Update() {
    UINT32 count = 0;
    for (const UIElement& child : grid.Children()) {
        if (child.Visibility() == Visibility::Visible) {
            ++count;
        }
    }
    if (!count) {
        return;
    }
    winrt::Windows::UI::Xaml::Thickness empty{};
    if (grid.Margin() != empty) {
        grid.Margin(empty);
    }
    int columns = static_cast<int>(std::ceil(std::sqrt(static_cast<double>(count))));
    int rows = static_cast<int>((count + columns - 1) / columns);
    if (grid.Orientation() != Orientation::Horizontal) {
        grid.Orientation(Orientation::Horizontal);
    }
    if (grid.MaximumRowsOrColumns() != columns) {
        grid.MaximumRowsOrColumns(columns);
    }
    if (grid.ItemWidth() != metrics.itemWidth) {
        grid.ItemWidth(metrics.itemWidth);
    }
    if (grid.ItemHeight() != metrics.itemHeight) {
        grid.ItemHeight(metrics.itemHeight);
    }
    double width = columns * metrics.itemWidth;
    double height = rows * metrics.itemHeight;
    if (items.Width() != width) {
        items.Width(width);
    }
    if (items.Height() != height) {
        items.Height(height);
    }
}

/// Refreshes overflow layout after native layout and records callback failures.
void TaskbarOverflowLayout::OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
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
        OutputDebugStringW(L"Pilox notification overflow layout failed with an unexpected exception.\n");
    }
}

/// Reloads native overflow measurements after an appearance change.
void TaskbarOverflowLayout::OnThemeChanged(const winrt::Windows::UI::Xaml::FrameworkElement& sender,
        const winrt::Windows::Foundation::IInspectable& arguments) {
    UNREFERENCED_PARAMETER(sender);
    UNREFERENCED_PARAMETER(arguments);
    try {
        winrt::check_hresult(LoadTaskbarOverflowMetrics(metrics));
        Update();
    } catch (const winrt::hresult_error& failure) {
        error = failure.code();
        OutputDebugStringW(failure.message().c_str());
    } catch (...) {
        error = winrt::to_hresult();
        OutputDebugStringW(L"Pilox notification overflow theme refresh failed unexpectedly.\n");
    }
}

/// Loads native tray-overflow dimensions and content metrics for the selected DPI.
HRESULT LoadTaskbarOverflowMetrics(TaskbarOverflowMetrics& metrics) {
    HTHEME theme = OpenThemeDataForDpi(nullptr, L"TrayNotifyFlyout", 96);
    if (!theme) {
        return HRESULT_FROM_WIN32(ERROR_NOT_SUPPORTED);
    }
    MARGINS margins{};
    int width = 0;
    int height = 0;
    HRESULT result = GetThemeMargins(theme, nullptr, 3, 0, TMT_CONTENTMARGINS, nullptr, &margins);
    if (SUCCEEDED(result)) {
        result = GetThemeMetric(theme, nullptr, 3, 0, TMT_WIDTH, &width);
    }
    if (SUCCEEDED(result)) {
        result = GetThemeMetric(theme, nullptr, 3, 0, TMT_HEIGHT, &height);
    }
    CloseThemeData(theme);
    if (FAILED(result)) {
        return result;
    }
    metrics.iconWidth = width;
    metrics.iconHeight = height;
    metrics.itemWidth = width + margins.cxLeftWidth + margins.cxRightWidth;
    metrics.itemHeight = height + margins.cyTopHeight + margins.cyBottomHeight;
    if (metrics.iconWidth <= 0
            || metrics.iconHeight <= 0
            || metrics.itemWidth < metrics.iconWidth
            || metrics.itemHeight < metrics.iconHeight) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_DATA);
    }
    return S_OK;
}

/// Renders the native tray chevron into a pixel buffer at the requested DPI.
HRESULT ReadTaskbarChevronPixels(UINT dpi, bool light, SIZE& size, std::vector<BYTE>& pixels) {
    const wchar_t* name = light ? L"TrayNotifyHorizHCWhite::Button" : L"TrayNotifyHoriz::Button";
    HTHEME theme = OpenThemeDataForDpi(nullptr, name, dpi);
    if (!theme) {
        return E_FAIL;
    }
    size = SIZE{ MulDiv(24, dpi, 96), MulDiv(30, dpi, 96) };
    HDC dc = CreateCompatibleDC(nullptr);
    BITMAPINFO information{};
    information.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    information.bmiHeader.biWidth = size.cx;
    information.bmiHeader.biHeight = -size.cy;
    information.bmiHeader.biPlanes = 1;
    information.bmiHeader.biBitCount = 32;
    void* buffer = nullptr;
    HBITMAP bitmap = dc ? CreateDIBSection(dc, &information, DIB_RGB_COLORS, &buffer, nullptr, 0) : nullptr;
    if (!bitmap) {
        HRESULT result = HRESULT_FROM_WIN32(GetLastError());
        if (dc) {
            DeleteDC(dc);
        }
        CloseThemeData(theme);
        if (FAILED(result)) {
            return result;
        }
        return E_OUTOFMEMORY;
    }
    size_t bytes = static_cast<size_t>(size.cx) * size.cy * 4;
    std::memset(buffer, 0, bytes);
    HGDIOBJ original = SelectObject(dc, bitmap);
    RECT bounds{ 0, 0, size.cx, size.cy };
    HRESULT result = DrawThemeBackground(theme, dc, 4, 1, &bounds, nullptr);
    if (SUCCEEDED(result)) {
        const BYTE* source = static_cast<const BYTE*>(buffer);
        pixels.assign(source, source + bytes);
    }
    SelectObject(dc, original);
    DeleteObject(bitmap);
    DeleteDC(dc);
    CloseThemeData(theme);
    return result;
}
