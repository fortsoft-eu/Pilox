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
#include "PushDownDisplacementHandler.h"

CPushDownDisplacementHandler::CPushDownDisplacementHandler() : m_cellArrayManager(nullptr) {}

HRESULT CPushDownDisplacementHandler::RuntimeClassInitialize() {
    return S_OK;
}

HRESULT CPushDownDisplacementHandler::SetCellArray(ICellArrayManager* cellArrayManager) {
    m_cellArrayManager = cellArrayManager;
    return S_OK;
}

HRESULT CPushDownDisplacementHandler::DisplaceItemsFromRect(const Geometry::CRect& targetRect,
        const Geometry::CRect& previousRect) {
    Geometry::CRect arrayDimensions = m_cellArrayManager->GetCurrentCellArrayBounds();
    int pushDownAmount = 0;
    CSet<GUID> itemsCollidingWithTargetRect;
    CSet<GUID> itemsToMove;
    RETURN_IF_FAILED(m_cellArrayManager->GetItemsInRect(targetRect, &itemsCollidingWithTargetRect)); // 37
    bool enumSuccess = itemsCollidingWithTargetRect.Enumerate([&](GUID itemID) -> bool {
        Geometry::CRect itemBounds;
        HRESULT hr = m_cellArrayManager->GetItemBounds(itemID, itemBounds);
        if (SUCCEEDED(hr)) {
            pushDownAmount = max(pushDownAmount, targetRect.bottom - itemBounds.top);
        }
        return SUCCEEDED(hr);
    });
    RETURN_HR_IF(E_FAIL, !enumSuccess); // 47
    if (pushDownAmount != 0) {
        Geometry::CRect itemsRect(arrayDimensions.left, targetRect.top, arrayDimensions.right,
            arrayDimensions.bottom);
        RETURN_IF_FAILED(m_cellArrayManager->GetItemsInRect(itemsRect, &itemsToMove)); // 52
        enumSuccess = itemsToMove.Enumerate([&](GUID itemID) -> bool {
            return SUCCEEDED(m_cellArrayManager->AddIgnoredItem(itemID));
        });
        RETURN_HR_IF(E_FAIL, !enumSuccess); // 58
        enumSuccess = itemsToMove.Enumerate([&](GUID itemID) -> bool {
            Geometry::CRect itemBounds;
            HRESULT hr = m_cellArrayManager->GetItemBounds(itemID, itemBounds);
            if (SUCCEEDED(hr)) {
                itemBounds.MoveTo(itemBounds.left, itemBounds.top + pushDownAmount);
                hr = m_cellArrayManager->MoveItemUncommitted(itemID, itemBounds);
            }
            return SUCCEEDED(hr);
        });
        RETURN_HR_IF(E_FAIL, !enumSuccess); // 71
        enumSuccess = itemsToMove.Enumerate([&](GUID itemID) -> bool {
            return SUCCEEDED(m_cellArrayManager->RemoveIgnoredItem(itemID));
        });
        RETURN_HR_IF(E_FAIL, !enumSuccess); // 77
    }
    return S_OK;
}
