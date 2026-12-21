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
#include "TaskbarNativeMetrics.h"
#include "TaskbarConnection.h"
#include "LegacyTray.h"
#include "TaskbarTray.h"
#include "TaskbarThumbnailStyling.h"
#include <array>
#include "MinHook/MinHook.h"
#include <cstring>
#include <cstdio>
#include <mutex>
#include <set>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include "TaskbarXamlFactory.h"

/// Native taskbar frame-size and flyout-animation entry points.
using ArrangeFunction = HRESULT(STDMETHODCALLTYPE*)
    (void* element, winrt::Windows::Foundation::Rect rectangle);
using FrameFunction = double(__cdecl*)(int size);
using MeasureFunction = HRESULT(STDMETHODCALLTYPE*)
    (IUnknown* element, winrt::Windows::Foundation::Size size);
using FlyoutEntranceFunction = void(__fastcall*)
    (void* instance, const winrt::Windows::UI::Xaml::UIElement& element);

/// Tray popup slots shared with the shell status protocol.
/// Measure and Arrange occupy slots 91 and 92 in the immutable Windows.UI.Xaml.IUIElement ABI.
constexpr size_t UIElementMeasureSlot = 91;
constexpr size_t UIElementArrangeSlot = 92;
constexpr size_t CurrentClock = 0;
constexpr size_t PreviousClock = 1;
constexpr size_t NetworkClick = 2;
constexpr size_t LanguageClick = 3;
constexpr size_t VolumeClick = 4;
constexpr size_t PowerClick = 5;
constexpr size_t TrayClickCount = 6;

/// Flyout-animation entry points and thumbnail preparation callback.
static FlyoutEntranceFunction entranceOriginal = nullptr;
static FlyoutEntranceFunction entranceEntry = nullptr;
static TaskbarPreviewPreparation previewPreparation = nullptr;
static void* previewContext = nullptr;
static ArrangeFunction arrangeOriginal = nullptr;
static ArrangeFunction arrangeEntry = nullptr;
static MeasureFunction measureOriginal = nullptr;
static MeasureFunction measureEntry = nullptr;
static TaskbarElementInspection elementInspection = nullptr;
static void* elementContext = nullptr;
static std::set<DWORD> elementThreads;
static std::recursive_mutex elementGate;
static thread_local bool inspectingElement = false;

/// Tray and thumbnail-hook activation and recursion state.
static bool trayHooksActive = false;
static bool previewHookActive = false;
static bool preparingPreview = false;

/// Tray hook storage and animation synchronization, in initialization order.
static std::mutex trayClickGate;
static std::array<TrayPopupHookState, TrayClickCount> trayClicks;
static std::recursive_mutex thumbnailAnimationGate;

/// Observes native layout while keeping the callback and its trampoline alive until return.
static HRESULT STDMETHODCALLTYPE ArrangeHook(void* element, winrt::Windows::Foundation::Rect rectangle) {
    TaskbarModuleLock lifetime;
    std::lock_guard<std::recursive_mutex> guard(elementGate);
    ArrangeFunction original = arrangeOriginal ? arrangeOriginal : arrangeEntry;
    HRESULT result = original(element, rectangle);
    bool inspectElement = SUCCEEDED(result)
        && elementInspection
        && !inspectingElement
        && elementThreads.contains(GetCurrentThreadId());
    if (inspectElement) {
        inspectingElement = true;
        elementInspection(elementContext, static_cast<IUnknown*>(element), false);
        inspectingElement = false;
    }
    return result;
}

/// Prepares cached notification-area content before Windows measures it for display.
static HRESULT STDMETHODCALLTYPE MeasureHook(IUnknown* element, winrt::Windows::Foundation::Size size) {
    TaskbarModuleLock lifetime;
    std::lock_guard<std::recursive_mutex> guard(elementGate);
    if (elementInspection && !inspectingElement && elementThreads.contains(GetCurrentThreadId())) {
        inspectingElement = true;
        elementInspection(elementContext, element, true);
        inspectingElement = false;
    }
    MeasureFunction original = measureOriginal ? measureOriginal : measureEntry;
    return original(element, size);
}

