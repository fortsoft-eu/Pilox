/**
 * Modifications for Pilox.
 **
 * This is open-source software licensed under the terms of the MIT License.
 *
 * Copyright (c) 2026 ExplorerPatcher Developers
 * Copyright (c) 2026 Petr Červinka - FortSoft <cervinka@fortsoft.eu>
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

#include "ItemLayoutResolver.h"
#include "RefCountedObject.h"

enum DISPLACEMENT_DIRECTION {
    DD_UP = 0,
    DD_DOWN = 1,
    DD_LEFT = 2,
    DD_RIGHT = 3,
    DD_MAX = 4,
};

using RefCountedDirectionArray =
    Microsoft::WRL::ComPtr<CRefCountedObject<CCoSimpleArray<DISPLACEMENT_DIRECTION>>>;

class DECLSPEC_UUID("f56d4a12-5ab3-438f-850d-e633763c12fc") CBaseDisplacementHandler
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        IItemLayoutDisplacementHandler> {
    //~ Begin IItemLayoutDisplacementHandler Interface
    STDMETHODIMP SetCellArray(ICellArrayManager* cellArrayManager) override;
    STDMETHODIMP DisplaceItemsFromRect(const Geometry::CRect& targetRect,
        const Geometry::CRect& previousRect) override;
    //~ End IItemLayoutDisplacementHandler Interface

protected:
    ICellArrayManager* m_cellArrayManager{};

    Geometry::CRect _GetAdjacentRect(const Geometry::CRect& displaceTargetRect,
        const Geometry::CRect& displaceBoundingRect, DISPLACEMENT_DIRECTION direction) const;
};
