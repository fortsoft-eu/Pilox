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

#include "pch.h"

#include "CDSStartCollectionWriter.h"

#include "TileInitializationHandlerManager.h"
#include "TransformerHelpers.h"

#if !NUKE_SHAREDSTARTLAYOUT
#include "SharedModelCommon.h"
#include "ItemLayoutResolver.h"
#endif

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    CDSStartCollectionWriter::CDSStartCollectionWriter() : _b(false), _columnCount(0) {
    }

    HRESULT CDSStartCollectionWriter::RuntimeClassInitialize(std::wstring collectionName, bool b,
            const std::shared_ptr<CollectionContext>& context) {
        _collectionName = collectionName;
        _b = b;
        _context = context;
        return S_OK;
    }

    // @MOD Do not perform copy operations with our opaque LogAllTilesActivity otherwise we'd have a heap
    // corruption (#5182). We do not call the original copy constructor.

    HRESULT CDSStartCollectionWriter::WriteCollection(std::shared_ptr<Internal::LayoutRoot> root,
            std::shared_ptr<TileInitializationHandlerManager> tileInitializationHandlerManager,
            CommonStartTelemetry::LogAllTilesActivity activity, wf::IAsyncAction** action) {
        auto functor = [&]() -> HRESULT {
            return WriteCollection(root, tileInitializationHandlerManager);
        };

        HRESULT hr = S_OK;

        if (action) {
            *action = nullptr;
            TransformerHelpers::BatchAction(_collectionName.c_str(), _context, functor, action);
        } else {
            hr = functor();
        }

        return hr;
    }

    bool CDSStartCollectionWriter::CanInitializeTiles() {
        return true;
    }

    void CDSStartCollectionWriter::ClearCollection(
            std::vector<std::shared_ptr<Internal::LayoutTile>>& removedTiles, wf::IAsyncAction** action) {
        if (action) {
            TransformerHelpers::BatchAction(
                _collectionName.c_str(), _context,
                [&]() -> HRESULT {
                    ClearCollection(removedTiles);
                    return S_OK;
                },
                action);
        } else {
            ClearCollection(removedTiles);
        }
    }

    bool CDSStartCollectionWriter::IsCollectionEmpty() {
        using namespace DataStoreCache;
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        if (!CDSStartCollectionWriter::DoesCollectionExist()) {
            return true;
        }

        std::shared_ptr<CuratedRoot> root = TransformerHelpers::GetTransformerRoot(
            CollectionConstants::c_startTileGridCollectionId, _context);
        std::unordered_map<GUID, std::shared_ptr<CuratedGroup>, Util::hashGUID> groups = root->GetGroups();
        return groups.empty();
    }

    bool CDSStartCollectionWriter::DoesCollectionExist() {
        return TransformerHelpers::HasTransformerRoot(CollectionConstants::c_startTileGridCollectionId,
            _context);
    }

    std::wstring CDSStartCollectionWriter::GetCollectionName() {
        return _collectionName;
    }

    std::shared_ptr<CollectionContext> CDSStartCollectionWriter::GetContext() {
        return _context;
    }

    void CDSStartCollectionWriter::OverrideGroupColumnCount(UINT columnCount) {
        _columnCount = columnCount;
    }

    void CDSStartCollectionWriter::ClearCollection(
            std::vector<std::shared_ptr<Internal::LayoutTile>>& removedTiles) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;
        using namespace Internal;

        if (TransformerHelpers::HasTransformerRoot(CollectionConstants::c_startTileGridCollectionId,
                _context)) {
            std::shared_ptr<CuratedRoot> transformerRoot = TransformerHelpers::GetTransformerRoot(
                CollectionConstants::c_startTileGridCollectionId, _context);

            for (const auto& groupPair : transformerRoot->GetGroups()) {
                for (const auto& tilePair : groupPair.second->GetTiles()) {
                    auto it = std::find_if(removedTiles.begin(), removedTiles.end(),
                        [&](const std::shared_ptr<LayoutTile>& item) -> bool {
                            return item->GetUniqueId() == tilePair.first;
                        });
                    if (it == removedTiles.end()) {
                        std::shared_ptr<LayoutTile> tile =
                            std::make_shared<LayoutTileInternal>(tilePair.second, nullptr);
                        removedTiles.emplace_back(tile);
                    }
                }

                transformerRoot->RemoveGroup(groupPair.first);
            }
        }
    }

    // && McTemplateU0z_EventWriteTransfer(

    HRESULT CDSStartCollectionWriter::WriteCollection(std::shared_ptr<Internal::LayoutRoot> root,
            std::shared_ptr<TileInitializationHandlerManager> tileInitializationHandlerManager) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;
        using namespace Internal;

        std::vector<std::shared_ptr<LayoutTile>> removedTiles;
        ClearCollection(removedTiles);

        _tileInitializationHandlerManager = tileInitializationHandlerManager;

        std::shared_ptr<CuratedRoot> transformerRoot =
            TransformerHelpers::EnsureTransformerRoot(_collectionName.c_str(), _context);
        _context->_transformerRoot = transformerRoot;

        {
            std::shared_ptr<ICuratedCollectionBatchCookieImpl> batchCookie =
                transformerRoot->BeginBatchUpdate();

            transformerRoot->SetGroupCellWidth(root->GetGroupCellWidth());
            if (_columnCount != 0) {
                root->SetGroupColumnCount(_columnCount);
                root->SetPreferredGroupColumnCount(_columnCount);
            }
            transformerRoot->SetGroupColumnCount(root->GetGroupColumnCount());
            transformerRoot->SetPreferredColumnCount(root->GetPreferredGroupColumnCount());

            transformerRoot->SetLayoutCustomizationRestriction(root->GetCustomizationRestriction());
            for (const std::pair<const std::wstring, std::wstring>& pair : root->GetCustomProperties()) {
                transformerRoot->SetCustomProperty(pair.first, pair.second);
            }

#if !NUKE_SHAREDSTARTLAYOUT
            THROW_IF_FAILED(SharedStartLayout_CreateGroupsLayoutResolver(&_groupsLayoutResolver));
            THROW_IF_FAILED(
                _groupsLayoutResolver->SetMaxCellBounds(root->GetPreferredGroupColumnCount(), -1));

            auto groupsLayoutResolverInternal = _groupsLayoutResolver.query<IItemLayoutResolverInternal>();
            groupsLayoutResolverInternal->EnableCollapse(FALSE);
#endif

            for (const std::shared_ptr<LayoutGroup>& group : root->GetGroupsInLayoutOrder()) {
                try {
                    WriteStartGroup(group, transformerRoot);

                } catch (std::exception& ex) {
                    OutputDebugStringA("Pilox: WriteStartGroup failed: ");
                    OutputDebugStringA(ex.what());
                    OutputDebugStringA("\r\n");
                }
            }
        }

        return S_OK;
    }

    void CDSStartCollectionWriter::WriteStartGroup(const std::shared_ptr<Internal::LayoutGroup>& group,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedRoot>&
            transformerRoot) {
        using namespace ABI::WindowsInternal::Shell::UnifiedTile;
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        std::shared_ptr<CuratedGroup> transformerGroup = transformerRoot->CreateGroup();

        if (group->GetDisplayName() != nullptr && !group->GetDisplayName()->empty()) {
            transformerGroup->SetDisplayName(group->GetDisplayName()->c_str());
        }

#if NUKE_SHAREDSTARTLAYOUT
        transformerGroup->SetLocation(group->GetLocation());
#else
        wil::com_ptr<IItemLayoutResolver> portraitLayoutResolver;
        THROW_IF_FAILED(SharedStartLayout_CreatePortraitLayoutResolver(&portraitLayoutResolver));
        THROW_IF_FAILED(portraitLayoutResolver->SetMaxCellBounds(8, -1));

        POINT groupLocation = group->GetLocation();
        if (groupLocation.x != -1 && groupLocation.y != -1) {
            THROW_IF_FAILED(_groupsLayoutResolver->AddContainer(transformerGroup->GetLayoutId(),
                portraitLayoutResolver.get(), groupLocation));
            transformerGroup->SetLocation(groupLocation);
        } else {
            RECT groupBounds = {};
            THROW_IF_FAILED(_groupsLayoutResolver->AddNewContainer(transformerGroup->GetLayoutId(),
                portraitLayoutResolver.get()));
            THROW_IF_FAILED(
                _groupsLayoutResolver->GetItemBounds(transformerGroup->GetLayoutId(), &groupBounds));
            transformerGroup->SetLocation({groupBounds.left, groupBounds.top});
        }
#endif

        transformerGroup->SetIsLockedForCustomization(group->GetIsCustomizationLocked());
        for (const std::pair<const std::wstring, std::wstring>& pair : group->GetCustomProperties()) {
            transformerGroup->SetCustomProperty(pair.first, pair.second);
        }

        for (const std::pair<const GUID, std::shared_ptr<Internal::LayoutFolder>>& pair :
                *group->GetFolders()) {
            try {
                WriteStartFolder(pair.second, transformerGroup
#if !NUKE_SHAREDSTARTLAYOUT
                    ,
                    portraitLayoutResolver.get()
#endif
                );

            } catch (std::exception& ex) {
                OutputDebugStringA("Pilox: WriteStartFolder failed: ");
                OutputDebugStringA(ex.what());
                OutputDebugStringA("\r\n");
            }
        }

        for (const std::pair<const GUID, std::shared_ptr<Internal::LayoutTile>>& pair : *group->GetTiles()) {

            try {
                WriteStartTile(pair.second, transformerGroup
#if !NUKE_SHAREDSTARTLAYOUT
                    ,
                    portraitLayoutResolver.get()
#endif
                );

            } catch (std::exception& ex) {
                OutputDebugStringA("Pilox: WriteStartTile failed: ");
                OutputDebugStringA(ex.what());
                OutputDebugStringA("\r\n");
            }
        }
    }

    void CDSStartCollectionWriter::WriteStartFolder(const std::shared_ptr<Internal::LayoutFolder>& folder,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedGroup>&
            transformerGroup
            #if !NUKE_SHAREDSTARTLAYOUT
            ,
            IItemLayoutResolver* portraitLayoutResolver
            #endif
            ) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        std::shared_ptr<CuratedGroup> transformerFolder = transformerGroup->CreateGroup();

        if (folder->GetDisplayName() != nullptr && !folder->GetDisplayName()->empty()) {
            transformerFolder->SetDisplayName(folder->GetDisplayName()->c_str());
        }

