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

#include "ItemLayoutResolver.h"

class CPortraitTileLayoutResolver : public CItemLayoutResolver {
public:
    CPortraitTileLayoutResolver();

    HRESULT RuntimeClassInitialize(LAYOUT_RESOLVER_OPTIONS options);

protected:
    //~ Begin CItemLayoutResolver Interface
    HRESULT _FindTargetDestinationForNewSize(REFGUID itemId, const SIZE& sizeItemCells,
        Geometry::CRect* rcItemBounds) override;
    IItemCellAssignor* _GetCellAssignor() override;
    HRESULT _PrepareLayoutBeforeOperation(const Geometry::CRect& rcSourceCells,
        const Geometry::CRect& rcTargetCells) override;
    HRESULT _CleanupLayoutAfterOperation(const Geometry::CRect& rcSourceCells,
        const Geometry::CRect& rcTargetCells) override;
    HRESULT _RepairLayout() override;
    HRESULT _ModifyItemUncommittedInternal(REFGUID itemID, const RECT& rcDestination,
        const ModificationOperation operation) override;
    HRESULT _CommitChangesInternal() override;
    //~ End CItemLayoutResolver Interface

private:
    bool _IsValidAndEmptyTargetRect(const Geometry::CRect& rcRect);

    Microsoft::WRL::ComPtr<IItemCellAssignor> _spCellAssignor;
    Microsoft::WRL::ComPtr<class CPathCollapseHandler> m_pathCollapseHandler;
    Geometry::CRect m_lastCleanupSource;
    Geometry::CRect m_lastCleanupTarget;
};
