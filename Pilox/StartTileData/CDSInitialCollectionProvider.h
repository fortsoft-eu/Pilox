/**
 * Modifications for Pilox.
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
 * Copyright (c) 2026 ExplorerPatcher Developers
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

#include "InitializationPipelineObjectModel.h"

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    MIDL_INTERFACE("511a70c8-def9-4797-b01c-e65dbe591eca")
    IInitialCollectionProvider : IUnknown {
        virtual std::shared_ptr<Internal::LayoutRoot> STDMETHODCALLTYPE GetMatchingDefaultLayout(
            const SelectionData&) = 0;
        virtual const WCHAR* STDMETHODCALLTYPE GetProviderLoggingName() = 0;
    };

    class CDSLayoutProvider
            : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<
            Microsoft::WRL::ClassicCom>, IInitialCollectionProvider> {

    public:
        HRESULT RuntimeClassInitialize(const WCHAR* collectionName, const std::shared_ptr<CollectionContext>&
            context);

        //~ Begin WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::IInitialCollectionProvider
        //~ Interface
        STDMETHODIMP_(std::shared_ptr<Internal::LayoutRoot>) GetMatchingDefaultLayout(const SelectionData&
            selectionData) override;
        STDMETHODIMP_(const WCHAR*) GetProviderLoggingName() override;
        //~ End WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::IInitialCollectionProvider
        //~ Interface

    private:
        std::shared_ptr<Internal::LayoutRoot> _layoutRoot;
    };
}
