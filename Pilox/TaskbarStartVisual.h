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
#include <windows.foundation.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Composition.h>
#include <string>
#include <winrt/Windows.UI.Xaml.h>
#include "TaskbarButton.h"
#include <array>
#include "TaskbarModel.h"
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <memory>
#include <vector>

/// Native animated Start-button visual interfaces.
MIDL_INTERFACE("84100919-9E15-5106-9647-9654EDE335DE")
INativeAnimatedVisual : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_RootVisual(IInspectable * *value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Size(winrt::Windows::Foundation::Numerics::float2* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Duration(ABI::Windows::Foundation::TimeSpan* value) = 0;
};

MIDL_INTERFACE("57AF690E-B331-5462-8CC6-C529A5DA4123")
INativeAnimatedVisualSource : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE TryCreateAnimatedVisual(IInspectable * compositor,
        IInspectable * *diagnostics, INativeAnimatedVisual * *visual) = 0;
};

MIDL_INTERFACE("1A3B53A7-A8FE-59A1-B544-43A4D9C81EF2")
INativeAnimatedVisualSource2 : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Markers(IInspectable * *value) = 0;
};

/// Owns and animates the native Start-button composition visual.
class TaskbarStartVisual {

public:
    void Open(const winrt::Windows::UI::Composition::Compositor& compositor, bool light);
    void Close();
    void Resize(float width, float height, float scale, float left = 0, float top = 0);
    void SetState(bool hovered, bool pressed, bool active);
    winrt::Windows::UI::Composition::Visual Root() const;
    winrt::Windows::Foundation::Numerics::float2 Size() const;
    std::wstring State() const;

private:
    winrt::Windows::UI::Composition::Compositor compositor{ nullptr };
    winrt::Windows::UI::Composition::Visual root{ nullptr };
    winrt::Windows::UI::Composition::LinearEasingFunction easing{ nullptr };
    winrt::Windows::Foundation::Collections::IMapView<winrt::hstring, double> markers{ nullptr };
    winrt::com_ptr<INativeAnimatedVisualSource> source;
    winrt::com_ptr<INativeAnimatedVisual> visual;
    winrt::Windows::Foundation::Numerics::float2 size{};
    ABI::Windows::Foundation::TimeSpan duration{};
    std::wstring state;

    void Animate(const wchar_t* target);
};

MIDL_INTERFACE("BF7F8865-7B79-5354-9788-C21E523591EA")
INativeAnimatedVisualPlayer : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Diagnostics(IInspectable * *value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Duration(ABI::Windows::Foundation::TimeSpan* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Source(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Source(IInspectable* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_FallbackContent(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_FallbackContent(IInspectable* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AutoPlay(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_AutoPlay(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsAnimatedVisualLoaded(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsPlaying(boolean* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PlaybackRate(double* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_PlaybackRate(double value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ProgressObject(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Stretch(INT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Stretch(INT32 value) = 0;
    virtual HRESULT STDMETHODCALLTYPE Pause() = 0;
    virtual HRESULT STDMETHODCALLTYPE PlayAsync(double from, double to, boolean looped,
        ABI::Windows::Foundation::IAsyncAction** action) = 0;
    virtual HRESULT STDMETHODCALLTYPE Resume() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProgress(double value) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop() = 0;
};

MIDL_INTERFACE("A4ADBA25-A34C-5D7A-BD40-61E0DDCA1298")
INativeAnimatedVisualPlayerStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AutoPlayProperty(IInspectable * *value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DiagnosticsProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DurationProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_FallbackContentProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsAnimatedVisualLoadedProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsPlayingProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PlaybackRateProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_SourceProperty(IInspectable** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_StretchProperty(IInspectable** value) = 0;
};

/// Draws the Start-button composition background using the native palette and interaction state.
class TaskbarStartBackground {

public:
    void Open(const winrt::Windows::UI::Composition::Compositor& compositor, bool light);
    void Close();
    void Resize(float width, float height, float left, float top, float scale);
    void SetState(bool hovered, bool pressed, bool active);
    winrt::Windows::UI::Composition::Visual Root() const;

private:
    winrt::Windows::UI::Composition::Compositor compositor{ nullptr };
    winrt::Windows::UI::Composition::ContainerVisual root{ nullptr };
    winrt::Windows::UI::Composition::SpriteVisual fill{ nullptr };
    winrt::Windows::UI::Composition::CompositionColorBrush brush{ nullptr };
    std::array<winrt::Windows::UI::Composition::SpriteVisual, 4> edges{ nullptr, nullptr, nullptr, nullptr };
    TaskbarButtonPalette palette;
    TaskbarAnimationSettings animation;
    bool light = false;
    bool transparent = true;
    bool accent = false;
    bool highContrast = false;
    bool hovered = false;
    bool pressed = false;
    bool active = false;
    bool initialized = false;
};

/// Tracks and restores the Start-button icon alignment.
class TaskbarStartIconAlignment : public std::enable_shared_from_this<TaskbarStartIconAlignment> {

public:
    TaskbarStartIconAlignment(const winrt::Windows::UI::Xaml::FrameworkElement& icon,
        const winrt::Windows::UI::Xaml::UIElement& button);
    winrt::Windows::UI::Xaml::Media::Transform GetTransform() const;
    void Attach();
    HRESULT Detach();
    void Refresh();
    void Update();

private:
    winrt::Windows::UI::Xaml::FrameworkElement icon{ nullptr };
    winrt::Windows::UI::Xaml::UIElement button{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Panel panel{ nullptr };
    winrt::Windows::UI::Xaml::Controls::Grid replacement{ nullptr };
    winrt::Windows::UI::Composition::Visual nativeVisual{ nullptr };
    winrt::Windows::UI::Composition::ContainerVisual layer{ nullptr };
    winrt::Windows::UI::Xaml::Media::TranslateTransform adjustment{ nullptr };
    winrt::Windows::UI::Xaml::Media::TransformGroup transform{ nullptr };
    winrt::com_ptr<INativeAnimatedVisualPlayer> player;
    TaskbarStartVisual animation;
    TaskbarStartBackground background;
    std::vector<TaskbarVisualStateSubscription> stateEvents;
    winrt::event_token layoutToken{};
    winrt::Windows::UI::Xaml::ElementTheme theme = winrt::Windows::UI::Xaml::ElementTheme::Default;
    bool originalVisible = true;
    bool attached = false;
    HRESULT error = S_OK;

    void BuildAnimatedIcon();
    void SubscribeVisualStates();
    void UpdateState();
    void OnStateChanged(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments);
    void OnStateChanging(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::UI::Xaml::VisualStateChangedEventArgs& arguments);
    void OnLayoutUpdated(const winrt::Windows::Foundation::IInspectable& sender,
        const winrt::Windows::Foundation::IInspectable& arguments);
};

/// Lookup of the native animated-visual playback property.
HRESULT GetAnimatedVisualPlayingProperty(winrt::Windows::UI::Xaml::DependencyProperty& property);
