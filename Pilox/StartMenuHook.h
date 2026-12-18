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
 * Last modified for version 1.4.2.0
 */

#pragma once

#include <windows.h>
#undef GetCurrentTime
#include <string_view>
#include <winrt/Windows.UI.Xaml.h>
#include <inspectable.h>

/// Forward declaration of the native XAML scroll viewer.
namespace winrt::Windows::UI::Xaml::Controls {
    struct ScrollViewer;
}

/// Native Start-menu settings, scrolling, experience and resource interfaces.
MIDL_INTERFACE("EE807266-A2DB-4C9A-A1B4-970D33F99C91")
IStartGlobalProperties : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_FullScreenMode(BOOLEAN * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_FullScreenMode(BOOLEAN value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HideAppList(BOOLEAN * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HideAppList(BOOLEAN value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HideRecentList(BOOLEAN * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HideRecentList(BOOLEAN value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_HideFrequentList(BOOLEAN * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_HideFrequentList(BOOLEAN value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_StartMenuRelativeHeightPixels(UINT * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_StartMenuRelativeHeightPixels(UINT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PlacesInitialized(BOOLEAN * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_PlacesInitialized(BOOLEAN value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_PlacesInitializedVersion(UINT * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_PlacesInitializedVersion(UINT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetVisiblePlaces(void** places) = 0;
};

MIDL_INTERFACE("2C670963-F8A9-4BBB-9ADF-683A3A89537E")
IStartGlobalPropertiesFactory : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Create(IInspectable * context, IInspectable * *result) = 0;
};

MIDL_INTERFACE("19094806-E26D-445F-9BF2-273B8E96E33E")
IScrollViewerPrivate : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_IsInDirectManipulation(boolean * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ArePointerWheelEventsIgnored(boolean * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_ArePointerWheelEventsIgnored(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsRequestBringIntoViewIgnored(boolean * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IsRequestBringIntoViewIgnored(boolean value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_IsInActiveDirectManipulation(boolean * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE DisableOverpan() = 0;
    virtual HRESULT STDMETHODCALLTYPE EnableOverpan() = 0;
};

MIDL_INTERFACE("4C4D0C66-5BD5-FD8C-617F-3C7778F46BB6")
IStartExperience : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE ProcessBackgroundImage(IInspectable * image, int mode,
        INT64* result) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_WaitableExplorerProcessHandle(UINT64 * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE PromoteAppsToTopOfFrequentList(IInspectable * apps) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_GlobalAnimationRequested(IUnknown * handler, INT64 * token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_GlobalAnimationRequested(INT64 token) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_ShellModeChanged(IUnknown * handler, INT64 * token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_ShellModeChanged(INT64 token) = 0;
};

MIDL_INTERFACE("FB2E3E59-B442-4B5B-9128-2319BF8DE3B0")
IStartExperienceStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE GetForCurrentView(IStartExperience * *result) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetIfNoCurrentView(IStartExperience * *result) = 0;
};

MIDL_INTERFACE("4A8EAC58-B652-459D-8DE1-239471E8B22B")
IStartResourceManagerStatics : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE GetResourceManagerForSystemProfile(IInspectable * *manager) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentResourceManagerForSystemProfile(IInspectable * *manager) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCurrentResourceManagerState(DWORD * state) = 0;
};

MIDL_INTERFACE("8C25E859-1042-4DA0-9232-BF2AA8FF3726")
IStartResourceManagerExtension : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE LoadPriFileForSystemUse(PCWSTR path) = 0;
};

/// Describes a native Start-menu parser value without owning its byte buffer.
struct StartMenuParserBuffer {
    UINT count;
    UINT type;
    const BYTE* bytes;
};

/// Start-menu module pattern matching, memory writes and import hooks.
BYTE* FindStartMenuPattern(HMODULE module, const char* section, std::string_view pattern);
HRESULT WriteStartMenuMemory(void* destination, const void* source, SIZE_T size);
HRESULT ReplaceStartMenuImport(HMODULE module, const char* name, void* replacement);
BYTE* StartMenuCallTarget(BYTE* instruction);

/// Start-menu scrolling, scrollbar and visible-place configuration.
HRESULT UpdateStartMenuScrolling(const winrt::Windows::UI::Xaml::DependencyObject& root, bool disableSmooth);

HRESULT ScrollStartMenuViewer(const winrt::Windows::UI::Xaml::Controls::ScrollViewer& viewer, int delta,
    bool horizontal, UINT units, bool& handled);

HRESULT PrepareStartMenuScrolling(const winrt::Windows::UI::Xaml::Window& window);
HRESULT PrepareStartMenuScrollBars(bool alwaysVisible);
HRESULT PrepareStartMenuPlaces(bool showSettingsIcon);

HRESULT ReadStartAppearanceFlags(DWORD& flags);
