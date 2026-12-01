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
#include <windows.foundation.h>
#include <wrl.h>
#include <winrt/Windows.Foundation.h>
#include <inspectable.h>

/// Native tile, command and extension interfaces used by the Start-menu adapters.
MIDL_INTERFACE("F9AD7985-244A-4E61-8BA2-55A3F5E1C665")
IStartNativeTileVerb : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_VerbProviderId(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_GroupPath(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_CanonicalName(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Glyph(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_GlyphFontFamily(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AccessKey(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ShortcutText(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Flags(int* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE Execute(IInspectable * arguments) = 0;
    virtual HRESULT STDMETHODCALLTYPE ExecuteAsync(IInspectable * arguments,
        ABI::Windows::Foundation::IAsyncOperation<bool> * *result) = 0;
};

MIDL_INTERFACE("22E86DA4-C5D3-50E2-B649-DD5A9E58FD26")
IStartNativeVerbVector : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT index, IStartNativeTileVerb * *value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Size(UINT * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetView(IInspectable * *view) = 0;
    virtual HRESULT STDMETHODCALLTYPE IndexOf(IStartNativeTileVerb * value, UINT * index,
        boolean * found) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetAt(UINT index, IStartNativeTileVerb * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE InsertAt(UINT index, IStartNativeTileVerb * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveAt(UINT index) = 0;
    virtual HRESULT STDMETHODCALLTYPE Append(IStartNativeTileVerb * value) = 0;
};

MIDL_INTERFACE("65B4E03E-A32E-40CF-8BAB-B2D9C5287307")
IStartNativeUnifiedTile : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Id(IInspectable * *value) = 0;
};

MIDL_INTERFACE("51A07090-3A1F-49EF-9932-A971B8154790")
IStartNativeCuratedCollection : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_CollectionName(HSTRING * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Attributes(int* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Attributes(int value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Version(UINT * value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Version(UINT value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetGroups(IInspectable * *groups) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTiles(IInspectable * *tiles) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetAllTilesInCollection(IInspectable * *tiles) = 0;
    virtual HRESULT STDMETHODCALLTYPE DoesCollectionContainTile(IInspectable * identifier,
        IInspectable * *tile, BOOLEAN * found) = 0;
    virtual HRESULT STDMETHODCALLTYPE FindTileAndParentGroup(IInspectable * identifier, IInspectable * *tile,
        IInspectable * *parent, BOOLEAN * found) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveExistingGroupToNewParent(IInspectable * group,
        IInspectable * parent) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateNewGroup(IInspectable * *group) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetGroup(GUID id, IInspectable * *group) = 0;
    virtual HRESULT STDMETHODCALLTYPE DeleteGroup(GUID id) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveGroup(GUID id) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveExistingTileToNewParent(IInspectable * tile,
        IInspectable * parent) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddTile(IInspectable * definition, IInspectable * *tile) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddTileWithId(IInspectable * definition, GUID id,
        IInspectable * *tile) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTile(GUID id, IInspectable * *tile) = 0;
    virtual HRESULT STDMETHODCALLTYPE DeleteTile(GUID id) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveTile(GUID id) = 0;
    virtual HRESULT STDMETHODCALLTYPE Commit() = 0;
};

MIDL_INTERFACE("ADBF8965-6056-4126-AB26-6660AF4661CE")
IStartNativeTileCollection : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE PinToStart(IInspectable * tile, int options) = 0;
    virtual HRESULT STDMETHODCALLTYPE PinToStartAtLocation(IInspectable * tile, IInspectable * parent,
        ABI::Windows::Foundation::Point position, ABI::Windows::Foundation::Size size) = 0;
    virtual HRESULT STDMETHODCALLTYPE UnpinFromStart(IInspectable * tile) = 0;
};

MIDL_INTERFACE("899EE71B-5C01-438F-B12E-61D49F6B4083")
IStartNativeCollectionManager : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE NotifyPackageStatusChanged(HSTRING packageName, int status) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetCollection(HSTRING name,
        IStartNativeCuratedCollection * *collection) = 0;
};

/// Adapts native tile commands to the replacement Start-menu implementation.
class StartTileVerb final
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRt>,
        IStartNativeTileVerb, Microsoft::WRL::FtmBase> {
    InspectableClass(L"FortSoft.Pilox.StartTileVerb", BaseTrust);

public:
    HRESULT RuntimeClassInitialize(IStartNativeTileVerb* original, IInspectable* identifier);
    HRESULT STDMETHODCALLTYPE get_VerbProviderId(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_GroupPath(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_CanonicalName(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_DisplayName(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Glyph(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_GlyphFontFamily(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_AccessKey(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_ShortcutText(HSTRING* value) override;
    HRESULT STDMETHODCALLTYPE get_Flags(int* value) override;
    HRESULT STDMETHODCALLTYPE Execute(IInspectable* arguments) override;
    HRESULT STDMETHODCALLTYPE ExecuteAsync(IInspectable* arguments,
        ABI::Windows::Foundation::IAsyncOperation<bool>** result) override;

private:
    bool pin = false;
    Microsoft::WRL::ComPtr<IStartNativeTileVerb> original;
    Microsoft::WRL::ComPtr<IInspectable> identifier;

    HRESULT Apply();
    winrt::Windows::Foundation::IAsyncOperation<bool> RunAsync();
};

MIDL_INTERFACE("836DA1ED-5BE8-5365-8452-6AF327AA427B")
IStartExtensionFactory : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE IsExtensionAvailable(HSTRING app, HSTRING name, bool* available) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsExtensionAvailableWithOptions(HSTRING app, HSTRING name, int options,
        bool* available) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetInstance(HSTRING app, HSTRING name, IInspectable * *instance) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetInstanceWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** instance) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFactory(HSTRING app, HSTRING name, IInspectable * *factory) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetFactoryWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** factory) = 0;
};

/// Resolves supported Start-menu extension instances and factories.
class StartExtensionFactory final : public Microsoft::WRL::RuntimeClass<
        Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRtClassicComMix>, IStartExtensionFactory> {
    InspectableClass(L"WindowsUdk.ApplicationModel.AppExtensions.ExtensionFactory", BaseTrust);

public:
    HRESULT STDMETHODCALLTYPE IsExtensionAvailable(HSTRING app, HSTRING name, bool* available) override;
    HRESULT STDMETHODCALLTYPE IsExtensionAvailableWithOptions(HSTRING app, HSTRING name, int options,
        bool* available) override;
    HRESULT STDMETHODCALLTYPE GetInstance(HSTRING app, HSTRING name, IInspectable** instance) override;
    HRESULT STDMETHODCALLTYPE GetInstanceWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** instance) override;
    HRESULT STDMETHODCALLTYPE GetFactory(HSTRING app, HSTRING name, IInspectable** factory) override;
    HRESULT STDMETHODCALLTYPE GetFactoryWithOptions(HSTRING app, HSTRING name, int options,
        IInspectable** factory) override;
};

/// Preparation of native tile compatibility for the replacement module.
HRESULT PrepareStartTileCompatibility(HMODULE replacement);
