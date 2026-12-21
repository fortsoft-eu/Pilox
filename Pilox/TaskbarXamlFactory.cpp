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
#include "TaskbarXamlFactory.h"
#include "TaskbarConnection.h"
#include <new>
#include "TaskbarStartVisual.h"
#include <cstdio>
#include <memory>
#include <exception>
#include <winrt/Windows.UI.Xaml.h>
#include <cwchar>
#include <vector>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <wrl/client.h>

/// WinRT imaging, storage and XAML types used by taskbar diagnostics.
using winrt::Windows::Foundation::IReference;
using winrt::Windows::Graphics::Imaging::BitmapAlphaMode;
using winrt::Windows::Graphics::Imaging::BitmapEncoder;
using winrt::Windows::Graphics::Imaging::BitmapPixelFormat;
using winrt::Windows::Storage::CreationCollisionOption;
using winrt::Windows::Storage::FileAccessMode;
using winrt::Windows::Storage::StorageFile;
using winrt::Windows::Storage::StorageFolder;
using winrt::Windows::Storage::Streams::DataReader;
using winrt::Windows::Storage::Streams::IBuffer;
using winrt::Windows::Storage::Streams::IRandomAccessStream;
using winrt::Windows::UI::Xaml::Controls::Border;
using winrt::Windows::UI::Xaml::Controls::Control;
using winrt::Windows::UI::Xaml::Controls::Grid;
using winrt::Windows::UI::Xaml::Controls::Primitives::LayoutInformation;
using winrt::Windows::UI::Xaml::Controls::Primitives::RangeBase;
using winrt::Windows::UI::Xaml::Controls::TextBlock;
using winrt::Windows::UI::Xaml::CornerRadius;
using winrt::Windows::UI::Xaml::DependencyObject;
using winrt::Windows::UI::Xaml::DependencyProperty;
using winrt::Windows::UI::Xaml::FrameworkElement;
using winrt::Windows::UI::Xaml::Media::Imaging::RenderTargetBitmap;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;
using winrt::Windows::UI::Xaml::Shapes::Shape;
using winrt::Windows::UI::Xaml::Thickness;
using winrt::Windows::UI::Xaml::VisualState;
using winrt::Windows::UI::Xaml::VisualStateGroup;
using winrt::Windows::UI::Xaml::VisualStateManager;

/// Inspectable values and an owned native file stream.
using InspectableValue = winrt::Windows::Foundation::IInspectable;
using FileStream = std::unique_ptr<FILE, decltype(&fclose)>;

/// Live COM objects exposed by the taskbar diagnostics module.
LONG TaskbarXamlObjectCount = 0;

/// Native attachment owns no reference after its watcher has stopped.
static std::mutex nativeStylerLock;
static TaskbarXamlStyler* nativeStyler = nullptr;

