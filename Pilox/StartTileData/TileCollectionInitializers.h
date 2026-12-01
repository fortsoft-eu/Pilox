/**
 * Modifications for Pilox.
 **
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 ExplorerPatcher Developers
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

#include "CDSStartCollectionWriter.h"
#include "InitializationPipelineObjectModel.h"

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {

    interface ILayoutModificationXMLParser;

    MIDL_INTERFACE("88734a32-4faf-4a40-a9d2-21c2341f2b36")
    ICollectionInitializationPipeline : IUnknown {
        virtual HRESULT STDMETHODCALLTYPE EnsureCollectionInitialized(bool*,
            ABI::Windows::Foundation::IAsyncAction**) = 0;
        virtual HRESULT STDMETHODCALLTYPE CheckForUpdate(bool*) = 0;
        virtual HRESULT STDMETHODCALLTYPE ResetCollection(ABI::Windows::Foundation::IAsyncAction**) = 0;
        virtual HRESULT STDMETHODCALLTYPE SetAllowLayoutOptions(int) = 0;
        virtual HRESULT STDMETHODCALLTYPE GetModificationParser(ILayoutModificationXMLParser**) = 0;
    };

    MIDL_INTERFACE("7a554b29-b633-4ebf-ad2a-919da582c85e")
    IInitialCollectionPostProcessor : IUnknown {
        virtual HRESULT STDMETHODCALLTYPE PostProcessLayout(const SelectionData&,
            std::shared_ptr<Internal::LayoutRoot>&) = 0;
        virtual const WCHAR* STDMETHODCALLTYPE GetPostProcessorLoggingName() = 0;
    };

    class BaseTileCollectionInitializer {
    public:
        BaseTileCollectionInitializer(ABI::Windows::System::IUser* user);

        virtual void InitializeCollection(const std::wstring& a2, bool* a3);
        virtual void CheckForUpdate(const std::wstring& a2, bool* outResult);
        virtual void ReinitializeCollection(const std::wstring& a2,
            ABI::Windows::Foundation::IAsyncAction** outAction);

    private:
        wil::com_ptr<ABI::Windows::System::IUser> _user;
        wil::com_ptr<ICollectionWriter> _writer;
        std::shared_ptr<CollectionContext> _context;
    };
}
