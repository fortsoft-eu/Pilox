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
#include "GenericTraversalOrder.h"

using namespace Microsoft::WRL;

CGenericTraversalOrder::CGenericTraversalOrder() {}

HRESULT CGenericTraversalOrder::RuntimeClassInitialize(IItemLayoutResolver* resolver, int maxGroupWidth) {
    RETURN_HR_IF(E_INVALIDARG, !resolver); // 12
    m_layoutResolver = resolver;
    m_maxGroupWidth = maxGroupWidth;
    return S_OK;
}

HRESULT CGenericTraversalOrder::GetAdjacent(const LayoutNavigationDirection direction,
        const POINT startingCell, POINT* endingCell, GUID* itemID) {
    return E_NOTIMPL;
}

HRESULT CGenericTraversalOrder::GetFirst(POINT* endingCell, GUID* itemID) {
    return E_NOTIMPL;
}

HRESULT CGenericTraversalOrder::GetCurrentItemGroup(const POINT& startingCell, GUID* itemID,
        IItemLayoutResolver** groupResolver, POINT* groupRelativeCell) {
    *groupResolver = nullptr;
    Geometry::CRect groupMargins;
    RETURN_IF_FAILED(m_layoutResolver->GetContainerMargins(&groupMargins)); // 22
    m_layoutResolver->GetMaxCellBounds();
    POINT currentGroupsCell = {
        startingCell.x / (groupMargins.left + m_maxGroupWidth + groupMargins.right),
        startingCell.y
    };
    RETURN_IF_FAILED(m_layoutResolver->GetItemByCell(currentGroupsCell, itemID)); // 30
    RETURN_IF_FAILED(m_layoutResolver->GetLayoutResolverForContainer(*itemID, groupResolver)); // 31
    POINT groupStartCell;
    RETURN_IF_FAILED(GetActualGroupStartCell(*itemID, &groupStartCell)); // 34
    *groupRelativeCell = { startingCell.x - groupStartCell.x, startingCell.y - groupStartCell.y };
    return S_OK;
}

HRESULT CGenericTraversalOrder::GetActualGroupStartCell(REFGUID groupID, POINT* cell) {
    RECT targetBounds;
    RETURN_IF_FAILED(m_layoutResolver->GetItemBounds(groupID, &targetBounds)); // 44
    Geometry::CRect groupMargins;
    RETURN_IF_FAILED(m_layoutResolver->GetContainerMargins(&groupMargins)); // 47
    m_layoutResolver->GetMaxCellBounds();
    *cell = {
        targetBounds.left * (groupMargins.left + m_maxGroupWidth + groupMargins.right),
        targetBounds.top
    };
    return S_OK;
}