/// Attaches on the native taskbar thread without registering a retained diagnostics object.
extern "C" __declspec(dllexport) LRESULT CALLBACK PiloxTaskbarHook(int code, WPARAM wParam, LPARAM lParam) {
    TaskbarModuleLock lifetime;
    if (code >= 0) {
        const CWPSTRUCT* message = reinterpret_cast<const CWPSTRUCT*>(lParam);
        UINT attach = RegisterWindowMessageW(TaskbarAttachMessage);
        if (message->message == attach) {
            HRESULT result = S_OK;
            try {
                std::lock_guard<std::mutex> guard(nativeStylerLock);
                if (nativeStyler) {
                    result = nativeStyler->TrackNativeThread(GetCurrentThreadId());
                } else {
                    TaskbarXamlStyler* styler = new TaskbarXamlStyler;
                    result = styler->StartNative(static_cast<DWORD>(message->wParam));
                    styler->Release();
                }
            } catch (...) {
                result = winrt::to_hresult();
            }
            SetPropW(message->hwnd, TaskbarAttachResult,
                reinterpret_cast<HANDLE>(static_cast<INT_PTR>(result) + 1));
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

/// Returns the WinRT runtime class name used to describe a diagnostic property value.
static std::wstring ValueType(const InspectableValue& value) {
    if (!value) {
        return L"null";
    }
    winrt::hstring name = winrt::get_class_name(value);
    return std::wstring(name);
}

/// Describes a dependency property's value, local value, binding and supported typed contents.
static std::wstring Describe(const FrameworkElement& element, const DependencyProperty& property,
        const wchar_t* name) {
    InspectableValue local = element.ReadLocalValue(property);
    InspectableValue value = element.GetValue(property);
    InspectableValue unset = DependencyProperty::UnsetValue();
    bool sameIdentity = false;
    if (local && unset) {
        winrt::com_ptr<::IUnknown> localIdentity = local.as<::IUnknown>();
        winrt::com_ptr<::IUnknown> unsetIdentity = unset.as<::IUnknown>();
        sameIdentity = localIdentity == unsetIdentity;
    }
    std::wstring result = name;
    result += L" local=" + ValueType(local) + L" value=" + ValueType(value);
    result += local == unset ? L" unsetPointer=1" : L" unsetPointer=0";
    result += sameIdentity ? L" unsetIdentity=1" : L" unsetIdentity=0";
    result += element.GetBindingExpression(property) ? L" binding=1" : L" binding=0";
    if (property == FrameworkElement::MarginProperty() || property == Control::PaddingProperty()) {
        result += local.try_as<IReference<Thickness>>() ? L" typedLocal=1" : L" typedLocal=0";
    }
    if (property == Border::CornerRadiusProperty()) {
        result += local.try_as<IReference<CornerRadius>>() ? L" typedLocal=1" : L" typedLocal=0";
    }
    IReference<Thickness> inset = value.try_as<IReference<Thickness>>();
    if (inset) {
        Thickness margin = inset.Value();
        result += L" inset=" + std::to_wstring(margin.Left) + L"," + std::to_wstring(margin.Top);
        result += L"," + std::to_wstring(margin.Right) + L"," + std::to_wstring(margin.Bottom);
    }
    IReference<double> number = value.try_as<IReference<double>>();
    if (number) {
        result += L" number=" + std::to_wstring(number.Value());
    }
    return result + L"; ";
}

/// Checks the element's ancestors for native tray text-icon content.
static bool IsTrayGlyph(const FrameworkElement& element) {
    DependencyObject current = element;
    for (int depth = 0; current && depth < 8; ++depth) {
        if (winrt::get_class_name(current) == L"SystemTray.TextIconContent") {
            return true;
        }
        current = VisualTreeHelper::GetParent(current);
    }
    return false;
}

/// Collects native layout and property information for the requested XAML diagnostic element.
static std::wstring InspectTaskbarMetrics(IUnknown* site, InstanceHandle handle) {
    try {
        Microsoft::WRL::ComPtr<IXamlDiagnostics> diagnostics;
        winrt::check_hresult(site->QueryInterface(IID_PPV_ARGS(&diagnostics)));
        InspectableValue value{ nullptr };
        winrt::check_hresult(diagnostics->GetIInspectableFromHandle(handle,
            reinterpret_cast<::IInspectable**>(winrt::put_abi(value))));
        FrameworkElement element = value.try_as<FrameworkElement>();
        if (!element) {
            return L"";
        }
        std::wstring result = L"Actual=" + std::to_wstring(element.ActualWidth()) + L",";
        result += std::to_wstring(element.ActualHeight());
        result += L" visibility=" + std::to_wstring(static_cast<int>(element.Visibility()));
        result += L" opacity=" + std::to_wstring(element.Opacity());
        winrt::Windows::UI::Xaml::UIElement parent =
            VisualTreeHelper::GetParent(element).try_as<winrt::Windows::UI::Xaml::UIElement>();
        if (parent) {
            winrt::Windows::Foundation::Point origin{};
            winrt::Windows::UI::Xaml::Media::GeneralTransform transform = element.TransformToVisual(parent);
            winrt::Windows::Foundation::Point position = transform.TransformPoint(origin);
            result += L" position=" + std::to_wstring(position.X) + L"," + std::to_wstring(position.Y);
        }
        winrt::Windows::Foundation::Rect slot = LayoutInformation::GetLayoutSlot(element);
        result += L" slot=" + std::to_wstring(slot.X) + L"," + std::to_wstring(slot.Y);
        result += L"," + std::to_wstring(slot.Width) + L"," + std::to_wstring(slot.Height);
        result += L" theme=" + std::to_wstring(static_cast<int>(element.ActualTheme()));
        winrt::Windows::UI::Xaml::Media::RectangleGeometry clip =
            element.Clip().try_as<winrt::Windows::UI::Xaml::Media::RectangleGeometry>();
        if (clip) {
            winrt::Windows::Foundation::Rect bounds = clip.Rect();
            result += L" clip=" + std::to_wstring(bounds.X) + L"," + std::to_wstring(bounds.Y);
            result += L"," + std::to_wstring(bounds.Width) + L"," + std::to_wstring(bounds.Height);
        } else {
            result += element.Clip() ? L" clip=other" : L" clip=null";
        }
        winrt::Windows::UI::Xaml::Media::TransformGroup transform =
            element.RenderTransform().try_as<winrt::Windows::UI::Xaml::Media::TransformGroup>();
        if (transform) {
            winrt::Windows::UI::Xaml::Media::Matrix matrix = transform.Value();
            result += L" matrix=" + std::to_wstring(matrix.M11) + L"," + std::to_wstring(matrix.M22);
            result += L"," + std::to_wstring(matrix.OffsetX) + L"," + std::to_wstring(matrix.OffsetY);
        }
        result += L"; ";
        if (IsTrayGlyph(element)) {
            result += L"GlyphModel=" + ValueType(element.DataContext()) + L"; ";
        }
        for (const VisualStateGroup& group : VisualStateManager::GetVisualStateGroups(element)) {
            VisualState current = group.CurrentState();
            result += L"State[" + std::wstring(group.Name()) + L"]=";
            result += current ? std::wstring(current.Name()) : L"none";
            result += L" available=";
            for (const VisualState& state : group.States()) {
                result += std::wstring(state.Name()) + L",";
            }
            result += L"; ";
        }
        result += Describe(element, FrameworkElement::HeightProperty(), L"Height");
        result += Describe(element, FrameworkElement::MinHeightProperty(), L"MinHeight");
        result += Describe(element, FrameworkElement::WidthProperty(), L"Width");
        result += Describe(element, FrameworkElement::MinWidthProperty(), L"MinWidth");
        result += Describe(element, FrameworkElement::MarginProperty(), L"Margin");
        result += L"Column=" + std::to_wstring(Grid::GetColumn(element));
        result += L" span=" + std::to_wstring(Grid::GetColumnSpan(element)) + L"; ";
        Grid grid = element.try_as<Grid>();
        if (grid) {
            result += Describe(element, Grid::PaddingProperty(), L"GridPadding");
            for (const winrt::Windows::UI::Xaml::Controls::ColumnDefinition& column
                    : grid.ColumnDefinitions()) {
                result += L"ColumnWidth=" + std::to_wstring(column.ActualWidth()) + L"; ";
            }
        }
        Border border = element.try_as<Border>();
        if (border) {
            result += Describe(element, Border::CornerRadiusProperty(), L"CornerRadius");
        }
        Control control = element.try_as<Control>();
        if (control) {
            result += L"FocusState=" + std::to_wstring(static_cast<int>(control.FocusState())) + L"; ";
            result += L"SystemFocus=" + std::to_wstring(control.UseSystemFocusVisuals()) + L"; ";
            result += Describe(element, Control::PaddingProperty(), L"Padding");
            result += L"ControlFont=" + std::wstring(control.FontFamily().Source());
            result += L"," + std::to_wstring(control.FontSize());
            result += L"," + std::to_wstring(control.FontWeight().Weight) + L"; ";
        }
        winrt::Windows::UI::Xaml::Controls::Image picture =
            element.try_as<winrt::Windows::UI::Xaml::Controls::Image>();
        if (picture) {
            winrt::Windows::UI::Xaml::Media::ImageSource source = picture.Source();
            result += L"ImageSource=" + ValueType(source) + L"; ";
            winrt::Windows::UI::Xaml::Media::Imaging::BitmapSource bitmap =
                source.try_as<winrt::Windows::UI::Xaml::Media::Imaging::BitmapSource>();
            if (bitmap) {
                result += L"SourcePixels=" + std::to_wstring(bitmap.PixelWidth()) + L",";
                result += std::to_wstring(bitmap.PixelHeight()) + L"; ";
            }
        }
        winrt::com_ptr<INativeAnimatedVisualPlayer> player = element.try_as<INativeAnimatedVisualPlayer>();
        if (player) {
            boolean playing = false;
            HRESULT animationResult = player->get_IsPlaying(&playing);
            winrt::Windows::UI::Xaml::DependencyProperty playingProperty{ nullptr };
            HRESULT factoryResult = GetAnimatedVisualPlayingProperty(playingProperty);
            result += L"AnimatedPlayer=" + std::to_wstring(animationResult);
            result += L",playing=" + std::to_wstring(playing);
            result += L",factory=" + std::to_wstring(factoryResult) + L"; ";
        }
        RangeBase range = element.try_as<RangeBase>();
        if (range) {
            result += L"Range=" + std::to_wstring(range.Minimum()) + L",";
            result += std::to_wstring(range.Maximum()) + L"," + std::to_wstring(range.Value()) + L"; ";
        }
        TextBlock label = element.try_as<TextBlock>();
        if (label) {
            result += Describe(element, TextBlock::FontFamilyProperty(), L"FontFamily");
            result += Describe(element, TextBlock::FontSizeProperty(), L"FontSize");
            if (IsTrayGlyph(element) && label.Text().size() <= 8) {
                result += L"GlyphCodes=";
                for (wchar_t character : label.Text()) {
                    wchar_t code[16]{};
                    swprintf_s(code, L"%04X,", static_cast<unsigned>(character));
                    result += code;
                }
                result += L"; ";
            }
            result += L"TextFont=" + std::wstring(label.FontFamily().Source());
            result += L"," + std::to_wstring(label.FontSize());
            result += L"," + std::to_wstring(label.FontWeight().Weight) + L"; ";
            winrt::Windows::Foundation::Point baseline{ 0, static_cast<float>(label.BaselineOffset()) };
            baseline = label.TransformToVisual(nullptr).TransformPoint(baseline);
            result += L"BaselineRootY=" + std::to_wstring(baseline.Y) + L"; ";
        }
        Shape shape = element.try_as<Shape>();
        if (shape) {
            SolidColorBrush fill = shape.Fill().try_as<SolidColorBrush>();
            if (fill) {
                winrt::Windows::UI::Color color = fill.Color();
                wchar_t description[64]{};
                swprintf_s(description, L"Fill=#%02X%02X%02X%02X; ", color.A, color.R, color.G, color.B);
                result += description;
            }
        }
        return result;
    } catch (const winrt::hresult_error& error) {
        wchar_t message[256]{};
        swprintf_s(message, L"Inspection 0x%08X %.160s", static_cast<unsigned>(error.code().value),
            error.message().c_str());
        OutputDebugStringW(message);
        return message;
    }
}

/// Retains the module while a native hook callback or asynchronous render is executing.
TaskbarModuleLock::TaskbarModuleLock() {
    InterlockedIncrement(&TaskbarXamlObjectCount);
}

/// Releases the callback or render module lock after its resources have been destroyed.
TaskbarModuleLock::~TaskbarModuleLock() {
    InterlockedDecrement(&TaskbarXamlObjectCount);
}

/// Returns the requested supported COM class factory from the shell hook module.
_Use_decl_annotations_ STDAPI DllGetClassObject(REFCLSID clsid, REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (clsid != TaskbarXamlProbeClass && clsid != TaskbarXamlStylerClass) {
        return CLASS_E_CLASSNOTAVAILABLE;
    }
    TaskbarXamlFactory* factory = new (std::nothrow) TaskbarXamlFactory(clsid == TaskbarXamlStylerClass);
    if (!factory) {
        return E_OUTOFMEMORY;
    }
    HRESULT result = factory->QueryInterface(iid, object);
    factory->Release();
    return result;
}

/// Reports whether COM objects or server locks still require the shell hook module.
_Use_decl_annotations_ STDAPI DllCanUnloadNow() {
    if (InterlockedCompareExchange(&TaskbarXamlObjectCount, 0, 0) == 0 && winrt::get_module_lock() == 0) {
        return S_OK;
    }
    return S_FALSE;
}

/// Records the factory role and increments the shell module's COM object count.
TaskbarXamlFactory::TaskbarXamlFactory(bool suppliedStyle) : style(suppliedStyle) {
    InterlockedIncrement(&TaskbarXamlObjectCount);
}

/// Decrements the shell module's COM object count after factory destruction.
TaskbarXamlFactory::~TaskbarXamlFactory() {
    InterlockedDecrement(&TaskbarXamlObjectCount);
}

/// Returns a supported factory COM interface and retains the returned object.
HRESULT STDMETHODCALLTYPE TaskbarXamlFactory::QueryInterface(REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (iid != IID_IUnknown && iid != IID_IClassFactory) {
        return E_NOINTERFACE;
    }
    *object = static_cast<IClassFactory*>(this);
    AddRef();
    return S_OK;
}

/// Atomically retains the factory object.
ULONG STDMETHODCALLTYPE TaskbarXamlFactory::AddRef() {
    return InterlockedIncrement(&references);
}

/// Atomically releases the factory and deletes it after its final reference.
ULONG STDMETHODCALLTYPE TaskbarXamlFactory::Release() {
    LONG remaining = InterlockedDecrement(&references);
    if (!remaining) {
        delete this;
    }
    return remaining;
}

/// Creates the requested taskbar diagnostic probe or styler COM object.
HRESULT STDMETHODCALLTYPE TaskbarXamlFactory::CreateInstance(IUnknown* outer, REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (outer) {
        return CLASS_E_NOAGGREGATION;
    }
    IObjectWithSite* probe = nullptr;
    if (style) {
        probe = new (std::nothrow) TaskbarXamlStyler;
    } else {
        probe = new (std::nothrow) TaskbarXamlProbe;
    }
    if (!probe) {
        return E_OUTOFMEMORY;
    }
    HRESULT result = probe->QueryInterface(iid, object);
    probe->Release();
    return result;
}

/// Updates the shell module's server-lock reference count.
HRESULT STDMETHODCALLTYPE TaskbarXamlFactory::LockServer(BOOL lock) {
    if (lock) {
        InterlockedIncrement(&TaskbarXamlObjectCount);
    } else {
        InterlockedDecrement(&TaskbarXamlObjectCount);
    }
    return S_OK;
}

/// Builds the output path used by a taskbar diagnostic snapshot.
static HRESULT SnapshotPath(IXamlDiagnostics* diagnostics, std::wstring& path) {
    BSTR value = nullptr;
    HRESULT result = diagnostics->GetInitializationData(&value);
    if (FAILED(result)) {
        return result;
    }
    try {
        path.assign(value ? value : L"", SysStringLen(value));
    } catch (const std::bad_alloc&) {
        SysFreeString(value);
        return E_OUTOFMEMORY;
    }
    SysFreeString(value);
    if (path.empty()) {
        return E_INVALIDARG;
    }
    return S_OK;
}

/// Escapes or normalizes a text field for the taskbar diagnostic output.
static std::wstring FieldText(const std::wstring& value) {
    std::wstring result;
    for (wchar_t character : value) {
        if (character == L'\t' || character == L'\n' || character == L'\r') {
            result += L' ';
        } else {
            result += character;
        }
    }
    return result;
}

/// Writes a line of taskbar diagnostic output to the selected file.
static HRESULT WriteLine(FILE* stream, const std::wstring& value) {
    int length = static_cast<int>(value.size());
    int count = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.data(), length, nullptr, 0, nullptr,
        nullptr);
    if (!count) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    std::string encoded(static_cast<size_t>(count), '\0');
    if (!WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value.data(), length, encoded.data(), count,
            nullptr, nullptr)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (fwrite(encoded.data(), 1, encoded.size(), stream) == encoded.size()) {
        return S_OK;
    }
    return STG_E_WRITEFAULT;
}

/// Initializes a taskbar probe and increments the module's COM object count.
TaskbarXamlProbe::TaskbarXamlProbe() {
    InterlockedIncrement(&TaskbarXamlObjectCount);
}

/// Releases probe resources and decrements the module's COM object count.
TaskbarXamlProbe::~TaskbarXamlProbe() {
    InterlockedDecrement(&TaskbarXamlObjectCount);
}

/// Returns a supported probe COM interface and retains the returned object.
HRESULT STDMETHODCALLTYPE TaskbarXamlProbe::QueryInterface(REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (iid == IID_IUnknown || iid == __uuidof(IObjectWithSite)) {
        *object = static_cast<IObjectWithSite*>(this);
    } else if (iid == __uuidof(IAgileObject)) {
        *object = static_cast<IAgileObject*>(this);
    } else if (iid == __uuidof(IVisualTreeServiceCallback) || iid == __uuidof(IVisualTreeServiceCallback2)) {
        *object = static_cast<IVisualTreeServiceCallback2*>(this);
    } else {
        return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
}

/// Atomically retains the diagnostic probe.
ULONG STDMETHODCALLTYPE TaskbarXamlProbe::AddRef() {
    return InterlockedIncrement(&references);
}

/// Atomically releases the probe and deletes it after its final reference.
ULONG STDMETHODCALLTYPE TaskbarXamlProbe::Release() {
    LONG remaining = InterlockedDecrement(&references);
    if (!remaining) {
        delete this;
    }
    return remaining;
}

/// Collects native XAML element information for the requested diagnostic capture.
HRESULT TaskbarXamlProbe::Capture(IUnknown* suppliedSite) {
    Microsoft::WRL::ComPtr<IXamlDiagnostics> diagnostics;
    HRESULT result = suppliedSite->QueryInterface(IID_PPV_ARGS(&diagnostics));
    if (FAILED(result)) {
        return result;
    }
    std::wstring path;
    result = SnapshotPath(diagnostics.Get(), path);
    if (FAILED(result)) {
        return result;
    }
    if (path.starts_with(L"capture:")) {
        reportCompletion = true;
        path.erase(0, 8);
    }
    if (path.starts_with(L"identity:")) {
        return ReportTaskbarModuleIdentity(path.c_str() + 9);
    }
    if (path.starts_with(L"start-animation:")) {
        verifyStartAnimation = true;
        path.erase(0, 16);
    }
    if (path.starts_with(L"overflow:")) {
        renderOverflow = true;
        path.erase(0, 9);
    }
    size_t separator = path.find(L'|');
    if (separator != std::wstring::npos) {
        size_t ownerSeparator = path.find(L'|', separator + 1);
        if (ownerSeparator == std::wstring::npos) {
            return E_INVALIDARG;
        }
        renderPath = path.substr(separator + 1, ownerSeparator - separator - 1);
        wchar_t* end = nullptr;
        renderOwner = wcstoul(path.c_str() + ownerSeparator + 1, &end, 10);
        if (!renderOwner || !end || *end || renderPath.empty() && !reportCompletion) {
            return E_INVALIDARG;
        }
        path.resize(separator);
    }
    snapshotPath = path;
    Microsoft::WRL::ComPtr<IVisualTreeService> tree;
    result = suppliedSite->QueryInterface(IID_PPV_ARGS(&tree));
    if (FAILED(result)) {
        return result;
    }
    result = tree->AdviseVisualTreeChange(this);
    if (FAILED(result)) {
        return result;
    }
    HRESULT detached = tree->UnadviseVisualTreeChange(this);
    if (FAILED(detached)) {
        OutputDebugStringW(L"Pilox taskbar snapshot: UnadviseVisualTreeChange failed.\n");
        return detached;
    }
    HRESULT written = WriteSnapshot(path);
    if (SUCCEEDED(written) && verifyStartAnimation) {
        return startAnimationResult;
    }
    return written;
}

/// Connects the probe to its native XAML diagnostic site.
HRESULT STDMETHODCALLTYPE TaskbarXamlProbe::SetSite(IUnknown* suppliedSite) {
    site = suppliedSite;
    if (!suppliedSite) {
        return S_OK;
    }
    HRESULT result = S_OK;
    try {
        result = Capture(suppliedSite);
    } catch (const std::bad_alloc&) {
        result = E_OUTOFMEMORY;
    } catch (const std::exception& error) {
        OutputDebugStringA("Pilox taskbar snapshot failed: ");
        OutputDebugStringA(error.what());
        result = E_FAIL;
    }
    return CompleteSnapshot(result);
}

/// Completes the queued diagnostic snapshot and publishes its result.
HRESULT TaskbarXamlProbe::CompleteSnapshot(HRESULT result) {
    if (!reportCompletion) {
        return result;
    }
    if (snapshotPath.empty() || !renderOwner) {
        return E_INVALIDARG;
    }
    std::wstring statusPath = snapshotPath + L".status";
    HANDLE file = CreateFileW(statusPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        if (!WriteFile(file, &result, sizeof(result), &written, nullptr) || written != sizeof(result)) {
            result = HRESULT_FROM_WIN32(ERROR_WRITE_FAULT);
        }
        CloseHandle(file);
    } else {
        result = HRESULT_FROM_WIN32(GetLastError());
        OutputDebugStringW(L"Pilox could not write its taskbar snapshot completion status.\n");
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.Snapshot.%lu", renderOwner);
    HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    if (!ready) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (!SetEvent(ready)) {
        result = HRESULT_FROM_WIN32(GetLastError());
    }
    CloseHandle(ready);
    return result;
}

/// Returns the requested COM interface from the probe's retained diagnostic site.
HRESULT STDMETHODCALLTYPE TaskbarXamlProbe::GetSite(REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (site) {
        return site->QueryInterface(iid, object);
    }
    return E_FAIL;
}

/// Captures the requested native taskbar visual into an image.
void TaskbarXamlProbe::CaptureImage(InstanceHandle handle) const {
    Microsoft::WRL::ComPtr<IXamlDiagnostics> diagnostics;
    winrt::check_hresult(site.As(&diagnostics));
    InspectableValue value{ nullptr };
    winrt::check_hresult(diagnostics->GetIInspectableFromHandle(handle,
        reinterpret_cast<::IInspectable**>(winrt::put_abi(value))));
    winrt::Windows::UI::Xaml::FrameworkElement root = value.as<winrt::Windows::UI::Xaml::FrameworkElement>();
    if (!renderOverflow) {
        root = winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(root)
            .as<winrt::Windows::UI::Xaml::FrameworkElement>();
    }
    RenderTaskbar(root, renderPath, renderOwner);
}

/// Checks the captured native Start visual's animation state.
void TaskbarXamlProbe::VerifyStartAnimation(InstanceHandle handle, TaskbarXamlNode& node) {
    Microsoft::WRL::ComPtr<IXamlDiagnostics> diagnostics;
    winrt::check_hresult(site.As(&diagnostics));
    InspectableValue value{ nullptr };
    winrt::check_hresult(diagnostics->GetIInspectableFromHandle(handle,
        reinterpret_cast<::IInspectable**>(winrt::put_abi(value))));
    winrt::Windows::UI::Xaml::DependencyObject parent =
        value.as<winrt::Windows::UI::Xaml::DependencyObject>();
    bool start = false;
    for (int depth = 0; parent && depth < 12; ++depth) {
        winrt::Windows::UI::Xaml::FrameworkElement framework =
            parent.try_as<winrt::Windows::UI::Xaml::FrameworkElement>();
        if (framework && framework.Name() == L"LaunchListButton") {
            start = true;
            break;
        }
        parent = winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(parent);
    }
    if (!start) {
        return;
    }
    startAnimationTested = true;
    winrt::com_ptr<INativeAnimatedVisualPlayer> player = value.as<INativeAnimatedVisualPlayer>();
    Microsoft::WRL::ComPtr<ABI::Windows::Foundation::IAsyncAction> action;
    startAnimationResult = player->PlayAsync(0.0, 1.0, false, &action);
    boolean playing = false;
    if (SUCCEEDED(startAnimationResult)) {
        startAnimationResult = player->get_IsPlaying(&playing);
    }
    if (playing) {
        HRESULT stopped = player->Stop();
        startAnimationResult = FAILED(stopped) ? stopped : E_FAIL;
    }
    wchar_t message[128]{};
    swprintf_s(message, L"StartAnimationTest=0x%08X,playingAfter=%u; ",
        static_cast<unsigned>(startAnimationResult), static_cast<unsigned>(playing));
    node.metrics += message;
}

/// Records relevant visual-tree changes observed by the diagnostic probe.
HRESULT STDMETHODCALLTYPE TaskbarXamlProbe::OnVisualTreeChange(ParentChildRelation relation,
        VisualElement element, VisualMutationType mutation) {
    if (mutation != VisualMutationType::Add) {
        return S_OK;
    }
    try {
        TaskbarXamlNode node;
        node.parent = relation.Parent;
        node.handle = element.Handle;
        node.type.assign(element.Type ? element.Type : L"", SysStringLen(element.Type));
        node.name.assign(element.Name ? element.Name : L"", SysStringLen(element.Name));
        if (node.type.starts_with(L"Taskbar.")
                || node.type.starts_with(L"SystemTray.")
                || node.type == L"Windows.UI.Xaml.Controls.Border"
                || node.type == L"Windows.UI.Xaml.Controls.StackPanel"
                || node.type == L"Windows.UI.Xaml.Controls.TextBlock"
                || node.type == L"Windows.UI.Xaml.Controls.Grid"
                || node.type == L"Windows.UI.Xaml.Controls.Canvas"
                || node.type == L"Windows.UI.Xaml.Shapes.Rectangle"
                || node.name == L"BackgroundElement"
                || node.name == L"LabelControl"
                || node.name == L"Icon"
                || node.name == L"DefaultIcon"
                || node.name == L"RunningIndicator"
                || node.name == L"IconPanel"
                || node.name == L"ProgressIndicator") {
            node.metrics = site ? InspectTaskbarMetrics(site.Get(), element.Handle) : L"";
        }
        if (verifyStartAnimation
                && !startAnimationTested
                && node.name == L"Icon"
                && node.type == L"Microsoft.UI.Xaml.Controls.AnimatedVisualPlayer") {
            VerifyStartAnimation(element.Handle, node);
        }
        const wchar_t* renderType = renderOverflow
            ? L"SystemTray.NotificationAreaOverflow"
            : L"Taskbar.TaskbarFrame";
        if (!renderPath.empty() && !renderRequested && node.type == renderType) {
            renderRequested = true;
            CaptureImage(element.Handle);
        }
        std::lock_guard<std::mutex> guard(nodeLock);
        if (nodes.size() >= 20000) {
            return HRESULT_FROM_WIN32(ERROR_BUFFER_OVERFLOW);
        }
        nodes.push_back(std::move(node));
        return S_OK;
    } catch (const std::bad_alloc&) {
        return E_OUTOFMEMORY;
    } catch (const winrt::hresult_error& error) {
        OutputDebugStringW(error.message().c_str());
        return error.code();
    } catch (const std::exception& error) {
        OutputDebugStringA("Pilox taskbar node capture failed: ");
        OutputDebugStringA(error.what());
        return E_FAIL;
    }
}

/// Records native element-state changes observed by the diagnostic probe.
HRESULT STDMETHODCALLTYPE TaskbarXamlProbe::OnElementStateChanged(InstanceHandle element,
        VisualElementState state, LPCWSTR context) {
    UNREFERENCED_PARAMETER(element);
    UNREFERENCED_PARAMETER(state);
    UNREFERENCED_PARAMETER(context);
    return S_OK;
}

/// Writes the probe's recorded XAML nodes and measurements to the snapshot file.
HRESULT TaskbarXamlProbe::WriteSnapshot(const std::wstring& path) {
    FILE* opened = nullptr;
    errno_t error = _wfopen_s(&opened, path.c_str(), L"wbx");
    if (error || !opened) {
        return STG_E_ACCESSDENIED;
    }
    FileStream stream(opened, fclose);
    HRESULT result = WriteLine(stream.get(), L"parent\thandle\ttype\tname\tmetrics\r\n");
    std::lock_guard<std::mutex> guard(nodeLock);
    for (const TaskbarXamlNode& node : nodes) {
        if (FAILED(result)) {
            return result;
        }
        std::wstring line = std::to_wstring(node.parent) + L"\t" + std::to_wstring(node.handle) + L"\t"
            + FieldText(node.type) + L"\t" + FieldText(node.name) + L"\t" + FieldText(node.metrics) + L"\r\n";
        result = WriteLine(stream.get(), line);
    }
    if (SUCCEEDED(result) && fflush(stream.get()) != 0) {
        result = STG_E_WRITEFAULT;
    }
    return result;
}

/// Refreshes native geometry before the connected taskbar session applies layout changes.
static HRESULT RefreshNativeGeometry() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    DWORD processId = 0;
    GetWindowThreadProcessId(taskbar, &processId);
    if (processId != GetCurrentProcessId()) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE);
    }
    DWORD_PTR reply = 0;
    SetLastError(ERROR_SUCCESS);
    if (!SendMessageTimeoutW(taskbar, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0,
            SMTO_ABORTIFHUNG, 2000, &reply)) {
        DWORD error = GetLastError();
        return HRESULT_FROM_WIN32(error ? error : ERROR_TIMEOUT);
    }
    return S_OK;
}

/// Checks whether a native XAML element is relevant to the taskbar styling session.
static bool StyleCandidate(const std::wstring& type, const std::wstring& name) {
    return type == L"Taskbar.TaskbarFrame"
        || type == L"SystemTray.SystemTrayFrame"
        || type == L"Taskbar.TaskListButton"
        || type == L"Taskbar.TaskItemThumbnailView"
        || type == L"Taskbar.TaskItemThumbnailList"
        || type == L"Taskbar.TaskItemThumbnailScrollableList"
        || type == L"Taskbar.FlyoutFrame"
        || type == L"Windows.UI.Xaml.Controls.FontIcon"
        || name == L"CloseButton"
        || name == L"LaunchListButton"
        || name == L"ExperienceToggleButtonRootPanel"
        || name == L"BackgroundFill"
        || name == L"BackgroundElement"
        || name == L"BackgroundStroke"
        || name == L"ScreenEdgeStroke"
        || name == L"InnerTextBlock"
        || name == L"Icon"
        || name == L"DefaultIcon"
        || name == L"LabelControl"
        || name == L"IconPanel"
        || name == L"RunningIndicator"
        || name == L"TimeInnerTextBlock"
        || name == L"OverflowRootGrid"
        || name == L"OverflowItemsControl"
        || name == L"OverflowFlyoutBackgroundBorder"
        || type == L"SystemTray.NotifyIconView"
        || type == L"SystemTray.ImageIconContent"
        || type == L"Windows.UI.Xaml.Controls.WrapGrid"
        || type == L"Windows.UI.Xaml.Controls.Border"
        || type == L"Windows.UI.Xaml.Controls.Grid"
        || type == L"Windows.UI.Xaml.Controls.TextBlock"
        || type == L"Windows.UI.Xaml.Controls.Image"
        || type == L"Microsoft.UI.Xaml.Controls.AnimatedVisualPlayer";
}

/// Initializes the taskbar styler and increments the module's COM object count.
TaskbarXamlStyler::TaskbarXamlStyler() {
    InterlockedIncrement(&TaskbarXamlObjectCount);
}

/// Releases styler resources and decrements the module's COM object count.
TaskbarXamlStyler::~TaskbarXamlStyler() {
    ReleaseSession();
    if (status) {
        UnmapViewOfFile(status);
    }
    CloseHandle(statusMapping);
    CloseHandle(owner);
    CloseHandle(applicationOwner);
    CloseHandle(refresh);
    CloseHandle(explorerChange);
    CloseHandle(initialized);
    CloseHandle(activeSession);
    CloseHandle(stop);
    CloseHandle(ready);
    CloseHandle(done);
    if (log != INVALID_HANDLE_VALUE) {
        CloseHandle(log);
    }
    InterlockedDecrement(&TaskbarXamlObjectCount);
}

/// Returns a supported styler COM interface and retains the returned object.
HRESULT STDMETHODCALLTYPE TaskbarXamlStyler::QueryInterface(REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (iid == IID_IUnknown || iid == __uuidof(IObjectWithSite)) {
        *object = static_cast<IObjectWithSite*>(this);
    } else if (iid == __uuidof(IAgileObject)) {
        *object = static_cast<IAgileObject*>(this);
    } else if (iid == __uuidof(IVisualTreeServiceCallback) || iid == __uuidof(IVisualTreeServiceCallback2)) {
        *object = static_cast<IVisualTreeServiceCallback2*>(this);
    } else {
        return E_NOINTERFACE;
    }
    AddRef();
    return S_OK;
}

/// Atomically retains the taskbar styler.
ULONG STDMETHODCALLTYPE TaskbarXamlStyler::AddRef() {
    return InterlockedIncrement(&references);
}

/// Atomically releases the styler and deletes it after its final reference.
ULONG STDMETHODCALLTYPE TaskbarXamlStyler::Release() {
    LONG remaining = InterlockedDecrement(&references);
    if (!remaining) {
        delete this;
    }
    return remaining;
}

/// Writes a taskbar-styler operation and its result to diagnostics.
void TaskbarXamlStyler::Log(const wchar_t* operation, HRESULT result, size_t count) {
    if (FAILED(result) && status) {
        InterlockedCompareExchange(&status->error, result, S_OK);
        if (stop) {
            SetEvent(stop);
        }
    }
    wchar_t message[256]{};
    swprintf_s(message, L"%.180s: 0x%08lX; count=%zu\r\n", operation, result, count);
    OutputDebugStringW(message);
    std::lock_guard<std::mutex> guard(logLock);
    if (log != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        DWORD bytes = static_cast<DWORD>(wcslen(message) * sizeof(wchar_t));
        if (!WriteFile(log, message, bytes, &written, nullptr) || written != bytes) {
            OutputDebugStringW(L"Pilox taskbar could not write the diagnostic log.\n");
        }
    }
}

/// Finds the taskbar UI session associated with the selected native dispatcher or thread.
std::shared_ptr<TaskbarUiSession> TaskbarXamlStyler::FindSession(DWORD threadId) {
    std::lock_guard<std::mutex> guard(sessionLock);
    std::map<DWORD, std::shared_ptr<TaskbarUiSession>>::iterator found = sessions.find(threadId);
    if (found == sessions.end()) {
        return nullptr;
    }
    return found->second;
}

/// Returns or creates the UI session associated with the selected native element.
std::shared_ptr<TaskbarUiSession> TaskbarXamlStyler::GetSession(const FrameworkElement& element) {
    DWORD threadId = GetCurrentThreadId();
    std::lock_guard<std::mutex> guard(sessionLock);
    std::map<DWORD, std::shared_ptr<TaskbarUiSession>>::iterator found = sessions.find(threadId);
    if (found != sessions.end()) {
        return found->second;
    }
    bool access = element.Dispatcher().HasThreadAccess();
    Log(access ? L"Callback has UI access" : L"Callback lacks UI access", S_OK, threadId);
    std::shared_ptr<TaskbarUiSession> session = std::make_shared<TaskbarUiSession>(element.Dispatcher());
    sessions.emplace(threadId, session);
    Log(L"Queue native tray initialization", session->QueueTrayInitialization());
    return session;
}

/// Copies retained UI-session references while holding the session-state lock.
std::vector<std::shared_ptr<TaskbarUiSession>> TaskbarXamlStyler::CopySessions() {
    std::lock_guard<std::mutex> guard(sessionLock);
    std::vector<std::shared_ptr<TaskbarUiSession>> result;
    for (const std::pair<const DWORD, std::shared_ptr<TaskbarUiSession>>& entry : sessions) {
        result.push_back(entry.second);
    }
    return result;
}

/// Reads legacy diagnostics data without changing the native attachment protocol.
HRESULT TaskbarXamlStyler::ReadInitialization(DWORD& processId) {
    BSTR data = nullptr;
    HRESULT result = diagnostics->GetInitializationData(&data);
    if (FAILED(result)) {
        return result;
    }
    std::wstring parameters;
    try {
        parameters.assign(data ? data : L"", SysStringLen(data));
    } catch (const std::bad_alloc&) {
        SysFreeString(data);
        return E_OUTOFMEMORY;
    }
    SysFreeString(data);
    wchar_t* end = nullptr;
    processId = wcstoul(parameters.c_str(), &end, 10);
    if (!processId || !end || *end != L'|') {
        return E_INVALIDARG;
    }
    if (end[1]) {
        log = CreateFileW(end + 1, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, CREATE_NEW,
            FILE_ATTRIBUTE_NORMAL, nullptr);
        if (log == INVALID_HANDLE_VALUE) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    return S_OK;
}

/// Initializes the styler without a permanently retained XAML diagnostics site.
HRESULT TaskbarXamlStyler::StartNative(DWORD worker) {
    if (!worker) {
        return E_INVALIDARG;
    }
    nativeWorker = worker;
    nativeStyler = this;
    HRESULT result = Connect(nullptr);
    if (FAILED(result) && !watcherStarted) {
        nativeStyler = nullptr;
    }
    return result;
}

/// Includes an additional taskbar UI thread in native element observation.
HRESULT TaskbarXamlStyler::TrackNativeThread(DWORD threadId) {
    if (stopping.load()) {
        return HRESULT_FROM_WIN32(ERROR_BUSY);
    }
    if (status && (status->features & ShellFeatureTaskbar)) {
        return nativeMetrics.AddElementThread(threadId);
    }
    return S_OK;
}

/// Opens the controller-supplied shared status and synchronization objects.
HRESULT TaskbarXamlStyler::InitializeControl() {
    DWORD processId = nativeWorker;
    if (!processId) {
        HRESULT result = ReadInitialization(processId);
        if (FAILED(result)) {
            return result;
        }
    }
    owner = OpenProcess(SYNCHRONIZE, FALSE, processId);
    if (!owner) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Stop", processId);
    stop = OpenEventW(SYNCHRONIZE | EVENT_MODIFY_STATE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Ready", processId);
    ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Done", processId);
    done = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Refresh", processId);
    refresh = OpenEventW(SYNCHRONIZE, FALSE, name);
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Explorer", processId);
    explorerChange = OpenEventW(SYNCHRONIZE, FALSE, name);
    if (!stop || !ready || !done || !refresh || !explorerChange) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    swprintf_s(name, L"Local\\Pilox.Taskbar.%lu.Status", processId);
    statusMapping = OpenFileMappingW(FILE_MAP_ALL_ACCESS, FALSE, name);
    if (!statusMapping) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    status = static_cast<TaskbarStyleStatus*>(MapViewOfFile(statusMapping, FILE_MAP_ALL_ACCESS,
        0, 0, sizeof(TaskbarStyleStatus)));
    if (!status) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (status->version != TaskbarProtocolVersion || status->size != sizeof(TaskbarStyleStatus)) {
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    DWORD ownerId = status->ownerProcess ? status->ownerProcess : processId;
    applicationOwner = OpenProcess(SYNCHRONIZE, FALSE, ownerId);
    if (!applicationOwner) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    initialized = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (initialized) {
        return S_OK;
    }
    return HRESULT_FROM_WIN32(GetLastError());
}

/// Retains the selected UI session while excluding concurrent session removal.
HRESULT TaskbarXamlStyler::AcquireSession() {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.Active.%lu", GetCurrentProcessId());
    activeSession = CreateSemaphoreW(nullptr, 1, 1, name);
    if (!activeSession) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    DWORD wait = WaitForSingleObject(activeSession, 5000);
    if (wait != WAIT_OBJECT_0) {
        return HRESULT_FROM_WIN32(wait == WAIT_TIMEOUT ? ERROR_BUSY : GetLastError());
    }
    sessionHeld = true;
    return S_OK;
}

/// Releases a UI-session acquisition held during a native callback.
void TaskbarXamlStyler::ReleaseSession() {
    if (sessionHeld) {
        if (!ReleaseSemaphore(activeSession, 1, nullptr)) {
            Log(L"Release active taskbar session", HRESULT_FROM_WIN32(GetLastError()));
        }
        sessionHeld = false;
    }
}

/// Initializes native hooks and controller monitoring for the requested shell features.
HRESULT TaskbarXamlStyler::Initialize(IUnknown* suppliedSite) {
    HRESULT result = S_OK;
    if (suppliedSite) {
        result = suppliedSite->QueryInterface(IID_PPV_ARGS(&diagnostics));
        if (SUCCEEDED(result)) {
            result = suppliedSite->QueryInterface(IID_PPV_ARGS(&tree));
        }
    }
    if (SUCCEEDED(result)) {
        result = InitializeControl();
    }
    if (FAILED(result)) {
        return result;
    }
    if (WaitForSingleObject(stop, 0) != WAIT_TIMEOUT
            || WaitForSingleObject(applicationOwner, 0) != WAIT_TIMEOUT) {
        return HRESULT_FROM_WIN32(ERROR_CANCELLED);
    }
    result = AcquireSession();
    if (FAILED(result)) {
        return result;
    }
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(WatchOwner), &watcherModule)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    AddRef();
    HANDLE worker = CreateThread(nullptr, 0, WatchOwner, this, 0, nullptr);
    if (!worker) {
        result = HRESULT_FROM_WIN32(GetLastError());
        Release();
        FreeLibrary(watcherModule);
        watcherModule = nullptr;
        return result;
    }
    watcherStarted = true;
    CloseHandle(worker);
    if (status->nativeMetrics) {
        result = nativeMetrics.Start(GetModuleHandleW(L"Taskbar.View.dll"), status->targets,
            GetModuleHandleW(L"SystemTray.dll"), PrepareThumbnail, this,
            (status->features & ShellFeatureModernVolume) == 0);
        Log(L"Start native metrics", result);
        if (FAILED(result)) {
            return result;
        }
        status->frameBefore = nativeMetrics.FrameBefore();
        status->frameActive = nativeMetrics.FrameSize(0);
    }
    bool menusEnabled = InterlockedCompareExchange(&status->explorerRequested, 0, 0) != 0;
    result = explorerMenus.Start(menusEnabled);
    if (SUCCEEDED(result)) {
        result = UpdateExplorerMenus();
    }
    if (FAILED(result)) {
        return result;
    }
    if (!(status->features & ShellFeatureTaskbar)) {
        return S_OK;
    }
    if (nativeWorker) {
        result = nativeMetrics.WatchElements(InspectNativeElement, this);
        Log(L"Observe native taskbar elements", result);
        return result;
    }
    result = tree->AdviseVisualTreeChange(this);
    advised = SUCCEEDED(result);
    Log(L"Advise", result, CopySessions().size());
    if (SUCCEEDED(result)) {
        result = InterlockedCompareExchange(&status->error, S_OK, S_OK);
    }
    return result;
}

/// Connects the styler to its native XAML diagnostic site.
HRESULT STDMETHODCALLTYPE TaskbarXamlStyler::SetSite(IUnknown* suppliedSite) {
    site = suppliedSite;
    if (!suppliedSite) {
        if (stop && !SetEvent(stop)) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
        return S_OK;
    }
    return Connect(suppliedSite);
}

/// Publishes initialization success or failure to the lifetime watcher.
HRESULT TaskbarXamlStyler::Connect(IUnknown* suppliedSite) {
    HRESULT result = S_OK;
    try {
        result = Initialize(suppliedSite);
    } catch (const winrt::hresult_error& error) {
        result = error.code();
    } catch (const std::bad_alloc&) {
        result = E_OUTOFMEMORY;
    } catch (const std::exception& error) {
        OutputDebugStringA(error.what());
        result = E_FAIL;
    } catch (...) {
        result = winrt::to_hresult();
    }
    initializationResult.store(result);
    if (FAILED(result)) {
        Log(L"Initialize", result);
        if (!watcherStarted) {
            ReleaseSession();
        }
    }
    if (initialized) {
        SetEvent(initialized);
    }
    return result;
}

/// Returns the requested COM interface from the styler's retained diagnostic site.
HRESULT STDMETHODCALLTYPE TaskbarXamlStyler::GetSite(REFIID iid, void** object) {
    if (!object) {
        return E_POINTER;
    }
    *object = nullptr;
    if (site) {
        return site->QueryInterface(iid, object);
    }
    return E_FAIL;
}

/// Applies the existing style rules to newly observed elements and their visual children.
HRESULT TaskbarXamlStyler::InspectElement(const FrameworkElement& element, bool revisit) {
    std::shared_ptr<TaskbarUiSession> session = GetSession(element);
    HRESULT observed = session->ObserveNative(element);
    if (FAILED(observed) || observed == S_FALSE && !revisit) {
        return observed;
    }
    std::wstring type(winrt::get_class_name(element));
    std::wstring name(element.Name());
    if (observed == S_OK && StyleCandidate(type, name)) {
        winrt::com_ptr<IUnknown> identity = element.as<IUnknown>();
        InstanceHandle handle = reinterpret_cast<InstanceHandle>(identity.get());
        HRESULT result = session->Apply(handle, type, name, element);
        if (FAILED(result)) {
            return result;
        }
    }
    int count = VisualTreeHelper::GetChildrenCount(element);
    for (int index = 0; index < count; ++index) {
        FrameworkElement child = VisualTreeHelper::GetChild(element, index).try_as<FrameworkElement>();
        if (child) {
            HRESULT result = InspectElement(child, revisit);
            if (FAILED(result)) {
                return result;
            }
        }
    }
    return S_OK;
}

/// Inspects native layout on its owning UI thread without retaining a diagnostics site.
HRESULT TaskbarXamlStyler::InspectNativeElement(void* context, IUnknown* value, bool prepareOverflow) {
    TaskbarXamlStyler* styler = static_cast<TaskbarXamlStyler*>(context);
    if (styler->stopping.load()) {
        return S_FALSE;
    }
    try {
        winrt::com_ptr<IUnknown> object;
        object.copy_from(value);
        FrameworkElement element = object.try_as<FrameworkElement>();
        if (!element) {
            return S_FALSE;
        }
        if (prepareOverflow) {
            if (winrt::get_class_name(element) != L"SystemTray.NotificationAreaOverflow") {
                return S_FALSE;
            }
            element.as<Control>().ApplyTemplate();
        }
        HRESULT result = styler->InspectElement(element, prepareOverflow);
        DependencyObject parent = result == S_OK ? VisualTreeHelper::GetParent(element) : nullptr;
        while (parent) {
            FrameworkElement framework = parent.try_as<FrameworkElement>();
            if (framework) {
                result = styler->InspectElement(framework);
                if (result != S_OK) {
                    break;
                }
            }
            parent = VisualTreeHelper::GetParent(parent);
        }
        if (SUCCEEDED(result) && prepareOverflow) {
            std::shared_ptr<TaskbarUiSession> session = styler->FindSession(GetCurrentThreadId());
            result = session ? session->FlushPending(element) : E_UNEXPECTED;
        }
        if (FAILED(result)) {
            styler->Log(L"Inspect native taskbar layout", result);
        }
        return result;
    } catch (...) {
        HRESULT result = winrt::to_hresult();
        styler->Log(L"Inspect native taskbar element", result);
        return result;
    }
}

/// Queues supported native element additions and removes styles for deleted elements.
HRESULT STDMETHODCALLTYPE TaskbarXamlStyler::OnVisualTreeChange(ParentChildRelation relation,
        VisualElement element, VisualMutationType mutation) {
    UNREFERENCED_PARAMETER(relation);
    try {
        if (stopping.load()) {
            return S_OK;
        }
        DWORD threadId = GetCurrentThreadId();
        if (mutation == VisualMutationType::Remove) {
            std::shared_ptr<TaskbarUiSession> session = FindSession(threadId);
            HRESULT result = session ? session->Remove(element.Handle) : S_OK;
            if (FAILED(result)) {
                Log(L"Restore removed taskbar element", result);
            }
            return result;
        }
        std::wstring type(element.Type ? element.Type : L"", SysStringLen(element.Type));
        std::wstring name(element.Name ? element.Name : L"", SysStringLen(element.Name));
        if (!StyleCandidate(type, name)) {
            return S_OK;
        }
        InspectableValue value{ nullptr };
        HRESULT result = diagnostics->GetIInspectableFromHandle(element.Handle,
            reinterpret_cast<::IInspectable**>(winrt::put_abi(value)));
        if (FAILED(result)) {
            Log(L"Get element", result);
            return result;
        }
        FrameworkElement framework = value.try_as<FrameworkElement>();
        if (!framework) {
            return S_OK;
        }
        std::shared_ptr<TaskbarUiSession> session = GetSession(framework);
        result = session->Apply(element.Handle, type, name, value);
        Log(type.c_str(), result, session->Count());
        return result;
    } catch (const winrt::hresult_error& error) {
        Log(L"Tree callback", error.code());
        return error.code();
    } catch (const std::bad_alloc&) {
        Log(L"Tree callback", E_OUTOFMEMORY);
        return E_OUTOFMEMORY;
    }
}

/// Processes native element-state changes relevant to the active style sessions.
HRESULT STDMETHODCALLTYPE TaskbarXamlStyler::OnElementStateChanged(InstanceHandle element,
        VisualElementState state, LPCWSTR context) {
    UNREFERENCED_PARAMETER(element);
    UNREFERENCED_PARAMETER(state);
    UNREFERENCED_PARAMETER(context);
    return S_OK;
}

/// Prepares thumbnail geometry before the native flyout animation begins.
HRESULT TaskbarXamlStyler::PrepareThumbnail(void* parameter, const FrameworkElement& frame) {
    TaskbarXamlStyler* styler = static_cast<TaskbarXamlStyler*>(parameter);
    if (styler->stopping.load()) {
        return S_FALSE;
    }
    std::shared_ptr<TaskbarUiSession> session = styler->FindSession(GetCurrentThreadId());
    if (!session) {
        return S_FALSE;
    }
    HRESULT result = session->FlushPending(frame);
    styler->Log(L"Prepare thumbnail before display", result, session->Count());
    return result;
}

/// Completes pending session changes and publishes native taskbar validation results.
HRESULT TaskbarXamlStyler::CompleteApply() {
    std::vector<std::shared_ptr<TaskbarUiSession>> pending = CopySessions();
    for (const std::shared_ptr<TaskbarUiSession>& session : pending) {
        HRESULT result = session->WaitForApply();
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}

/// Stops controller monitoring, restores UI sessions and removes owned native hooks.
void TaskbarXamlStyler::Shutdown() {
    stopping.store(true);
    nativeMetrics.SuspendElements();
    InterlockedExchange(&status->active, 0);
    HRESULT result = S_OK;
    HRESULT restoreResult = S_OK;
    std::vector<std::shared_ptr<TaskbarUiSession>> pending = CopySessions();
    for (const std::shared_ptr<TaskbarUiSession>& session : pending) {
        result = session->QueueRestore();
        Log(L"Queue restore", result);
    }
    for (const std::shared_ptr<TaskbarUiSession>& session : pending) {
        result = session->WaitForRestore();
        Log(L"Restore", result, session->Count());
        if (FAILED(result)) {
            Log(session->Diagnostic(), result);
        }
        if (FAILED(result) && SUCCEEDED(restoreResult)) {
            restoreResult = result;
        }
    }
    result = explorerMenus.Stop();
    Log(L"Stop Explorer context menus", result);
    if (FAILED(result) && SUCCEEDED(restoreResult)) {
        restoreResult = result;
    }
    if (status->nativeMetrics || nativeWorker) {
        result = nativeMetrics.Stop();
        if (FAILED(result)) {
            Log(L"Remove native hooks before releasing the module", result);
            do {
                Sleep(100);
                result = nativeMetrics.Stop();
            } while (FAILED(result));
        }
        for (size_t index = 0; index < ARRAYSIZE(status->popups); ++index) {
            status->popups[index] = nativeMetrics.PopupStatus(index);
        }
        status->frameRestored = nativeMetrics.FrameRestored();
        Log(L"Stop native metrics", result);
        if (FAILED(result) && SUCCEEDED(restoreResult)) {
            restoreResult = result;
        }
    }
    InterlockedExchange(&status->restoreResult, restoreResult);
    if (advised) {
        result = tree->UnadviseVisualTreeChange(this);
        Log(L"Unadvise", result);
    }
    if (status->nativeMetrics) {
        result = RefreshNativeGeometry();
        Log(L"Restore native geometry", result);
        if (FAILED(result) && SUCCEEDED(restoreResult)) {
            restoreResult = result;
            InterlockedExchange(&status->restoreResult, restoreResult);
        }
    }
    ReleaseSession();
    SetEvent(done);
}

/// Updates Explorer-menu integration from the controller's shared feature state.
HRESULT TaskbarXamlStyler::UpdateExplorerMenus() {
    bool enabled = InterlockedCompareExchange(&status->explorerRequested, 0, 0) != 0;
    HRESULT result = explorerMenus.SetEnabled(enabled);
    Log(L"Update Explorer context menus", result);
    if (SUCCEEDED(result)) {
        InterlockedExchange(&status->explorerActive, enabled ? 1 : 0);
    }
    return result;
}

/// Waits for owner, Explorer or control changes and coordinates shell-feature shutdown.
DWORD WINAPI TaskbarXamlStyler::WatchOwner(void* parameter) {
    TaskbarXamlStyler* styler = static_cast<TaskbarXamlStyler*>(parameter);
    HMODULE module = styler->watcherModule;
    HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    WaitForSingleObject(styler->initialized, INFINITE);
    if (FAILED(comResult)) {
        styler->Log(L"Initialize owner watcher COM", comResult);
    }
    if (SUCCEEDED(styler->initializationResult.load())) {
        HRESULT completed = styler->CompleteApply();
        styler->Log(L"Complete initial taskbar layout", completed);
        if (FAILED(completed)) {
            for (const std::shared_ptr<TaskbarUiSession>& session : styler->CopySessions()) {
                styler->Log(session->Diagnostic(), completed);
            }
        }
        if (SUCCEEDED(completed) && styler->status->nativeMetrics) {
            completed = RefreshNativeGeometry();
            styler->Log(L"Apply native geometry", completed);
        }
        if (SUCCEEDED(completed)) {
            completed = styler->CompleteApply();
            styler->Log(L"Complete native taskbar layout", completed);
        }
        if (SUCCEEDED(completed)) {
            InterlockedExchange(&styler->status->active, 1);
            SetEvent(styler->ready);
        }
        HANDLE handles[]{
            styler->owner,
            styler->stop,
            styler->applicationOwner,
            styler->refresh,
            styler->explorerChange
        };
        while (true) {
            DWORD result = WaitForMultipleObjects(ARRAYSIZE(handles), handles, FALSE, INFINITE);
            if (result == WAIT_OBJECT_0 + 4) {
                styler->UpdateExplorerMenus();
                continue;
            }
            if (result != WAIT_OBJECT_0 + 3) {
                HRESULT waitResult = result == WAIT_FAILED ? HRESULT_FROM_WIN32(GetLastError()) : S_OK;
                styler->Log(L"Owner stopped", waitResult);
                break;
            }
            std::vector<std::shared_ptr<TaskbarUiSession>> pending = styler->CopySessions();
            for (const std::shared_ptr<TaskbarUiSession>& session : pending) {
                styler->Log(L"Refresh caption font", session->QueueFontRefresh());
            }
        }
    } else {
        styler->Log(L"Rolling back failed initialization", styler->initializationResult.load());
    }
    while (true) {
        try {
            styler->Shutdown();
            break;
        } catch (...) {
            HRESULT error = winrt::to_hresult();
            styler->Log(L"Shutdown exception; retrying owned-state restoration", error);
            InterlockedExchange(&styler->status->restoreResult, error);
            Sleep(100);
        }
    }
    if (styler->nativeWorker) {
        std::lock_guard<std::mutex> guard(nativeStylerLock);
        if (nativeStyler == styler) {
            nativeStyler = nullptr;
        }
    }
    styler->Release();
    if (SUCCEEDED(comResult)) {
        CoFreeUnusedLibrariesEx(0, 0);
    }
    while (InterlockedCompareExchange(&TaskbarXamlObjectCount, 0, 0)
            || winrt::get_module_lock() != 0) {
        Sleep(10);
        if (SUCCEEDED(comResult)) {
            CoFreeUnusedLibrariesEx(0, 0);
        }
    }
    if (SUCCEEDED(comResult)) {
        CoFreeUnusedLibrariesEx(0, 0);
        CoUninitialize();
    }
    FreeLibraryAndExitThread(module, 0);
}

/// Completes asynchronous bitmap rendering and signals the requesting connection.
static void CompleteRender(const std::wstring& path, HANDLE ready, HRESULT result) {
    std::wstring statusPath = path + L".status";
    HANDLE file = CreateFileW(statusPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    DWORD written = 0;
    if (file == INVALID_HANDLE_VALUE
            || !WriteFile(file, &result, sizeof(result), &written, nullptr)
            || written != sizeof(result)) {
        OutputDebugStringW(L"Pilox taskbar could not write the render completion status.\n");
    }
    if (file != INVALID_HANDLE_VALUE) {
        CloseHandle(file);
    }
    SetEvent(ready);
    CloseHandle(ready);
}

/// Writes the captured WinRT bitmap to the requested image file.
static winrt::fire_and_forget WriteTaskbarImage(FrameworkElement element, std::wstring path, HANDLE ready) {
    TaskbarModuleLock moduleLock;
    HRESULT result = S_OK;
    try {
        RenderTargetBitmap bitmap;
        co_await bitmap.RenderAsync(element);
        IBuffer buffer = co_await bitmap.GetPixelsAsync();
        size_t split = path.find_last_of(L"\\/");
        if (split == std::wstring::npos || !bitmap.PixelWidth() || !bitmap.PixelHeight()) {
            winrt::throw_hresult(E_INVALIDARG);
        }
        StorageFolder folder = co_await StorageFolder::GetFolderFromPathAsync(path.substr(0, split));
        StorageFile file = co_await folder.CreateFileAsync(path.substr(split + 1),
            CreationCollisionOption::FailIfExists);
        IRandomAccessStream stream = co_await file.OpenAsync(FileAccessMode::ReadWrite);
        BitmapEncoder encoder = co_await BitmapEncoder::CreateAsync(BitmapEncoder::PngEncoderId(), stream);
        DataReader reader = DataReader::FromBuffer(buffer);
        std::vector<uint8_t> pixels(buffer.Length());
        reader.ReadBytes(pixels);
        encoder.SetPixelData(BitmapPixelFormat::Bgra8, BitmapAlphaMode::Premultiplied, bitmap.PixelWidth(),
            bitmap.PixelHeight(), 96.0, 96.0, pixels);
        co_await encoder.FlushAsync();
        stream.Close();
    } catch (const winrt::hresult_error& error) {
        result = error.code();
        OutputDebugStringW(error.message().c_str());
    } catch (const std::bad_alloc&) {
        result = E_OUTOFMEMORY;
        OutputDebugStringW(L"Pilox taskbar rendering ran out of memory.\n");
    } catch (...) {
        result = winrt::to_hresult();
        OutputDebugStringW(L"Pilox taskbar rendering failed with an unexpected exception.\n");
    }
    CompleteRender(path, ready, result);
}

/// Renders the selected native taskbar visual and completes the capture request.
void RenderTaskbar(const FrameworkElement& element, const std::wstring& path, DWORD owner) {
    wchar_t name[96]{};
    swprintf_s(name, L"Local\\Pilox.Taskbar.Render.%lu", owner);
    HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, name);
    if (!ready) {
        winrt::throw_last_error();
    }
    WriteTaskbarImage(element, path, ready);
}