#if !NUKE_SHAREDSTARTLAYOUT
        THROW_IF_FAILED(portraitLayoutResolver->AddItem(transformerFolder->GetLayoutId(),
            {
                folder->GetLocation().x,
                folder->GetLocation().y,
                folder->GetLocation().x + folder->GetSize().cx,
                folder->GetLocation().y + folder->GetSize().cy
            }));
#endif

        transformerFolder->SetLocation(folder->GetLocation());
        transformerFolder->SetSize(folder->GetSize());
        transformerFolder->SetIsLockedForCustomization(transformerGroup->GetIsLockedForCustomization());

#if !NUKE_SHAREDSTARTLAYOUT
        wil::com_ptr<IItemLayoutResolver> folderLayoutResolver;
        THROW_IF_FAILED(SharedStartLayout_CreatePortraitLayoutResolver(&folderLayoutResolver));
        THROW_IF_FAILED(folderLayoutResolver->SetMaxCellBounds(8, -1));
#endif

        for (const std::pair<const GUID, std::shared_ptr<Internal::LayoutTile>>& pair : *folder->GetTiles()) {
            wil::unique_hstring string;
            THROW_IF_FAILED(pair.second->GetTileIdentifier()->get_SerializedIdentifier(&string));
            try {
                WriteStartTile(pair.second, transformerFolder
#if !NUKE_SHAREDSTARTLAYOUT
                    ,
                    folderLayoutResolver.get()
#endif
                );

            } catch (std::exception& ex) {
                OutputDebugStringA("Pilox: WriteStartTile failed: ");
                OutputDebugStringA(ex.what());
                OutputDebugStringA("\r\n");
            }
        }
    }

    void CDSStartCollectionWriter::WriteStartTile(const std::shared_ptr<Internal::LayoutTile>& tile,
            const std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedGroup>&
            transformerGroup
            #if !NUKE_SHAREDSTARTLAYOUT
            ,
            IItemLayoutResolver* portraitLayoutResolver
            #endif
            ) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        if (_tileInitializationHandlerManager != nullptr) {
            _tileInitializationHandlerManager->InitializeTile(tile);
        }

        std::shared_ptr<CuratedTile> transformerTile =
            transformerGroup->CreateTile(tile->GetTileIdentifier().get());