/// Prepares thumbnail animation under its synchronization gate before calling the original function.
static void __fastcall FlyoutEntranceHook(void* object, const winrt::Windows::UI::Xaml::UIElement& element) {
    TaskbarModuleLock lifetime;
    std::lock_guard<std::recursive_mutex> guard(thumbnailAnimationGate);
    try {
        winrt::Windows::UI::Xaml::FrameworkElement frame =
            element.try_as<winrt::Windows::UI::Xaml::FrameworkElement>();
        bool preparePreview = previewHookActive
            && previewPreparation
            && frame
            && frame.Name() == L"HoverFlyoutGrid"
            && IsTaskbarThumbnailElement(frame);
        if (preparePreview) {
            if (preparingPreview) {
                return;
            }
            preparingPreview = true;
            HRESULT result = previewPreparation(previewContext, frame);
            preparingPreview = false;
            if (result == S_OK) {
                return;
            }
        }
    } catch (const winrt::hresult_error& failure) {
        preparingPreview = false;
        OutputDebugStringW(L"Pilox thumbnail preparation before display failed: ");
        OutputDebugStringW(failure.message().c_str());
    } catch (const std::exception& failure) {
        preparingPreview = false;
        OutputDebugStringA("Pilox thumbnail preparation before display failed: ");
        OutputDebugStringA(failure.what());
    } catch (...) {
        preparingPreview = false;
        HRESULT result = winrt::to_hresult();
        wchar_t message[128]{};
        swprintf_s(message, L"Pilox thumbnail preparation before display failed: 0x%08lX\n", result);
        OutputDebugStringW(message);
    }
    FlyoutEntranceFunction original = entranceOriginal ? entranceOriginal : entranceEntry;
    if (original) {
        original(object, element);
    }
}

/// Returns the compact taskbar frame height of 30 device-independent pixels.
static double __cdecl FrameSizeHook(int size) {
    TaskbarModuleLock lifetime;
    UNREFERENCED_PARAMETER(size);
    return 30.0;
}

/// Returns the compact taskbar icon height of 16 device-independent pixels.
static double __cdecl IconInstanceHook(void* instance) {
    TaskbarModuleLock lifetime;
    UNREFERENCED_PARAMETER(instance);
    return 16.0;
}

/// Returns the compact icon height for the native taskbar-size query.
static double __cdecl IconEnumHook(int size) {
    TaskbarModuleLock lifetime;
    UNREFERENCED_PARAMETER(size);
    return 16.0;
}

/// Routes a hooked tray click to the configured popup or the original native handler.
static HRESULT DispatchTrayClick(size_t index, void* object, IInspectable* arguments) {
    std::lock_guard<std::mutex> guard(trayClickGate);
    TrayPopupHookState& hook = trayClicks[index];
    if (!trayHooksActive) {
        if (hook.entry) {
            return hook.entry(object, arguments);
        }
        return E_UNEXPECTED;
    }
    HWND owner = FindWindowW(L"Shell_TrayWnd", nullptr);
    TrayPopupPresenter presenter = ShowLegacyTrayClock;
    if (index == NetworkClick) {
        presenter = ShowLegacyNetworkConnections;
    } else if (index == LanguageClick) {
        presenter = ShowLegacyInputSwitcher;
    } else if (index == VolumeClick) {
        presenter = ShowLegacyTrayVolume;
    } else if (index == PowerClick) {
        presenter = ShowLegacyTrayBattery;
    }
    ++hook.status.calls;
    hook.status.threadId = GetCurrentThreadId();
    HRESULT result = index <= PreviousClock ? ConsumeLegacyClockPointer(arguments) : S_FALSE;
    if (result == S_FALSE) {
        result = RouteTrayPopupClick(owner, arguments, presenter);
    }
    hook.status.result = result;
    if (result == S_OK) {
        return S_OK;
    }
    if (FAILED(result)) {
        wchar_t message[128]{};
        swprintf_s(message, L"Pilox tray action %zu failed: 0x%08lX\n", index, result);
        OutputDebugStringW(message);
    }
    if (hook.original) {
        return hook.original(object, arguments);
    }
    return result;
}

