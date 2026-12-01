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

#include "DataStoreCache_MoveMe.h"
#include "InitializationPipelineObjectModel.h"
#include "ExternalFunctions.h"

interface IItemLayoutResolver;

namespace CommonStartTelemetry {
    class LogAllTilesActivity {
    public:
        // Native copies retain a shared telemetry context; copying these bytes does not.
        LogAllTilesActivity(const LogAllTilesActivity&) = delete;
        LogAllTilesActivity& operator=(const LogAllTilesActivity&) = delete;

        ~LogAllTilesActivity() {
            if (g_pfnLogAllTilesActivity_Dtor) {
                g_pfnLogAllTilesActivity_Dtor(this);
            }
        }

    private:
        char data[344]; ///< NI: 320 bytes; GE: 344 (+24) bytes
    };
}

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    class TileInitializationHandlerManager;

    MIDL_INTERFACE("8fea4543-90d5-4ebd-9831-64b31f83e85d")
    ICollectionWriter : IUnknown {
        virtual HRESULT STDMETHODCALLTYPE WriteCollection(std::shared_ptr<Internal::LayoutRoot>,
            std::shared_ptr<TileInitializationHandlerManager>, CommonStartTelemetry::LogAllTilesActivity,
            ABI::Windows::Foundation::IAsyncAction**) = 0;
        virtual bool STDMETHODCALLTYPE CanInitializeTiles() = 0;
        virtual void STDMETHODCALLTYPE ClearCollection(std::vector<std::shared_ptr<Internal::LayoutTile>>&,
            ABI::Windows::Foundation::IAsyncAction**) = 0;
        virtual bool STDMETHODCALLTYPE IsCollectionEmpty() = 0;
        virtual bool STDMETHODCALLTYPE DoesCollectionExist() = 0;
        virtual std::wstring STDMETHODCALLTYPE GetCollectionName() = 0;
        virtual std::shared_ptr<CollectionContext> STDMETHODCALLTYPE GetContext() = 0;
    };

    MIDL_INTERFACE("2da4f607-aff6-4324-a7c5-9a0ee03d59c9")
    IStartCollectionWriter : IUnknown {
        virtual void STDMETHODCALLTYPE OverrideGroupColumnCount(UINT) = 0;
    };

    namespace wf = ABI::Windows::Foundation;

    // Created by StartTileGridCollectionInitializer::CreateStartCollectionPipeline()
    // -> Hook MakeAndInitialize<CDSStartCollectionWriter> in this function
    class CDSStartCollectionWriter
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
              ICollectionWriter, IStartCollectionWriter> {
    public:
        CDSStartCollectionWriter();

        HRESULT RuntimeClassInitialize(std::wstring collectionName, bool b,
            const std::shared_ptr<CollectionContext>& context);

        //~ Begin WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter Interface
        STDMETHODIMP WriteCollection(std::shared_ptr<Internal::LayoutRoot> root,
            std::shared_ptr<TileInitializationHandlerManager> tileInitializationHandlerManager,
            CommonStartTelemetry::LogAllTilesActivity activity, wf::IAsyncAction** action) override;
        STDMETHODIMP_(bool) CanInitializeTiles() override;
        STDMETHODIMP_(void)
        ClearCollection(std::vector<std::shared_ptr<Internal::LayoutTile>>& removedTiles,
            wf::IAsyncAction** action) override;
        STDMETHODIMP_(bool) IsCollectionEmpty() override;
        STDMETHODIMP_(bool) DoesCollectionExist() override;
        STDMETHODIMP_(std::wstring) GetCollectionName() override;
        STDMETHODIMP_(std::shared_ptr<CollectionContext>) GetContext() override;
        //~ End WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter Interface

        //~ Begin WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter Interface
        STDMETHODIMP_(void) OverrideGroupColumnCount(UINT columnCount) override;
        //~ End WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter Interface

    private:
        void ClearCollection(std::vector<std::shared_ptr<Internal::LayoutTile>>& removedTiles);
        HRESULT WriteCollection(std::shared_ptr<Internal::LayoutRoot> root,
            std::shared_ptr<TileInitializationHandlerManager> tileInitializationHandlerManager);
        void WriteStartGroup(const std::shared_ptr<Internal::LayoutGroup>& group,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedRoot>&
                transformerRoot);
        void WriteStartFolder(const std::shared_ptr<Internal::LayoutFolder>& folder,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedGroup>&
                transformerGroup
#if !NUKE_SHAREDSTARTLAYOUT
            ,
            IItemLayoutResolver* portraitLayoutResolver
#endif
        );
        void WriteStartTile(const std::shared_ptr<Internal::LayoutTile>& tile,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedGroup>&
                transformerGroup
#if !NUKE_SHAREDSTARTLAYOUT
            ,
            IItemLayoutResolver* portraitLayoutResolver
#endif
        );

#if !NUKE_SHAREDSTARTLAYOUT
        wil::com_ptr<IItemLayoutResolver> _groupsLayoutResolver;
#endif
        std::shared_ptr<CollectionContext> _context;
        std::shared_ptr<TileInitializationHandlerManager> _tileInitializationHandlerManager;
        bool _b;
        int _columnCount;
        std::wstring _collectionName;
    };

}
