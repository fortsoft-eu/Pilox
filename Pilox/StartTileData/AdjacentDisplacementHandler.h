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

#include "BaseDisplacementHandler.h"

enum SINGLE_TILE_ADJACENT_OPTION_FLAGS {
    STAOF_NONE = 0,
    STAOF_PREFER_SHORTEST_DISPLACEMENT = 0x1,
    STAOF_DISPLACE_BLOCK_IS_CONTAINED_IN_TARGET = 0x2,
    STAOF_DISPLACE_INTO_NEGATIVE_SPACE = 0x4,
    STAOF_PREFER_SWAP_OVER_DIRECTION_PRIORITY = 0x8,
};

DEFINE_ENUM_FLAG_OPERATORS(SINGLE_TILE_ADJACENT_OPTION_FLAGS);

class CAdjacentDisplacementHandler
        : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        Microsoft::WRL::Implements<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
        CBaseDisplacementHandler>> {
public:
    CAdjacentDisplacementHandler();

    HRESULT RuntimeClassInitialize(CCoSimpleArray<DISPLACEMENT_DIRECTION>& directionPriorities,
        SINGLE_TILE_ADJACENT_OPTION_FLAGS options);

    //~ Begin IItemLayoutDisplacementHandler Interface
    STDMETHODIMP DisplaceItemsFromRect(const Geometry::CRect& targetRect,
        const Geometry::CRect& previousRect) override;
    //~ End IItemLayoutDisplacementHandler Interface

private:
    struct DisplaceResult {
        bool valid;
        Geometry::CPoint offset;
        int distanceMoved{};
        Geometry::CRect displacementDestination;

        DisplaceResult();
    };

    DisplaceResult _TestDisplaceDirection(Geometry::CRect displaceTarget, DISPLACEMENT_DIRECTION direction,
        const Geometry::CRect& previousRect);
    DisplaceResult _ChoosePreferredResult(const CCoSimpleArray<DisplaceResult>& displacementOptions,
        const Geometry::CRect& previousRect);
    HRESULT _DisplaceTilesByResult(Geometry::CRect target, DisplaceResult displaceResult);
    HRESULT _IgnoreTiles(CSet<GUID>& tilesToIgnore);
    void _StopIgnoringTiles(CSet<GUID>& tilesToStopIgnoring);

    CCoSimpleArray<DISPLACEMENT_DIRECTION> m_directionPriorities;
    SINGLE_TILE_ADJACENT_OPTION_FLAGS m_options;
};
