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
#include "ColumnChangeMigrationHandler.h"

HRESULT CColumnChangeMigrationHandler::MigrateItems(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager, IItemCellAssignor* pTileCellAssignor) {
    Geometry::CSize sizeMaxSourceBounds;
    sizeMaxSourceBounds.cx = pSourceCellArrayManager->GetMaximumCellArrayDimensions().cx;
    Geometry::CSize sizeMaxDestinationBounds;
    sizeMaxDestinationBounds.cx = pDestinationCellArrayManager->GetMaximumCellArrayDimensions().cx;
    if (sizeMaxSourceBounds.cx > sizeMaxDestinationBounds.cx) {
        return _ToNarrowerLayout(pSourceCellArrayManager, pDestinationCellArrayManager, pTileCellAssignor);
    }
    return _ToWiderLayout(pSourceCellArrayManager, pDestinationCellArrayManager);
}

HRESULT CColumnChangeMigrationHandler::SetUnassignedItemId(REFGUID unassignedItemId) {
    if (unassignedItemId == GUID_NULL) {
        return S_OK;
    }
    return E_INVALIDARG;
}

HRESULT CColumnChangeMigrationHandler::_ToWiderLayout(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager) {
    CSet<GUID> setAllItems;
    HRESULT hr = pSourceCellArrayManager->GetItemsInRect(pSourceCellArrayManager->GetCurrentCellArrayBounds(),
        &setAllItems);
    if (SUCCEEDED(hr)) {
        (void)setAllItems.Enumerate([&hr, &pSourceCellArrayManager,
                &pDestinationCellArrayManager](REFGUID key) -> bool {
            Geometry::CRect rcTileBounds;
            hr = pSourceCellArrayManager->GetItemBounds(key, rcTileBounds);
            if (SUCCEEDED(hr)) {
                hr = pDestinationCellArrayManager->SetItem(key, rcTileBounds, SIO_SEND_BOUNDS_UPDATE);
            }
            return SUCCEEDED(hr);
        });
    }
    return hr;
}

HRESULT CColumnChangeMigrationHandler::_ToNarrowerLayout(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager, IItemCellAssignor* pTileCellAssignor) {
    CSet<GUID> setAllItems;
    CSet<GUID> setOverflowedItems;
    HRESULT hr = pSourceCellArrayManager->GetItemsInRect(pSourceCellArrayManager->GetCurrentCellArrayBounds(),
        &setAllItems);
    if (SUCCEEDED(hr)) {
        (void)setAllItems.Enumerate([&hr, &pSourceCellArrayManager, &pDestinationCellArrayManager,
                &setOverflowedItems](REFGUID tileID) -> bool {
            Geometry::CRect rcTileBounds;
            hr = pSourceCellArrayManager->GetItemBounds(tileID, rcTileBounds);
            if (SUCCEEDED(hr)) {
                if (pDestinationCellArrayManager->IsValidRect(rcTileBounds)) {
                    hr = pDestinationCellArrayManager->SetItem(tileID, rcTileBounds, SIO_SEND_BOUNDS_UPDATE);
                } else {
                    setOverflowedItems.Add(tileID);
                }
            }
            return SUCCEEDED(hr);
        });
        if (SUCCEEDED(hr)) {
            (void)setOverflowedItems.Enumerate([&hr, &pSourceCellArrayManager, &pTileCellAssignor,
                    &pDestinationCellArrayManager](REFGUID tileID) -> bool {
                if (SUCCEEDED(hr)) {
                    Geometry::CRect rcTileBounds;
                    Geometry::CRect rcNewTileCellBounds;

                    hr = pSourceCellArrayManager->GetItemBounds(tileID, rcTileBounds);
                    if (SUCCEEDED(hr)) {
                        hr = pTileCellAssignor->CalculateLocationForNewItem(rcTileBounds.GetSize(),
                            &rcNewTileCellBounds);
                    }
                    if (SUCCEEDED(hr)) {
                        hr = pDestinationCellArrayManager->SetItem(tileID, rcNewTileCellBounds,
                            SIO_SEND_BOUNDS_UPDATE);
                    }
                }
                return SUCCEEDED(hr);
            });
        }
    }
    return hr;
}