/// Routes the current native clock click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE CurrentClockHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(CurrentClock, object, arguments);
}

/// Routes the earlier native clock click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE PreviousClockHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(PreviousClock, object, arguments);
}

/// Routes the native network-icon click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE NetworkClickHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(NetworkClick, object, arguments);
}

/// Routes the native language-icon click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE LanguageClickHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(LanguageClick, object, arguments);
}

/// Routes the native volume-icon click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE VolumeClickHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(VolumeClick, object, arguments);
}

/// Routes the native power-icon click through the tray-popup dispatcher.
static HRESULT STDMETHODCALLTYPE PowerClickHook(void* object, IInspectable* arguments) {
    TaskbarModuleLock lifetime;
    return DispatchTrayClick(PowerClick, object, arguments);
}

/// Stops owned native hooks and records a restoration failure.
TaskbarNativeMetrics::~TaskbarNativeMetrics() {
    HRESULT result = Stop();
    if (FAILED(result)) {
        OutputDebugStringW(L"Pilox native taskbar hooks failed to stop.\n");
    }
}

/// Checks the loaded module's symbol signature and age against the resolved hook targets.
bool TaskbarNativeMetrics::Matches(const TaskbarHookTargets& targets) const {
    TaskbarModuleIdentity identity;
    HRESULT result = ReadTaskbarModuleIdentity(module, identity);
    return SUCCEEDED(result) && identity.signature == targets.signature && identity.age == targets.age;
}

