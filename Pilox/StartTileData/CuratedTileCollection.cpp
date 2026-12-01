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

#include "CuratedTileCollection.h"

#include "CuratedTile.h"
#include "CuratedTileGroup.h"
#include "InternalAsync.h"
#include "TileCollectionInitializers.h"
#include "windowscollections.h"
#include "ExternalFunctions.h"
#include "UserHelpers.h"

typedef struct _WNF_STATE_NAME {
    ULONG Data[2];
} WNF_STATE_NAME, *PWNF_STATE_NAME;

typedef struct _WNF_TYPE_ID {
    GUID TypeId;
} WNF_TYPE_ID, *PWNF_TYPE_ID;

typedef const WNF_TYPE_ID* PCWNF_TYPE_ID;

extern "C" NTSYSCALLAPI NTSTATUS NTAPI RtlPublishWnfStateData(WNF_STATE_NAME StateName, PCWNF_TYPE_ID TypeId,
    const VOID* Buffer, ULONG Length, const VOID* ExplicitScope);

inline const WNF_STATE_NAME WNF_SHEL_INSTALL_PLACEHOLDER_TILES = {0xA3BDC075, 0x0D83063E};

struct PlaceholderTileWnf {
    int operation;
    UINT64 userContextToken;
};

template <typename TFunctor>
// TODO Change this to break and see disasm
bool EnumerateAllTilesInGroupRecursive(utctc::ICuratedTileGroup* group, const TFunctor& functor) {
    wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTile*>> tiles;
    THROW_IF_FAILED(group->GetTiles(&tiles));

    auto tilesIterable = tiles.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>*>>();

    wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>*>> tilesIterator;
    THROW_IF_FAILED(tilesIterable->First(&tilesIterator));

    bool bContinue = true;
    wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>> tileCurrent;

    boolean bTileHasCurrent = FALSE;
    THROW_IF_FAILED(tilesIterator->get_HasCurrent(&bTileHasCurrent));
    while (bTileHasCurrent) {
        THROW_IF_FAILED(tilesIterator->get_Current(&tileCurrent));

        GUID key;
        THROW_IF_FAILED(tileCurrent->get_Key(&key));

        wil::com_ptr<utctc::ICuratedTile> value;
        THROW_IF_FAILED(tileCurrent->get_Value(&value));

        bContinue = functor(group, key, value.get());
        if (!bContinue) {
            return bContinue;
        }

        THROW_IF_FAILED(tilesIterator->MoveNext(&bTileHasCurrent));
    }

    wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups;
    THROW_IF_FAILED(group->GetGroups(&groups));

    auto groupsIterable =
        groups.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>();

    wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>> groupsIterator;
    THROW_IF_FAILED(groupsIterable->First(&groupsIterator));

    wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>> groupCurrent;

    boolean bGroupHasCurrent = FALSE;
    THROW_IF_FAILED(groupsIterator->get_HasCurrent(&bGroupHasCurrent));
    while (bGroupHasCurrent) {
        THROW_IF_FAILED(groupsIterator->get_Current(&groupCurrent));

        wil::com_ptr<utctc::ICuratedTileGroup> value;
        THROW_IF_FAILED(groupCurrent->get_Value(&value));

        bContinue = EnumerateAllTilesInGroupRecursive(value.get(), functor);
        if (!bContinue) {
            return bContinue;
        }

        THROW_IF_FAILED(groupsIterator->MoveNext(&bGroupHasCurrent));
    }

    return bContinue;
}

