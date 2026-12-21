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

#include <Windows.h>
#include "Geometry.h"
#include "Set.h"

MIDL_INTERFACE("92a95f12-bd8c-4327-93f9-898f0bb01d61")
ICellArray : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CloneArray(ICellArray**) = 0;
    virtual const GUID STDMETHODCALLTYPE GetCellValue(const int, const int) = 0;
    virtual const Geometry::CRect& STDMETHODCALLTYPE GetArrayBounds() = 0;
    virtual void STDMETHODCALLTYPE GetItemsInRect(const Geometry::CRect&, CSet<GUID>*) = 0;
    virtual void STDMETHODCALLTYPE FixCoordinatesToBeNonNegative() = 0;
    virtual HRESULT STDMETHODCALLTYPE SetItem(REFGUID, const Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetArrayBounds(const Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddIgnoredItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveIgnoredItem(REFGUID) = 0;
};

MIDL_INTERFACE("da5ab758-b158-4490-963c-87916bd8049a")
ICellArrayManagerCallback : IUnknown {
    virtual void STDMETHODCALLTYPE ItemBoundsUpdated(REFGUID, const Geometry::CRect&) = 0;
    virtual void STDMETHODCALLTYPE CellArrayBoundsUpdated(const Geometry::CRect&) = 0;
    virtual void STDMETHODCALLTYPE ItemRemovedPending(REFGUID) = 0;
    virtual void STDMETHODCALLTYPE ItemRemoved(REFGUID) = 0;
};

enum SET_ITEM_OPTIONS {
    SIO_NONE = 0x0,
    SIO_SEND_BOUNDS_UPDATE = 0x1,
};

// @Note: Same GUID as IItemLayoutResolver
MIDL_INTERFACE("dd5c8f3a-3ca5-4964-a162-192c9b8fd2bc")
ICellArrayManager : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE RegisterCallback(ICellArrayManagerCallback*) = 0;
    virtual HRESULT STDMETHODCALLTYPE UnregisterCallback(ICellArrayManagerCallback*) = 0;
    virtual const Geometry::CRect& STDMETHODCALLTYPE GetCurrentCellArrayBounds() = 0;
    virtual const Geometry::CSize& STDMETHODCALLTYPE GetMaximumCellArrayDimensions() = 0;
    virtual bool STDMETHODCALLTYPE IsEmpty() = 0;
    virtual bool STDMETHODCALLTYPE IsValidRect(const Geometry::CRect&) = 0;
    virtual bool STDMETHODCALLTYPE IsValidCellCoordinate(const Geometry::CPoint&) = 0;
    virtual const GUID STDMETHODCALLTYPE GetItemAtCell(const int, const int) = 0;
    virtual bool STDMETHODCALLTYPE IsRectEmpty(const Geometry::CRect) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetItemsInRect(const Geometry::CRect, CSet<GUID>*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetItemsOutsideOfRect(const Geometry::CRect, CSet<GUID>*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetItemBounds(REFGUID, Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetBoundingRectForItems(const CSet<GUID>&, Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetLayoutBoundsWithoutItem(REFGUID, RECT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE ContainRectInsideFixedArrayBounds(Geometry::CRect&) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetMaximumCellArrayDimensions(const int, const int) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetItem(REFGUID, Geometry::CRect, SET_ITEM_OPTIONS) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveItemUncommitted(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE InsertEmptyColumn(Geometry::CRect, bool) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveItemUncommitted(REFGUID, Geometry::CRect) = 0;
    virtual HRESULT STDMETHODCALLTYPE SwapItemsUncommitted(REFGUID, REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE InsertItemUncommitted(REFGUID, const Geometry::CRect) = 0;
    virtual HRESULT STDMETHODCALLTYPE AddIgnoredItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE RemoveIgnoredItem(REFGUID) = 0;
    virtual HRESULT STDMETHODCALLTYPE CommitChanges() = 0;
    virtual HRESULT STDMETHODCALLTYPE AbandonChanges() = 0;
    virtual HRESULT STDMETHODCALLTYPE FixCoordinatesToBeNonNegative() = 0;
};

MIDL_INTERFACE("7ae8c636-b6f2-48db-a6ef-88bb015c01cb")
IItemCellAssignor : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetCellArray(ICellArrayManager* cellArrayManager) = 0;
    virtual HRESULT STDMETHODCALLTYPE CalculateLocationForNewItem(const Geometry::CSize& sizeItemCells,
        Geometry::CRect* rcNewBounds) = 0;
};

MIDL_INTERFACE("c44d7f05-9680-4583-a2de-090cd1645d1a")
IItemMigrationHandler : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE MigrateItems(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager, IItemCellAssignor* pTileCellAssignor) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetUnassignedItemId(REFGUID unassignedItemId) = 0;
};

MIDL_INTERFACE("16d714e3-2917-489e-81f1-fbd6b8e72742")
IItemLayoutCollapseHandler : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE SetCellArray(ICellArrayManager* cellArrayManager) = 0;
    virtual HRESULT STDMETHODCALLTYPE Collapse(const Geometry::CRect& sourceCells,
        const Geometry::CRect& targetCells) = 0;
};
