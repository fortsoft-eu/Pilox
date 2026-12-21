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

#include "ItemLayoutResolver.h"

class CGroupsLayoutResolver : public CItemLayoutResolver {

public:
    CGroupsLayoutResolver();
    ~CGroupsLayoutResolver() override;

    HRESULT RuntimeClassInitialize() override;

    //~ Begin IItemLayoutResolver Interface
    STDMETHODIMP ResizeItemUncommitted(REFGUID itemID, const SIZE sizeItemCells) override;
    STDMETHODIMP AddNewContainer(REFGUID containerID, IItemLayoutResolver* resolver) override;
    STDMETHODIMP AddContainer(REFGUID containerID, IItemLayoutResolver* resolver,
        const POINT destination) override;
    STDMETHODIMP AddSizedContainer(REFGUID containerID, IItemLayoutResolver* pResolver,
        const RECT destination) override;
    STDMETHODIMP InsertContainerUncommitted(REFGUID containerID, IItemLayoutResolver* resolver,
        const POINT destination) override;
    STDMETHODIMP GetLayoutResolverForContainer(REFGUID containerID,
        IItemLayoutResolver** ppResolver) override;
    STDMETHODIMP RemoveItemUncommitted(REFGUID itemID) override;
    STDMETHODIMP SetContainerMargins(const RECT containerMargins) override;
    STDMETHODIMP GetContainerMargins(RECT* containerMargins) override;
    STDMETHODIMP MigrateItems(IItemLayoutResolver* pSourceLayout,
        const LayoutMigrationOptions migrationOptions) override;
    STDMETHODIMP GetContainerSizeWithMargins(REFGUID containerID, SIZE* size) override;
    STDMETHODIMP CommitChanges() override;
    //~ End IItemLayoutResolver Interface

    //~ Begin IGroupBoundsChangeNotification Interface
    STDMETHODIMP_(void) NewItemAddedBegin() override;
    STDMETHODIMP_(void) NewItemAddedEnd() override;
    STDMETHODIMP_(void) OnItemsMigrated(IItemLayoutResolver* pDestinationLayoutResolver,
        REFGUID groupID) override;
    STDMETHODIMP GroupBoundsChanged(REFGUID groupID) override;
    STDMETHODIMP_(void) GroupEmptiedPending(REFGUID groupID) override;
    STDMETHODIMP_(void) GroupEmptied() override;
    //~ End IGroupBoundsChangeNotification Interface

    //~ Begin ICellArrayManagerCallback Interface
    STDMETHODIMP_(void) ItemRemoved(REFGUID itemID) override;
    //~ End ICellArrayManagerCallback Interface

    bool IsGroupPendingRemoval();

protected:
    //~ Begin CItemLayoutResolver Interface
    HRESULT _FindTargetDestinationForNewSize(REFGUID itemId, const SIZE& sizeItemCells,
        Geometry::CRect* rcItemBounds) override;
    IItemCellAssignor* _GetCellAssignor() override;
    HRESULT _PrepareLayoutBeforeOperation(const Geometry::CRect& rcSourceCells,
        const Geometry::CRect& rcTargetCells) override;
    HRESULT _CleanupLayoutAfterOperation(const Geometry::CRect& rcSourceCells,
        const Geometry::CRect& rcTargetCells) override;
    HRESULT _RepairLayout() override;
    //~ End CItemLayoutResolver Interface

private:
    struct GroupResolverInternal {
        Microsoft::WRL::ComPtr<IItemLayoutResolver> resolver;
        Microsoft::WRL::ComPtr<class CGroupsLayoutResolverCallbackListener> resolverCallback;
    };

    HRESULT _MigrateItemsForColumnChange(IItemLayoutResolver* pSourceLayout,
        const LayoutMigrationOptions& migrationOptions);
    HRESULT _RegisterForCallbacksWithSubresolver(IItemLayoutResolver* resolver, REFGUID containerID);
    HRESULT _UnregisterFromCallback(REFGUID groupID);
    HRESULT _GetGroupSizeWithMarginFromLayoutResolver(IItemLayoutResolver* resolver,
        Geometry::CSize* size) const;
    HRESULT _PositionGroupAtPoint(IItemLayoutResolver* resolver, const Geometry::CPoint& destination,
        Geometry::CRect* rect);
    HRESULT _GetResolverBoundsWithMargins(REFGUID itemID, Geometry::CRect* bounds);
    HRESULT _EnsureConsistencyWithResolverBounds(REFGUID groupID);

    template <typename T>
    static HRESULT EnumerateGroupsInLayoutOrder(ICellArrayManager* pCellArrayManager, T lambda);

    const int c_groupWidth;

    bool m_newItemBeingAdded;
    GUID m_pendingRemovedGroup{};
    RECT m_containerMargins{};
    Microsoft::WRL::ComPtr<IItemCellAssignor> m_cellAssignor;
    CSimpleHashTable<GUID, GroupResolverInternal> m_groupResolvers;
};
