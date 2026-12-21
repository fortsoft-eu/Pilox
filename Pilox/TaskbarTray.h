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
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Composition.h>
#include "TaskbarModel.h"
#include <winrt/Windows.UI.Xaml.Input.h>
#include <array>
#include <memory>
#include <vector>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <wrl.h>
#include <atomic>
#include <winrt/Windows.UI.Core.h>
#include <inspectable.h>
#include <string>
#include <mutex>
#include <roapi.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <xamlom.h>
#include <winrt/Windows.UI.Xaml.h>

/// Native notification-icon registration entry point.
using TaskbarNotifyFunction = BOOL(WINAPI*)(DWORD message, PNOTIFYICONDATAW data);

class TaskbarTrayNotificationIcon;
class TaskbarTrayInput;
class TaskbarTrayPowerIcon;
class TaskbarStyleChanges;

/// Tracks the notification-area expansion arrow and its animation state.
class TaskbarTrayChevron : public std::enable_shared_from_this<TaskbarTrayChevron> {

public:
    explicit TaskbarTrayChevron(const winrt::Windows::UI::Xaml::FrameworkElement& view);
    void Update();
    void Refresh();
    void SetAnimationEnabled(bool enabled);
    void Detach();
    winrt::Windows::UI::Xaml::FrameworkElement View() const;

private:
    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    std::vector<TaskbarVisualStateSubscription> stateEvents;
    UINT dpi = 0;
    bool light = false;
    bool visible = true;
    bool animationEnabled = true;

    void SubscribeVisualStates();
    void UpdateAnimation(bool resume);
    void StopAnimationOnThread();
    void OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments);
};

/// Tracks the native hover and pressed highlight for a tray icon.
class TaskbarTrayIconHighlight : public std::enable_shared_from_this<TaskbarTrayIconHighlight> {

public:
    explicit TaskbarTrayIconHighlight(const winrt::Windows::UI::Xaml::FrameworkElement& view);
    winrt::Windows::UI::Xaml::FrameworkElement View() const;
    void Update();
    void Refresh();
    void Detach();
    void SetPointerState(bool over, bool down);

private:
    using PointerHandlerMethod = void (TaskbarTrayIconHighlight::*)
        (const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);

    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    std::array<winrt::Windows::Foundation::IInspectable, 6> pointerHandlers{};
    SIZE size{};
    UINT dpi = 0;
    int state = 0;
    bool pointerOver = false;
    bool pointerDown = false;

    void AttachPointers();
    void DetachPointers();
    void OnPointerEntered(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);
    void OnPointerExited(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);
    void OnPointerPressed(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);
    void OnPointerReleased(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);
    void OnPointerCanceled(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::Input::PointerRoutedEventArgs& arguments);
};

/// Loads native network icon pixels for the notification area.
class TaskbarTrayNetworkIcon {

public:
    explicit TaskbarTrayNetworkIcon(const winrt::Windows::UI::Xaml::FrameworkElement& view);
    winrt::Windows::UI::Xaml::FrameworkElement View() const;
    void Update();
    void Detach();

private:
    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    UINT identifier = 0;
    UINT dpi = 0;
    bool light = false;
    bool visible = true;
};

/// Identifies the legacy sound icon shown by a native tray view.
enum class TaskbarTrayAudioIconKind {
    Volume,
    Microphone
};

/// Displays a native sound icon while preserving the original tray control.
class TaskbarTrayAudioIcon {

public:
    TaskbarTrayAudioIcon(const winrt::Windows::UI::Xaml::FrameworkElement& view,
        TaskbarTrayAudioIconKind kind);
    ~TaskbarTrayAudioIcon();
    winrt::Windows::UI::Xaml::FrameworkElement View() const;
    TaskbarTrayAudioIconKind Kind() const;
    void Update();
    void Detach();

private:
    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    HMODULE resources = nullptr;
    TaskbarTrayAudioIconKind kind;
    UINT identifier = 0;
    UINT dpi = 0;
    bool light = false;
    bool visible = true;
};

