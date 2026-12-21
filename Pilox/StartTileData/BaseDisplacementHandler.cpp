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
#include "BaseDisplacementHandler.h"

HRESULT CBaseDisplacementHandler::SetCellArray(ICellArrayManager* cellArrayManager) {
    m_cellArrayManager = cellArrayManager;
    return S_OK;
}

HRESULT CBaseDisplacementHandler::DisplaceItemsFromRect(const Geometry::CRect& targetRect,
        const Geometry::CRect& previousRect) {
    return E_FAIL;
}

Geometry::CRect CBaseDisplacementHandler::_GetAdjacentRect(const Geometry::CRect& displaceTargetRect,
        const Geometry::CRect& displaceBoundingRect, DISPLACEMENT_DIRECTION direction) const {
    Geometry::CRect result;
    switch (direction) {
        case DD_UP:
            result.left = displaceBoundingRect.left;
            result.top = result.bottom = displaceBoundingRect.top - displaceBoundingRect.bottom
                + displaceTargetRect.top;
            break;
        case DD_DOWN:
            result.left = displaceBoundingRect.left;
            result.top = result.bottom = displaceTargetRect.bottom;
            break;
        case DD_LEFT:
            result.left = displaceBoundingRect.left - displaceBoundingRect.right + displaceTargetRect.left;
            result.top = result.bottom = displaceBoundingRect.top;
            break;
        case DD_RIGHT:
            result.left = displaceTargetRect.right;
            result.top = result.bottom = displaceBoundingRect.top;
            break;
    }
    result.right = result.left + displaceBoundingRect.right - displaceBoundingRect.left;
    result.bottom = result.bottom + displaceBoundingRect.bottom - displaceBoundingRect.top;
    return result;
}
