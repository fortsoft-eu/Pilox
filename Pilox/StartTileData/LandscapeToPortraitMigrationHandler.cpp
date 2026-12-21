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
#include "LandscapeToPortraitMigrationHandler.h"

HRESULT CLandscapeToPortraitMigrationHandler::MigrateItems(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager, IItemCellAssignor*) {
    HRESULT hr = S_OK;
    Geometry::CSize sizeMaxDestinationBounds = pDestinationCellArrayManager->GetMaximumCellArrayDimensions();
    if (sizeMaxDestinationBounds.cx == -1) {
        hr = E_FAIL;
    }
    CSet<GUID> setAllItems;
    if (SUCCEEDED(hr)) {
        hr = pSourceCellArrayManager->GetItemsInRect(pSourceCellArrayManager->GetCurrentCellArrayBounds(),
            &setAllItems);
        if (SUCCEEDED(hr)) {
            setAllItems.Enumerate([&](REFGUID key) -> bool {
                Geometry::CRect rcTileBounds;
                hr = pSourceCellArrayManager->GetItemBounds(key, rcTileBounds);
                if (SUCCEEDED(hr)) {
                    // @Note: Guessed based on name from pdb
                    Geometry::CRect rcInvertedBounds(sizeMaxDestinationBounds.cx - rcTileBounds.bottom,
                        rcTileBounds.left, sizeMaxDestinationBounds.cx - rcTileBounds.top,
                        rcTileBounds.right);
                    hr = pDestinationCellArrayManager->SetItem(key, rcInvertedBounds, SIO_SEND_BOUNDS_UPDATE);
                }
                return SUCCEEDED(hr);
            });
        }
    }
    return hr;
}

HRESULT CLandscapeToPortraitMigrationHandler::SetUnassignedItemId(REFGUID unassignedItemId) {
    if (unassignedItemId == GUID_NULL) {
        return S_OK;
    }
    return E_INVALIDARG;
}