/// Native notification status and visibility interfaces.
MIDL_INTERFACE("ED06FB14-DEAD-4395-BEEF-8041900A9B1D")
INativeNotificationStatusChanged : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE OnStatusChanged(int messages, int state, ULONGLONG count) = 0;
};

MIDL_INTERFACE("D1030845-4F26-487A-BCC1-F529D0B5F0FB")
INativeNotificationStatus : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Initialize(INativeNotificationStatusChanged * listener) = 0;
};

/// Receives native notification-status changes for a subscribed tray icon.
class NativeNotificationStatus
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        INativeNotificationStatusChanged> {

public:
    HRESULT Start(const std::weak_ptr<TaskbarTrayNotificationIcon>& icon);
    void Stop();
    bool ReadCount(ULONGLONG& outputCount) const;
    HRESULT STDMETHODCALLTYPE OnStatusChanged(int messages, int state, ULONGLONG suppliedCount) override;

private:
    std::atomic<std::weak_ptr<TaskbarTrayNotificationIcon>> icon;
    Microsoft::WRL::ComPtr<INativeNotificationStatus> service;
    std::atomic<ULONGLONG> count{ 0 };
    std::atomic<bool> current{ false };
};

/// Tracks notification status and updates its tray icon and caption.
class TaskbarTrayNotificationIcon : public std::enable_shared_from_this<TaskbarTrayNotificationIcon> {

public:
    explicit TaskbarTrayNotificationIcon(const winrt::Windows::UI::Xaml::FrameworkElement& view,
        bool monitorNotifications = true);
    void Update();
    void Detach();
    void StopInput();
    void Refresh();
    void QueueUpdate();
    winrt::Windows::UI::Xaml::FrameworkElement View() const;

private:
    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Button replacement{ nullptr };
    winrt::Windows::UI::Xaml::Controls::ColumnDefinition column{ nullptr };
    std::vector<std::pair<winrt::Windows::UI::Xaml::FrameworkElement, int>> shiftedColumns;
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Xaml::Media::SolidColorBrush hover{ nullptr };
    winrt::Windows::UI::Xaml::Media::SolidColorBrush pressed{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{ nullptr };
    Microsoft::WRL::ComPtr<NativeNotificationStatus> status;
    std::shared_ptr<TaskbarTrayInput> input;
    winrt::event_token clickToken{};
    UINT identifier = 0;
    UINT dpi = 0;
    bool monitorNotifications = true;
    bool visible = true;
    bool light = false;
    bool colorsLoaded = false;

    void OnQueuedUpdate();
    void CreateButton(const winrt::Windows::UI::Xaml::Controls::Panel& container);
    void InsertColumn(const winrt::Windows::UI::Xaml::Controls::Grid& grid);
    void RestoreColumn();
    void UpdateImage(UINT resource, UINT currentDpi, bool currentLight);
    void OnClick(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::RoutedEventArgs& arguments);
};

struct __declspec(uuid("2E8FCB18-A0EE-41AD-8EF8-77FB3A370CA5")) INativeExperienceFactory : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE GetExperienceManager(HSTRING name, IInspectable** manager) = 0;
};

struct __declspec(uuid("DF65DB57-D504-456E-8BD7-004CE308D8D9")) INativeActionCenterManager : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Toggle(UINT options) = 0;
};

struct __declspec(uuid("FD8022E5-1099-53F9-B49A-B39BF3F15861")) INativeNotificationVisibility : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_IsVisible(boolean* visible) = 0;
};

/// Owns the native notification-center service and its activation state.
class NativeNotificationCenter {

public:
    ~NativeNotificationCenter();
    HRESULT Toggle();
    void Stop();

private:
    std::mutex gate;
    Microsoft::WRL::ComPtr<IAgileReference> manager;
    CO_MTA_USAGE_COOKIE cookie = nullptr;
    std::atomic<bool> stopped{ false };
};