template <typename T>
void FindCollectionParentOfTile(GUID tileId, T instance, IInspectable** outCollectionParent) {
    *outCollectionParent = nullptr;

    wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTile*>> tiles;
    THROW_IF_FAILED(instance->GetTiles(&tiles));

    auto tilesIterable = tiles.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>*>>();

    wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>*>> tilesIterator;
    THROW_IF_FAILED(tilesIterable->First(&tilesIterator));

    wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTile*>> tileCurrent;

    boolean bHasCurrent = FALSE;
    THROW_IF_FAILED(tilesIterator->get_HasCurrent(&bHasCurrent));
    while (bHasCurrent) {
        THROW_IF_FAILED(tilesIterator->get_Current(&tileCurrent));

        wil::com_ptr<utctc::ICuratedTile> tileOther;
        THROW_IF_FAILED(tileCurrent->get_Value(&tileOther));

        GUID tileIdOther = GUID_NULL;
        THROW_IF_FAILED(tileOther->get_UniqueId(&tileIdOther));
        if (tileId == tileIdOther) {
            wil::com_query_to<IInspectable>(instance, outCollectionParent);
        }

        THROW_IF_FAILED(tilesIterator->MoveNext(&bHasCurrent));
    }

    if (*outCollectionParent == nullptr) {
        wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups2;
        THROW_IF_FAILED(instance->GetGroups(&groups2));

        auto groupsIterable2 =
            groups2.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>();

        wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>> groupsIterator2;
        THROW_IF_FAILED(groupsIterable2->First(&groupsIterator2));

        wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>> groupCurrent2;

        boolean bHasCurrent2 = FALSE;
        THROW_IF_FAILED(groupsIterator2->get_HasCurrent(&bHasCurrent2));
        while (bHasCurrent2) {
            THROW_IF_FAILED(groupsIterator2->get_Current(&groupCurrent2));

            wil::com_ptr<utctc::ICuratedTileGroup> groupOther;
            THROW_IF_FAILED(groupCurrent2->get_Value(&groupOther));
            FindCollectionParentOfTile(tileId, groupOther.get(), outCollectionParent);
            if (*outCollectionParent != nullptr) {
                break;
            }

            THROW_IF_FAILED(groupsIterator2->MoveNext(&bHasCurrent2));
        }
    }
}

