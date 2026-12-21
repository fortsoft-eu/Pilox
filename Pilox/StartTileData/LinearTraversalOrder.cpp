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
#include "LinearTraversalOrder.h"

EXTERN_C static const inline GUID c_emptyCellValue = {};

HRESULT CLinearTraversalOrder::GetAdjacent(const LayoutNavigationDirection direction,
        const POINT startingCell, POINT* endingCell, GUID* itemID) {
    RETURN_HR_IF_EXPECTED(E_INVALIDARG,
        direction != LayoutNavigationDirection_Left && direction != LayoutNavigationDirection_Right);
    RECT bounds;
    RETURN_IF_FAILED(m_layoutResolver->GetLayoutBounds(&bounds)); // 40
    GUID localID = c_emptyCellValue;
    int delta = direction == LayoutNavigationDirection_Right ? 1 : -1;
    POINT checkCell = { startingCell.x + delta, startingCell.y };
    while (checkCell.y < bounds.bottom - bounds.top && checkCell.y >= 0) {
        while (checkCell.x < bounds.right - bounds.left && checkCell.x >= 0) {
            GUID tempID;
            RETURN_IF_FAILED(m_layoutResolver->GetItemByCell(checkCell, &tempID)); // 53
            if (tempID != c_emptyCellValue) {
                RECT itemBounds;
                RETURN_IF_FAILED(m_layoutResolver->GetItemBounds(tempID, &itemBounds)); // 57
                if (itemBounds.left == checkCell.x && itemBounds.top == checkCell.y) {
                    localID = tempID;
                    break;
                }
            }
            checkCell.x += delta;
        }
        if (localID == c_emptyCellValue) {
            checkCell.x = direction == LayoutNavigationDirection_Right ? 0 : bounds.right - bounds.left - 1;
            checkCell.y += delta;
            continue;
        }
        break;
    }
    *endingCell = checkCell;
    *itemID = localID;
    if (localID == c_emptyCellValue) {
        return TYPE_E_ELEMENTNOTFOUND;
    }
    return S_OK;
}

HRESULT CLinearTraversalOrder::GetFirst(POINT* endingCell, GUID* itemID) {
    GUID localItemID = c_emptyCellValue;
    RETURN_IF_FAILED(m_layoutResolver->GetItemByCell(POINT{}, &localItemID)); // 16
    POINT localEndingCell = {};
    HRESULT hr = S_OK;
    if (localItemID == c_emptyCellValue) {
        hr = GetAdjacent(LayoutNavigationDirection_Right, POINT{}, &localEndingCell, &localItemID);
    }
    RETURN_HR_IF(hr, FAILED(hr) && hr != TYPE_E_ELEMENTNOTFOUND); // 23
    *itemID = localItemID;
    *endingCell = localEndingCell;
    return hr;
}
