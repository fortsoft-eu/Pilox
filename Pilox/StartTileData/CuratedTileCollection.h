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

#include "Common.h"

typedef struct _WNF_STATE_NAME {
    ULONG Data[2];
} WNF_STATE_NAME, * PWNF_STATE_NAME;

typedef struct _WNF_TYPE_ID {
    GUID TypeId;
} WNF_TYPE_ID, * PWNF_TYPE_ID;

typedef const WNF_TYPE_ID* PCWNF_TYPE_ID;

EXTERN_C NTSYSAPI NTSTATUS NTAPI RtlPublishWnfStateData(WNF_STATE_NAME StateName, PCWNF_TYPE_ID TypeId,
    const VOID* Buffer, ULONG Length, const VOID* ExplicitScope);

template <typename TFunctor>
bool EnumerateAllTilesInGroupRecursive(utctc::ICuratedTileGroup* group, const TFunctor& functor);

template <typename T>
void FindCollectionParentOfTile(GUID tileId, T instance, IInspectable** outCollectionParent);

template <typename T>
void FindCollectionParentOfGroup(GUID groupId, T instance, IInspectable** outCollectionParent);

namespace WindowsInternal::Shell::UnifiedTile::CuratedTileCollections {
    MIDL_INTERFACE("20477929-b8fb-43e2-9c9e-a346c98180e1")
    ICuratedTileCollectionInternal : utctc::ICuratedTileCollection {
        virtual HRESULT STDMETHODCALLTYPE EnsureTileRegistration() = 0;
        virtual HRESULT STDMETHODCALLTYPE ResurrectTile(std::shared_ptr<
            DataStoreCache::CuratedTileCollectionTransformer::CuratedTile> transformerTile,
            const GUID& tileId) = 0;
        virtual HRESULT STDMETHODCALLTYPE OnTileAddedWithinCollection(ut::IUnifiedTileIdentifier*
            identifier) = 0;
        virtual HRESULT STDMETHODCALLTYPE OnTileRemovedWithinCollection(ut::IUnifiedTileIdentifier*
            identifier) = 0;
    };

    enum CuratedTileCollectionOptionsInternal {
        CuratedTileCollectionOptionsInternal_None = 0,
        CuratedTileCollectionOptionsInternal_Batched = 0x1,
        CuratedTileCollectionOptionsInternal_Placeholder = 0x2,
    };

    DEFINE_ENUM_FLAG_OPERATORS(CuratedTileCollectionOptionsInternal);