template <typename T>
void FindCollectionParentOfGroup(GUID groupId, T instance, IInspectable** outCollectionParent) {
    *outCollectionParent = nullptr;

    wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups;
    THROW_IF_FAILED(instance->GetGroups(&groups));

    auto groupsIterable =
        groups.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>();

    wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>> groupsIterator;
    THROW_IF_FAILED(groupsIterable->First(&groupsIterator));

    wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>> groupCurrent;

    boolean bHasCurrent = FALSE;
    THROW_IF_FAILED(groupsIterator->get_HasCurrent(&bHasCurrent));
    while (bHasCurrent) {
        THROW_IF_FAILED(groupsIterator->get_Current(&groupCurrent));

        wil::com_ptr<utctc::ICuratedTileGroup> groupOther;
        THROW_IF_FAILED(groupCurrent->get_Value(&groupOther));

        GUID groupIdOther = GUID_NULL;
        THROW_IF_FAILED(groupOther->get_UniqueId(&groupIdOther));
        if (groupId == groupIdOther) {
            wil::com_query_to<IInspectable>(instance, outCollectionParent);
        }

        THROW_IF_FAILED(groupsIterator->MoveNext(&bHasCurrent));
    }

    if (*outCollectionParent == nullptr) {
        wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups2;
        THROW_IF_FAILED(instance->GetGroups(&groups2));

        auto groupsIterable2 =
            groups2.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>();

        wil::com_ptr<wfc::IIterator<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>> groupsIterator2;
        THROW_IF_FAILED(groupsIterable2->First(&groupsIterator2));

        wil::com_ptr<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>> groupCurrent2;

        boolean bHasCurrent2 = FALSE;
        THROW_IF_FAILED(groupsIterator2->get_HasCurrent(&bHasCurrent2));
        while (bHasCurrent2) {
            THROW_IF_FAILED(groupsIterator2->get_Current(&groupCurrent2));

            wil::com_ptr<utctc::ICuratedTileGroup> groupOther;
            THROW_IF_FAILED(groupCurrent2->get_Value(&groupOther));
            FindCollectionParentOfGroup(groupId, groupOther.get(), outCollectionParent);
            if (*outCollectionParent != nullptr) {
                break;
            }

            THROW_IF_FAILED(groupsIterator2->MoveNext(&bHasCurrent2));
        }
    }
}

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    HRESULT CuratedTileCollectionBase::get_CollectionName(HSTRING* outResult) {
        try {
            RETURN_HR(WindowsCreateString(_transformerRoot->GetLayoutName()->c_str(),
                static_cast<UINT32>(_transformerRoot->GetLayoutName()->size()), outResult));
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::get_Attributes(utctc::CollectionAttributes* outResult) {
        return E_NOTIMPL;
    }

    HRESULT CuratedTileCollectionBase::put_Attributes(utctc::CollectionAttributes attributes) {
        return E_NOTIMPL;
    }

    HRESULT CuratedTileCollectionBase::get_Version(UINT* outResult) {
        *outResult = _transformerRoot->GetLayoutVersion();
        return S_OK;
    }

    HRESULT CuratedTileCollectionBase::put_Version(UINT version) {
        _transformerRoot->SetLayoutVersion(version);
        return S_OK;
    }

    HRESULT CuratedTileCollectionBase::GetGroups(wfc::IMapView<GUID, utctc::ICuratedTileGroup*>** outResult) {
        *outResult = nullptr;

        wil::com_ptr<Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTileGroup*>>
            groups;
        Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTileGroup*>::Make(&groups);

        for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTileGroup>>& pair : _groups) {
            boolean bReplaced;
            RETURN_IF_FAILED(groups->Insert(pair.first, pair.second.get(), &bReplaced));
        }

        RETURN_HR(groups->GetView(outResult));
    }

    HRESULT CuratedTileCollectionBase::GetTiles(wfc::IMapView<GUID, utctc::ICuratedTile*>** outResult) {
        *outResult = nullptr;

        wil::com_ptr<Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTile*>> tiles;
        Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTile*>::Make(&tiles);

        for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTile>>& pair : _tiles) {
            boolean bReplaced;
            tiles->Insert(pair.first, pair.second.get(), &bReplaced);
        }

        RETURN_HR(tiles->GetView(outResult));
    }

    HRESULT CuratedTileCollectionBase::GetAllTilesInCollection(
            wfc::IMapView<GUID, utctc::ICuratedTile*>** outResult) {
        *outResult = nullptr;

        wil::com_ptr<Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTile*>> tiles;
        Windows::Foundation::Collections::Internal::HashMap<GUID, utctc::ICuratedTile*>::Make(&tiles);

        try {
            for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTile>>& pair : _tiles) {
                boolean bReplaced;
                tiles->Insert(pair.first, pair.second.get(), &bReplaced);
            }

            for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTileGroup>>& pair : _groups) {
                EnumerateAllTilesInGroupRecursive(pair.second.get(),
                    [tiles = tiles.get()](utctc::ICuratedTileGroup* group, REFGUID key,
                        utctc::ICuratedTile* value) -> bool {
                        boolean bReplaced;
                        tiles->Insert(key, value, &bReplaced);
                        return true;
                    });
            }

            RETURN_HR(tiles->GetView(outResult));
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::DoesCollectionContainTile(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outTile, boolean* outResult) {
        *outResult = false;

        try {
            *outResult = TryFindTileAndParentGroup(identifier, outTile, nullptr);
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::FindTileAndParentGroup(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outTile, utctc::ICuratedTileGroup** outGroup, boolean* outResult) {
        *outResult = false;

        try {
            *outResult = TryFindTileAndParentGroup(identifier, outTile, outGroup);
            return S_OK;
        }
        CATCH_RETURN()
    }

    // ReSharper disable CppJoinDeclarationAndAssignment
    // ReSharper restore CppJoinDeclarationAndAssignment
    HRESULT CuratedTileCollectionBase::MoveExistingGroupToNewParent(utctc::ICuratedTileGroup* existingGroup,
            utctc::ICuratedTileGroup* newParent) {

        try {
            GUID groupId;
            RETURN_IF_FAILED(existingGroup->get_UniqueId(&groupId));

            if (newParent == nullptr) {
                RETURN_HR_IF(E_INVALIDARG, _groups.find(groupId) != _groups.end());
            } else {
                wil::com_ptr<utctc::ICuratedTileGroup> group;
                if (SUCCEEDED(newParent->GetGroup(groupId, &group))) {
                    RETURN_HR_IF(E_INVALIDARG, group != nullptr);
                }
            }

            wil::com_ptr<IInspectable> parent;
            FindCollectionParentOfGroup(groupId, this, &parent);
            RETURN_HR_IF(E_INVALIDARG, parent == nullptr);

            auto existingGroupPrivate = wil::com_query<ICuratedTileGroupPrivate>(existingGroup);
            if (newParent == nullptr) {
                _transformerRoot->AddGroup(existingGroupPrivate->GetTransformerData());
                _groups[existingGroupPrivate->GetTransformerData()->GetLayoutId()] = existingGroup;
            } else {
                auto newParentPrivate = wil::com_query<ICuratedTileGroupPrivate>(newParent);
                newParentPrivate->AddGroup(existingGroupPrivate.get());
            }

            wil::com_ptr<ICuratedTileCollection> parentCollection;
            wil::com_ptr<utctc::ICuratedTileGroup> parentGroup;

            parentCollection = parent.try_query<ICuratedTileCollection>();
            if (parentCollection != nullptr) {
                LOG_IF_FAILED(parentCollection->RemoveGroup(groupId));
            } else {
                parentGroup = parent.query<utctc::ICuratedTileGroup>();
                LOG_IF_FAILED(parentGroup->RemoveGroup(groupId));
            }

            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::CreateNewGroup(utctc::ICuratedTileGroup** outGroup) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        *outGroup = nullptr;

        try {
            std::shared_ptr<CuratedGroup> transformerGroup = _transformerRoot->CreateGroup();

            wil::com_ptr<utctc::ICuratedTileGroup> group;
            RETURN_IF_FAILED(MakeAndInitialize<CuratedTileGroup>(&group, transformerGroup, this));

            _groups[transformerGroup->GetLayoutId()] = group.get();
            group.copy_to(outGroup);

            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::GetGroup(GUID groupId, utctc::ICuratedTileGroup** outResult) {
        *outResult = nullptr;

        auto it = _groups.find(groupId);
        try {
            if (it != _groups.end()) {
                it->second.copy_to(outResult);
            }
            RETURN_HR_IF(E_INVALIDARG, *outResult == nullptr);
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::DeleteGroup(GUID groupId) {

        return UnparentGroup(groupId, UnparentItemOptions_Delete);
    }

    HRESULT CuratedTileCollectionBase::RemoveGroup(GUID groupId) {

        return UnparentGroup(groupId, UnparentItemOptions_Remove);
    }

    // ReSharper disable CppJoinDeclarationAndAssignment
    // ReSharper restore CppJoinDeclarationAndAssignment
    HRESULT CuratedTileCollectionBase::MoveExistingTileToNewParent(utctc::ICuratedTile* existingTile,
            utctc::ICuratedTileGroup* newParent) {

        try {
            GUID tileId;
            RETURN_IF_FAILED(existingTile->get_UniqueId(&tileId));

            if (newParent == nullptr) {
                RETURN_HR_IF(E_INVALIDARG, _tiles.find(tileId) != _tiles.end());
            } else {
                wil::com_ptr<utctc::ICuratedTile> tile;
                if (SUCCEEDED(newParent->GetTile(tileId, &tile))) {
                    RETURN_HR_IF(E_INVALIDARG, tile != nullptr);
                }
            }

            wil::com_ptr<IInspectable> parent;
            FindCollectionParentOfTile(tileId, this, &parent);
            RETURN_HR_IF(E_INVALIDARG, parent == nullptr);

            auto existingTilePrivate = wil::com_query<ICuratedTilePrivate>(existingTile);
            if (newParent == nullptr) {
                _transformerRoot->AddTile(existingTilePrivate->GetTransformerData());
                _tiles[existingTilePrivate->GetTransformerData()->GetLayoutId()] = existingTile;
            } else {
                auto newParentPrivate = wil::com_query<ICuratedTileGroupPrivate>(newParent);
                newParentPrivate->AddTile(existingTilePrivate.get());
            }

            wil::com_ptr<ICuratedTileCollection> parentCollection;
            wil::com_ptr<utctc::ICuratedTileGroup> parentGroup;

            parentCollection = parent.try_query<ICuratedTileCollection>();
            if (parentCollection != nullptr) {
                LOG_IF_FAILED(parentCollection->RemoveTile(tileId));
            } else {
                parentGroup = parent.query<utctc::ICuratedTileGroup>();
                LOG_IF_FAILED(parentGroup->RemoveTile(tileId));
            }

            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::AddTile(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outResult) {

        *outResult = nullptr;

        try {
            std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedTile> transformerTile =
                _transformerRoot->CreateTile(identifier);

            wil::com_ptr<utctc::ICuratedTile> tile;
            RETURN_IF_FAILED(Microsoft::WRL::MakeAndInitialize<CuratedTile>(&tile, transformerTile));

            _tiles[transformerTile->GetLayoutId()] = tile.get();
            LOG_IF_FAILED(OnTileAddedWithinCollection(identifier));
            tile.copy_to(outResult);

            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::AddTileWithId(ut::IUnifiedTileIdentifier* identifier, GUID tileId,
            utctc::ICuratedTile** outResult) {
        *outResult = nullptr;

        try {
            std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedTile> transformerTile =
                _transformerRoot->CreateTile(tileId, identifier);

            wil::com_ptr<utctc::ICuratedTile> tile;
            RETURN_IF_FAILED(Microsoft::WRL::MakeAndInitialize<CuratedTile>(&tile, transformerTile));

            _tiles[transformerTile->GetLayoutId()] = tile.get();
            LOG_IF_FAILED(OnTileAddedWithinCollection(identifier));
            tile.copy_to(outResult);

            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::GetTile(GUID tileId, utctc::ICuratedTile** outResult) {
        *outResult = nullptr;

        auto it = _tiles.find(tileId);
        try {
            if (it != _tiles.end()) {
                it->second.copy_to(outResult);
            }
            RETURN_HR_IF(E_INVALIDARG, *outResult == nullptr);
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::DeleteTile(GUID tileId) {

        return UnparentTile(tileId, UnparentItemOptions_Delete);
    }

    HRESULT CuratedTileCollectionBase::RemoveTile(GUID tileId) {

        return UnparentTile(tileId, UnparentItemOptions_Remove);
    }

    HRESULT CuratedTileCollectionBase::Commit() {
        wil::com_ptr<wf::IAsyncAction> actionIgnored;
        return CommitAsync(&actionIgnored);
    }

    HRESULT CuratedTileCollectionBase::CommitAsync(wf::IAsyncAction** outResult) {
        try {
            return CommitAsyncInternal(nullptr, outResult);
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::CommitAsyncWithTimerBypass(wf::IAsyncAction** outResult) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        try {
            RETURN_IF_FAILED(CommitAsyncInternal(nullptr, outResult));

            auto inner = [this, thisStrong = wil::com_ptr(this)]() -> Concurrency::task<void> {
                wil::com_ptr<ICuratedTileCollectionTransformer> transformer;
                CreateCuratedTileCollectionTransformer(nullptr, _user.get(), &transformer);
                return transformer->CommitAsyncWithTimerBypass(_transformerRoot->GetLayoutName()->c_str());
            };

            RETURN_IF_FAILED(
                wil::run_when_complete_nothrow(*outResult, [inner = std::move(inner)](HRESULT) -> void {
                    try {
                        (void)WaitTask(inner());
                    }
                    CATCH_LOG()
                }));

            return S_OK;
        }
        CATCH_RETURN()
    }

    // @MOD We're only replacing StartTileCollection, where its CheckForUpdate override does not call this
    // super method
    HRESULT CuratedTileCollectionBase::ResetToDefault() {
        FAIL_FAST_HR(E_NOTIMPL);
    }

    HRESULT CuratedTileCollectionBase::ResetToDefaultAsync(wf::IAsyncAction** outResult) {
        return E_NOTIMPL;
    }

    // @MOD We're only replacing StartTileCollection, where its CheckForUpdate override does not call this
    // super method
    HRESULT CuratedTileCollectionBase::CheckForUpdate() {
        FAIL_FAST_HR(E_NOTIMPL);
    }

    HRESULT CuratedTileCollectionBase::GetCustomProperty(const HSTRING key, HSTRING* outResult) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        Microsoft::WRL::Wrappers::HString result;
        try {
            result.Set(_transformerRoot->GetCustomProperty(WindowsGetStringRawBuffer(key, nullptr)).c_str());
            *outResult = result.Detach();
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::HasCustomProperty(const HSTRING key, boolean* outResult) {
        try {
            *outResult = _transformerRoot->HasCustomProperty(WindowsGetStringRawBuffer(key, nullptr));
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::RemoveCustomProperty(const HSTRING key) {
        try {
            _transformerRoot->RemoveCustomProperty(WindowsGetStringRawBuffer(key, nullptr));
            return S_OK;
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::SetCustomProperty(const HSTRING key, HSTRING value) {
        try {
            _transformerRoot->SetCustomProperty(WindowsGetStringRawBuffer(key, nullptr),
                WindowsGetStringRawBuffer(value, nullptr));
            return S_OK;
        }
        CATCH_RETURN()
    }

    // @MOD Skipped this because IPackageManagerInternal changes often without GUID changes
    HRESULT CuratedTileCollectionBase::EnsureTileRegistration() {
        return S_OK;
    }

    HRESULT CuratedTileCollectionBase::ResurrectTile(
            std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedTile> transformerTile,
            const GUID& tileId) {
        using namespace DataStoreCache::CuratedTileCollectionTransformer;

        wil::com_ptr<ICuratedTileCollectionTransformer> transformer;
        CreateCuratedTileCollectionTransformer(nullptr, _user.get(), &transformer);

        RECT layoutRect = transformerTile->GetLayoutRect();

        wf::Size size;
        size.Width = (float)(layoutRect.right - layoutRect.left);
        size.Height = (float)(layoutRect.bottom - layoutRect.top);

        wf::Point location;
        location.X = (float)layoutRect.left;
        location.Y = (float)layoutRect.top;

        wil::com_ptr<utctc::ICuratedTileGroup> group;
        wil::com_ptr<utctc::ICuratedTile> tile;

        if (SUCCEEDED(GetGroupRecursive(tileId, &group))) {
            RETURN_IF_FAILED(group->AddTile(transformerTile->GetTileIdentifier().get(), &tile));
        } else {
            RETURN_IF_FAILED(AddTile(transformerTile->GetTileIdentifier().get(), &tile));
        }

        RETURN_IF_FAILED(tile->put_Location(location));
        RETURN_IF_FAILED(tile->put_Size(size));

        return S_OK;
    }

    HRESULT CuratedTileCollectionBase::OnTileAddedWithinCollection(ut::IUnifiedTileIdentifier* identifier) {
        if ((_options & CuratedTileCollectionOptionsInternal_Placeholder) != 0) {
            if (!_bInstallPlaceholderTilesOnNextCommit && !_placeholderTileTransformer->HasTile(identifier)) {
                _bInstallPlaceholderTilesOnNextCommit = true;
            }

            _placeholderTileTransformer->AddTileToCollection(identifier,
                Microsoft::WRL::Wrappers::HStringReference(_transformerRoot->GetLayoutName()->c_str()).Get());
        }

        return S_OK;
    }

    HRESULT CuratedTileCollectionBase::OnTileRemovedWithinCollection(ut::IUnifiedTileIdentifier* identifier) {
        if ((_options & CuratedTileCollectionOptionsInternal_Placeholder) != 0) {
            _placeholderTileTransformer->RemoveTileFromCollection(identifier,
                Microsoft::WRL::Wrappers::HStringReference(_transformerRoot->GetLayoutName()->c_str()).Get());
        }

        return S_OK;
    }

    CuratedTileCollectionBase::CuratedTileCollectionBase()
        : _options(CuratedTileCollectionOptionsInternal_Batched), _userContextToken(0),
          _bInstallPlaceholderTilesOnNextCommit(false), _bCommitOnDestroy(true) {
    }

    CuratedTileCollectionBase::~CuratedTileCollectionBase() {
        if (_bCommitOnDestroy) {
            CuratedTileCollectionBase::Commit();
        }
    }

    HRESULT CuratedTileCollectionBase::CommitAsyncInternal(std::function<void()>&& callback,
            wf::IAsyncAction** outAction) {
        using namespace Windows::Internal;

        HRESULT hr;

        if (_batchCookie != nullptr) {
            bool bInstallPlaceholderTiles = _bInstallPlaceholderTilesOnNextCommit;
            _bInstallPlaceholderTilesOnNextCommit = false;

            wil::com_ptr<ABI::Windows::System::IUser> user = _user;
            Concurrency::task<void> task = _transformerRoot->EndBatchUpdate(_batchCookie);

            hr = MakeAsyncAction<Microsoft::WRL::DisableCausality>(
                ComTaskPoolHandler(TaskApartment::MTA, TaskOptions::SyncNesting), outAction, BaseTrust,
                [user, task, bInstallPlaceholderTiles, callback = std::move(callback)](
                    CNoResult&) -> HRESULT {
                    try {
                        (void)WaitTask(task);

                        if (bInstallPlaceholderTiles) {
                            PlaceholderTileWnf data;
                            data.operation = 1;
                            data.userContextToken = UserHelpers::GetUserContextToken(user.get());
                            RtlPublishWnfStateData(WNF_SHEL_INSTALL_PLACEHOLDER_TILES, nullptr, &data,
                                sizeof(data), nullptr);
                        }

                        if (callback != nullptr) {
                            callback();
                        }
                        return S_OK;
                    }
                    CATCH_RETURN()
                });

            _batchCookie = nullptr;
        } else {
            hr = MakeAsyncAction<Microsoft::WRL::DisableCausality>(
                ComTaskPoolHandler(TaskApartment::MTA, TaskOptions::SyncNesting), outAction, BaseTrust,
                [callback = std::move(callback)](CNoResult&) -> HRESULT {
                    if (callback != nullptr) {
                        callback();
                    }
                    return S_OK;
                });
        }

        BeginBatchIfNecessary();
        RETURN_IF_FAILED(hr);

        return S_OK;
    }

    void CuratedTileCollectionBase::BeginBatchIfNecessary() {
        if (_transformerRoot != nullptr && (_options & CuratedTileCollectionOptionsInternal_Batched) != 0) {
            _batchCookie = _transformerRoot->BeginBatchUpdate();
        }
    }

    bool CuratedTileCollectionBase::TryFindTileAndParentGroup(ut::IUnifiedTileIdentifier* const identifier,
            utctc::ICuratedTile** outTile, utctc::ICuratedTileGroup** outGroup) {
        if (outTile != nullptr) {
            *outTile = nullptr;
        }
        if (outGroup != nullptr) {
            *outGroup = nullptr;
        }

        wil::com_ptr<utctc::ICuratedTile> foundTile;
        wil::com_ptr<utctc::ICuratedTileGroup> foundGroup;

        for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTile>>& pair : _tiles) {
            wil::com_ptr<ut::IUnifiedTileIdentifier> otherIdentifier;
            THROW_IF_FAILED(pair.second->get_Identifier(&otherIdentifier));

            boolean bEqual = FALSE;
            THROW_IF_FAILED(identifier->IsEqual(otherIdentifier.get(), &bEqual));
            if (bEqual) {
                foundTile = pair.second.get();
                break;
            }
        }

        for (const std::pair<const GUID, wil::com_ptr<utctc::ICuratedTileGroup>>& pair : _groups) {
            if (TryFindTileAndParentGroupInGroup(pair.second.get(), identifier, &foundTile, &foundGroup)) {
                break;
            }
        }

        bool bFound = foundTile != nullptr;

        if (outTile != nullptr && foundTile != nullptr) {
            *outTile = foundTile.detach();
        }
        if (outGroup != nullptr && foundGroup != nullptr) {
            *outGroup = foundGroup.detach();
        }

        return bFound;
    }

    bool CuratedTileCollectionBase::TryFindTileAndParentGroupInGroup(utctc::ICuratedTileGroup* const group,
            ut::IUnifiedTileIdentifier* const identifier, utctc::ICuratedTile** outTile,
            utctc::ICuratedTileGroup** outGroup) {
        if (outTile != nullptr) {
            *outTile = nullptr;
        }
        if (outGroup != nullptr) {
            *outGroup = nullptr;
        }

        wil::com_ptr<utctc::ICuratedTile> foundTile;
        wil::com_ptr<utctc::ICuratedTileGroup> foundGroup;

        EnumerateAllTilesInGroupRecursive(group,
            [&foundTile, &foundGroup, identifier](utctc::ICuratedTileGroup* group, REFGUID key,
                utctc::ICuratedTile* value) -> bool {
                wil::com_ptr<ut::IUnifiedTileIdentifier> otherIdentifier;
                THROW_IF_FAILED(value->get_Identifier(&otherIdentifier));

                boolean bEqual = FALSE;
                THROW_IF_FAILED(identifier->IsEqual(otherIdentifier.get(), &bEqual));
                if (bEqual) {
                    foundTile = value;
                    foundGroup = group;
                }

                return !bEqual;
            });

        bool bFound = foundTile != nullptr;

        if (outTile != nullptr && foundTile != nullptr) {
            *outTile = foundTile.detach();
        }
        if (outGroup != nullptr && foundGroup != nullptr) {
            *outGroup = foundGroup.detach();
        }

        return bFound;
    }

    void CuratedTileCollectionBase::PopulateFromTransformerData() {
        _groups.clear();
        _tiles.clear();

        for (const auto& pair : _transformerRoot->GetGroups()) {
            wil::com_ptr<utctc::ICuratedTileGroup> group;
            THROW_IF_FAILED(Microsoft::WRL::MakeAndInitialize<CuratedTileGroup>(&group, pair.second, this));
            _groups[pair.first] = group.get();
        }

        for (const auto& pair : _transformerRoot->GetTiles()) {
            wil::com_ptr<utctc::ICuratedTile> tile;
            THROW_IF_FAILED(Microsoft::WRL::MakeAndInitialize<CuratedTile>(&tile, pair.second));
            _tiles[pair.first] = tile.get();
        }
    }

    // TODO Do the returns like the other overload, and check disasm
    HRESULT CuratedTileCollectionBase::GetGroupRecursive(const GUID& groupId,
            utctc::ICuratedTileGroup** outGroup) {
        HRESULT hr = S_OK;
        *outGroup = nullptr;

        wil::com_ptr<utctc::ICuratedTileGroup> groupUnused;
        if (FAILED(GetGroup(groupId, outGroup))) {
            wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups;
            RETURN_IF_FAILED(GetGroups(&groups));

            for (const auto& pair : wil::iterable_range(
                    groups.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>()
                    .get())) {
                wil::com_ptr<utctc::ICuratedTileGroup> parentGroup;
                RETURN_IF_FAILED(pair->get_Value(&parentGroup));
                if (SUCCEEDED(GetGroupRecursive(parentGroup.get(), groupId, outGroup))) {
                    return hr;
                }
            }

            hr = E_INVALIDARG;
        }

        return hr;
    }

    HRESULT CuratedTileCollectionBase::GetGroupRecursive(utctc::ICuratedTileGroup* parentGroup,
            const GUID& groupId, utctc::ICuratedTileGroup** outGroup) {
        *outGroup = nullptr;
        if (SUCCEEDED(parentGroup->GetGroup(groupId, outGroup))) {
            return S_OK;
        }

        wil::com_ptr<wfc::IMapView<GUID, utctc::ICuratedTileGroup*>> groups;
        RETURN_IF_FAILED(parentGroup->GetGroups(&groups));

        auto groupsIterable =
            groups.query<wfc::IIterable<wfc::IKeyValuePair<GUID, utctc::ICuratedTileGroup*>*>>();
        for (const auto& pair : wil::iterable_range(groupsIterable.get())) {
            wil::com_ptr<utctc::ICuratedTileGroup> group;
            RETURN_IF_FAILED(pair->get_Value(&group));
            if (SUCCEEDED(GetGroupRecursive(group.get(), groupId, outGroup))) {
                return S_OK;
            }
        }

        return E_INVALIDARG;
    }

    HRESULT CuratedTileCollectionBase::UnparentGroup(const GUID& groupId, UnparentItemOptions options) {
        try {
            auto it = _groups.find(groupId);
            if (it != _groups.end()) {
                _groups.erase(groupId);

                if (options == UnparentItemOptions_Remove) {
                    _transformerRoot->RemoveGroup(groupId);
                } else {
                    _transformerRoot->DeleteGroup(groupId);
                }

                return S_OK;
            }
            RETURN_HR(E_INVALIDARG);
        }
        CATCH_RETURN()
    }

    HRESULT CuratedTileCollectionBase::UnparentTile(const GUID& tileId, UnparentItemOptions options) {
        try {
            auto it = _tiles.find(tileId);
            if (it != _tiles.end()) {
                wil::com_ptr<ut::IUnifiedTileIdentifier> identifier;
                THROW_IF_FAILED(it->second->get_Identifier(&identifier));

                _tiles.erase(tileId);

                if (options == UnparentItemOptions_Remove) {
                    _transformerRoot->RemoveTile(tileId);
                } else {
                    _transformerRoot->DeleteTile(tileId);
                }

                LOG_IF_FAILED(OnTileRemovedWithinCollection(identifier.get()));
                return S_OK;
            }
            RETURN_HR(E_INVALIDARG);
        }
        CATCH_RETURN()
    }
}