/// Validates and installs one native taskbar hook while preserving its original target.
HRESULT TaskbarNativeMetrics::Add(DWORD offset, void* replacement, HMODULE suppliedModule, void** original) {
    HMODULE target = suppliedModule ? suppliedModule : module;
    const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(target);
    const IMAGE_NT_HEADERS* image =
        reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const BYTE*>(target) + dos->e_lfanew);
    bool executable = false;
    const IMAGE_SECTION_HEADER* sections = IMAGE_FIRST_SECTION(image);
    for (WORD index = 0; index < image->FileHeader.NumberOfSections; ++index) {
        if (offset >= sections[index].VirtualAddress
                && offset - sections[index].VirtualAddress < sections[index].Misc.VirtualSize
                && (sections[index].Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0) {
            executable = true;
            break;
        }
    }
    if (!offset || !executable) {
        return E_INVALIDARG;
    }
    BYTE* address = reinterpret_cast<BYTE*>(target) + offset;
    MH_STATUS result = MH_CreateHook(address, replacement, original);
    if (result != MH_OK) {
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    hooks.push_back(address);
    return S_OK;
}

/// Prepares supported native tray-click hooks for the requested popup behavior.
HRESULT TaskbarNativeMetrics::PrepareTrayPopups(const TaskbarHookTargets& targets) {
    if (!trayModule) {
        return S_OK;
    }
    std::lock_guard<std::mutex> guard(trayClickGate);
    const std::array<DWORD, TrayClickCount> offsets{
        targets.clockCurrent,
        targets.clockPrevious,
        targets.networkClick,
        targets.languageClick,
        targets.volumeClick,
        targets.powerClick
    };
    const std::array<TrayClickFunction, TrayClickCount> replacements{
        CurrentClockHook,
        PreviousClockHook,
        NetworkClickHook,
        LanguageClickHook,
        VolumeClickHook,
        PowerClickHook
    };
    HRESULT result = S_OK;
    for (size_t index = 0; index < offsets.size() && SUCCEEDED(result); ++index) {
        trayClicks[index].original = nullptr;
        trayClicks[index].status = TrayPopupStatus{};
        if (offsets[index]) {
            void* original = nullptr;
            result = Add(offsets[index], reinterpret_cast<void*>(replacements[index]), trayModule, &original);
            if (SUCCEEDED(result)) {
                trayClicks[index].entry =
                    reinterpret_cast<TrayClickFunction>(reinterpret_cast<BYTE*>(trayModule) + offsets[index]);
                trayClicks[index].original = reinterpret_cast<TrayClickFunction>(original);
            }
        }
    }
    if (SUCCEEDED(result) && targets.powerClick) {
        TaskbarNotifyFunction entry = Shell_NotifyIconW;
        HMODULE notificationModule = nullptr;
        bool moduleFound = GetModuleHandleExW(
            GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(entry), &notificationModule) != FALSE;
        if (!moduleFound) {
            result = HRESULT_FROM_WIN32(GetLastError());
        } else {
            DWORD offset = static_cast<DWORD>(reinterpret_cast<const BYTE*>(entry)
                - reinterpret_cast<const BYTE*>(notificationModule));
            void* original = nullptr;
            result = Add(offset, reinterpret_cast<void*>(TaskbarPowerNotifyHook),
                notificationModule, &original);
            if (SUCCEEDED(result)) {
                StartTaskbarPowerIconFeed(entry, reinterpret_cast<TaskbarNotifyFunction>(original));
            }
        }
    }
    trayHooksActive = SUCCEEDED(result);
    return result;
}

/// Prepares the native thumbnail-entrance hook when a target and callback are available.
HRESULT TaskbarNativeMetrics::PrepareThumbnailAnimation(const TaskbarHookTargets& targets,
        TaskbarPreviewPreparation preparation, void* context) {
    if (!targets.flyoutEntrance || !preparation) {
        return S_OK;
    }
    std::lock_guard<std::recursive_mutex> guard(thumbnailAnimationGate);
    void* original = nullptr;
    HRESULT result = Add(targets.flyoutEntrance, reinterpret_cast<void*>(FlyoutEntranceHook),
        nullptr, &original);
    if (SUCCEEDED(result)) {
        entranceEntry = reinterpret_cast<FlyoutEntranceFunction>(reinterpret_cast<BYTE*>(module)
            + targets.flyoutEntrance);
        entranceOriginal = reinterpret_cast<FlyoutEntranceFunction>(original);
        previewPreparation = preparation;
        previewContext = context;
    }
    return result;
}

/// Validates the target modules and installs the requested native metric and tray hooks.
HRESULT TaskbarNativeMetrics::Start(HMODULE loadedModule, const TaskbarHookTargets& targets,
        HMODULE loadedTray, TaskbarPreviewPreparation preparation, void* context, bool classicVolume) {
    if (initialized) {
        return S_FALSE;
    }
    if (!loadedModule) {
        return E_INVALIDARG;
    }
    bool moduleFound = GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
        reinterpret_cast<LPCWSTR>(loadedModule), &module) != FALSE;
    if (!moduleFound) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (!Matches(targets)) {
        Stop();
        return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
    }
    if (targets.clockCurrent
            || targets.clockPrevious
            || targets.networkClick
            || targets.languageClick
            || targets.volumeClick
            || targets.powerClick) {
        if (!loadedTray
            || !GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
                reinterpret_cast<LPCWSTR>(loadedTray), &trayModule)) {
            HRESULT result = HRESULT_FROM_WIN32(loadedTray ? GetLastError() : ERROR_MOD_NOT_FOUND);
            Stop();
            return result;
        }
        TaskbarModuleIdentity identity;
        HRESULT result = ReadTaskbarModuleIdentity(trayModule, identity);
        if (FAILED(result)
                || identity.signature != targets.traySignature
                || identity.age != targets.trayAge) {
            Stop();
            return HRESULT_FROM_WIN32(ERROR_REVISION_MISMATCH);
        }
    }
    frameOffset = targets.frameSize;
    frameBefore = 0;
    frameRestored = 0;
    frameCaptured = false;
    hooks.reserve(5 + TrayClickCount);
    MH_STATUS status = MH_Initialize();
    if (status != MH_OK) {
        Stop();
        return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    initialized = true;
    HRESULT result = Add(targets.frameSize, reinterpret_cast<void*>(FrameSizeHook));
    if (SUCCEEDED(result) && targets.iconInstance) {
        result = Add(targets.iconInstance, reinterpret_cast<void*>(IconInstanceHook));
    }
    if (SUCCEEDED(result) && targets.iconEnum) {
        result = Add(targets.iconEnum, reinterpret_cast<void*>(IconEnumHook));
    }
    if (SUCCEEDED(result)) {
        result = PrepareTrayPopups(targets);
    }
    if (SUCCEEDED(result) && trayModule && targets.volumeClick) {
        result = volumePolicy.Start(classicVolume);
    }
    if (SUCCEEDED(result)) {
        result = PrepareThumbnailAnimation(targets, preparation, context);
    }
    if (SUCCEEDED(result)) {
        frameBefore = FrameSize(0);
        frameCaptured = true;
        for (void* address : hooks) {
            status = MH_EnableHook(address);
            if (status != MH_OK) {
                result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
                break;
            }
        }
    }
    if (FAILED(result)) {
        Stop();
    } else {
        std::lock_guard<std::recursive_mutex> guard(thumbnailAnimationGate);
        previewHookActive = true;
    }
    return result;
}

