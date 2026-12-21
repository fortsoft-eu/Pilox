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
 * Last modified for version 1.0.0.0
 */

#pragma once

#include "GenericTraversalOrder.h"

class CGridTraversalOrder : public CGenericTraversalOrder {

public:
    CGridTraversalOrder() = default;

    //~ Begin ILayoutTraversalOrder Interface
    STDMETHODIMP GetAdjacent(const LayoutNavigationDirection direction, const POINT startingCell,
        POINT* endingCell, GUID* itemID) override;
    STDMETHODIMP GetFirst(POINT* endingCell, GUID* itemID) override;
    //~ End ILayoutTraversalOrder Interface

private:
    HRESULT GetAdjacentHorizontal(IItemLayoutResolver* groupResolver, REFGUID currentGroup,
        const POINT& groupStartCell, const RECT& margins, const POINT& groupRelativeCell,
        const POINT& startingCell, LayoutNavigationDirection direction, POINT* endingCell, GUID* itemID);
    HRESULT GetAdjacentUp(IItemLayoutResolver* groupResolver, REFGUID currentGroup,
        const POINT& groupStartCell, const RECT& margins, const POINT& groupRelativeCell,
        const POINT& startingCell, POINT* endingCell, GUID* itemID);
    HRESULT GetAdjacentDown(IItemLayoutResolver* groupResolver, REFGUID currentGroup,
        const POINT& groupStartCell, const RECT& margins, const POINT& groupRelativeCell,
        const POINT& startingCell, POINT* endingCell, GUID* itemID);
    HRESULT GetClosestVerticallyInGroup(IItemLayoutResolver* groupResolver, const POINT& groupStartCell,
        const RECT& margins, const POINT& startingCell, const UINT startingRow,
        const LayoutNavigationDirection direction, POINT* endingCell, GUID* itemID);
    HRESULT GetClosestInGroupInVerticalBounds(IItemLayoutResolver* groupResolver, const POINT& groupStartCell,
        const RECT& verticalBounds, const POINT& startingCell, const LayoutNavigationDirection direction,
        POINT* endingCell, GUID* itemID);
    HRESULT GetClosestInVerticalBounds(const POINT& startingCell, const RECT& verticalBounds,
        REFGUID currentGroup, const LayoutNavigationDirection direction, POINT* endingCell, GUID* itemID);
    void ConvertAbsoluteCellToRelativeCell(const POINT& groupStartCell, const RECT& margins,
        const POINT& absoluteCell, POINT* relativeCell);
    HRESULT ConvertAbsoluteVerticalBoundsToRelativeVerticalBounds(const POINT& groupStartCell,
        const Geometry::CRect& groupBounds, const RECT& margins, const RECT& absoluteBounds,
        RECT* relativeBounds);
    HRESULT GetVerticalBounds(IItemLayoutResolver* groupResolver, const POINT& groupStartCell,
        const RECT& margins, const POINT& groupRelativeCell, RECT* verticalBounds);
};
