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

#pragma once

#include <windows.h>
#undef GetCurrentTime
#include <unknwn.h>
#include "TaskbarModel.h"
#include <ocidl.h>
#include <wrl/client.h>
#include <mutex>
#include <vector>
#include "TaskbarStyleChanges.h"
#include "ExplorerMenu.h"
#include "TaskbarNativeMetrics.h"
#include "TaskbarConnection.h"
#include <map>
#include <winrt/Windows.UI.Xaml.h>
#include <string>

/// Live COM object count used by the diagnostics module lifetime checks.
extern LONG TaskbarXamlObjectCount;

/// Returns the requested supported COM class factory from the shell hook module.
_Check_return_ STDAPI DllGetClassObject(_In_ REFCLSID clsid, _In_ REFIID iid, _Outptr_ void** object);

/// Retains the module while a native hook callback or asynchronous render is executing.
class TaskbarModuleLock {

public:
    TaskbarModuleLock();
    ~TaskbarModuleLock();
    TaskbarModuleLock(const TaskbarModuleLock& other) = delete;
    TaskbarModuleLock& operator=(const TaskbarModuleLock& other) = delete;
};

/// Provides the COM activation factory for taskbar diagnostics classes.
class TaskbarXamlFactory final : public IClassFactory {

public:
    explicit TaskbarXamlFactory(bool style = false);
    ~TaskbarXamlFactory();
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE CreateInstance(IUnknown* outer, REFIID iid, void** object) override;
    HRESULT STDMETHODCALLTYPE LockServer(BOOL lock) override;

private:
    LONG references = 1;
    bool style = false;
};

/// Captures native taskbar visual-tree properties, measurements and requested images.
class TaskbarXamlProbe final
        : public IObjectWithSite, public IVisualTreeServiceCallback2, public IAgileObject {

public:
    TaskbarXamlProbe();
    ~TaskbarXamlProbe();
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID iid, void** object) override;
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
        VisualMutationType mutation) override;
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle element, VisualElementState state,
        LPCWSTR context) override;

private:
    Microsoft::WRL::ComPtr<IUnknown> site;
    LONG references = 1;
    std::wstring renderPath;
    std::wstring snapshotPath;
    DWORD renderOwner = 0;
    bool renderRequested = false;
    bool reportCompletion = false;
    bool renderOverflow = false;
    bool verifyStartAnimation = false;
    bool startAnimationTested = false;
    HRESULT startAnimationResult = E_PENDING;
    std::mutex nodeLock;
    std::vector<TaskbarXamlNode> nodes;

    HRESULT Capture(IUnknown* suppliedSite);
    void CaptureImage(InstanceHandle handle) const;
    void VerifyStartAnimation(InstanceHandle handle, TaskbarXamlNode& node);
    HRESULT WriteSnapshot(const std::wstring& path);
    HRESULT CompleteSnapshot(HRESULT result);
};

/// Attaches the taskbar styling session to the native XAML visual tree.
class TaskbarXamlStyler final
        : public IObjectWithSite, public IVisualTreeServiceCallback2, public IAgileObject {

public:
    TaskbarXamlStyler();
    ~TaskbarXamlStyler();
    HRESULT StartNative(DWORD worker);
    HRESULT TrackNativeThread(DWORD threadId);
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** object) override;
    ULONG STDMETHODCALLTYPE AddRef() override;
    ULONG STDMETHODCALLTYPE Release() override;
    HRESULT STDMETHODCALLTYPE SetSite(IUnknown* site) override;
    HRESULT STDMETHODCALLTYPE GetSite(REFIID iid, void** object) override;
    HRESULT STDMETHODCALLTYPE OnVisualTreeChange(ParentChildRelation relation, VisualElement element,
        VisualMutationType mutation) override;
    HRESULT STDMETHODCALLTYPE OnElementStateChanged(InstanceHandle element, VisualElementState state,
        LPCWSTR context) override;

private:
    HMODULE watcherModule = nullptr;
    HANDLE owner = nullptr;
    HANDLE applicationOwner = nullptr;
    HANDLE refresh = nullptr;
    HANDLE explorerChange = nullptr;
    HANDLE initialized = nullptr;
    HANDLE activeSession = nullptr;
    HANDLE statusMapping = nullptr;
    TaskbarStyleStatus* status = nullptr;
    HANDLE stop = nullptr;
    HANDLE ready = nullptr;
    HANDLE done = nullptr;
    HANDLE log = INVALID_HANDLE_VALUE;
    DWORD nativeWorker = 0;
    LONG references = 1;
    bool advised = false;
    bool sessionHeld = false;
    bool watcherStarted = false;
    std::atomic<HRESULT> initializationResult{ E_PENDING };
    TaskbarNativeMetrics nativeMetrics;
    ExplorerMenu explorerMenus;
    std::atomic<bool> stopping{ false };
    Microsoft::WRL::ComPtr<IUnknown> site;
    Microsoft::WRL::ComPtr<IXamlDiagnostics> diagnostics;
    Microsoft::WRL::ComPtr<IVisualTreeService> tree;
    std::mutex sessionLock;
    std::mutex logLock;
    std::map<DWORD, std::shared_ptr<TaskbarUiSession>> sessions;

    std::shared_ptr<TaskbarUiSession> FindSession(DWORD threadId);
    std::shared_ptr<TaskbarUiSession> GetSession(const winrt::Windows::UI::Xaml::FrameworkElement& element);
    std::vector<std::shared_ptr<TaskbarUiSession>> CopySessions();
    HRESULT Initialize(IUnknown* suppliedSite);
    HRESULT Connect(IUnknown* suppliedSite);
    HRESULT ReadInitialization(DWORD& processId);
    HRESULT InspectElement(const winrt::Windows::UI::Xaml::FrameworkElement& element, bool revisit = false);
    static HRESULT InspectNativeElement(void* context, IUnknown* element, bool prepareOverflow);
    HRESULT InitializeControl();
    HRESULT AcquireSession();
    void ReleaseSession();
    void Shutdown();
    HRESULT CompleteApply();
    HRESULT UpdateExplorerMenus();
    void Log(const wchar_t* operation, HRESULT result, size_t count = 0);
    static DWORD WINAPI WatchOwner(void* parameter);
    static HRESULT PrepareThumbnail(void* parameter, const winrt::Windows::UI::Xaml::FrameworkElement& frame);
};

/// Rendering of the captured taskbar visual tree.
void RenderTaskbar(const winrt::Windows::UI::Xaml::FrameworkElement& element, const std::wstring& path,
    DWORD owner);
