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

#include "pch.h"
#include "CDSInitialCollectionProvider.h"
#include "TransformerHelpers.h"

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    // @MOD Force optimized arg, otherwise collectionName.
    HRESULT CDSLayoutProvider::RuntimeClassInitialize(const WCHAR* collectionName,
            const std::shared_ptr<CollectionContext>& context) try {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;
        std::shared_ptr<CuratedRoot> transformerRoot =
            TransformerHelpers::GetTransformerRoot(CollectionConstants::c_startTileGridCollectionId, context);
        _layoutRoot = std::make_shared<Internal::LayoutRootInternal>(context, transformerRoot);
        return S_OK;
    } CATCH_RETURN() // 37

    std::shared_ptr<Internal::LayoutRoot> CDSLayoutProvider::GetMatchingDefaultLayout(
            const SelectionData& selectionData) {
        return _layoutRoot;
    }

    const WCHAR* CDSLayoutProvider::GetProviderLoggingName() {
        return L"CDSLayoutProvider";
    }
}

template HRESULT __declspec(dllexport) Microsoft::WRL::Details::MakeAndInitialize<
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CDSLayoutProvider,
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::IInitialCollectionProvider,
    const wchar_t(&)[15],
    const std::shared_ptr<WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CollectionContext>&>(
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::IInitialCollectionProvider**,
    const wchar_t(&)[15],
    const std::shared_ptr<WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CollectionContext>&);

// Verify the mangled name
#pragma comment(linker, "/INCLUDE:??$MakeAndInitialize@VCDSLayoutProvider@CuratedTileCollections@UnifiedTil" \
    "e@Shell@WindowsInternal@@UIInitialCollectionProvider@2345@AEAY0P@$$CBGAEBV?$shared_ptr@UCollectionCont" \
    "ext@CuratedTileCollections@UnifiedTile@Shell@WindowsInternal@@@std@@@Details@WRL@Microsoft@@YAJPEAPEAU" \
    "IInitialCollectionProvider@CuratedTileCollections@UnifiedTile@Shell@WindowsInternal@@AEAY0P@$$CBGAEBV?" \
    "$shared_ptr@UCollectionContext@CuratedTileCollections@UnifiedTile@Shell@WindowsInternal@@@std@@@Z")
