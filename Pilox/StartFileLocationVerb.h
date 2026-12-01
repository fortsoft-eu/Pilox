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

#include "StartTileCompatibility.h"
#include <string>

/// Canonical command name used to identify the file-location verb.
constexpr wchar_t StartFileLocationCanonicalName[] = L"OpenFileLocation";

/// Native application-resolution and Start-menu verb interfaces.
MIDL_INTERFACE("D3653510-4FFF-4BFA-905B-EA038B142FA5")
IStartFileIdentifier : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_Kind(int* value) = 0;
};

MIDL_INTERFACE("A7668288-CC23-4B67-BE8B-6C10455986B8")
IStartPackagedFileIdentifier : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppUserModelId(HSTRING * value) = 0;
};

MIDL_INTERFACE("5E8C6B47-79D6-40AC-8F45-30F87E82C583")
IStartWin32FileIdentifier : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE get_AppResolverAppId(HSTRING * value) = 0;
};

/// Stores the resolved file or folder path used by the file-location command.
struct StartFileLocationTarget {
    std::wstring path;
    bool folder = false;
};

/// Exposes the Open File Location command through the native Start-menu verb interface.
class StartFileLocationVerb final
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRt>,
        IStartNativeTileVerb, Microsoft::WRL::FtmBase> {
    InspectableClass(L"FortSoft.Pilox.StartFileLocationVerb", BaseTrust);

public:
    HRESULT RuntimeClassInitialize(StartFileLocationTarget&& supplied);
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
    StartFileLocationTarget target;

    winrt::Windows::Foundation::IAsyncOperation<bool> RunAsync();
};

/// Native file-location verb preparation, resolution and execution.
HRESULT PrepareStartFileLocation(HMODULE module, bool enabled);
HRESULT ResolveStartFileLocation(IInspectable* identifier, StartFileLocationTarget& target);
HRESULT EnsureStartFileLocation(IInspectable* identifier, IStartNativeVerbVector* verbs);
HRESULT OpenStartFileLocation(const StartFileLocationTarget& target);