#if !NUKE_SHAREDSTARTLAYOUT
        THROW_IF_FAILED(portraitLayoutResolver->AddItem(tile->GetUniqueId(),
            {
                tile->GetLocation().x,
                tile->GetLocation().y,
                tile->GetLocation().x + tile->GetSize().cx,
                tile->GetLocation().y + tile->GetSize().cy
            }));
#endif

        transformerTile->SetLocation(tile->GetLocation());
        transformerTile->SetSize(tile->GetSize());
        for (const std::pair<const std::wstring, std::wstring>& pair : tile->GetCustomProperties()) {
            transformerTile->SetCustomProperty(pair.first, pair.second);
        }
    }
}

template HRESULT __declspec(dllexport) Microsoft::WRL::Details::MakeAndInitialize<
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CDSStartCollectionWriter,
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter, std::wstring&, bool,
    const std::shared_ptr<WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CollectionContext>&>(
    WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::ICollectionWriter**, std::wstring&, bool&&,
    const std::shared_ptr<WindowsInternal::Shell::UnifiedTile::CuratedTileCollections::CollectionContext>&);

// Verify the mangled name
__pragma(comment(linker,
    "/INCLUDE:??$MakeAndInitialize@VCDSStartCollectionWriter@CuratedTileCollections@UnifiedTile@Shell@Windows"
        "Internal@@UICollectionWriter@2345@AEAV?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@_"
        "NAEBV?$shared_ptr@UCollectionContext@CuratedTileCollections@UnifiedTile@Shell@WindowsInternal@@@8@@D"
        "etails@WRL@Microsoft@@YAJPEAPEAUICollectionWriter@CuratedTileCollections@UnifiedTile@Shell@WindowsIn"
        "ternal@@AEAV?$basic_string@GU?$char_traits@G@std@@V?$allocator@G@2@@std@@$$QEA_NAEBV?$shared_ptr@UCo"
        "llectionContext@CuratedTileCollections@UnifiedTile@Shell@WindowsInternal@@@9@@Z"))