    class CuratedTileCollectionBase
            : public Microsoft::WRL::Implements<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::WinRt>,
            Microsoft::WRL::ChainInterfaces<ICuratedTileCollectionInternal, utctc::ICuratedTileCollection>> {

    public:
        //~ Begin utctc::ICuratedTileCollection Interface
        STDMETHODIMP get_CollectionName(HSTRING* outResult) override;
        STDMETHODIMP get_Attributes(utctc::CollectionAttributes* outResult) override;
        STDMETHODIMP put_Attributes(utctc::CollectionAttributes attributes) override;
        STDMETHODIMP get_Version(UINT* outResult) override;
        STDMETHODIMP put_Version(UINT version) override;
        STDMETHODIMP GetGroups(wfc::IMapView<GUID, utctc::ICuratedTileGroup*>** outResult) override;
        STDMETHODIMP GetTiles(wfc::IMapView<GUID, utctc::ICuratedTile*>** outResult) override;
        STDMETHODIMP GetAllTilesInCollection(wfc::IMapView<GUID, utctc::ICuratedTile*>** outResult) override;
        STDMETHODIMP DoesCollectionContainTile(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outTile, boolean* outResult) override;
        STDMETHODIMP FindTileAndParentGroup(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outTile, utctc::ICuratedTileGroup** outGroup, boolean* outResult) override;
        STDMETHODIMP MoveExistingGroupToNewParent(utctc::ICuratedTileGroup* existingGroup,
            utctc::ICuratedTileGroup* newParent) override;
        STDMETHODIMP CreateNewGroup(utctc::ICuratedTileGroup** outGroup) override;
        STDMETHODIMP GetGroup(GUID groupId, utctc::ICuratedTileGroup** outResult) override;
        STDMETHODIMP DeleteGroup(GUID groupId) override;
        STDMETHODIMP RemoveGroup(GUID groupId) override;
        STDMETHODIMP MoveExistingTileToNewParent(utctc::ICuratedTile* existingTile,
            utctc::ICuratedTileGroup* newParent) override;
        STDMETHODIMP AddTile(ut::IUnifiedTileIdentifier* identifier,
            utctc::ICuratedTile** outResult) override;
        STDMETHODIMP AddTileWithId(ut::IUnifiedTileIdentifier* identifier, GUID tileId,
            utctc::ICuratedTile** outResult) override;
        STDMETHODIMP GetTile(GUID tileId, utctc::ICuratedTile** outResult) override;
        STDMETHODIMP DeleteTile(GUID tileId) override;
        STDMETHODIMP RemoveTile(GUID tileId) override;
        STDMETHODIMP Commit() override;
        STDMETHODIMP CommitAsync(wf::IAsyncAction** outResult) override;
        STDMETHODIMP CommitAsyncWithTimerBypass(wf::IAsyncAction** outResult) override;
        STDMETHODIMP ResetToDefault() override;
        STDMETHODIMP ResetToDefaultAsync(wf::IAsyncAction** outResult) override;
        STDMETHODIMP CheckForUpdate() override;
        STDMETHODIMP GetCustomProperty(const HSTRING key, HSTRING* outResult) override;
        STDMETHODIMP HasCustomProperty(const HSTRING key, boolean* outResult) override;
        STDMETHODIMP RemoveCustomProperty(const HSTRING key) override;
        STDMETHODIMP SetCustomProperty(const HSTRING key, HSTRING value) override;
        //~ End utctc::ICuratedTileCollection Interface

        //~ Begin ICuratedTileCollectionInternal Interface
        STDMETHODIMP EnsureTileRegistration() override;
        STDMETHODIMP ResurrectTile(std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer
            ::CuratedTile> transformerTile, const GUID& tileId) override;
        STDMETHODIMP OnTileAddedWithinCollection(ut::IUnifiedTileIdentifier* identifier) override;
        STDMETHODIMP OnTileRemovedWithinCollection(ut::IUnifiedTileIdentifier* identifier) override;
        //~ End ICuratedTileCollectionInternal Interface

        CuratedTileCollectionBase();

        virtual ~CuratedTileCollectionBase();

    protected:
        HRESULT CommitAsyncInternal(std::function<void()>&& callback, wf::IAsyncAction** outAction);
        void BeginBatchIfNecessary();
        bool TryFindTileAndParentGroup(ut::IUnifiedTileIdentifier* const identifier,
            utctc::ICuratedTile** outTile, utctc::ICuratedTileGroup** outGroup);
        static bool TryFindTileAndParentGroupInGroup(utctc::ICuratedTileGroup* const group,
            ut::IUnifiedTileIdentifier* const identifier, utctc::ICuratedTile** outTile,
            utctc::ICuratedTileGroup** outGroup);
        void PopulateFromTransformerData();
        HRESULT GetGroupRecursive(const GUID& groupId, utctc::ICuratedTileGroup** outGroup);
        HRESULT GetGroupRecursive(utctc::ICuratedTileGroup* parentGroup, const GUID& groupId,
            utctc::ICuratedTileGroup** outGroup);
        HRESULT UnparentGroup(const GUID& groupId, UnparentItemOptions options);
        HRESULT UnparentTile(const GUID& tileId, UnparentItemOptions options);

        CuratedTileCollectionOptionsInternal _options;
        std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::CuratedRoot>
            _transformerRoot;
        wil::com_ptr<DataStoreCache::PlaceholderTileTransformer::IPlaceholderTileTransformer>
            _placeholderTileTransformer;
        std::shared_ptr<DataStoreCache::CuratedTileCollectionTransformer::ICuratedCollectionBatchCookieImpl>
            _batchCookie;
        std::unordered_map<GUID, wil::com_ptr<utctc::ICuratedTileGroup>, hashGUIDCuratedTileCollections>
            _groups;
        std::unordered_map<GUID, wil::com_ptr<utctc::ICuratedTile>, hashGUIDCuratedTileCollections>
            _tiles;
        wil::com_ptr<ABI::Windows::System::IUser> _user;
        UINT64 _userContextToken;
        bool _bInstallPlaceholderTilesOnNextCommit;
        bool _bCommitOnDestroy;
    };
}