/// Adds a taskbar thread while excluding concurrent native layout callbacks.
HRESULT TaskbarNativeMetrics::AddElementThread(DWORD threadId) {
    std::lock_guard<std::recursive_mutex> guard(elementGate);
    elementThreads.insert(threadId);
    return S_OK;
}

/// Installs removable observation through the public native UIElement layout interface.
HRESULT TaskbarNativeMetrics::WatchElements(TaskbarElementInspection inspection, void* context) {
    winrt::Windows::UI::Xaml::Shapes::Rectangle rectangle;
    winrt::Windows::UI::Xaml::UIElement element = rectangle.as<winrt::Windows::UI::Xaml::UIElement>();
    void** vtable = *reinterpret_cast<void***>(winrt::get_abi(element));
    void* address = vtable[UIElementArrangeSlot];
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
            reinterpret_cast<LPCWSTR>(address), &xamlModule)) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    if (!initialized) {
        if (MH_Initialize() != MH_OK) {
            return HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
        }
        initialized = true;
    }
    std::lock_guard<std::recursive_mutex> guard(elementGate);
    arrangeEntry = reinterpret_cast<ArrangeFunction>(address);
    ULONG_PTR offset = reinterpret_cast<ULONG_PTR>(address) - reinterpret_cast<ULONG_PTR>(xamlModule);
    HRESULT result = Add(static_cast<DWORD>(offset), reinterpret_cast<void*>(ArrangeHook), xamlModule,
        reinterpret_cast<void**>(&arrangeOriginal));
    void* measureAddress = vtable[UIElementMeasureSlot];
    if (SUCCEEDED(result)) {
        measureEntry = reinterpret_cast<MeasureFunction>(measureAddress);
        offset = reinterpret_cast<ULONG_PTR>(measureAddress) - reinterpret_cast<ULONG_PTR>(xamlModule);
        result = Add(static_cast<DWORD>(offset), reinterpret_cast<void*>(MeasureHook), xamlModule,
            reinterpret_cast<void**>(&measureOriginal));
    }
    if (SUCCEEDED(result)) {
        elementThreads.insert(GetCurrentThreadId());
        elementContext = context;
        elementInspection = inspection;
        if (MH_EnableHook(measureAddress) != MH_OK || MH_EnableHook(address) != MH_OK) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
        }
    }
    return result;
}

/// Prevents further element callbacks before UI-thread observations are restored.
void TaskbarNativeMetrics::SuspendElements() {
    std::lock_guard<std::recursive_mutex> guard(elementGate);
    elementInspection = nullptr;
    elementContext = nullptr;
    elementThreads.clear();
}

