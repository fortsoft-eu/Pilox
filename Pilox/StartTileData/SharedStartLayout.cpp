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

#include "pch.h"

#include "GenericTraversalOrder.h"
#include "GridTraversalOrder.h"
#include "GroupsLayoutResolver.h"
#include "ItemLayoutResolver.h"
#include "LinearTraversalOrder.h"
#include "PortraitTileLayoutResolver.h"
#include "TileGridMetricsCalculator.h"

#include "SharedModelCommon.h"

using namespace Microsoft::WRL;

EXTERN_C STDAPI SharedStartLayout_CreatePortraitLayoutResolver(IItemLayoutResolver** ppLayoutResolver) {
    *ppLayoutResolver = nullptr;

    ComPtr<IItemLayoutResolver> spLayoutResolver;
    RETURN_IF_FAILED(
        MakeAndInitialize<CPortraitTileLayoutResolver>(&spLayoutResolver, LRO_DISPLACE_INTO_NEGATIVE_SPACE));
    *ppLayoutResolver = spLayoutResolver.Detach();
    return S_OK;
}

EXTERN_C STDAPI SharedStartLayout_CreateDesktopPortraitLayoutResolver(
        IItemLayoutResolver** ppLayoutResolver) {
    *ppLayoutResolver = nullptr;

    ComPtr<IItemLayoutResolver> spLayoutResolver;
    RETURN_IF_FAILED(MakeAndInitialize<CPortraitTileLayoutResolver>(&spLayoutResolver, LRO_NONE));
    *ppLayoutResolver = spLayoutResolver.Detach();
    return S_OK;
}

EXTERN_C STDAPI SharedStartLayout_CreateGroupsLayoutResolver(IItemLayoutResolver** ppLayoutResolver) {
    *ppLayoutResolver = nullptr;

    ComPtr<IItemLayoutResolver> layoutResolver;
    RETURN_IF_FAILED(MakeAndInitialize<CGroupsLayoutResolver>(&layoutResolver));

    static constexpr RECT c_GroupsLayoutResolverContainerMargins = {0, 1, 0, 0};

    RETURN_IF_FAILED(layoutResolver->SetContainerMargins(c_GroupsLayoutResolverContainerMargins));
    *ppLayoutResolver = layoutResolver.Detach();
    return S_OK;
}

// @Note: Added in 15063
EXTERN_C STDAPI SharedStartLayout_CreateLayoutTraversalOrder(IItemLayoutResolver* layoutResolver,
        int maxGroupWidth, LayoutOrder order, ILayoutTraversalOrder** ppLayoutTraversalOrder) {
    *ppLayoutTraversalOrder = nullptr;

    ComPtr<ILayoutTraversalOrder> spLayoutTraversalOrder;
    switch (order) {
    case LayoutOrder_Grid:
        RETURN_IF_FAILED(
            MakeAndInitialize<CGridTraversalOrder>(&spLayoutTraversalOrder, layoutResolver, maxGroupWidth));
        break;
    case LayoutOrder_Two:
        RETURN_IF_FAILED(MakeAndInitialize<CGridTraversalOrder>(&spLayoutTraversalOrder, layoutResolver, -1));
        break;
    case LayoutOrder_Linear:
        RETURN_IF_FAILED(
            MakeAndInitialize<CLinearTraversalOrder>(&spLayoutTraversalOrder, layoutResolver, maxGroupWidth));
        break;
    }

    *ppLayoutTraversalOrder = spLayoutTraversalOrder.Detach();
    return S_OK;
}

EXTERN_C STDAPI SharedStartLayout_CreateTileGridMetricsCalculator(TileSizingMode tileSizingMode,
        const float displayWidth, const float displayHeight, const float screenDiagonal,
        ITileGridMetricsCalculator** tileSizeCalculator) {
    *tileSizeCalculator = nullptr;

    ComPtr<ITileGridMetricsCalculator> spTileGridMetricsCalculator;
    RETURN_IF_FAILED(MakeAndInitialize<TileGridMetricsCalculator>(&spTileGridMetricsCalculator,
        tileSizingMode, displayWidth, displayHeight, screenDiagonal));
    *tileSizeCalculator = spTileGridMetricsCalculator.Detach();
    return S_OK;
}
