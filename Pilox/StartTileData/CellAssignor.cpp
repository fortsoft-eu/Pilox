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
#include "CellAssignor.h"

HRESULT CPortraitTileCellAssignor::SetCellArray(ICellArrayManager* cellArrayManager) {
    _spCellArrayManager = cellArrayManager;
    return S_OK;
}

HRESULT CPortraitTileCellAssignor::CalculateLocationForNewItem(const Geometry::CSize& sizeItemCells,
        Geometry::CRect* rcNewBounds) {
    Geometry::CRect rcMaxBounds = _spCellArrayManager->GetCurrentCellArrayBounds();
    int yStart = max(rcMaxBounds.bottom - sizeItemCells.cy, rcMaxBounds.top);
    return _CalculateLocationForNewItem(yStart, sizeItemCells, rcNewBounds);
}

HRESULT CPortraitTileCellAssignor::_CalculateLocationForNewItem(int yStart,
        const Geometry::CSize& sizeItemCells, Geometry::CRect* rcNewBounds) {
    HRESULT hr = E_FAIL;
    Geometry::CSize sizeMaximumCellArray = _spCellArrayManager->GetMaximumCellArrayDimensions();
    Geometry::CRect rcMaxBounds = _spCellArrayManager->GetCurrentCellArrayBounds();
    for (int nYIndex = yStart; nYIndex < rcMaxBounds.bottom && FAILED(hr); ++nYIndex) {
        for (int nXIndex = rcMaxBounds.left;
                nXIndex < sizeMaximumCellArray.cx - sizeItemCells.cx - rcMaxBounds.left + 1 && FAILED(hr);
                ++nXIndex) {
            Geometry::CRect rcPotentialTileSpot(nXIndex, nYIndex, nXIndex + sizeItemCells.cx,
                nYIndex + sizeItemCells.cy);
            if (_spCellArrayManager->IsValidRect(rcPotentialTileSpot)
                    && _spCellArrayManager->IsRectEmpty(rcPotentialTileSpot)) {
                hr = S_OK;
                *rcNewBounds = rcPotentialTileSpot;
            }
        }
    }
    if (FAILED(hr)) {
        rcNewBounds->left = rcMaxBounds.left;
        rcNewBounds->top = rcMaxBounds.bottom;
        rcNewBounds->right = sizeItemCells.cx;
        rcNewBounds->bottom = rcNewBounds->top + sizeItemCells.cy;
        hr = S_OK;
    }
    return hr;
}

HRESULT CGroupsCellAssignor::CalculateLocationForNewItem(const Geometry::CSize& sizeItemCells,
        Geometry::CRect* newBounds) {
    return _CalculateLocationForNewItem(_spCellArrayManager->GetCurrentCellArrayBounds().top,
        sizeItemCells, newBounds);
}