/// Calls the native frame-size function at the resolved module offset.
double TaskbarNativeMetrics::FrameSize(int size) const {
    FrameFunction function = reinterpret_cast<FrameFunction>(reinterpret_cast<BYTE*>(module) + frameOffset);
    return function(size);
}

/// Returns the native frame height recorded before hook activation.
double TaskbarNativeMetrics::FrameBefore() const {
    return frameBefore;
}

/// Returns the native frame height measured after hook restoration.
double TaskbarNativeMetrics::FrameRestored() const {
    return frameRestored;
}

/// Returns a tray-popup hook's last result under its synchronization gate.
TrayPopupStatus TaskbarNativeMetrics::PopupStatus(size_t index) const {
    std::lock_guard<std::mutex> guard(trayClickGate);
    return trayClicks.at(index).status;
}

/// Removes native hooks while excluding concurrent tray and thumbnail callbacks.
HRESULT TaskbarNativeMetrics::RemoveHooks() {
    std::scoped_lock<std::mutex, std::recursive_mutex, std::recursive_mutex> guard(trayClickGate,
        thumbnailAnimationGate, elementGate);
    trayHooksActive = false;
    previewHookActive = false;
    HRESULT result = S_OK;
    size_t index = hooks.size();
    while (index > 0) {
        --index;
        void* address = hooks[index];
        MH_STATUS removed = MH_RemoveHook(address);
        if (removed != MH_OK && removed != MH_ERROR_NOT_CREATED) {
            result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
            continue;
        }
        if (address == reinterpret_cast<void*>(arrangeEntry)) {
            arrangeOriginal = nullptr;
        }
        if (address == reinterpret_cast<void*>(measureEntry)) {
            measureOriginal = nullptr;
        }
        if (address == reinterpret_cast<void*>(entranceEntry)) {
            entranceOriginal = nullptr;
        }
        for (TrayPopupHookState& hook : trayClicks) {
            if (address == reinterpret_cast<void*>(hook.entry)) {
                hook.original = nullptr;
            }
        }
        hooks.erase(hooks.begin() + static_cast<ptrdiff_t>(index));
    }
    if (FAILED(result)) {
        return result;
    }
    for (TrayPopupHookState& hook : trayClicks) {
        hook.original = nullptr;
    }
    arrangeOriginal = nullptr;
    measureOriginal = nullptr;
    elementInspection = nullptr;
    elementContext = nullptr;
    elementThreads.clear();
    entranceOriginal = nullptr;
    previewPreparation = nullptr;
    previewContext = nullptr;
    hooks.clear();
    MH_STATUS uninitialized = MH_Uninitialize();
    if (uninitialized != MH_OK && uninitialized != MH_ERROR_NOT_INITIALIZED) {
        result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
    }
    return result;
}

/// Closes owned popup resources, removes hooks and records the restored native frame height.
HRESULT TaskbarNativeMetrics::Stop() {
    CloseNativeNotificationCenter();
    HRESULT result = volumePolicy.Stop();
    if (initialized) {
        for (void* address : hooks) {
            MH_STATUS disabled = MH_DisableHook(address);
            if (disabled != MH_OK && disabled != MH_ERROR_DISABLED) {
                result = HRESULT_FROM_WIN32(ERROR_INVALID_FUNCTION);
            }
        }
        StopTaskbarPowerIconFeed();
        HRESULT removed = RemoveHooks();
        if (FAILED(removed)) {
            return removed;
        }
        if (frameCaptured) {
            frameRestored = FrameSize(0);
        }
        initialized = false;
    }
    if (xamlModule) {
        FreeLibrary(xamlModule);
        xamlModule = nullptr;
    }
    if (trayModule) {
        FreeLibrary(trayModule);
        trayModule = nullptr;
    }
    if (module) {
        FreeLibrary(module);
        module = nullptr;
    }
    return result;
}
