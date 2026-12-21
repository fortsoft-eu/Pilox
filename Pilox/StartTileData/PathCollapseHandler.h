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

#pragma once

#include "ItemLayoutInterfaces.h"

enum EXPAND_COLLAPSE_DIRECTION {
    EXPAND_COLLAPSE_DIRECTION_ROW = 0,
    EXPAND_COLLAPSE_DIRECTION_COLUMN = 1,
};

class CPathCollapseHandler
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        IItemLayoutCollapseHandler> {

public:
    CPathCollapseHandler();

    HRESULT RuntimeClassInitialize(EXPAND_COLLAPSE_DIRECTION expandCollapseDirection);

    //~ Begin IItemLayoutCollapseHandler Interface
    STDMETHODIMP SetCellArray(ICellArrayManager* cellArrayManager) override;
    STDMETHODIMP Collapse(const Geometry::CRect& sourceCells, const Geometry::CRect& targetCells) override;
    //~ End IItemLayoutCollapseHandler Interface

    void EnableSmartCollapse();
    void DisableSmartCollapse();

protected:
    ICellArrayManager* m_cellArrayManager;

private:
    HRESULT _CollapseByOffset(const Geometry::CRect& bounds, const int offset);
    HRESULT _CollapseByPath(const int shiftAmount, CCoSimpleArray<Geometry::CPoint>& path);
    bool _FindEmptyPath(const int firstAxisStart, const int firstAxisMin, const int firstAxisMax,
        const int secondAxis, const int spread, Geometry::CRect& pathMustInclude, const Geometry::CRect&
        pathCannotInclude, bool haveMetIncludeRequirement, CCoSimpleArray<Geometry::CPoint>& path);

    EXPAND_COLLAPSE_DIRECTION m_expandCollapseDirection;
    bool m_smartCollapseEnabled;
};
