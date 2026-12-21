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
#include "EmptyColumnCollapseMigrationHandler.h"

CEmptyColumnCollapseMigrationHandler::CEmptyColumnCollapseMigrationHandler() {}

HRESULT CEmptyColumnCollapseMigrationHandler::MigrateItems(ICellArrayManager* pSourceCellArrayManager,
        ICellArrayManager* pDestinationCellArrayManager, IItemCellAssignor* pTileCellAssignor) {
    Geometry::CSize sizeMaxDestinationBounds = pDestinationCellArrayManager->GetMaximumCellArrayDimensions();
    Geometry::CSize sizeMaxSourceBounds = pSourceCellArrayManager->GetMaximumCellArrayDimensions();
    Geometry::CRect sizeCurrentSourceBounds = pSourceCellArrayManager->GetCurrentCellArrayBounds();
    int columnsToCollapse = sizeMaxSourceBounds.cx - sizeMaxDestinationBounds.cx;
    RETURN_HR_IF_EXPECTED(E_INVALIDARG, columnsToCollapse <= 0);
    RETURN_HR_IF(E_INVALIDARG, sizeMaxSourceBounds.cx <= 0); // 17
    CCoSimpleArray<int> amountsToShift;
    amountsToShift.Resize(sizeMaxSourceBounds.cx, 0);
    int numEmptyColumnsFound = 0;
    for (int i = sizeMaxSourceBounds.cx - 1; i >= 0 && numEmptyColumnsFound < columnsToCollapse; --i) {
        Geometry::CRect rectForColumn(i, 0, i + 1, sizeCurrentSourceBounds.GetHeight());
        CSet<GUID> itemsInColumn;
        RETURN_IF_FAILED(pSourceCellArrayManager->GetItemsInRect(rectForColumn, &itemsInColumn)); // 29
        if (itemsInColumn.GetCount() == 0) {
            for (int j = i + 1; j < sizeMaxSourceBounds.cx; ++j) {
                ++amountsToShift[j];
            }
            ++numEmptyColumnsFound;
        }
    }
    RETURN_HR_IF_EXPECTED(E_INVALIDARG, numEmptyColumnsFound != columnsToCollapse);
    for (int i = 0; i < sizeMaxSourceBounds.cx; ++i) {
        Geometry::CRect rectForColumn(i, 0, i + 1, sizeCurrentSourceBounds.GetHeight());
        CSet<GUID> itemsInColumn;
        RETURN_IF_FAILED(pSourceCellArrayManager->GetItemsInRect(rectForColumn, &itemsInColumn)); // 52
        HRESULT enumerateResult = S_OK;
        itemsInColumn.Enumerate([i, &enumerateResult, &amountsToShift, &pSourceCellArrayManager,
                &pDestinationCellArrayManager](REFGUID itemID) -> bool {
            Geometry::CRect itemBounds;
            enumerateResult = pSourceCellArrayManager->GetItemBounds(itemID, itemBounds);
            if (SUCCEEDED(enumerateResult) && itemBounds.left == i) {
                Geometry::CRect newBounds(itemBounds.left - amountsToShift[i], itemBounds.top,
                    itemBounds.right - amountsToShift[i], itemBounds.bottom);
                enumerateResult = pDestinationCellArrayManager->SetItem(itemID, newBounds,
                    SIO_SEND_BOUNDS_UPDATE);
            }
            return SUCCEEDED(enumerateResult);
        });
        RETURN_IF_FAILED(enumerateResult); // 72
    }
    return S_OK;
}

HRESULT CEmptyColumnCollapseMigrationHandler::SetUnassignedItemId(REFGUID unassignedItemId) {
    if (unassignedItemId == GUID_NULL) {
        return S_OK;
    }
    return E_INVALIDARG;
}