/// Subscribes to native battery-icon updates and refreshes its XAML image.
class TaskbarTrayPowerIcon : public std::enable_shared_from_this<TaskbarTrayPowerIcon> {

public:
    explicit TaskbarTrayPowerIcon(const winrt::Windows::UI::Xaml::FrameworkElement& view);
    void Attach();
    void Update();
    void Detach();
    void QueueUpdate();
    winrt::Windows::UI::Xaml::FrameworkElement View() const;

private:
    winrt::Windows::UI::Xaml::FrameworkElement view{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    winrt::Windows::UI::Core::CoreDispatcher dispatcher{ nullptr };
    ULONGLONG generation = 0;
    UINT dpi = 0;
    bool visible = true;
    bool attached = false;

    void OnQueuedUpdate();
};

/// Renders notification-area text using the native tray font and metrics.
class TaskbarTrayText {

public:
    explicit TaskbarTrayText(const winrt::Windows::UI::Xaml::Controls::TextBlock& label);
    ~TaskbarTrayText();
    winrt::Windows::UI::Xaml::Controls::TextBlock Label() const;
    void Update();
    void Refresh();
    void Detach();

private:
    winrt::Windows::UI::Xaml::Controls::TextBlock label{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement owner{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid parent{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Canvas surface{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Image image{ nullptr };
    winrt::Windows::UI::Composition::Visual native{ nullptr };
    HTHEME theme = nullptr;
    std::wstring text;
    SIZE size{};
    UINT dpi = 0;
    bool light = false;
    bool visible = true;

    bool Attach();
};

/// Tracks and restores the text-baseline adjustment of a tray label.
class TaskbarTextBaseline : public std::enable_shared_from_this<TaskbarTextBaseline> {

public:
    explicit TaskbarTextBaseline(const winrt::Windows::UI::Xaml::Controls::TextBlock& label);
    winrt::Windows::UI::Xaml::Media::Transform GetTransform() const;
    bool SetReference(const winrt::Windows::UI::Xaml::Controls::TextBlock& value);
    void Attach();
    HRESULT Detach();
    void Update();

private:
    winrt::Windows::UI::Xaml::Controls::TextBlock label{ nullptr };
    winrt::Windows::UI::Xaml::Controls::TextBlock reference{ nullptr };
    winrt::Windows::UI::Xaml::UIElement root{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform adjustment{ nullptr };
    winrt::Windows::UI::Xaml::Media::TransformGroup transform{ nullptr };
    winrt::event_token layoutToken{};
    bool attached = false;
    HRESULT error = S_OK;
    LOGFONTW nativeFont{};
    LONG nativeHeight = 0;
    LONG nativeAscent = 0;

    double NativeBaseline();
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Stores native notification-area fonts, sizes and spacing.
struct TaskbarTrayMetrics {
    LOGFONTW font{};
    SIZE icon{};
    SIZE notification{};
    SIZE systemButton{};
    int inputWidth = 0;
    int clockWidth = 0;
    int notificationCenterWidth = 0;
    int desktopWidth = 0;
    int desktopDividerWidth = 0;
};

/// Identifies the native popup or command assigned to a tray control.
enum class TaskbarTrayAction {
    Clock,
    Notifications
};

/// Routes pointer and keyboard actions from a tray control to native shell commands.
class TaskbarTrayInput : public std::enable_shared_from_this<TaskbarTrayInput> {

public:
    explicit TaskbarTrayInput(const winrt::Windows::UI::Xaml::FrameworkElement& content,
        TaskbarTrayAction action = TaskbarTrayAction::Clock);
    ~TaskbarTrayInput();
    static HRESULT StopThread();
    winrt::Windows::UI::Xaml::FrameworkElement Content() const;
    void Attach();
    void Detach();
    void Update();

private:
    HWND owner = nullptr;
    winrt::Windows::UI::Xaml::FrameworkElement content{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement target{ nullptr };
    RECT bounds{};
    TaskbarTrayAction action = TaskbarTrayAction::Clock;
    bool registered = false;

    static void RemoveHooks();
    void Invoke() const;
    void QueueInvoke();
    void SetPressed(bool pressed, bool over);
    static std::shared_ptr<TaskbarTrayInput> HitTest(POINT screen);
    static BOOL CALLBACK AttachWindow(HWND window, LPARAM parameter);
    static LRESULT CALLBACK MouseProcedure(int code, WPARAM message, LPARAM data);
    static LRESULT CALLBACK ActivationProcedure(int code, WPARAM window, LPARAM data);
    static LRESULT CALLBACK MessageProcedure(int code, WPARAM removed, LPARAM data);
    static bool ProcessInput(HWND window, UINT message, WPARAM value, LPARAM data, LRESULT& result,
        ULONG_PTR extraInfo);
    static LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM value, LPARAM data,
        UINT_PTR identifier, DWORD_PTR referenceData);
};

/// Tracks and restores notification-area layout properties.
class TaskbarTrayLayout : public std::enable_shared_from_this<TaskbarTrayLayout> {

public:
    TaskbarTrayLayout(TaskbarStyleChanges& changes, InstanceHandle handle,
        const winrt::Windows::UI::Xaml::FrameworkElement& frame);
    void Attach();
    HRESULT Detach();
    void Refresh();
    void Update();

private:
    TaskbarStyleChanges& changes;
    InstanceHandle handle = 0;
    winrt::Windows::UI::Xaml::FrameworkElement frame{ nullptr };
    winrt::Windows::UI::Xaml::Media::FontFamily family{ nullptr };
    winrt::Windows::UI::Xaml::Media::FontFamily glyphFamily{ L"Segoe MDL2 Assets, Segoe Fluent Icons" };
    std::vector<winrt::Windows::UI::Xaml::FrameworkElement> members;
    winrt::Windows::UI::Xaml::Controls::Panel orderPanel{ nullptr };
    std::vector<winrt::Windows::UI::Xaml::UIElement> originalOrder;
    winrt::Windows::UI::Xaml::Controls::Panel systemOrderPanel{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement volumeTarget{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement networkTarget{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform volumeOffset{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform networkOffset{ nullptr };
    std::vector<std::shared_ptr<TaskbarTrayInput>> clocks;
    std::vector<std::shared_ptr<TaskbarTrayChevron>> chevrons;
    std::vector<std::shared_ptr<TaskbarTrayPowerIcon>> powerIcons;
    std::vector<std::shared_ptr<TaskbarTrayNotificationIcon>> notificationIcons;
    std::vector<std::shared_ptr<TaskbarTrayText>> labels;
    std::vector<std::shared_ptr<TaskbarTrayAudioIcon>> audioIcons;
    std::vector<std::shared_ptr<TaskbarTrayNetworkIcon>> networkIcons;
    std::vector<std::shared_ptr<TaskbarTrayIconHighlight>> highlights;
    winrt::Windows::UI::Xaml::Media::RectangleGeometry systemBackgroundClip;
    TaskbarTrayMetrics metrics;
    winrt::event_token layoutToken{};
    UINT dpi = 0;
    bool attached = false;
    bool classicMicrophone = true;
    HRESULT error = S_OK;

    void Set(const winrt::Windows::UI::Xaml::FrameworkElement& element,
        const winrt::Windows::UI::Xaml::DependencyProperty& property,
        const winrt::Windows::Foundation::IInspectable& value);
    void SetHeight(const winrt::Windows::UI::Xaml::FrameworkElement& element, double height);
    void SetWidth(const winrt::Windows::UI::Xaml::FrameworkElement& element, double width);
    void ApplyOrder(const winrt::Windows::UI::Xaml::Controls::Panel& panel);
    void RestoreOrder();
    void RestoreSystemOrder();
    void ApplySystemOrder(const winrt::Windows::UI::Xaml::Controls::Panel& panel);
    void ApplyIconHighlight(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyNetworkIcon(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyAudioIcon(const winrt::Windows::UI::Xaml::FrameworkElement& element,
        TaskbarTrayAudioIconKind kind);
    void ApplyPowerIcon(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyClock(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyChevron(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyNotificationIcon(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyText(const winrt::Windows::UI::Xaml::Controls::TextBlock& label);
    void ApplyFont(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void ApplyGlyphFont(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    void Visit(const winrt::Windows::UI::Xaml::FrameworkElement& element, bool text, bool glyph, bool chevron,
        bool notification, bool desktop, bool system,
        winrt::Windows::UI::Xaml::FrameworkElement notificationIcon,
        std::vector<winrt::Windows::UI::Xaml::FrameworkElement>& found);
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Tracks and restores the alignment of notification-area controls.
class TaskbarTrayAlignment : public std::enable_shared_from_this<TaskbarTrayAlignment> {

public:
    TaskbarTrayAlignment(const winrt::Windows::UI::Xaml::FrameworkElement& frame,
        const winrt::Windows::UI::Xaml::FrameworkElement& parent);
    winrt::Windows::UI::Xaml::Media::Transform GetTransform() const;
    void Attach();
    HRESULT Detach();
    void Update();

private:
    winrt::Windows::UI::Xaml::FrameworkElement frame{ nullptr };
    winrt::Windows::UI::Xaml::FrameworkElement parent{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform adjustment{ nullptr };
    winrt::Windows::UI::Xaml::Media::TransformGroup transform{ nullptr };
    winrt::event_token layoutToken{};
    bool attached = false;
    HRESULT error = S_OK;

    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Stores native overflow-panel dimensions and spacing.
struct TaskbarOverflowMetrics {
    double iconWidth = 0;
    double iconHeight = 0;
    double itemWidth = 0;
    double itemHeight = 0;
};

/// Tracks and restores the notification-area overflow layout.
class TaskbarOverflowLayout : public std::enable_shared_from_this<TaskbarOverflowLayout> {

public:
    TaskbarOverflowLayout(const winrt::Windows::UI::Xaml::Controls::WrapGrid& grid,
        const winrt::Windows::UI::Xaml::Controls::ItemsControl& items);
    void Attach();
    HRESULT Detach();
    void Update();

private:
    winrt::Windows::UI::Xaml::Controls::WrapGrid grid{ nullptr };
    winrt::Windows::UI::Xaml::Controls::ItemsControl items{ nullptr };
    winrt::event_token layoutToken{};
    winrt::event_token themeToken{};
    TaskbarOverflowMetrics metrics;
    bool layoutAttached = false;
    bool themeAttached = false;
    HRESULT error = S_OK;

    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
    void OnThemeChanged(const winrt::Windows::UI::Xaml::FrameworkElement& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Native tray painting, service activation, icon subscriptions and layout metrics.
HRESULT ReadTaskbarTrayHighlightPixels(UINT dpi, int state, const SIZE& size, std::vector<BYTE>& pixels);
void CloseNativeNotificationCenter();
HRESULT AcquireNativeNotificationCenter(INativeActionCenterManager** manager);
HRESULT ToggleNativeNotificationCenter();
std::wstring ReadNativeNotificationCaption();
bool IsTaskbarPowerIcon(const winrt::Windows::UI::Xaml::FrameworkElement& element);
void StartTaskbarPowerIconFeed(TaskbarNotifyFunction entry, TaskbarNotifyFunction original);
void StopTaskbarPowerIconFeed();
BOOL WINAPI TaskbarPowerNotifyHook(DWORD message, PNOTIFYICONDATAW data);
ULONGLONG TaskbarPowerIconGeneration();
void UnsubscribeTaskbarPowerIcon(const TaskbarTrayPowerIcon* icon);
void SubscribeTaskbarPowerIcon(const std::weak_ptr<TaskbarTrayPowerIcon>& icon);
HRESULT ReadTaskbarPowerIcon(UINT pixels, ULONGLONG& generation, std::vector<BYTE>& data);
HTHEME OpenTaskbarTrayTheme(UINT dpi, bool light);
bool UseTaskbarClockRatio(const LOGFONTW& font);
HRESULT LoadTaskbarTrayMetrics(UINT dpi, bool light, TaskbarTrayMetrics& metrics);
HRESULT LoadTaskbarOverflowMetrics(TaskbarOverflowMetrics& metrics);
HRESULT ReadTaskbarChevronPixels(UINT dpi, bool light, SIZE& size, std::vector<BYTE>& pixels);
